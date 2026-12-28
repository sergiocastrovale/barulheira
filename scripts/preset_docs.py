#!/usr/bin/env python3
"""Writes docs/presets.md from the files in presets/. Run it after changing one of them."""
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
FOLDERS = re.findall(r'"presets/(.+?)\.json"', (ROOT / "CMakeLists.txt").read_text())
ABOUT = {
    "Classic": "Full rigs of famous records, with invented names. What was on the record, and what we changed: [classic presets](classic-presets.md).",
    "Pedals Only": "Without amps, for use in front of a real amp or another amp plugin.",
    "Bass": "For bass guitar.",
}


def title(kind, name):
    """The name as its own file spells it."""
    first = (ROOT / "docs" / kind / f"{name}.md").read_text().splitlines()[0]
    return f"[{first.lstrip('# ')}]({kind}/{name}.md)"


text = """# Presets

The factory presets, folder by folder. Several amps play side by side: the first left, the second right, a third in the middle.

## Write one

1. Set the sound up in the plugin and export it. The exported file has the ID and value of every control.
2. Add it to the file of its folder in [presets](../presets), in the form of its neighbours: only the controls that differ from their default. `BarulheiraTests --ranges` prints all controls with their ranges.
3. Run `scripts/preset_docs.py`, which writes this page.
4. Run the tests "Presets" and "Preset levels" with the name of the folder behind it. They check names, controls, ranges and loudness.

Names must be there only once. A name cannot change after a release, because projects remember it.
"""

total = 0
for folder in FOLDERS:
    presets = json.loads((ROOT / "presets" / f"{folder}.json").read_text())["presets"]
    total += len(presets)
    text += f"\n## {folder}\n\n" + (ABOUT[folder] + "\n\n" if folder in ABOUT else "")
    text += "| Preset | For | Amps | Pedals |\n|---|---|---|---|\n"
    for preset in presets:
        amps = " and ".join(title("amps", amp["amp"]) for amp in preset.get("amps", []))
        pedals = ", ".join(title("pedals", pedal) for pedal in preset["board"].split(",") if pedal != "amps")
        if steps := preset["values"].get("transpose"):
            pedals = f"Transpose {steps:+d}" + (f", {pedals}" if pedals else "")
        text += f"| {preset['name']} | {preset['genre']} | {amps} | {pedals} |\n"

(ROOT / "docs" / "presets.md").write_text(text)
print(f"{total} presets in {len(FOLDERS)} folders")
