#!/usr/bin/env python3
import glob
import os
import re
import sys

os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
out = {}
for p in sorted(glob.glob("src/main/**/*.c", recursive=True) + glob.glob("src/main/**/*.inc", recursive=True)):
    if "psxsdk" in p:
        continue
    t = re.sub(r"//[^\n]*|/\*.*?\*/", "", open(p).read(), flags=re.S)
    for m in re.finditer(r"^((?:static\s+)?[a-zA-Z_][\w \t\*]*?\b(\w+)\s*\([^;{)]*(?:\([^)]*\)[^;{)]*)*\))\s*\{", t, re.M):
        head, name = m.group(1), m.group(2)
        if name in ("if", "while", "for", "switch") or head.lstrip().startswith("static"):
            continue
        out.setdefault(name, re.sub(r"\s+", " ", head.strip()) + ";")
path = sys.argv[1]
contents = "".join("%s\t%s\n" % (n, proto) for n, proto in sorted(out.items()))
previous = open(path).read() if os.path.exists(path) else None
if contents != previous:
    with open(path, "w") as f:
        f.write(contents)
print(len(out), "prototypes")
