#!/usr/bin/env python3
import os
import sys


def members(data):
    assert data[:8] == b"!<arch>\n"
    pos, longnames = 8, b""
    while pos + 60 <= len(data):
        hdr = data[pos:pos + 60]
        name = hdr[:16].decode("latin1").rstrip()
        size = int(hdr[48:58].decode().strip())
        body = data[pos + 60:pos + 60 + size]
        pos += 60 + size + (size & 1)
        if name == "//":
            longnames = body
            continue
        if name == "/" or name == "":
            continue
        if name.startswith("/") and name[1:].isdigit():
            off = int(name[1:])
            end = longnames.find(b"\0", off)
            name = longnames[off:end].decode("latin1")
        yield name.rstrip("/"), body


def main():
    lib, out = sys.argv[1], sys.argv[2]
    os.makedirs(out, exist_ok=True)
    seen = {}
    for name, body in members(open(lib, "rb").read()):
        if body[:2] != b"\x4c\x01":
            continue
        base = os.path.basename(name.replace("\\", "/")).replace(".obj", "")
        seen[base] = seen.get(base, 0) + 1
        fn = base if seen[base] == 1 else "%s_%d" % (base, seen[base])
        open(os.path.join(out, fn + ".obj"), "wb").write(body)
    print(sum(seen.values()), "objects")


main()
