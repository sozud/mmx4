#!/usr/bin/env python3
import hashlib
import json
import re
import struct
import subprocess
import sys

CONFIG = "config/x86"
SPLIT = "build/x86/split"
# A relink can't reproduce the timestamp, or the Rich header, which counts the @comp.id stamps
# of the original objects.
TIMESTAMP = 0x35582BE8
RICH = bytes.fromhex("cc6c6253880d0c00880d0c00880d0c00880d0c00a60e0c000c0b0a00890d0c00"
                     "52696368880d0c000000000000000000")
FLAGS = ("/nologo /machine:ix86 /incremental:no /opt:noref,noicf /nodefaultlib /base:0x400000"
         " /subsystem:windows,4.0 /stack:0x100000,0x1000 /heap:0x100000,0x1000"
         " /entry:WinMainCRTStartup /fixed")


def units():
    out = {}
    for line in open(f"{CONFIG}/objects.txt"):
        line = line.strip()
        if line and not line.startswith("#"):
            out[line.lstrip("*").strip()] = line.startswith("*")
    return out


def compiled(unit):
    return "build/x86/obj/" + re.sub(r"(\.part\d+)?\.\w+$", "", unit) + ".obj"


def fix_idata(path):
    """LINK.EXE only folds .idata into .rdata, and fills in the import directory, when the
    sections have the flags of an import library's (read/write, 4-aligned)."""
    data = bytearray(open(path, "rb").read())
    for i in range(struct.unpack_from("<H", data, 2)[0]):
        header = 20 + 40 * i
        name = data[header:header + 8]
        if name.startswith(b".idata"):
            struct.pack_into("<I", data, header + 36, 0xC0300040)
    open(path, "wb").write(data)


def stamp(path):
    data = bytearray(open(path, "rb").read())
    pe = struct.unpack_from("<I", data, 0x3C)[0]
    assert pe == 0xB0, hex(pe)
    data[0x80:0xB0] = RICH
    struct.pack_into("<I", data, pe + 8, TIMESTAMP)
    open(path, "wb").write(data)
    return hashlib.sha1(data).hexdigest()


def main():
    out, wibo, link = sys.argv[1:4]
    from_c = units()
    objs = []
    for unit in json.load(open(f"{SPLIT}/config.json"))["units"]:
        obj = unit["object"]
        if from_c.get(unit["name"]):
            obj = compiled(unit["name"])
        elif "idata" in unit["name"]:
            fix_idata(obj)
        objs.append(obj)
    base = out.rsplit(".", 1)[0]
    with open(f"{base}.rsp", "w") as f:
        f.write(f"{FLAGS} /map:{base}.map /out:{out}\n".replace("build/", "build\\"))
        f.writelines(o.replace("/", "\\") + "\n" for o in objs)
    run = subprocess.run([wibo, link, f"@{base}.rsp"], stdout=subprocess.PIPE,
                         stderr=subprocess.STDOUT, encoding="latin1")
    open(f"{base}.log", "w").write(run.stdout)
    if run.returncode:
        print(run.stdout[:4000])
        sys.exit(f"LINK.EXE failed ({run.returncode}), see {base}.log")
    want = re.search(r"^hash: (\w+)", open(f"{CONFIG}/config.yml").read(), re.M).group(1)
    got = stamp(out)
    n = sum(from_c.values())
    if got != want:
        sys.exit(f"{out}: FAILED ({got}), {n} units linked from C")
    print(f"{out}: OK, {n} of {len(from_c)} units linked from C")


if __name__ == "__main__":
    main()
