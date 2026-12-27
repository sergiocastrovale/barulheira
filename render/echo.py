"""The covered cabinet of a tape echo, seen from the front like an amp: its meter, its jacks and the knobs with a turned metal cap."""

import math

import scene
from boxes import disc, mounted
from heads import RAYS, around, block, flat, hexagon, line, make_cabinet, spun, vinyl, write
from parts import glow, paint
from scene import TOP


def cabinet(spec, m):
    make_cabinet(spec, vinyl(spec["covering"], *spec.get("grain", (8.5, 0.55, 0.10, 0.42))))
    w, h, rim = spec["width"] / 2, spec["height"] / 2, TOP + spec["recess"]
    for x in spec["feet"]:
        block("Foot", m["dull"], (x - 0.95, -h - 0.42, x + 0.95, -h + 0.3), rim - 2.6, rim - 0.75, 0.12, 0.08)


def polar(x, y, r, clock):
    """A point around a knob. clock: degrees from the top, to the right."""
    return x + r * math.sin(math.radians(clock)), y + r * math.cos(math.radians(clock))


def bow(x, y, r, start, end, width):
    """A piece of a ring as lines, clockwise."""
    n = max(2, round(abs(end - start) / 1.5))
    points = [polar(x, y, r, start + (end - start) * k / n) for k in range(n + 1)]
    return [line(*a, *b, width) for a, b in zip(points, points[1:])]


def bold(text, font, size, x, y, mat, z, by, spacing=1.0, turn=0.0):
    """Print that is bolder than its font: struck nine times, a little to all sides. The fonts of Blender get spikes when they grow."""
    first = write(text, font, size, x, y, mat, spacing, z=TOP + z)
    first.rotation_euler.z = math.radians(turn)
    first.data.extrude, first.data.resolution_u = 0.0, 5         # there are nine of each
    for k in range(8):
        more = scene.add_object(text, first.data, None)
        more.location = (x + by * math.cos(math.pi * k / 4), y + by * math.sin(math.pi * k / 4), TOP + z + 0.0002 * (k + 1))
        more.rotation_euler.z = first.rotation_euler.z


# ---------------------------------------------------------------- on the panel

def words(p, spec, m, fonts):
    """Bold print. at: [text, x, y, size]."""
    mat = paint(p["color"], 0.5, specular=0.2) if "color" in p else m["print"]
    for text, x, y, size in p["at"]:
        bold(text, fonts["extended"], size, x, y, mat, p["z"], p["bold"] * size, p.get("spacing", 1.06))


def dials(p, spec, m, fonts):
    """Eleven lines around each knob, the one at the top with a dot."""
    r, shapes = p["r"], []
    for x, y in p["at"]:
        for k in range(-5, 6):
            shapes.append(line(*polar(x, y, r, 30 * k), *polar(x, y, r + p["long"], 30 * k), 0.040))
        shapes.append(line(x, y + r + p["long"] + 0.045, x, y + r + p["long"] + 0.095, 0.045))
    flat("Scale", m["print"], shapes, p.get("z", 0.014))


def selector(p, spec, m, fonts):
    """The ring of numbers around the big knob, a bar between each two of them, and brackets with words around that."""
    x, y, r, z = p["x"], p["y"], p["r"], 0.014
    shapes = [line(*polar(x, y, r, 30 * k), *polar(x, y, r + 0.20, 30 * k), 0.052) for k in range(-5, 6)]
    shapes.append(line(x, y - r, x, y - p["tail"], 0.058))
    middle = p["ring"]
    for k in range(10):
        shapes += bow(x, y, middle, -135 + 30 * k - 8.6, -135 + 30 * k + 8.6, 0.165)
    for text, start, end, first, last, size in p["brackets"]:
        outer = p["bracket"]
        shapes += bow(x, y, outer, start, first, 0.030) + bow(x, y, outer, last, end, 0.030)
        shapes += [line(*polar(x, y, outer + 0.015, clock), *polar(x, y, outer - 0.17, clock), 0.034) for clock in (start, end)]
        for i, letter in enumerate(text):
            clock = first + (last - first) * (i + 0.9) / (len(text) + 0.8)
            if letter != " ":
                bold(letter, fonts["extended"], size, *polar(x, y, outer, clock), m["print"], z, 0.008, turn=-clock)
    flat("Selector", m["print"], shapes, z)
    for k in range(11):
        clock = -150 + 30 * k
        bold(str(k + 1), fonts["extended"], p["size"], *polar(x, y, middle, clock), m["print"], z, 0.013, 0.96, -clock)


def hatch(p, spec, m, fonts):
    """A row of short lines. at: [from, to, y, height, how many]."""
    flat("Hatch", paint(p["color"], 0.5), [line(x1 + (x2 - x1) * k / (n - 1), y - h / 2, x1 + (x2 - x1) * k / (n - 1), y + h / 2, p.get("width", 0.028)) for x1, x2, y, h, n in p["at"] for k in range(n)], p.get("z", 0.014))


