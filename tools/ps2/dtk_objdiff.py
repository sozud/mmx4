#!/usr/bin/env python3
import json
import os

OUT = "build/ps2dtk"
CONFIG = "config/ps2"

units = []
for line in open(f"{CONFIG}/objects.txt"):
    line = line.strip()
    if not line or line.startswith("#"):
        continue
    matching = line.startswith("*")
    unit = line.lstrip("*").strip()
    base = unit[:-2] if unit.endswith(".c") else unit
    entry = {
        "name": base,
        "target_path": f"{OUT}/split/obj/{base}.o",
        "metadata": {
            "complete": matching,
            "progress_categories": ["ps2" if unit.startswith("ps2/") else "game"],
        },
    }
    if os.path.exists(f"src/{unit}"):
        entry["base_path"] = f"{OUT}/src/{base}.o"
        entry["metadata"]["source_path"] = f"src/{unit}"
    units.append(entry)

config = {
    "build_base": False,
    "build_target": False,
    "units": units,
    "progress_categories": [
        {"id": "game", "name": "Game code"},
        {"id": "ps2", "name": "PS2 port code"},
    ],
}
with open("objdiff.json", "w") as f:
    json.dump(config, f, indent=2)
    f.write("\n")
print(f"objdiff.json: {len(units)} units, {sum('base_path' in u for u in units)} with source, "
      f"{sum(u['metadata']['complete'] for u in units)} complete")
