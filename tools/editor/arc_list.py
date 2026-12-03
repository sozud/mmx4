#!/usr/bin/env python3
import struct
import sys

SECTOR = 0x800
HANDLERS = {0: "ram", 1: "vram", 2: "vab", 3: "sep"}


def parse(data):
    count, total = struct.unpack_from("<II", data, 0)
    if total != len(data) or 8 + count * 8 > SECTOR:
        raise ValueError("not an ARC container")
    entries = []
    offset = SECTOR
    for i in range(count):
        command, size = struct.unpack_from("<II", data, 8 + i * 8)
        entries.append({
            "index": i,
            "handler": command >> 16,
            "op": (command >> 8) & 0xFF,
            "arg": command & 0xFF,
            "offset": offset,
            "size": size,
        })
        offset += (size + SECTOR - 1) // SECTOR * SECTOR
    return total, entries, offset


def main(paths):
    for path in paths:
        with open(path, "rb") as f:
            data = f.read()
        try:
            total, entries, end = parse(data)
        except ValueError as error:
            print(f"{path}: {error}")
            continue
        ok = "ok" if end == len(data) == total else "MISMATCH"
        print(f"{path}: {len(entries)} entries, total {total:#x}, file {len(data):#x}, end {end:#x} {ok}")
        for e in entries:
            kind = HANDLERS.get(e["handler"], f"h{e['handler']}")
            print(f"  [{e['index']:2}] {kind:4} arg {e['arg']:2} op {e['op']} offset {e['offset']:#8x} size {e['size']:#x}")


if __name__ == "__main__":
    main(sys.argv[1:])
