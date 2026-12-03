#!/usr/bin/env python3

import argparse
import os
import selectors
import subprocess
import time


CASES = (
    (0, 0, "32x8, 86 placeable screens, 86 layout IDs"),
    (0, 1, "32x8, 157 placeable screens, 157 layout IDs"),
    (1, 0, "28x9, 121 placeable screens, 123 layout IDs"),
)


def boot(binary, cue, stage, substage, expected):
    environment = os.environ.copy()
    environment.update(
        SDL_AUDIODRIVER="dummy",
        MMX4_ORACLE_SCENE="initial-stage",
        MMX4_DIRECT_STAGE=str(stage),
        MMX4_DIRECT_SUBSTAGE=str(substage),
        MMX4_DIRECT_CHECKPOINT="0",
        MMX4_DIRECT_CHARACTER="0",
    )
    process = subprocess.Popen(
        [binary, "--cue", cue],
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        env=environment,
        bufsize=0,
    )
    lines = bytearray()
    marker = f"MMX4 editor: attached stage {stage}-{substage} ({expected}".encode()
    selector = selectors.DefaultSelector()
    selector.register(process.stdout, selectors.EVENT_READ)
    try:
        deadline = time.monotonic() + 30
        while time.monotonic() < deadline:
            if process.poll() is not None:
                break
            if selector.select(timeout=0.2):
                chunk = os.read(process.stdout.fileno(), 65536)
                lines.extend(chunk)
                if marker in lines:
                    time.sleep(0.3)
                    if process.poll() is not None:
                        break
                    print(f"stage {stage}-{substage}: attached ({expected})")
                    return
        raise AssertionError(
            f"stage {stage}-{substage} did not attach:\n"
            + lines.decode(errors="replace")[-4000:]
        )
    finally:
        selector.close()
        process.terminate()
        try:
            process.wait(timeout=5)
        except subprocess.TimeoutExpired:
            process.kill()
            process.wait()
        process.stdout.close()


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--binary", required=True)
    parser.add_argument("--cue", required=True)
    args = parser.parse_args()
    for case in CASES:
        boot(args.binary, args.cue, *case)


if __name__ == "__main__":
    main()
