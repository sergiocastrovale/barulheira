"""Pictures of the pedals and amps for the documentation. See docs/scripts.md.

    python3 scripts/docs_pictures.py                    builds the test program, then makes all pictures again
    python3 scripts/docs_pictures.py fado               only those of one: its ID, our name or the real model
    python3 scripts/docs_pictures.py --check            only says what is missing

    --build FOLDER      the build folder, "build" if not given. It is set up if it does not exist
    --program FILE      a test program that is already built. Nothing is built then

The test program draws them as the plugin does. Here they lose their empty border and become WebP,
which needs a tenth of the space of PNG. Making them needs Pillow, the check does not.
"""
import argparse
import os
import re
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DOCS = ROOT / "docs"
FULL = DOCS / "img"            # every pedal and amp at the full size of its artwork, in FULL / kind
ROWS = {"pedals": 4, "amps": 5}                                     # of the pictures with all of them
SIZE = {"pedals": 'height="360"', "amps": 'width="720"'}            # in the file of each
GREY = (125, 133, 144, 255)     # can be read on white and on black
WIDTH, GAP, LABEL = 2400, 26, 78


def built(kind):
    """The IDs of all that exist: each has a folder with its artwork."""
    return sorted(file.parent.name for file in (ROOT / kind).glob("*/enclosure.png"))


def table(kind):
    """ID and name of each, from the table in docs/KIND/README.md."""
    return re.findall(r"^\| \[(\w+)\.md\]\([^)]*\) \| ([^|]+?) \|", (DOCS / kind / "README.md").read_text(encoding="utf-8"), re.M)


def missing_docs(kind):
    """What has to be written by hand."""
    readme, names = (ROOT / "README.md").read_text(encoding="utf-8"), [name for name, _ in table(kind)]
    for name in built(kind):
        if not (DOCS / kind / (name + ".md")).exists():
            yield f"docs/{kind}/{name}.md does not exist"
        if name not in names:
            yield f"{name} is not in the table of docs/{kind}/README.md"
        if f"(docs/{kind}/{name}.md)" not in readme:
            yield f"{name} is not in the table of README.md"
    for name in names:
        if name not in built(kind):
            yield f"docs/{kind}/README.md lists {name}, which does not exist"


def missing_pictures(kind):
    """What this script makes."""
    if f"(docs/all_{kind}.webp)" not in (ROOT / "README.md").read_text(encoding="utf-8"):
        yield f"README.md does not show docs/all_{kind}.webp"
    for file in [DOCS / f"all_{kind}.webp"] + [DOCS / kind / "images" / (name + ".webp") for name in built(kind)] + [FULL / kind / (name + ".webp") for name in built(kind)]:
        if not file.exists():
            yield f"{file.relative_to(ROOT)} does not exist"
    for name in built(kind):
        file = DOCS / kind / (name + ".md")
        if file.exists() and f"images/{name}.webp" not in file.read_text(encoding="utf-8"):
            yield f"docs/{kind}/{name}.md does not show its picture"


def show(kind, name):
    """Puts the picture under the title of the file, if it is not there yet."""
    file = DOCS / kind / (name + ".md")
    text = file.read_text(encoding="utf-8")
    if f"images/{name}.webp" not in text:
        title, rest = text.split("\n", 1)
        file.write_text(f'{title}\n\n<img src="images/{name}.webp" alt="{title.lstrip("# ")}" {SIZE[kind]}>\n{rest}', encoding="utf-8")
        print(f"added the picture to docs/{kind}/{name}.md")


def find(wanted):
    """Kind and ID of the one pedal or amp that is meant."""
    rows = {}
    for kind in ROWS:
        for line in (DOCS / kind / "README.md").read_text(encoding="utf-8").splitlines():
            if row := re.match(r"\| \[(\w+)\.md\]\([^)]*\) \| ([^|]+?) \| ([^|]+?) \|", line):
                rows[kind, row[1]] = [text.casefold() for text in row.groups()]
    wanted = wanted.casefold()
    found = [key for key, row in rows.items() if wanted in row[:2]] or [key for key, row in rows.items() if any(wanted in text for text in row)]
    if len(found) != 1:
        sys.exit(f'"{wanted}" fits {", ".join(name for _, name in found) or "no pedal or amp in the tables of docs/pedals/README.md and docs/amps/README.md"}.')
    return found[0]


def build(folder):
    """The test program, built from the source as it is now."""
    if not (folder / "CMakeCache.txt").exists():
        subprocess.run(["cmake", "-S", ROOT, "-B", folder, "-DCMAKE_BUILD_TYPE=Release"], check=True)
    subprocess.run(["cmake", "--build", folder, "--config", "Release", "--target", "BarulheiraTests", "--parallel", str(os.cpu_count())], check=True)
    found = [file for pattern in ("BarulheiraTests", "BarulheiraTests.exe")
             for file in folder.glob(f"tests/BarulheiraTests_artefacts/**/{pattern}") if file.is_file()]
    if not found:
        sys.exit(f"No test program in {folder}.")
    return max(found, key=lambda file: file.stat().st_mtime)


def convert(png, folder, quality=85):
    from PIL import Image
    image = Image.open(png).convert("RGBA")
    image.crop(image.getbbox()).save(folder / (png.stem + ".webp"), "WEBP", quality=quality, method=4)


