"""Pictures for each size of the window, made from the full-size artwork in the repository. Blender is not needed.

    python3 render/sizes.py                 makes those that are missing or outdated
    python3 render/sizes.py grito vaivem    the same, but only of these pedals, amps or cabinets
    python3 render/sizes.py --all           makes all of them again
    python3 render/sizes.py --check         only says which are missing or outdated

render/assemble.py does this by itself for new artwork. Next to enclosure.png there are enclosure_75.png, _100, _125 and _150.
Each knows its scale and from which picture it was made. The plugin reads the scale, see ui/Artwork.h.
"""

import argparse
import hashlib
import json
import math
import sys
from collections import Counter, defaultdict
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

try:
    from PIL import Image, PngImagePlugin
except ImportError:         # --check works without it
    Image = PngImagePlugin = None

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "render"))
import geometry as geo  # noqa: E402

ASSETS = ROOT / "ui" / "assets"
KEY = "barulheira"
FORMAT = 1          # goes up when this script makes other pictures than before, so that all of them are outdated

# Renders have noise, and noise does not compress. With only every third value a file is a third smaller, and no colour
# is off by more than 1 of 255.
THIRDS = [(v + 1) // 3 * 3 for v in range(256)]


def save(picture, path, **more):
    """Writes artwork of the plugin, as small as it gets without anybody seeing it."""
    alpha = picture.getchannel("A")
    seen = alpha.point(lambda v: 255 if v else 0)
    rounded = picture.point(THIRDS * 3 + list(range(256)))
    Image.composite(rounded, Image.new("RGBA", picture.size), seen).save(path, optimize=True, **more)


def of_set(path, percent):
    return path.with_name(f"{path.stem}_{percent}{path.suffix}")


# ---------------------------------------------------------------- what there is

def specs(kind):
    return {path.stem: json.loads(path.read_text(encoding="utf-8")) for path in sorted((ROOT / "render" / kind).glob("*.json"))}


def shared_factors():
    """The scale at 100 % of the pictures that several pedals and amps have in common. A knob can have another size on each of them.
    Its pictures are exact where most have it, and shrink a little on the others."""
    votes = defaultdict(Counter)
    for kind in ("pedals", "amps"):
        for spec in specs(kind).values():
            view = geo.view_factor(spec, kind)
            for style, radius in {geo.knob_of(spec, k) for k in spec["knobs"]} if "knob_style" in spec else ():
                votes[f"knob_{style}"][round(view * radius / geo.KNOB_RADII[style], 9)] += 1
            if spec.get("faders"):
                for name in ("fader", "fader_dark", "fader_lit") if "fader_style" not in spec else (f"fader_{spec['fader_style']}",):
                    votes[name][round(view, 9)] += 1
    return {name: max(found, key=lambda v: (found[v], v)) for name, found in votes.items()}


def jobs_of(name, kind, spec):
    """(how, picture, factor at 100 %, more) for each picture of a pedal, an amp or a cabinet."""
    factor = geo.view_factor(spec, kind)
    if kind == "cabs":
        yield "whole", ASSETS / f"cab_{name}.png", factor, None
        return
    folder = ROOT / kind / name
    yield "whole", folder / "enclosure.png", factor, None
    if (folder / "switches.png").exists():
        yield "row", folder / "switches.png", factor, [(box, left, 2 if s.get("positions") == 3 else 1) for s, box, left in switch_pictures(spec)]
    if (folder / "treadle.jpg").exists():
        yield "treadle", folder / "treadle_alpha.png", factor, geo.treadle_area(spec)


def all_jobs(names=()):
    for kind in ("pedals", "amps", "cabs"):
        for name, spec in specs(kind).items():
            if not names or name in names:
                yield from jobs_of(name, kind, spec)
    if names:
        return
    factors = shared_factors()
    for path in sorted(ASSETS.glob("*.png")):
        if path.name.startswith("cab_") or path.stem.rsplit("_", 1)[-1] in map(str, geo.SETS):
            continue
        yield "sheet" if path.name.startswith("knob") else "sprite", path, factors.get(path.stem, geo.PEDAL_VIEW / geo.OVERSAMPLE), None


def switch_pictures(spec):
    """Every switch with its area in rendered pixels, and where its picture starts in the row of all pictures.
    A switch with three positions has two pictures side by side."""
    found, left = [], 0
    for s in spec["switches"]:
        box = geo.pixels_of(spec, s["area"], math.floor, math.ceil, s.get("plane"))
        found.append((s, box, left))
        left += (box[2] - box[0] + 8) * (2 if s.get("positions") == 3 else 1)
    return found


def sources(how, path):
    """All files that a picture is made from."""
    return [path, path.with_name("treadle.jpg"), path.with_name("enclosure.png")] if how == "treadle" else [path]


def label(how, path, factor, more):
    """What a set says about itself: its scale, and a checksum of all that it was made from."""
    digest = hashlib.sha1(repr((FORMAT, how, more)).encode())
    for file in sources(how, path):
        digest.update(file.read_bytes())
    return f"{factor:.9f} {digest.hexdigest()}"


# ---------------------------------------------------------------- making them

def piece(picture, corner, box, factor):
    """The pixels box of a set, in which picture has its top left corner at this rendered pixel. All that is cut out of one enclosure
    has the same pixels this way, wherever it is cut."""
    left, top = (math.floor(v / factor) - 8 for v in box[:2])
    size = tuple(math.ceil(v / factor) + 8 - start for v, start in zip(box[2:], (left, top)))
    ground = Image.new("RGBa", size)
    ground.paste(picture, (corner[0] - left, corner[1] - top))
    # Colours are multiplied by their opacity, or the invisible ones would shine through at the edges.
    return ground.resize((box[2] - box[0], box[3] - box[1]), Image.LANCZOS, tuple(v / factor - start for v, start in zip(box, (left, top) * 2)))


def whole(picture, factor):
    return piece(picture, (0, 0), geo.on_grid((0, 0, *picture.size), factor), factor)


def row(picture, factor, switches):
    parts = []
    for (x, y, right, bottom), left, count in switches:
        box = geo.on_grid((x, y, right, bottom), factor)
        for i in range(count):
            start = left + i * (right - x + 8)
            assert right - x >= 24, "too narrow for geo.in_row()"
            parts.append((piece(picture.crop((start, 0, start + right - x, bottom - y)), (x, y), box, factor), geo.in_row(start, factor)))
    result = Image.new("RGBa", (max(left + part.width for part, left in parts), max(part.height for part, _ in parts)))
    for part, left in parts:
        result.paste(part, (left, 0))
    return result


def sheet(picture, factor, columns):
    """Every frame for itself, so that nothing of its neighbours gets into it."""
    size = picture.width // columns
    rows, small = picture.height // size, round(size * factor)
    result = Image.new("RGBa", (small * columns, small * rows))
    for y in range(rows):
        for x in range(columns):
            result.paste(picture.crop((x * size, y * size, (x + 1) * size, (y + 1) * size)).resize((small, small), Image.LANCZOS), (x * small, y * small))
    return result


def treadle(path, factor, area):
    """Colours on black, and opacity, of all positions beside each other. They replace this area of the enclosure."""
    pedal = Image.open(path.with_name("enclosure.png")).convert("RGBA").convert("RGBa")
    frames = Image.merge("RGBa", (*Image.open(path.with_name("treadle.jpg")).convert("RGB").split(), Image.open(path).convert("L")))
    width, box = area[2] - area[0], geo.on_grid(area, factor)
    result = Image.new("RGBa", ((box[2] - box[0]) * (frames.width // width), box[3] - box[1]))
    for i in range(frames.width // width):
        pedal.paste(frames.crop((i * width, 0, (i + 1) * width, frames.height)), area[:2])
        result.paste(piece(pedal, (0, 0), box, factor), (i * (box[2] - box[0]), 0))
    return result


def make(job):
    (how, path, factor, more), percent, text = job
    factor, to = factor * percent / 100, of_set(path, percent)
    info = PngImagePlugin.PngInfo()
    info.add_text(KEY, text)
    if how == "treadle":
        picture = treadle(path, factor, more)
        r, g, b, alpha = picture.split()
        Image.merge("RGB", (r, g, b)).save(of_set(path.with_name("treadle.jpg"), percent), quality=92, subsampling=0, optimize=True)
        alpha.save(to, optimize=True, pnginfo=info)
        return
    picture = Image.open(path).convert("RGBA").convert("RGBa")
    if how == "row":
        result = row(picture, factor, more)
    elif how == "sheet":
        result = sheet(picture, factor, geo.KNOB_COLUMNS)
    else:
        result = sheet(picture, factor, 1) if how == "sprite" else whole(picture, factor)
    save(result.convert("RGBA"), to, pnginfo=info)


def label_of(path):
    """What a picture says about itself. It is before the first pixels."""
    with open(path, "rb") as file:
        start = file.read(2048)
    at = start.find(b"tEXt" + KEY.encode() + b"\0")
    if at < 4:
        return None
    return start[at + 4 + len(KEY) + 1:at + 4 + int.from_bytes(start[at - 4:at], "big")].decode("latin-1")


def outdated(jobs):
    for job in jobs:
        how, path, factor, more = job
        for percent in geo.SETS:
            text, to = label(how, path, factor * percent / 100, more), of_set(path, percent)
            there = to.exists() and (how != "treadle" or of_set(path.with_name("treadle.jpg"), percent).exists())
            if not there or label_of(to) != text:
                yield job, percent, text


def update(names=(), everything=False):
    """Makes what is missing or outdated, or all. Returns how many pictures that were."""
    if everything:
        todo = [(job, percent, label(job[0], job[1], job[2] * percent / 100, job[3])) for job in all_jobs(names) for percent in geo.SETS]
    else:
        todo = list(outdated(all_jobs(names)))
    with ProcessPoolExecutor() as pool:
        list(pool.map(make, todo))
    return len(todo)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("names", nargs="*")
    parser.add_argument("--all", action="store_true")
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()
    unknown = set(args.names) - {name for kind in ("pedals", "amps", "cabs") for name in specs(kind)}
    if unknown:
        parser.error("no such gear: " + ", ".join(sorted(unknown)))
    if args.check:
        found = [of_set(job[1], percent) for job, percent, _ in outdated(all_jobs(args.names))]
        for path in found:
            print("missing or outdated:", path.relative_to(ROOT))
        print(f"{len(found)} pictures to make" + (". Run: python3 render/sizes.py" if found else ""))
        return 1 if found else 0
    if Image is None:
        parser.error("needs Pillow")
    print(update(args.names, args.all), "pictures made")
    return 0


if __name__ == "__main__":
    sys.exit(main())
