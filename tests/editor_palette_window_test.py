#!/usr/bin/env python3
import argparse
import os
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
X_AREA = "160x200+560+580"

SCRIPT = """\
wait 400
ui-edit
wait 5
ui-shot {d}/before.png
pick-player -16
wait 3
ui-color 3
wait 2
ui-rgb 31 0 0
wait 3
expect ARC/COL00_0X.ARC 0 3 801f
expect ARC/PL00_U.ARC 0 3 801f
expect-vram 0 3 801f
ui-shot {d}/colour3.png
ui-color 5
wait 2
ui-rgb 0 31 0
wait 3
expect-vram 0 5 83e0
ui-shot {d}/colour5.png
undo
wait 3
expect-vram 0 5 D306
ui-play
wait 60
expect-vram 0 3 801f
quit
"""


def changed_pixels(before, after):
    result = subprocess.run(["compare", "-metric", "AE", "-crop", X_AREA, before, after,
                             "null:"], stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                            text=True)
    return int(float(result.stdout.split()[0]))


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--binary", required=True)
    parser.add_argument("--cue", required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as temp:
        script = os.path.join(temp, "script.txt")
        with open(script, "w") as handle:
            handle.write(SCRIPT.format(d=temp))
        environment = dict(os.environ, SDL_VIDEO_DRIVER="x11", SDL_AUDIO_DRIVER="dummy",
                           SDL_AUDIODRIVER="dummy", MMX4_ORACLE_SCENE="initial-stage",
                           MMX4_DIRECT_STAGE="0", MMX4_DIRECT_SUBSTAGE="0",
                           MMX4_DIRECT_CHECKPOINT="0", MMX4_DIRECT_CHARACTER="0",
                           MMX4_EDITOR_SCRIPT=script)
        result = subprocess.run([args.binary, "--cue", args.cue], cwd=ROOT, env=environment,
                                stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                                text=True, errors="replace", timeout=400)
        lines = [line for line in result.stdout.splitlines() if "MMX4 editor" in line]
        print("\n".join(lines[-5:]))
        if result.returncode != 0 or "MMX4 editor script: done" not in lines:
            print("editor exited with %d" % result.returncode)
            return 1
        before = os.path.join(temp, "before.png")
        status = 0
        for name in ("colour3", "colour5"):
            count = changed_pixels(before, os.path.join(temp, name + ".png"))
            print("%s: %d window pixels changed around X" % (name, count))

            if count < 2000:
                status = 1
        return status


if __name__ == "__main__":
    sys.exit(main())