def rows_of(widths, count):
    """Cuts the list into this many rows, in order, so that the widest row is as narrow as possible."""
    def cut(limit):
        rows, used = [[]], 0
        for i, width in enumerate(widths):
            if rows[-1] and used + width > limit:
                rows.append([])
                used = 0
            rows[-1].append(i)
            used += width
        return rows
    return next(rows for limit in range(int(max(widths)), int(sum(widths)) + 2) if len(rows := cut(limit)) <= count)


def together(kind, count):
    """All of one kind at one scale, with their names, on a transparent ground."""
    from PIL import Image, ImageDraw, ImageFont
    font = ImageFont.truetype(ROOT / "ui/fonts/BarlowCondensed-SemiBold.ttf", 34)
    listed = table(kind)
    images = [Image.open(DOCS / kind / "images" / (name + ".webp")).convert("RGBA") for name, _ in listed]
    rows = rows_of([image.width for image in images], count)
    scale = min((WIDTH - GAP * (len(row) + 1)) / sum(images[i].width for i in row) for row in rows)
    images = [image.resize((round(image.width * scale), round(image.height * scale)), Image.LANCZOS) for image in images]
    heights = [max(images[i].height for i in row) + LABEL for row in rows]
    sheet = Image.new("RGBA", (WIDTH, sum(heights)))
    draw = ImageDraw.Draw(sheet)
    top = 0
    for row, height in zip(rows, heights):
        space = (WIDTH - sum(images[i].width for i in row)) / (len(row) + 1)
        x = space
        for i in row:
            image = images[i]
            sheet.alpha_composite(image, (round(x), top + height - LABEL - image.height))
            left, _, right, _ = image.getchannel("A").point(lambda a: 255 * (a > 240)).getbbox()    # without its shadow
            draw.text((x + (left + right) / 2, top + height - LABEL + 8), listed[i][1], GREY, font, "ma")
            x += image.width + space
        top += height
    file = DOCS / f"all_{kind}.webp"
    sheet.save(file, "WEBP", quality=85, method=4)
    print(f"{len(images)} {kind} in {file}, {sheet.width} x {sheet.height}, {file.stat().st_size // 1024} kB")


def make(program, only=None):
    """only: kind and ID of a single one. Without it, all are made and pictures of gear that is gone are deleted."""
    print(f"drawn by {program}")
    with tempfile.TemporaryDirectory() as made:
        made = Path(made)
        subprocess.run([program, "--pictures", made], check=True)
        everything = {name for kind in ROWS for name in built(kind)}
        drawn = {folder: {png.stem for png in (made / folder).glob("*.png")} for folder in ("pedals/images", "amps/images", "img/pedals", "img/amps")}
        for folder, wanted in (("pedals/images", set(built("pedals"))), ("amps/images", set(built("amps"))),
                               ("img/pedals", set(built("pedals"))), ("img/amps", set(built("amps")))):
            if drawn[folder] != wanted:
                sys.exit(f"The test program is older or newer than the source: {', '.join(sorted(drawn[folder] ^ wanted))}. Build it again. Nothing was changed.")

        chosen = [only] if only else [(kind, name) for kind in ROWS for name in built(kind)]
        jobs = [(made / kind / "images" / (name + ".png"), DOCS / kind / "images", 85) for kind, name in chosen]
        jobs += [(made / "img" / kind / (name + ".png"), FULL / kind, 90) for kind, name in chosen]
        for folder in {folder for _, folder, _ in jobs}:
            folder.mkdir(parents=True, exist_ok=True)
        with ThreadPoolExecutor() as pool:
            list(pool.map(lambda job: convert(*job), jobs))
        if not only:
            for folder, names in [(folder, built(kind)) for kind in ROWS for folder in (DOCS / kind / "images", FULL / kind)]:
                for old in folder.glob("*.webp"):
                    if old.stem not in names:
                        old.unlink()
        for kind, name in chosen:
            show(kind, name)
        for kind in sorted({kind for kind, _ in chosen}):
            together(kind, ROWS[kind])
        print(f"{len(chosen)} of {len(everything)} pedals and amps drawn again, in full size in {FULL}")


def main():
    parser = argparse.ArgumentParser(description="Makes the pictures of pedals and amps in docs/ again.")
    parser.add_argument("model", nargs="?", help="only this pedal or amp: its ID, our name or the real model")
    parser.add_argument("--check", action="store_true", help="only say what is missing")
    parser.add_argument("--build", type=Path, default=ROOT / "build", metavar="FOLDER", help="build folder, set up if it does not exist")
    parser.add_argument("--program", type=Path, metavar="FILE", help="a test program that is already built")
    args = parser.parse_args()

    missing = [line for kind in ROWS for line in missing_docs(kind)]
    if not args.check and not missing:
        only = find(args.model) if args.model else None
        make(args.program.resolve() if args.program else build(args.build.resolve()), only)
    if args.check or not missing:
        missing += [line for kind in ROWS for line in missing_pictures(kind)]
    for line in missing:
        print("FAIL ", line)
    if missing:
        sys.exit("Write what is missing, then run scripts/docs_pictures.py. See docs/pictures.md.")
    print("Every pedal and amp has its picture.")


if __name__ == "__main__":
    main()
