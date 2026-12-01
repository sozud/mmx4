#!/usr/bin/env python3
"""usage: python3 tools/ps2/dtk_configure.py && ninja -f build/ps2dtk/build.ninja [progress]

Set DTK to use another dtk than the tag gc/configure.py pins.
"""
import os
import re
import sys

sys.path.insert(0, os.getcwd())
import ninja_syntax  # noqa: E402

OUT = "build/ps2dtk"
CONFIG = "config/ps2"
DTK = os.environ.get("DTK", f"{OUT}/tools/dtk")
WIBO = os.environ.get("PS2_WIBO", "build/ps2/tools/wibo")
CC = os.environ.get("PS2_CC", "build/ps2/compilers/mwcps2-3.0.1b95-040309/mwccps2.exe")
LD = os.environ.get("PS2_LD", "build/ps2/compilers/mwcps2-3.0.1b95-040309/mwldps2.exe")
CFLAGS = ("-c -O4,p -inline auto -sdatathreshold 0 -nostdinc -nosyspath -relax_pointers -enum int"
          " -DSKIP_ASM -DMMX4_PS2 -DMMX4_COLLECTION -prefix ps2/prefix.h -i ps2/sysinc -i include"
          " -i include/psy-q-4.0")


def dtk_tag():
    m = re.search(r'^config\.dtk_tag = "([^"]+)"', open("gc/configure.py").read(), re.M)
    if not m:
        sys.exit("gc/configure.py: no config.dtk_tag")
    return m.group(1)


def units():
    """(unit, matching) in objects.txt order; unit = source path relative to src/."""
    out = []
    for line in open(f"{CONFIG}/objects.txt"):
        line = line.strip()
        if not line or line.startswith("#"):
            continue
        out.append((line[1:].strip(), True) if line.startswith("*") else (line, False))
    return out


def main():
    os.makedirs(OUT, exist_ok=True)
    all_units = units()
    n = ninja_syntax.Writer(open(f"{OUT}/build.ninja", "w"))
    n.variable("python", sys.executable)
    if "DTK" not in os.environ:
        n.rule("download", "$python gc/tools/download_tool.py dtk $out --tag $tag",
               description="download $out")
        n.build(DTK, "download", implicit=["gc/tools/download_tool.py", "gc/configure.py"],
                variables={"tag": dtk_tag()})
    n.rule("split", f"{DTK} dol split {CONFIG}/config.yml {OUT}/split && touch $out",
           description="dtk split", restat=True)
    # empty environment: mwccps2 reads uninitialised memory, so its output depends on it.
    n.rule("cc", f"env -i {WIBO} {CC} {CFLAGS} $in -o $out", description="mwcc $in")
    n.rule("lcf", "$python tools/ps2/dtk_lcf.py $config $symbols $lcf $rsp $overrides",
           description="lcf")
    n.rule("ld", f"env -i {WIBO} {LD} -nodead -nostdlib -map -o $out $lcf @$rsp",
           description="mwld $out")
    n.rule("mwo3", f"{DTK} mwo3 elf2mwo3 $in $out --name mmx4.bin --id 5", description="mwo3 $out")
    n.rule("check", "cmp $in disks/ps2/MMX4.BIN && echo 'MMX4.BIN: OK' && touch $out",
           description="check $in")
    n.rule("objdiff_json", "$python tools/ps2/dtk_objdiff.py", description="objdiff.json")

    stamp = f"{OUT}/split.stamp"
    n.build(stamp, "split", implicit=[f"{CONFIG}/config.yml", f"{CONFIG}/symbols.txt",
                                      f"{CONFIG}/splits.txt", DTK])
    split_objs = []
    c_objs = {}
    for unit, matching in all_units:
        base = unit[:-2] if unit.endswith(".c") else unit
        split_objs.append(f"{OUT}/split/obj/{base}.o")
        src = f"src/{unit}"
        if os.path.exists(src):
            c_objs[unit] = (f"{OUT}/src/{base}.o", matching)
            n.build(c_objs[unit][0], "cc", src)
    n.build(split_objs, "phony", stamp)

    overrides = [f"{u}={o}" for u, (o, m) in c_objs.items() if m]
    linked = [o for u, (o, m) in c_objs.items() if m]
    lcf, rsp = f"{OUT}/mmx4.lcf", f"{OUT}/mmx4.rsp"
    n.build([lcf, rsp], "lcf", implicit=[stamp, f"{CONFIG}/symbols.txt", "tools/ps2/dtk_lcf.py"],
            variables={"config": f"{OUT}/split/config.json", "symbols": f"{CONFIG}/symbols.txt",
                       "lcf": lcf, "rsp": rsp, "overrides": " ".join(overrides)})
    n.build(f"{OUT}/mmx4.elf", "ld", implicit=[lcf, rsp, stamp] + linked,
            variables={"lcf": lcf, "rsp": rsp})
    n.build(f"{OUT}/MMX4.BIN", "mwo3", f"{OUT}/mmx4.elf", implicit=[DTK])
    n.build(f"{OUT}/MMX4.BIN.ok", "check", f"{OUT}/MMX4.BIN")
    n.default(f"{OUT}/MMX4.BIN.ok")
    n.build("objdiff.json", "objdiff_json", implicit=[f"{CONFIG}/objects.txt", "tools/ps2/dtk_objdiff.py"])
    n.build("progress", "phony", ["objdiff.json", stamp] + [o for o, _ in c_objs.values()])
    print(f"{OUT}/build.ninja: {len(all_units)} units, {len(c_objs)} with source, "
          f"{len(linked)} linked from C")


if __name__ == "__main__":
    main()
