#!/usr/bin/env python3
import argparse
import os
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EXPECTED = "picked SLUS_005.61 palette 5 "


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

            handle.write("wait 5250\n" + "pick-working 21\nwait 10\n" * 60 + "quit\n")
        environment = dict(os.environ, SDL_AUDIO_DRIVER="dummy", SDL_AUDIODRIVER="dummy",
                           MMX4_EDITOR_SCRIPT=script)
        if not (sys.platform.startswith("linux") and environment.get("DISPLAY")):
            environment["SDL_VIDEO_DRIVER"] = "dummy"
        else:
            environment["SDL_VIDEO_DRIVER"] = "x11"
        result = subprocess.run([args.binary, "--cue", args.cue, "--replay", replay],
                                cwd=ROOT, env=environment, stdout=subprocess.PIPE,
                                stderr=subprocess.STDOUT, text=True, errors="replace",
                                timeout=850)
    picks = [line for line in result.stdout.splitlines() if "MMX4 editor script: picked" in line]
    print("\n".join(picks[:3]) or "no pick happened")
    if result.returncode != 0:
        print("editor exited with %d" % result.returncode)
        return 1
    return 0 if picks and all(EXPECTED in line for line in picks) else 1


if __name__ == "__main__":
    sys.exit(main())
