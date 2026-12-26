"""Says what the files of pedals, amps and cabinets lack: sections, rows, sources, links.

    python3 scripts/check_gear_docs.py [ID...]      for example fado voz_30. Without one: all of them

The pictures have a check of their own: scripts/docs_pictures.py --check.
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DOCS = ROOT / "docs"
START = ["How to use it", "1. Exact model", "2. Published specs"]
CIRCUIT = START + ["3. ", "4. Controls", "5. How our code models it", "6. Checks", "7. Caveats", "8. Sources"]
SECTIONS = {"pedals": CIRCUIT, "amps": CIRCUIT, "cabs": START + ["3. Values in our model", "4. Checks", "5. Caveats", "6. Sources"]}


def problems(file):
    kind, text = file.parent.name, file.read_text(encoding="utf-8")
    parts = re.split(r"(?m)^## (.+)$", text)
    sections = dict(zip(parts[1::2], parts[2::2]))
    order = [next((i for i, title in enumerate(sections) if title.startswith(wanted)), None) for wanted in SECTIONS[kind]]
    for wanted, place in zip(SECTIONS[kind], order):
        if place is None:
            yield f'section "{wanted}" is missing'
    found = [place for place in order if place is not None]
    if found != sorted(found):
        yield "the sections are not in the usual order"
    for title, body in sections.items():
        if not body.strip():
            yield f'section "{title}" is empty'
    if kind != "cabs":
        for row in ("Maker and model", "Looks"):
            if f"| {row} |" not in text:
                yield f'row "{row}" is missing in "1. Exact model"'
    if kind == "pedals" and "### Differences in the looks" not in text:
        yield 'section "Differences in the looks" is missing'
    sources = next((body for title, body in sections.items() if title.endswith("Sources")), "")
    numbers = set(re.findall(r"(?m)^(\d+)\. ", sources))
    if numbers:
        cited = {n for group in re.findall(r"\[(\d+(?:, ?\d+)*)\](?!\()", text) for n in re.findall(r"\d+", group)}
        for n in sorted(cited - numbers, key=int):
            yield f"[{n}] is cited but not in the sources"
    for link in re.findall(r'(?:src="|\]\()([^")#\s]+)', text):
        if not re.match(r"[a-z]+:", link) and not (file.parent / link).exists():
            yield f"link to {link} is broken"


if __name__ == "__main__":
    files = {file.stem: file for kind in SECTIONS for file in sorted((DOCS / kind).glob("*.md")) if file.stem != "README"}
    unknown = [name for name in sys.argv[1:] if name not in files]
    if unknown:
        sys.exit(f"No file for {', '.join(unknown)}. There are: {', '.join(files)}")
    chosen = sys.argv[1:] or list(files)
    lines = [f"{files[name].relative_to(ROOT)}: {line}" for name in chosen for line in problems(files[name])]
    print("\n".join(lines + [f"{len(chosen)} files checked, {len(lines)} problems."]))
    sys.exit(1 if lines else 0)
