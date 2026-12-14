#!/usr/bin/env python3
"""usage: python3 tools/x86/configure.py && ninja -f build/x86/build.ninja"""
import glob
import json
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
import ninja_syntax

from link import SPLIT, compiled, units

B = "build/x86"
CONFIG = "config/x86"
WIBO = "tools/msvc/wibo"
MSVC = "tools/msvc/msvc5.0sp3"
DTK = "tools/msvc/dtk"
EXE = "disks/Mega_Man_X4/MMX4.exe"

CFLAGS = {
    "main/win32/soundstream": "/Od /GX",
    "main/win32/game": "/Od /Ob1 /GX",
    "main/win32/mmx4": "/Ogtyb1 /Gs /Gy /GX",
    "main/win32/psxsys": "/Ogtyb1 /Gs /Gy",
    "main/win32/gpu": "/Ogtyb1 /Gs /Gy",
    "main/win32/keyconfig": "/Ogtyb1 /Gs /Gy /GX",
    "main/win32/pccd": "/Ogtyb1 /Gs /Gy /GX",
    "main/win32/sndbank": "/Ogtyb1 /Gs /Gy /GX",
    "main/win32/pc3d88": "/Ogtyb1 /Gs /Gy",
    "main/win32/geom": "/Ogtyb1 /Gs /Gy",
    "main/win32/raster": "/Ogtyb1 /Gs /Gy",
}
NOPP = {"main/win32/geom", "main/win32/raster"}
OBJDIFF_TAG = "v3.8.3"
CATEGORIES = {"game": "Game code", "win32": "Windows port code", "crt": "C runtime"}


def write_objdiff():
    out = []
    for unit, complete in units().items():
        name = os.path.splitext(unit)[0]
        category = ("crt" if unit.startswith("crtlib/") else
                    "win32" if unit.startswith("main/win32/") else "game")
        entry = {"name": name, "target_path": f"{SPLIT}/obj/{name.replace('_', '__')}.o",
                 "metadata": {"complete": complete, "progress_categories": [category]}}
        # objdiff can't read the thread-local (SECREL) relocations in psxsys.obj.
        if not unit.startswith("asm/") and unit != "main/win32/psxsys.cpp":
            entry["base_path"] = compiled(unit)
            source = "src/" + re.sub(r"\.part\d+(?=\.\w+$)", "", unit)
            if os.path.exists(source):
                entry["metadata"]["source_path"] = source
        out.append(entry)
    with open("objdiff.json", "w") as f:
        json.dump({"build_base": False, "build_target": False, "units": out,
                   "progress_categories": [{"id": i, "name": n} for i, n in CATEGORIES.items()]},
                  f, indent=2)


def main():
    os.makedirs(B, exist_ok=True)
    w = ninja_syntax.Writer(open(f"{B}/build.ninja", "w"))
    w.variable("builddir", B)
    cl = (f"{WIBO} {MSVC}/bin/cl.exe /nologo /c $cflags /I{MSVC}/include /Isrc/main/win32 /Fo$out"
          " {} > $out.log 2>&1 || (cat $out.log; exit 1)")
    w.rule("protos", "python3 tools/x86/protos.py $out", description="protos", restat=True)
    w.rule("pp", "tools/x86/pp.sh $in $out.d > $out", depfile="$out.d", deps="gcc",
           description="pp $in")
    w.rule("cc", cl.format("$in"), description="cl $in")
    w.rule("cxx", cl.format("/Tp$in"), description="cl $in")
    w.rule("split", f"{DTK} coff split {CONFIG}/config.yml {B}/split --no-update && touch $out",
           description="split MMX4.exe")
    w.rule("link", f"python3 tools/x86/link.py $out {WIBO} {MSVC}/bin/link.exe",
           description="link $out")

    sources = [s for s in sorted(glob.glob("src/main/**/*.c", recursive=True))
               if "/psxsdk/" not in s]
    protos = f"{B}/protos.txt"
    w.build(protos, "protos",
            implicit=["tools/x86/protos.py"] + sources
            + sorted(glob.glob("src/main/**/*.inc", recursive=True)))
    win32_headers = sorted(glob.glob("src/main/win32/*.h"))
    objs = []
    for src in sources + sorted(glob.glob("src/main/**/*.cpp", recursive=True)):
        key, ext = os.path.splitext(src[len("src/"):])
        obj = f"{B}/obj/{key}.obj"
        objs.append(obj)
        if ext == ".cpp":
            w.build(obj, "cxx", src, implicit=win32_headers,
                    variables={"cflags": CFLAGS.get(key, "/Od")})
            continue
        if key not in NOPP:
            pre = f"{B}/obj/{key}.i.c"
            w.build(pre, "pp", src, implicit=["tools/x86/pp.sh", "tools/x86/x86fix.py", protos])
            src = pre
        w.build(obj, "cc", src, variables={"cflags": CFLAGS.get(key, "/O2")})

    subprocess.run([sys.executable, "tools/x86/libextract.py", f"{MSVC}/lib/libcmt.lib",
                    f"{B}/obj/crtlib/libcmt"], check=True)
    stamp = f"{B}/split.stamp"
    w.build(stamp, "split", implicit=[EXE, DTK] + [f"{CONFIG}/{f}" for f in
                                                   ("config.yml", "symbols.txt", "splits.txt")])
    w.build(f"{B}/MMX4.exe", "link",
            implicit=[stamp, "tools/x86/link.py", f"{CONFIG}/objects.txt"] + objs)
    w.default(f"{B}/MMX4.exe")

    write_objdiff()
    objdiff = f"{B}/objdiff-cli"
    w.rule("download", f"python3 gc/tools/download_tool.py objdiff-cli $out --tag {OBJDIFF_TAG}",
           description="download $out")
    w.build(objdiff, "download")
    w.rule("report", f"{objdiff} report generate -o $out", description="report $out")
    w.build(f"{B}/report.json", "report", implicit=[objdiff, "objdiff.json", stamp] + objs)


if __name__ == "__main__":
    main()
