#!/usr/bin/env python3
import argparse
import os
import shutil
import sys

SECTOR = 2352
USER = 2048
DATA_OFFSET = 24


class PatchError(Exception):
    pass




def fingerprint(data):

    value = 14695981039346656037
    for byte in data:
        value = ((value ^ byte) * 1099511628211) & 0xFFFFFFFFFFFFFFFF
    return value


def parse_patch(text):
    lines = text.splitlines()
    if not lines or lines[0].strip() != "MMX4PAL 1":
        raise PatchError("not an MMX4PAL 1 patch")
    blocks = []
    for number, line in enumerate(lines[1:], 2):
        words = line.split()
        if not words or words[0].startswith("#"):
            continue
        if words[0] == "file" and len(words) == 11 and words[2] == "region" and \
                words[5] == "fingerprint" and words[7] == "lba" and words[9] == "index":
            blocks.append({"file": words[1], "region": int(words[3], 16),
                           "colors": int(words[4]), "fingerprint": int(words[6], 16),
                           "lba": int(words[8]), "patches": []})
        elif words[0] == "patch" and len(words) == 6 and words[2] == "old" and words[4] == "new":
            if not blocks:
                raise PatchError("line %d: patch before any file line" % number)
            old, new = bytes.fromhex(words[3]), bytes.fromhex(words[5])
            if len(old) != 2 or len(new) != 2:
                raise PatchError("line %d: colours are two bytes" % number)
            block = blocks[-1]
            offset = int(words[1], 16)
            if not block["region"] <= offset < block["region"] + block["colors"] * 2 or offset & 1:
                raise PatchError("line %d: 0x%x is outside the palette region" % (number, offset))
            if any(p[0] == offset for p in block["patches"]):
                raise PatchError("line %d: 0x%x is patched twice" % (number, offset))
            block["patches"].append((offset, old, new))
        else:
            raise PatchError("line %d: not understood: %s" % (number, line))
    return blocks


def check_block(block, read):

    region = read(block["region"], block["colors"] * 2)
    if fingerprint(region) != block["fingerprint"]:
        raise PatchError("%s does not match this patch (fingerprint differs)" % block["file"])
    for offset, old, _new in block["patches"]:
        if read(offset, 2) != old:
            raise PatchError("%s: old bytes differ at 0x%x" % (block["file"], offset))




def _edc_table():
    table = []
    for i in range(256):
        value = i
        for _ in range(8):
            value = (value >> 1) ^ (0xD8018001 if value & 1 else 0)
        table.append(value)
    return table


EDC_TABLE = _edc_table()
ECC_F = [0] * 256
ECC_B = [0] * 256
for _i in range(256):
    _j = ((_i << 1) ^ (0x11D if _i & 0x80 else 0)) & 0xFF
    ECC_F[_i] = _j
    ECC_B[_i ^ _j] = _i


def edc(data):
    value = 0
    for byte in data:
        value = (value >> 8) ^ EDC_TABLE[(value ^ byte) & 0xFF]
    return value


def _ecc(sector, major_count, minor_count, major_mult, minor_inc, dest):
    size = major_count * minor_count
    for major in range(major_count):
        index = (major >> 1) * major_mult + (major & 1)
        a = b = 0
        for _ in range(minor_count):
            value = sector[12 + index]
            index += minor_inc
            if index >= size:
                index -= size
            a ^= value
            b ^= value
            a = ECC_F[a]
        a = ECC_B[ECC_F[a] ^ b]
        sector[dest + major] = a
        sector[dest + major + major_count] = a ^ b


def fix_sector(sector):

    if sector[15] != 2 or sector[18] & 0x20:
        raise PatchError("sector is not Mode 2 Form 1")
    sector[2072:2076] = edc(sector[16:2072]).to_bytes(4, "little")
    header = bytes(sector[12:16])
    sector[12:16] = b"\0\0\0\0"
    _ecc(sector, 86, 24, 2, 86, 2076)
    _ecc(sector, 52, 43, 86, 88, 2248)
    sector[12:16] = header



