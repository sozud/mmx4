#!/usr/bin/env python3
"""usage: dtk_lcf.py CONFIG_JSON SYMBOLS OUT.lcf OUT.rsp [UNIT=OBJECT...]

UNIT=OBJECT links OBJECT in place of the unit's split object. ABS symbols are the main executable's.
"""
import json
import re
import sys

config, symbols, lcf, rsp = sys.argv[1:5]
override = dict(a.split("=", 1) for a in sys.argv[5:])
TEXT_START = 0x662EC0

absolute = []
entry = None
for line in open(symbols):
    m = re.match(r"(\S+) = (\S+):0x([0-9A-Fa-f]+);", line)
    if not m:
        continue
    name, sect, addr = m.group(1), m.group(2), int(m.group(3), 16)
    if sect == "ABS":
        absolute.append(f"\t{name} = 0x{addr:08X};\n")
    elif sect == ".text" and addr == TEXT_START and entry is None:
        entry = name
if entry is None:
    sys.exit(f"no symbol at the start of .text ({TEXT_START:#x})")

with open(lcf, "w") as f:
    f.write("MEMORY {\n")
    f.write(f"\t.text : ORIGIN = 0x{TEXT_START:08X}, LENGTH = 0\n")
    f.write("\t.data : ORIGIN = AFTER(.text), LENGTH = 0\n")
    f.write("\t.rodata : ORIGIN = AFTER(.data), LENGTH = 0\n")
    f.write("\t.bss : ORIGIN = AFTER(.rodata), LENGTH = 0\n")
    f.write("}\n\nSECTIONS {\n")
    f.write("\t.text : { * (.text) } > .text\n")
    f.write("\t.data : { ALIGNALL(8); * (.data) } > .data\n")
    f.write("\t.rodata : { * (.rodata) } > .rodata\n")
    f.write("\t.bss : { ALIGNALL(8); * (.bss) } > .bss\n\n")
    f.writelines(absolute)
    f.write("}\n")

units = json.load(open(config))["units"]
with open(rsp, "w") as f:
    f.write(f"-main {entry}\n")
    for u in units:
        f.write(override.get(u["name"], u["object"]) + "\n")
print(f"{lcf}: {len(units)} objects, {len(override)} from C, {len(absolute)} ABS symbols")
