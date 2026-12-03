#!/usr/bin/env python3
import argparse
import os
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ORIGINAL, EDITED = "ADFA", "001F"
FRAMES = 700


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--binary", required=True)
    parser.add_argument("--cue", required=True)
    args = parser.parse_args()
    replay = os.path.join(ROOT, "tools", "oracle", "recordings",
                          "intro-20260912-153816-normalized.mmx4r")
    with tempfile.TemporaryDirectory() as temp:
        script = os.path.join(temp, "script.txt")
        with open(script, "w") as handle:
            handle.write("wait 250\npick-player -16\nwait 1\n")
            handle.write("set-picked-all 3 %s\nwait 1\nexpect-vram 0 3 %s\n" % (EDITED, EDITED))
            handle.write("vram 0 3\nwait 1\n" * FRAMES)
            handle.write("quit\n")
        environment = dict(os.environ, SDL_AUDIO_DRIVER="dummy", SDL_AUDIODRIVER="dummy",
                           MMX4_EDITOR_SCRIPT=script)
        if not (sys.platform.startswith("linux") and environment.get("DISPLAY")):
            environment["SDL_VIDEO_DRIVER"] = "dummy"
        else:
            environment["SDL_VIDEO_DRIVER"] = "x11"
        result = subprocess.run([args.binary, "--cue", args.cue, "--replay", replay],
                                cwd=ROOT, env=environment, stdout=subprocess.PIPE,
                                stderr=subprocess.STDOUT, text=True, errors="replace",
                                timeout=280)
    colours = [line.split()[-1] for line in result.stdout.splitlines()
               if "MMX4 editor script: vram 0:3" in line]
    episodes = sum(1 for a, b in zip(colours, colours[1:]) if a != EDITED and b == EDITED)
    print("%d frames, %d effect episodes ended on the edited colour, values %s" %
          (len(colours), episodes, sorted(set(colours))))
    if result.returncode != 0 or len(colours) != FRAMES:
        print("\n".join(l for l in result.stdout.splitlines() if "MMX4 editor" in l)[-2000:])
        return 1
    if ORIGINAL in colours:
        print("the original colour came back")
        return 1
    if episodes == 0:
        print("no palette effect was seen")
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