def jacks(p, spec, m, fonts):
    """Nickel jacks with a six-sided nut. at: [x, y, colour of the ring around them, if there is one]."""
    old = paint((0.60, 0.56, 0.49), 0.30, 1.0)
    for x, y, *ring in p["at"]:
        root = scene.empty("Jack", (x, y, TOP + p.get("z", 0.0)))
        if ring:
            disc("Colour", scene.rounded([(0.60, 0.0), (0.60, 0.05), (0.0, 0.05)], 0.02), paint(ring[0], 0.4), root)
        disc("Washer", scene.rounded([(0.485, 0.0), (0.485, 0.07), (0.0, 0.07)], 0.02), old, root)
        disc("Nut", scene.rounded([(0.44, 0.07), (0.44, 0.22), (0.20, 0.22)], 0.03), old, root, shape=hexagon, segments=192)
        disc("Sleeve", [(0.31, 0.10), (0.31, 0.27), (0.295, 0.29), (0.20, 0.29), (0.185, 0.27), (0.185, 0.02)], m["nickel"], root)
        disc("Hole", [(0.195, 0.26), (0.0, 0.26)], m["hole"], root)


def needle_places(p):
    """Middle of the arcs, their radius, and the angle at a share of the way of the needle, clockwise from the top."""
    left, low, right, high = p["box"]
    return (left + right) / 2, low + p["pivot"], p["reach"], lambda share: -p["swing"] + 2 * p["swing"] * share


def meter(p, spec, m, fonts):
    """A meter for the level under clear plastic. Its needle belongs to the plugin."""
    left, low, right, high = p["box"]
    x, y, r, clock = needle_places(p)
    block("Frame", paint((0.030, 0.030, 0.032), 0.18, 0.0, 1.0), (left, low, right, high), TOP, TOP + 0.13, 0.06, 0.05)
    block("Window", paint((0.009, 0.0095, 0.010), 0.50, specular=0.15), (left + 0.16, low + 0.13, right - 0.16, high - 0.13), TOP, TOP + 0.134, 0.03, 0.001)
    green, red = paint((0.004, 0.23, 0.095), 0.5), paint((0.62, 0.060, 0.018), 0.5)
    share = lambda db: 10 ** ((db - 3) / 20)
    z = 0.138
    places = [clock(share(db)) for db in (-15, -10, -7, -5, -3, -1.6, 0, 3)]
    blocks, thin = [], []
    for a, b in zip(places[:6], places[1:7]):
        blocks += bow(x, y, r, a + 0.55, b - 0.55 if b != places[6] else b, 0.17)
    thin += bow(x, y, r - 0.21, places[0], places[6], 0.075)
    flat("Green", green, blocks + thin, z)
    rim = bow(x, y, r + 0.066, places[6], places[7], 0.045) + bow(x, y, r - 0.066, places[6], places[7], 0.045) + bow(x, y, r - 0.21, places[6], places[7], 0.075)
    flat("Red", red, rim, z)
    flat("Ends", red, [line(*polar(x, y, r - 0.088, c), *polar(x, y, r + 0.088, c), 0.045) for c in (places[6] + 0.5, places[7] - 0.5)], z + 0.001)
    for text, at, mat in (("15", 0, green), ("10", 1, green), ("7", 2, green), ("5", 3, green), ("3", 4, green), ("0", 6, red), ("3+", 7, red)):
        ob = write(text, fonts["extended"], 0.17, *polar(x, y, r + 0.24, places[at]), mat, z=TOP + z)
        ob.rotation_euler.z = math.radians(-places[at])
    write("VU", fonts["extended"], 0.27, x, low + 0.80, green, 1.15, z=TOP + z).data.offset = 0.006
    write(p["maker"], fonts["extended"], 0.22, x, low + 0.45, red, z=TOP + z)
    # Light that the plastic throws back, at its edges.
    shine = paint((0.16, 0.16, 0.17), 0.3)
    flat("Shine", shine, [line(left + 0.10, low + 0.12, left + 0.10, high - 0.10, 0.022), line(right - 0.10, low + 0.12, right - 0.10, high - 0.10, 0.030), line(left + 0.12, low + 0.09, right - 0.12, low + 0.09, 0.030)], z)


def orbit(p, spec, m, fonts):
    """Our sign: a loop of tape around a head, in three fine lines."""
    x, y, s = p["x"], p["y"], p["size"]
    mat, shapes = paint(p["color"], 0.4), []
    for r in (1.0, 0.80, 0.60):
        a = [(x + s * (1.35 * r * math.cos(t) * math.cos(0.45) - 0.55 * r * math.sin(t) * math.sin(0.45)), y + s * (1.35 * r * math.cos(t) * math.sin(0.45) + 0.55 * r * math.sin(t) * math.cos(0.45))) for t in (2 * math.pi * k / 96 for k in range(97))]
        shapes += [line(*q, *w, 0.032) for q, w in zip(a, a[1:])]
    n = [(x + 0.20 * s * math.cos(2 * math.pi * k / 40), y + 0.20 * s * math.sin(2 * math.pi * k / 40)) for k in range(40)]
    flat("Orbit", mat, shapes + [n], p.get("z", 0.05))