class Disc:
    def __init__(self, path):
        self.file = open(path, "rb")
        self.files = {}
        pvd = self.user(16)
        if pvd[1:6] != b"CD001":
            raise PatchError("%s: no ISO 9660 volume" % path)
        self._walk(pvd[156:156 + 34], "")

    def user(self, lba):
        self.file.seek(lba * SECTOR + DATA_OFFSET)
        data = self.file.read(USER)
        if len(data) != USER:
            raise PatchError("sector %d is past the end of the image" % lba)
        return data

    def _walk(self, record, prefix):
        lba = int.from_bytes(record[2:6], "little")
        size = int.from_bytes(record[10:14], "little")
        data = b"".join(self.user(lba + i) for i in range((size + USER - 1) // USER))
        position = 0
        while position < size:
            length = data[position]
            if length == 0:
                position = (position // USER + 1) * USER
                continue
            entry = data[position:position + length]
            name = entry[33:33 + entry[32]]
            position += length
            if name in (b"\0", b"\1"):
                continue
            name = name.decode("ascii").split(";")[0]
            if entry[25] & 2:
                self._walk(entry, prefix + name + "/")
            else:
                self.files[prefix + name] = (int.from_bytes(entry[2:6], "little"),
                                             int.from_bytes(entry[10:14], "little"))




def apply_dir(blocks, source, out):

    results = {}
    for block in blocks:
        path = os.path.join(source, *block["file"].split("/"))
        if block["file"] not in results:
            if not os.path.isfile(path):
                raise PatchError("%s: no such file" % path)
            with open(path, "rb") as handle:
                results[block["file"]] = bytearray(handle.read())
        data = results[block["file"]]
        check_block(block, lambda offset, size: bytes(data[offset:offset + size]))
        for offset, _old, new in block["patches"]:
            data[offset:offset + 2] = new
    if out:
        for name, data in results.items():
            target = os.path.join(out, *name.split("/"))
            os.makedirs(os.path.dirname(target), exist_ok=True)
            with open(target + ".tmp", "wb") as handle:
                handle.write(data)
            os.replace(target + ".tmp", target)
    return results


def apply_bin(blocks, source, out):

    disc = Disc(source)
    changes = {}
    for block in blocks:
        if block["file"] not in disc.files:
            raise PatchError("%s is not on the disc" % block["file"])
        lba, size = disc.files[block["file"]]
        if lba != block["lba"]:
            raise PatchError("%s is at sector %d, the patch expects %d" %
                             (block["file"], lba, block["lba"]))
        if block["region"] + block["colors"] * 2 > size:
            raise PatchError("%s is smaller than the palette region" % block["file"])
        def read(offset, count, lba=lba):
            data = b"".join(disc.user(lba + s) for s in
                            range(offset // USER, (offset + count - 1) // USER + 1))
            start = offset % USER
            return data[start:start + count]

        check_block(block, read)
        for offset, _old, new in block["patches"]:
            for k in range(2):
                changes.setdefault(lba + (offset + k) // USER, {})[(offset + k) % USER] = new[k]
    if out:
        shutil.copyfile(source, out + ".tmp")
        with open(out + ".tmp", "r+b") as handle:
            for lba, bytes_ in sorted(changes.items()):
                handle.seek(lba * SECTOR)
                sector = bytearray(handle.read(SECTOR))
                for position, value in bytes_.items():
                    sector[DATA_OFFSET + position] = value
                fix_sector(sector)
                handle.seek(lba * SECTOR)
                handle.write(sector)
        os.replace(out + ".tmp", out)
    disc.file.close()
    return changes


def main(argv=None):
    parser = argparse.ArgumentParser(description="Apply an MMX4 palette patch (.mmx4pal, written by the stage editor).")
    parser.add_argument("command", choices=["check", "apply"])
    parser.add_argument("patch")
    group = parser.add_mutually_exclusive_group(required=True)
    group.add_argument("--dir", help="directory of extracted disc files")
    group.add_argument("--bin", help="raw MODE2/2352 disc image")
    parser.add_argument("--out", help="output directory (--dir) or image (--bin)")
    args = parser.parse_args(argv)
    if args.command == "apply" and not args.out:
        parser.error("apply needs --out")
    if args.out and os.path.abspath(args.out) == os.path.abspath(args.bin or args.dir):
        parser.error("--out must differ from the input")
    try:
        with open(args.patch, encoding="ascii") as handle:
            blocks = parse_patch(handle.read())
        out = args.out if args.command == "apply" else None
        if args.dir:
            apply_dir(blocks, args.dir, out)
        else:
            apply_bin(blocks, args.bin, out)
    except (PatchError, OSError, ValueError) as error:
        print("palette_patch: %s" % error, file=sys.stderr)
        return 1
    count = sum(len(b["patches"]) for b in blocks)
    print("%s: %d colour(s) in %d file block(s)" %
          ("applied" if args.command == "apply" else "ok", count, len(blocks)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
