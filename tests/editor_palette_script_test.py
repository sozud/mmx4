#!/usr/bin/env python3
import argparse
import os
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

SCRIPT = """\
wait 400
pause
wait 2
shot {shot}
set ARC/PL00_U.ARC 0 5 7c00
wait 2
expect-vram 0 5 7c00
expect-shown-changed {shot}
expect ARC/COL00_0X.ARC 0 5 D306
undo
wait 2
expect-vram 0 5 D306
resume
pick-player -16
wait 1
set-picked-all 3 001f
set-picked-all 4 03e0
wait 1
expect ARC/COL00_0X.ARC 0 3 001f
expect ARC/PL00_U.ARC 0 3 001f
expect-live ARC/COL00_0X.ARC 0 3 001f
expect-live ARC/PL00_U.ARC 0 3 001f
expect-vram 0 3 001f
undo
wait 1
expect-vram 0 4 C6BB
expect-vram 0 3 001f
undo
wait 1
expect-vram 0 3 ADFA
expect ARC/PL00_U.ARC 0 3 ADFA
redo
redo
wait 1
expect-vram 0 4 03e0
pick 100 180
wait 1
expect-shared
set ARC/COL00_0X.ARC 116 5 7c00
wait 1
expect-vram 116 5 7c00
pick 150 150
wait 1
set-picked 5 7c00
wait 1
expect-live-picked 5 7c00
set SLUS_005.61 0 15 801f
wait 1
expect-live SLUS_005.61 0 15 801f
save {project}
restart
wait 300
expect-live ARC/COL00_0X.ARC 0 3 001f
expect-vram 0 3 001f
expect-vram 116 5 7c00
load {project}
wait 2
expect ARC/PL00_U.ARC 0 4 03e0
load-fail {other}
wait 2
expect ARC/PL00_U.ARC 0 4 03e0
quit
"""


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--binary", required=True)
    parser.add_argument("--cue", required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as temp:
        project = os.path.join(temp, "project")
        other = os.path.join(temp, "other")
        os.makedirs(other)

        with open(os.path.join(other, "palettes.mmx4pal"), "w") as handle:
            handle.write("MMX4PAL 1\nfile ARC/COL00_0X.ARC region 0x800 2048 "
                         "fingerprint 0123456789abcdef lba 32 index 1\n"
                         "patch 0x806 old faad new 1f00\n")
        script = os.path.join(temp, "script.txt")
        with open(script, "w") as handle:
            handle.write(SCRIPT.format(project=project, other=other,
                                        shot=os.path.join(temp, "paused.ppm")))
        environment = dict(os.environ, SDL_AUDIO_DRIVER="dummy",
                           SDL_AUDIODRIVER="dummy", MMX4_ORACLE_SCENE="initial-stage",
                           MMX4_DIRECT_STAGE="0", MMX4_DIRECT_SUBSTAGE="0",
                           MMX4_DIRECT_CHECKPOINT="0", MMX4_DIRECT_CHARACTER="0",
                           MMX4_EDITOR_SCRIPT=script)
        if not (sys.platform.startswith("linux") and environment.get("DISPLAY")):
            environment["SDL_VIDEO_DRIVER"] = "dummy"
        else:
            environment["SDL_VIDEO_DRIVER"] = "x11"
        result = subprocess.run([args.binary, "--cue", args.cue], cwd=ROOT, env=environment,
                                stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                                text=True, errors="replace", timeout=240)
        lines = [line for line in result.stdout.splitlines() if "MMX4 editor" in line]
        print("\n".join(lines))
        if result.returncode != 0 or "MMX4 editor script: done" not in lines:
            print("editor exited with %d" % result.returncode)
            return 1
        patch = os.path.join(project, "palettes.mmx4pal")
        text = open(patch).read()
        print(text)
        if text.count("\npatch ") != 9 or "file SLUS_005.61 " not in text or "file ARC/ST00_00.ARC " not in text:
            print("expected 9 colours, including SLUS and the ST00_00 animation frames")
            return 1
        disc = os.path.join(os.path.dirname(args.cue), "mmx4.us.bin")
        check = subprocess.run([sys.executable, "-I",
                                os.path.join(ROOT, "tools", "editor", "palette_patch.py"),
                                "check", patch, "--bin", disc])
        return check.returncode


if __name__ == "__main__":
    sys.exit(main())