# ---------------------------------------------------------------- knobs

def make_turned_knob(m, x, y, r, turn=0.5, name="Turned", dark=False):
    """A silver skirt like a flat cone, a black ring with fine ribs, and a cap of turned aluminium with a black line. dark: the cap is
    black, its line white and at its edge."""
    root, still = mounted(m, x, y, 0.4)
    ring, cap, foot, top = 0.80 * r, 0.665 * r, 0.27 * r, 1.12 * r
    silver = paint((0.92, 0.93, 0.95), 0.40, 0.92)
    disc("Skirt", [(0.99 * r, 0.05), (r, 0.075), (r, 0.10), (0.985 * r, 0.12), (ring + 0.02, foot), (ring - 0.05, foot)], silver, root, segments=192)
    body = [(ring, foot - 0.02), (ring, foot + 0.02), (0.985 * ring, top - 0.10), (0.965 * ring, top - 0.05)] + scene.rounded([(0.955 * ring, top - 0.04), (0.94 * ring, top), (cap + 0.01, top)], 0.025)

    def ribs(angle, i):
        return 1.0 - 0.022 * (0.5 + 0.5 * math.cos(96 * angle)) if i < 3 else 1.0

    disc("Body", body + [(cap + 0.01, top - 0.02), (0.0, top - 0.02)], m["black"], root, shape=ribs, segments=1152)
    disc("Cap", scene.rounded([(cap, top - 0.03), (cap, top + 0.012), (0.0, top + 0.012)], 0.010), spun("Cap", (0.045, 0.043, 0.042) if dark else (0.99, 0.98, 0.95), [0.30 + 0.95 * ray for ray in RAYS], still, 0.40), root, segments=192)
    black = paint((0.008, 0.008, 0.009), 0.5)
    block("Line", m["white"] if dark else black, (-0.055 * r, 0.34 * r, 0.055 * r, 0.70 * r) if dark else (-0.040 * r, 0.24 * r, 0.040 * r, 0.62 * r), top - 0.01, top + 0.018, 0.015, 0.003, root)
    point = scene.empty("Mark", (0, 0, 0))
    point.parent = root
    slope = (foot - 0.12) / (0.985 * r - ring)
    at = 0.915 * r
    ob = flat("Mark", black, [[(-0.070 * r, 0.0), (0.070 * r, 0.0), (0.0, 0.085 * r)]], -TOP)
    ob.parent = root
    ob.location = (0, at - 0.02 * r, 0.12 + (0.985 * r - at + 0.02 * r) * slope + 0.012)
    ob.rotation_euler.x = -math.atan(slope)
    root.rotation_euler.z = math.radians(150.0 - 300.0 * turn)
    return root


# ---------------------------------------------------------------- switches

def make_tipped_lever(m, s, right):
    """A small lever with a cream tip that goes from left to right."""
    from parts import make_toggle

    root = make_toggle(m, s["x"], s["y"], 1 if right else -1, s.get("size", 1.0))
    root.rotation_euler.z = math.radians(-90)
    lever = next(ob for ob in scene.tree_of(root) if ob.name.startswith("Lever"))
    disc("Tip", scene.rounded([(0.135, 0.50), (0.145, 0.60), (0.135, 0.92), (0.0, 0.94)], 0.06), paint((0.78, 0.62, 0.36), 0.35, 0.0, 0.4), lever)
    return root


def make_block_slider(m, s, position):
    """A black block that sticks out of a dark slot, at the left, in the middle or at the right."""
    root = scene.empty("Slider", (s["x"], s["y"], TOP + s.get("z", 0.0)))
    w, h = s["slot"]
    block("Well", m["hole"], around(0, 0, w, h), 0.0, 0.006, 0.02, 0.002, root)
    block("Rail", paint((0.006, 0.006, 0.007), 0.5), around(0, 0, w - 0.06, h - 0.06), 0.0, 0.010, 0.02, 0.002, root)
    at = (int(position) - 1) * (w - 0.34) / 2
    block("Cap", paint((0.016, 0.016, 0.018), 0.36), around(at, 0, 0.34, h + 0.06), 0.0, 0.40, 0.03, 0.03, root)
    return root


SHAPES = {"cabinet": cabinet}
PARTS = {f.__name__: f for f in (words, dials, selector, hatch, jacks, meter, orbit)}
SWITCHES = {"lever": make_tipped_lever, "block": make_block_slider}
KNOBS = {"turned": make_turned_knob, "selector": make_turned_knob, "ferrule": lambda m, x, y, r, turn=0.5: make_turned_knob(m, x, y, r, turn, dark=True)}
