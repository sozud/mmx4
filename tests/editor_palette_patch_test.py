#!/usr/bin/env python3
import hashlib
import os
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tools", "editor"))
import palette_patch as pp
SYNC = b"\x00" + b"\xff" * 10 + b"\x00"


def bcd(value):
    return (value // 10) << 4 | value % 10


def raw_sector(lba, user):

    frames = lba + 150
    header = bytes([bcd(frames // 4500), bcd(frames // 75 % 60), bcd(frames % 75), 2])
    sector = bytearray(SYNC + header + b"\0\0\x08\0" * 2 + user + b"\0" * 280)
    pp.fix_sector(sector)
    return sector


def record(name, lba, size, directory=False):
    body = bytes([0, 0]) + lba.to_bytes(4, "little") + lba.to_bytes(4, "big") + \
        size.to_bytes(4, "little") + size.to_bytes(4, "big") + bytes(7) + \
        bytes([2 if directory else 0, 0, 0]) + b"\1\0\0\1" + bytes([len(name)]) + name
    if len(body) & 1:
        body += b"\0"
    return bytes([len(body)]) + body[1:]


def palette_file():

    data = bytearray((i * 37 + 11) & 0xFF for i in range(0x1800))
    return data


def build_disc(path, file_data):

    sectors = [bytes(2048)] * 16
    pvd = bytearray(2048)
    pvd[0:6] = b"\x01CD001"
    root = record(b"\0", 18, 2048, True)
    pvd[156:156 + len(root)] = root
    sectors.append(bytes(pvd))
    sectors.append(bytes(2048))
    root_dir = record(b"\0", 18, 2048, True) + record(b"\1", 18, 2048, True) + \
        record(b"ARC", 19, 2048, True)
    sectors.append(root_dir.ljust(2048, b"\0"))
    arc_dir = record(b"\0", 19, 2048, True) + record(b"\1", 18, 2048, True) + \
        record(b"COL00_0X.ARC;1", 20, len(file_data))
    sectors.append(arc_dir.ljust(2048, b"\0"))
    for i in range(0, len(file_data), 2048):
        sectors.append(bytes(file_data[i:i + 2048]).ljust(2048, b"\0"))
    sectors.append(bytes(2048))
    with open(path, "wb") as handle:
        for lba, user in enumerate(sectors):
            handle.write(raw_sector(lba, user))


def patch_text(data, edits, region=0x7F0, colors=32, lba=20, fingerprint=None):
    if fingerprint is None:
        fingerprint = pp.fingerprint(data[region:region + colors * 2])
    lines = ["MMX4PAL 1", "# test",
             "file ARC/COL00_0X.ARC region 0x%x %d fingerprint %016x lba %d index 1" %
             (region, colors, fingerprint, lba)]
    for offset, value in edits:
        lines.append("patch 0x%x old %s new %s" %
                     (offset, bytes(data[offset:offset + 2]).hex(), value.to_bytes(2, "little").hex()))
    return "\n".join(lines) + "\n"


class Checksums(unittest.TestCase):
    def test_known_answer(self):

        user = bytes((i * 7 + 3) & 0xFF for i in range(2048))
        sector = raw_sector(1234, user)
        self.assertEqual(pp.edc(b"123456789"), 0x6EC2EDC4)
        self.assertEqual(hashlib.sha256(sector).hexdigest(), KNOWN_SECTOR)

    def test_header_ignored_by_ecc(self):
        a, b = raw_sector(5, bytes(2048)), raw_sector(6, bytes(2048))
        self.assertEqual(a[2076:], b[2076:])

    def test_refuses_form2(self):
        sector = bytearray(raw_sector(5, bytes(2048)))
        sector[18] |= 0x20
        with self.assertRaises(pp.PatchError):
            pp.fix_sector(sector)


class Parsing(unittest.TestCase):
    def test_errors(self):
        data = palette_file()
        good = patch_text(data, [(0x7F2, 0x1234)])
        self.assertEqual(len(pp.parse_patch(good)[0]["patches"]), 1)
        for text, message in [
            ("MMX4PAL 2\n", "not an MMX4PAL"),
            ("MMX4PAL 1\npatch 0x800 old 0000 new 0000\n", "before any file"),
            (good + "patch 0x7f2 old 0000 new 0000\n", "twice"),
            (good + "patch 0x900 old 0000 new 0000\n", "outside"),
            (good + "patch 0x7f3 old 0000 new 0000\n", "outside"),
            (good + "bogus\n", "not understood"),
        ]:
            with self.assertRaisesRegex(pp.PatchError, message):
                pp.parse_patch(text)


class Apply(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.dir = self.temp.name
        self.data = palette_file()
        self.bin = os.path.join(self.dir, "disc.bin")
        build_disc(self.bin, self.data)
        self.extracted = os.path.join(self.dir, "files", "ARC")
        os.makedirs(self.extracted)
        with open(os.path.join(self.extracted, "COL00_0X.ARC"), "wb") as handle:
            handle.write(self.data)

    def tearDown(self):
        self.temp.cleanup()

    def write_patch(self, text):
        path = os.path.join(self.dir, "p.mmx4pal")
        with open(path, "w") as handle:
            handle.write(text)
        return path

    def test_bin_with_checksums(self):

        patch = self.write_patch(patch_text(self.data, [(0x7FE, 0x7C00), (0x800, 0x001F)]))
        out = os.path.join(self.dir, "out.bin")
        self.assertEqual(pp.main(["apply", patch, "--bin", self.bin, "--out", out]), 0)
        before, after = open(self.bin, "rb").read(), open(out, "rb").read()
        self.assertEqual(len(before), len(after))
        changed = {i // pp.SECTOR for i in range(len(before)) if before[i] != after[i]}
        self.assertEqual(changed, {20, 21})
        for lba in range(len(after) // pp.SECTOR):
            sector = bytearray(after[lba * pp.SECTOR:(lba + 1) * pp.SECTOR])
            fixed = bytearray(sector)
            pp.fix_sector(fixed)
            self.assertEqual(fixed, sector, "bad checksums in sector %d" % lba)
        disc = pp.Disc(out)
        self.assertEqual(disc.files["ARC/COL00_0X.ARC"], (20, len(self.data)))
        self.assertEqual(disc.user(20)[0x7FE:0x800], b"\x00\x7c")
        self.assertEqual(disc.user(21)[0:2], b"\x1f\x00")
        disc.file.close()

        self.assertEqual(pp.main(["check", patch, "--bin", out]), 1)
    def test_noop_is_identical(self):
        patch = self.write_patch(patch_text(self.data, []))
        out = os.path.join(self.dir, "out.bin")
        self.assertEqual(pp.main(["apply", patch, "--bin", self.bin, "--out", out]), 0)
        self.assertEqual(open(self.bin, "rb").read(), open(out, "rb").read())

    def test_mismatch_writes_nothing(self):
        out = os.path.join(self.dir, "out.bin")
        for text in [patch_text(self.data, [(0x7F2, 1)], fingerprint=1),
                     patch_text(self.data, [(0x7F2, 1)], lba=21)]:
            patch = self.write_patch(text)
            self.assertEqual(pp.main(["apply", patch, "--bin", self.bin, "--out", out]), 1)
            self.assertFalse(os.path.exists(out))
            self.assertFalse(os.path.exists(out + ".tmp"))

    def test_directory(self):
        patch = self.write_patch(patch_text(self.data, [(0x7F2, 0x1234)]))
        out = os.path.join(self.dir, "patched")
        self.assertEqual(pp.main(["apply", patch, "--dir", os.path.join(self.dir, "files"),
                                  "--out", out]), 0)
        result = open(os.path.join(out, "ARC", "COL00_0X.ARC"), "rb").read()
        expected = bytearray(self.data)
        expected[0x7F2:0x7F4] = b"\x34\x12"
        self.assertEqual(result, bytes(expected))
        self.assertEqual(pp.main(["check", patch, "--dir", out]), 1)
        self.assertEqual(pp.main(["check", patch, "--dir", self.dir]), 1)

KNOWN_SECTOR = "8886a1168f2a9c20e73dbe6719098b7c05744ed6637029b15b693343fa5a669e"

if __name__ == "__main__":
    unittest.main()
