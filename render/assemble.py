"""Turns raw renders of a pedal, an amp or a cabinet into plugin artwork, and writes the C++ layout header.

    python3 render/assemble.py aperto RENDER_DIR            install artwork into the repo
                                                            (shared sprites only if they were rendered)
    python3 render/assemble.py aperto RENDER_DIR --mockup   only write RENDER_DIR/mockup.png
"""

import argparse
import json
import math
import sys
from pathlib import Path

from PIL import Image, ImageChops, ImageFilter

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "render"))
import geometry as geo  # noqa: E402

GLOW = (255, 120, 30)

# Renders have noise, and noise does not compress. With only every third value a file is a third smaller, and no colour
# is off by more than 1 of 255.
THIRDS = [(v + 1) // 3 * 3 for v in range(256)]


def save(picture, path):
    """Writes artwork of the plugin, as small as it gets without anybody seeing it."""
    alpha = picture.getchannel("A")
    seen = alpha.point(lambda v: 255 if v else 0)
    rounded = picture.point(THIRDS * 3 + list(range(256)))
    Image.composite(rounded, Image.new("RGBA", picture.size), seen).save(path, optimize=True)


def led_with_glow(path):
    """Adds the light an LED throws on the paint around it."""
    led = Image.open(path).convert("RGBA")
    size = led.width
    core = Image.new("L", led.size, 0)
    r = size * 0.085
    core.paste(255, tuple(int(v) for v in (size / 2 - r, size / 2 - r, size / 2 + r, size / 2 + r)))
    wide = core.filter(ImageFilter.GaussianBlur(size * 0.13)).point(lambda v: min(255, int(v * 3.2)))
    near = core.filter(ImageFilter.GaussianBlur(size * 0.05)).point(lambda v: int(v * 0.55))
    alpha = ImageChops.lighter(wide.point(lambda v: int(v * 0.75)), near)
    # Fade to nothing before the frame edge, so the sprite never shows a square outline.
    mask = Image.radial_gradient("L").resize(led.size).point(lambda v: max(0, min(255, int((168 - v) * 2.4))))
    glow = Image.new("RGBA", led.size, GLOW + (0,))
    glow.putalpha(ImageChops.multiply(alpha, mask))
    lit = Image.alpha_composite(glow, led)
    bloom = Image.new("RGBA", led.size, GLOW + (0,))
    bloom.putalpha(near)
    return Image.alpha_composite(lit, bloom)


def with_cap_shadow(cap):
    """The cap of a slider moves, so it brings its own shadow, which falls to the lower right."""
    outline = cap.getchannel("A")
    shadow = Image.new("RGBA", cap.size)
    shadow.putalpha(ImageChops.offset(outline, 7, 9).filter(ImageFilter.GaussianBlur(6)).point(lambda v: int(v * 0.55)))
    return Image.alpha_composite(shadow, cap)


def cap_with_glow(lit, dark):
    """Adds the light that the window of a slider throws around it."""
    window = ImageChops.subtract(lit.convert("RGB"), dark.convert("RGB")).convert("L").point(lambda v: min(255, v * 4))
    halo = window.filter(ImageFilter.GaussianBlur(9)).point(lambda v: int(v * 0.6))
    color = Image.new("RGBA", lit.size, (60, 150, 255, 255)).split()[:3]
    under, over = (Image.merge("RGBA", (*color, halo.point(lambda v: int(v * k)))) for k in (1.0, 0.35))
    return Image.alpha_composite(Image.alpha_composite(with_cap_shadow(lit), under), over)


def caps(folder):
    """The cap of the sliders of a pedal, dark and lit."""
    dark, lit = (Image.open(folder / name).convert("RGBA") for name in ("fader_dark.png", "fader_lit.png"))
    return with_cap_shadow(dark), cap_with_glow(lit, dark)


def knob_sheet(folder, size=geo.KNOB_PX):
    rows = -(-geo.KNOB_FRAMES // geo.KNOB_COLUMNS)
    sheet = Image.new("RGBA", (size * geo.KNOB_COLUMNS, size * rows))
    for i in range(geo.KNOB_FRAMES):
        frame = Image.open(folder / f"knob_{i:03d}.png")
        sheet.paste(frame, (size * (i % geo.KNOB_COLUMNS), size * (i // geo.KNOB_COLUMNS)))
    return sheet


def amp_positions(spec):
    points = {k["id"]: geo.amp_to_canvas(spec, k["x"], k.get("y", spec.get("knob_y")), geo.KNOB_LIFT) for k in spec["knobs"]}
    points.update({f["id"]: geo.amp_to_canvas(spec, f["x"], f["y"], geo.FADER_MID if "shape" in spec else 0) for f in spec.get("faders", [])})
    return points


def positions(spec):
    if "width" in spec:
        return amp_positions(spec)
    points = {k["id"]: geo.to_canvas(spec["size"], k["x"], k["y"], geo.KNOB_MID) for k in spec["knobs"]}
    for s in spec["switches"]:
        points[s["id"] + "Switch"] = geo.to_canvas(spec["size"], s["x"], s["y"], geo.SWITCH_MID)
        points[s["id"] + "Led"] = geo.to_canvas(spec["size"], s.get("led_x", s["x"]), s["led_y"], geo.LED_MID)
    for l in spec.get("lights", []):
        points[l["id"] + "Light"] = geo.to_canvas(spec["size"], l["x"], l["y"], geo.LED_MID)
    for t in spec.get("toggles", []):
        points[t["id"] + "Toggle"] = geo.to_canvas(spec["size"], t["x"], t["y"], geo.TOGGLE_MID)
    for f in spec.get("faders", []):
        points[f["id"]] = geo.to_canvas(spec["size"], f["x"], spec["fader_y"], geo.FADER_MID)
    return points


def rectangle(name, box):
    """box: in rendered pixels."""
    x, y, right, bottom = (v / geo.OVERSAMPLE for v in box)
    return f"inline const juce::Rectangle<float> {name} {{ {x:.1f}f, {y:.1f}f, {right - x:.1f}f, {bottom - y:.1f}f }};"


def write_layout(spec, name, path):
    lines = []
    if "width" in spec:
        width, height = geo.amp_canvas(spec)
        if "shape" not in spec:         # pedals have it where PedalLayout expects it
            lines.append(f"inline const juce::Rectangle<float> body {{ {geo.AMP_MARGIN}.0f, {geo.AMP_MARGIN}.0f, {width - 2 * geo.AMP_MARGIN}.0f, {height - 2 * geo.AMP_MARGIN}.0f }};")
        for s, box, left in switch_pictures(spec):
            lines.append(rectangle(s["id"] + "Area", box))
            lines.append(f"inline constexpr int {s['id']}Picture = {left};")
            if "reach" in s:
                lines.append(rectangle(s["id"] + "Reach", geo.pixels_of(spec, s["reach"], round, round, s.get("plane"))))
        if "treadle" in spec:
            lines.append(rectangle("treadleArea", geo.treadle_area(spec)))
            if "toe" in spec["treadle"]:
                lines.append(rectangle("toe", geo.pixels_of(spec, spec["treadle"]["toe"], round, round)))
            for b in spec["treadle"].get("buttons", []):
                lines.append(rectangle(b["id"] + "Switch", geo.pixels_of(spec, b["area"], round, round)))
        for p in (p for p in spec.get("front", []) if p["part"] == "meter"):
            left, low, right, high = p["box"]
            axis, tip = (geo.amp_to_canvas(spec, (left + right) / 2, low + p["pivot"] + r, 0.15) for r in (0.0, p["reach"]))
            lines.append(f"inline constexpr juce::Point<float> meterAxis {{ {axis[0]:.2f}f, {axis[1]:.2f}f }};")
            lines.append(f"inline constexpr float meterLength = {axis[1] - tip[1]:.2f}f, meterSwing = {math.radians(p['swing']):.4f}f;")
            lines.append(rectangle("meterWindow", geo.pixels_of(spec, (left + 0.16, low + 0.13, right - 0.16, high - 0.13), round, round)))
        for p in (p for p in spec.get("front", []) if p["part"] == "readout"):
            left, low, right, high = p["box"]
            lines.append(rectangle(p["id"], geo.pixels_of(spec, (left + 0.10, low + 0.10, right - 0.10, high - 0.10), round, round)))
        if spec["knobs"] and spec["knob_radius"] != geo.KNOB_RADII[spec["knob_style"]]:
            lines.append(f"inline constexpr float knobSize = {spec['knob_radius'] / geo.KNOB_RADII[spec['knob_style']]:.4f}f;")
        for k in spec["knobs"]:
            if "radius" in k:
                style, radius = geo.knob_of(spec, k)
                lines.append(f"inline constexpr float {k['id']}Size = {radius / geo.KNOB_RADII[style]:.4f}f;")
            if "turn" in k:
                lines.append("inline constexpr std::pair<float, float> {}Turn {{ {:.4f}f, {:.4f}f }};".format(k["id"], *geo.knob_turn(k)))
    if "faders" in spec:
        seen = 1.0 if spec.get("fader_sideways") else math.cos(geo.tilt_of(spec))
        lines.append(f"inline constexpr float faderTravel = {spec['fader_travel'] * seen * geo.PX_PER_CM:.2f}f;")
    lines += [f"inline constexpr juce::Point<float> {n} {{ {x:.2f}f, {y:.2f}f }};" for n, (x, y) in positions(spec).items()]
    path.write_text("// Generated by render/assemble.py. Do not edit.\n#pragma once\n\n#include <juce_graphics/juce_graphics.h>\n\n"
                    f"namespace barulheira::{name}_layout\n{{\n" + "\n".join(lines) + "\n}\n")


def with_shadow(path, height=1.0, only_shadow=False):
    """Puts the shadow of the key light under the enclosure. The light stands at the top left.
    height: of the box, compared to a pedal."""
    box = Image.open(path).convert("RGBA")
    outline = box.getchannel("A")
    reach = tuple(cm * height * geo.PX_PER_CM * geo.OVERSAMPLE for cm in (1.5, 1.9))
    cast = Image.new("L", box.size, 0)
    steps = 24
    for i in range(steps):
        # Points higher up on the box throw their shadow further, and softer.
        x, y = (round(r * (i + 1) / steps) for r in reach)
        cast = ImageChops.lighter(cast, ImageChops.offset(outline, x, y).point(lambda v: v * (steps - i // 2) // steps))
    soft = cast.filter(ImageFilter.GaussianBlur(26))
    contact = outline.filter(ImageFilter.GaussianBlur(9))
    shadow = Image.new("RGBA", box.size, (0, 0, 0, 0))
    shadow.putalpha(ImageChops.lighter(soft.point(lambda v: int(v * 0.72)), contact.point(lambda v: int(v * 0.85))))
    return shadow if only_shadow else Image.alpha_composite(shadow, box)


def neutral(image):
    """Removes the enclosure's colour from reflections, so the part suits a pedal of any colour.
    Warm pixels stay: those are the light itself."""
    image = image.convert("RGBA")
    grey = image.convert("LA").convert("RGBA")
    r, g, b, _ = image.split()
    warm = ImageChops.subtract(r, ImageChops.lighter(g, b)).point(lambda v: min(255, v * 12))
    return Image.composite(image, grey, warm)


def mockup(spec, folder):
    canvas = with_shadow(folder / "enclosure.png")
    points = positions(spec)

    def place(image, name):
        x, y = (v * geo.OVERSAMPLE for v in points[name])
        canvas.alpha_composite(neutral(image), (round(x - image.width / 2), round(y - image.height / 2)))

    frames = sorted(folder.glob("knob_*.png"))
    for i, k in enumerate(spec["knobs"]):
        place(Image.open(frames[i * (len(frames) - 1) // max(1, len(spec["knobs"]) - 1)]), k["id"])
    for i, s in enumerate(spec["switches"]):
        place(Image.open(folder / ("switch_down.png" if i else "switch_up.png")), s["id"] + "Switch")
        place(Image.open(folder / "led_off.png"), s["id"] + "Led")
        if i == 0:
            place(led_with_glow(folder / "led_on.png"), s["id"] + "Led")
    for i, f in enumerate(spec.get("faders", [])):
        cap = caps(folder)[i % 4 > 0]
        x, y = (v * geo.OVERSAMPLE for v in points[f["id"]])
        y += (i * 5 % 7 / 6 - 0.5) * spec["fader_travel"] * math.cos(geo.TILT) * geo.PX_PER_CM * geo.OVERSAMPLE
        canvas.alpha_composite(cap, (round(x - cap.width / 2), round(y - cap.height / 2)))
    for i, t in enumerate(spec.get("toggles", [])):
        place(Image.open(folder / ("toggle_down.png" if i else "toggle_up.png")), t["id"] + "Toggle")
    backdrop = Image.new("RGBA", canvas.size, (26, 27, 30, 255))
    Image.alpha_composite(backdrop, canvas).convert("RGB").save(folder / "mockup.png")


# ---------------------------------------------------------------- amp heads of a certain make, see heads.py

def switch_pictures(spec):
    """Every switch with its area in rendered pixels, and where its picture starts in the row of all pictures.
    A switch with three positions has two pictures side by side."""
    found, left = [], 0
    for s in spec["switches"]:
        box = geo.pixels_of(spec, s["area"], math.floor, math.ceil, s.get("plane"))
        found.append((s, box, left))
        left += (box[2] - box[0] + 8) * (2 if s.get("positions") == 3 else 1)
    return found


def with_glow(picture, dark, color):
    """Adds the light that a lamp throws around it. dark: the same place while it is off."""
    change = ImageChops.subtract(picture.convert("RGB"), dark.convert("RGB")).split()
    shine = ImageChops.lighter(ImageChops.lighter(*change[:2]), change[2]).point(lambda v: min(255, max(0, v - 40) * 3))
    halo = ImageChops.subtract(shine.filter(ImageFilter.GaussianBlur(shine.getbbox() and (shine.getbbox()[2] - shine.getbbox()[0]) * 0.22 or 1)).point(lambda v: int(v * 0.8)), shine)
    glow = Image.composite(Image.new("RGB", picture.size, color), Image.new("RGB", picture.size), halo)
    return Image.merge("RGBA", (*ImageChops.screen(picture.convert("RGB"), glow).split(), picture.getchannel("A")))


LAMPS = {"jewel", "light", "led", "gem", "pull", "bulb", "window", "square", "lamp", "crystal"}


def switched(spec, folder):
    """All switches in a row, on. The plugin draws them over the amp, where everything is off."""
    views = [Image.open(folder / name).convert("RGBA") for name in geo.VIEWS[:geo.pictures_of(spec)]]
    pictures = switch_pictures(spec)
    row = Image.new("RGBA", (max(left + (box[2] - box[0] + 8) * (2 if s.get("positions") == 3 else 1) - 8 for s, box, left in pictures), max(box[3] - box[1] for _, box, _ in pictures)))
    for s, box, left in pictures:
        for i, view in enumerate((1, 2) if s.get("positions") == 3 else (s.get("pass", 1),)):
            picture = views[view].crop(box)
            if s["kind"] in LAMPS or "led" in s:
                glow = s.get("glow", (255, 60, 40))           # or one for each picture
                picture = with_glow(picture, views[0].crop(box), tuple(glow[i] if isinstance(glow[0], list) else glow))
            # It fades into the panel around it.
            soft = Image.new("L", picture.size, 0)
            soft.paste(255, (5, 5, picture.width - 5, picture.height + (9 if s["kind"] in ("plug", "patch") else -5)))
            picture.putalpha(ImageChops.multiply(soft.filter(ImageFilter.GaussianBlur(2)), picture.getchannel("A")))
            row.paste(picture, (left + i * (picture.width + 8), 0))
    return row


def treadle_pictures(spec, folder, shadowed):
    """All positions of a treadle beside each other, on the shadow of the whole pedal."""
    x, y, right, bottom = geo.treadle_area(spec)
    frames = [Image.open(path).convert("RGBA") for path in sorted(folder.glob("treadle_*.png"))]
    row = Image.new("RGBA", ((right - x) * len(frames), bottom - y))
    for i, frame in enumerate(frames):
        under = shadowed.crop((x, y, right, bottom))
        under.alpha_composite(frame)
        row.paste(under, (i * (right - x), 0))
    return row


def save_treadle(row, plugin):
    """As a photo is much smaller as JPEG, but that has no transparency: the colours on black, and how opaque each pixel is."""
    alpha = row.getchannel("A")
    Image.composite(row.convert("RGB"), Image.new("RGB", row.size), alpha).save(plugin / "treadle.jpg", quality=90, subsampling=0, optimize=True)
    alpha.save(plugin / "treadle_alpha.png", optimize=True)


def knob_pictures(spec, folder, style, radius):
    """Some positions of a knob: fresh ones, or those of another amp from the assets."""
    frames = [Image.open(path) for path in sorted((folder / style).glob("knob_*.png"))]
    path = ROOT / "ui" / "assets" / f"knob_{style}.png"
    if not frames and path.exists():
        sheet = Image.open(path).convert("RGBA")
        size = sheet.width // geo.KNOB_COLUMNS
        frames = [sheet.crop((size * (i % 10), size * (i // 10), size * (i % 10 + 1), size * (i // 10 + 1))) for i in range(0, geo.KNOB_FRAMES, 10)]
    zoom = radius / geo.KNOB_RADII[style]
    return [f.resize((round(f.width * zoom),) * 2, Image.LANCZOS) for f in frames] if zoom != 1 else frames


def slider_caps(spec, folder):
    """The caps of the sliders by the names of their pictures, if they were rendered. Those of pedals are high enough to throw a shadow."""
    if (folder / "fader_lit.png").exists():
        return dict(zip(("fader_dark", "fader_lit"), caps(folder)))
    if not (folder / "fader.png").exists():
        return {}
    cap = Image.open(folder / "fader.png").convert("RGBA")
    return {f"fader_{spec['fader_style']}": with_cap_shadow(cap)} if "fader_style" in spec else {"fader": cap}


def head(spec, name, folder, only_mockup):
    """An amp, or a pedal that is built after a photo."""
    if (folder / "enclosure.png").exists():
        front, row = with_shadow(folder / "enclosure.png", 1.0 if "shape" in spec else 0.35), switched(spec, folder) if spec["switches"] else None
        treadle = treadle_pictures(spec, folder, with_shadow(folder / "enclosure.png", only_shadow=True)) if "treadle" in spec else None
        plugin = ROOT / ("pedals" if "shape" in spec else "amps") / name
        plugin.mkdir(exist_ok=True)
        if only_mockup:
            canvas = Image.alpha_composite(Image.new("RGBA", front.size, (26, 27, 30, 255)), front)
            for s, box, left in switch_pictures(spec):
                if s.get("mockup", True):
                    canvas.alpha_composite(row.crop((left, 0, left + box[2] - box[0], box[3] - box[1])), box[:2])
            places = positions(spec)
            for i, k in enumerate(spec["knobs"]):
                frames = knob_pictures(spec, folder, *geo.knob_of(spec, k))
                x, y = (v * geo.OVERSAMPLE for v in places[k["id"]])
                if frames:
                    share = geo.knob_turn(k)
                    knob = frames[(2 * i + 1) % len(frames) if share == (0.0, 1.0) else round(share[0] * (len(frames) - 1))]
                    canvas.alpha_composite(knob, (round(x - knob.width / 2), round(y - knob.height / 2)))
            for cap in list(slider_caps(spec, folder).values())[-1:]:       # lit, if it has a light
                for f in spec["faders"]:
                    x, y = (v * geo.OVERSAMPLE for v in places[f["id"]])
                    away = (0.5 - f.get("mockup", 0.5)) * spec["fader_travel"] * geo.PX_PER_CM * geo.OVERSAMPLE
                    if spec.get("fader_sideways"):
                        x -= away
                    else:
                        y += away * math.cos(geo.tilt_of(spec))
                    canvas.alpha_composite(cap, (round(x - cap.width / 2), round(y - cap.height / 2)))
            return canvas.convert("RGB").save(folder / "mockup.png")
        save(front, plugin / "enclosure.png")
        if row:
            save(row, plugin / "switches.png")
        if treadle:
            save_treadle(treadle, plugin)
        write_layout(spec, name, plugin / f"{spec['class']}Layout.h")
    for style, radius in {geo.knob_of(spec, k) for k in spec["knobs"]}:
        if len(list((folder / style).glob("knob_*.png"))) == geo.KNOB_FRAMES:
            if radius != geo.KNOB_RADII[style]:
                continue                                    # from an amp or a pedal that has it in its own size
            save(knob_sheet(folder / style, geo.knob_frame(style, radius)), ROOT / "ui" / "assets" / f"knob_{style}.png")
    for picture, cap in slider_caps(spec, folder).items():
        save(cap, ROOT / "ui" / "assets" / f"{picture}.png")


def write_cab_pictures():
    lines = []
    for path in sorted((ROOT / "render" / "cabs").glob("*.json")):
        spec = json.loads(path.read_text())
        width, height = geo.amp_canvas(spec)
        m, (x, y) = geo.AMP_MARGIN, geo.amp_to_canvas(spec, *spec["speakers"][0], 0)
        lines.append(f"inline const CabPicture cab{path.stem} {{ {{ {m}.0f, {m}.0f, {width - 2 * m}.0f, {height - 2 * m}.0f }}, {{ {x:.1f}f, {y:.1f}f }}, {spec['speaker_radius'] * geo.PX_PER_CM:.1f}f }};")
    (ROOT / "ui" / "CabPictures.h").write_text("""// Generated by render/assemble.py. Do not edit.
#pragma once

#include <juce_graphics/juce_graphics.h>

namespace barulheira
{
/** Where things are in the picture of a cabinet: the box without its shadow, and the speaker with the microphone. */
struct CabPicture
{
    juce::Rectangle<float> box;
    juce::Point<float> speaker;
    float radius;
};

""" + "\n".join(lines) + "\n}\n")


def cab(name, folder):
    save(with_shadow(folder / "enclosure.png", 0.35), ROOT / "ui" / "assets" / f"cab_{name}.png")
    write_cab_pictures()


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("pedal")
    parser.add_argument("renders", type=Path)
    parser.add_argument("--mockup", action="store_true")
    args = parser.parse_args()
    amp = ROOT / "render" / "amps" / f"{args.pedal}.json"
    if amp.exists():
        return head(json.loads(amp.read_text()), args.pedal, args.renders, args.mockup)
    if (ROOT / "render" / "cabs" / f"{args.pedal}.json").exists():
        return cab(args.pedal, args.renders)
    spec = json.loads((ROOT / "render" / "pedals" / f"{args.pedal}.json").read_text())
    if "shape" in spec:
        return head(spec, args.pedal, args.renders, args.mockup)

    has_sprites = (args.renders / "led_on.png").exists()
    if has_sprites:
        mockup(spec, args.renders)
    if args.mockup:
        return

    shared, plugin = ROOT / "ui" / "assets", ROOT / "pedals" / args.pedal
    plugin.mkdir(exist_ok=True)
    if has_sprites:
        if spec["knobs"]:
            save(neutral(knob_sheet(args.renders)), shared / "knob.png")
        for name in ("switch_up", "switch_down", "led_off"):
            save(neutral(Image.open(args.renders / f"{name}.png")), shared / f"{name}.png")
        save(neutral(led_with_glow(args.renders / "led_on.png")), shared / "led_on.png")
    for sprite in args.renders.glob("toggle_*.png"):
        save(neutral(Image.open(sprite)), shared / sprite.name)
    if (args.renders / "fader_lit.png").exists():
        for image, name in zip(caps(args.renders), ("fader_dark.png", "fader_lit.png")):
            save(image, shared / name)
    save(with_shadow(args.renders / "enclosure.png"), plugin / "enclosure.png")
    write_layout(spec, args.pedal, plugin / f"{spec['name']}Layout.h")


main()
