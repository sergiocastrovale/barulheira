"""Parts of the pedals after synthesizers: a folded box of bare metal, what sticks out of its back, and ivory caps on sliders."""

import math

import heads
import parts as kit
import scene
from heads import around, block, disc, edge, hexagon, loft
from scene import TOP


def far_things(p, spec, m, fonts):
    """What sticks out of the back wall, of which one sees the upper side. jacks, screws: x of each. switches: [x, width]. z: below TOP."""
    back = spec["body"]["line"][0][0]

    def outwards(name, x, z):
        root = scene.empty(name, (x, back, TOP + z))
        root.rotation_euler = (math.radians(-90), 0, 0)
        return root

    z, nickel = p["z"], m["nickel"]
    for x in p.get("jacks", []):
        root, r = outwards("Socket", x, z), p.get("r", 0.34)
        disc("Nut", scene.rounded([(1.62 * r, -0.05), (1.62 * r, 0.22), (0.0, 0.22)], 0.03), nickel, root, shape=hexagon, segments=192)
        disc("Thread", [(r - (0.030 if i % 2 else 0.0), 0.20 + 0.030 * i) for i in range(15)] + [(0.62 * r, 0.62), (0.62 * r, 0.2)], nickel, root, segments=128)
    for x in p.get("screws", []):
        root = outwards("Screw", x, z + 0.15)
        disc("Head", scene.rounded([(0.24, -0.05), (0.21, 0.13), (0.0, 0.17)], 0.05), nickel, root)
    for x, width in p.get("switches", []):
        root = outwards("Switch", x, z)
        block("Frame", nickel, around(0.0, 0.0, 2.6 * width, 1.1), -0.05, 0.05, 0.03, 0.02, root)
        block("Lever", m["dull"], around(0.0, -0.1, width, 0.95), 0.0, 0.66, 0.05, 0.05, root)
        for i in range(5):
            block("Rib", m["dull"], around(0.0, -0.1, width + 0.03, 0.97), 0.20 + 0.09 * i, 0.245 + 0.09 * i, 0.05, 0.01, root)


def bezel(p, spec, m, fonts):
    """The rubber ring that holds a lamp."""
    root = scene.empty("Bezel", (p["x"], p["y"], TOP))
    disc("Ring", scene.rounded([(p["r"], 0.0), (0.97 * p["r"], 0.09), (0.70 * p["r"], 0.11), (0.68 * p["r"], 0.0)], 0.03), kit.paint((0.030, 0.028, 0.030), 0.55), root)


def emblem(p, spec, m, fonts):
    """Two letters cut out of a printed block."""
    x1, y1, x2, y2 = p["box"]
    wide, tall = x2 - x1, y2 - y1
    heads.flat("Emblem", m["print"], [[(x1 + wide * a, y1 + tall * b) for a, b in shape] for shape in p["shapes"]], p.get("z", 0.012))


def make_ivory_fader(m, x, y):
    """An oval cap, higher than wide, that bulges in the middle."""
    root = scene.empty("Fader", (x, y, TOP))
    ivory = scene.material("Ivory", Base_Color=scene.rgba((0.76, 0.68, 0.47)), Roughness=0.34, Coat_Weight=0.35, Coat_Roughness=0.15, Subsurface_Weight=0.12, Subsurface_Scale=0.10)[0]

    def oval(grow, power=2.5):
        w, h = 0.275 * grow, 0.405 * grow
        points = [math.radians(a) for a in range(0, 360, 4)]
        return [(w * math.copysign(abs(math.cos(a)) ** (2 / power), math.cos(a)), h * math.copysign(abs(math.sin(a)) ** (2 / power), math.sin(a))) for a in points]

    block("Stem", m["dull"], around(0.0, 0.0, 0.13, 0.34), 0.0, 0.32, 0.03, 0.02, root)
    profile = [(0.62, 0.20), (0.80, 0.22), (0.92, 0.28), (0.985, 0.37), (1.0, 0.46), (0.985, 0.55), (0.93, 0.635), (0.83, 0.70), (0.68, 0.745), (0.48, 0.772), (0.24, 0.785), (0.04, 0.79)]
    loft("Cap", ivory, [(oval(grow), z) for grow, z in profile], parent=root, smooth=60)
    return root


def make_window_fader(m, x, y, on=False):
    """A narrow black lever. Its middle is a window of clear blue plastic, in which one sees a light."""
    root = scene.empty("Fader", (x, y, TOP))
    black = kit.paint((0.020, 0.020, 0.024), 0.34)
    block("Lever", black, around(0.0, 0.0, 0.42, 0.94), 0.0, 0.44, 0.03, 0.04, root)
    for side in (-1, 1):
        block("End", black, around(0.0, 0.385 * side, 0.42, 0.17), 0.40, 0.52, 0.03, 0.03, root)
    glass = kit.glow((0.006, 0.095, 0.560), 0.72) if on else kit.paint((0.022, 0.050, 0.085), 0.12, 0.0, 1.0, 0.5)
    core = kit.glow((0.560, 0.840, 1.000), 1.60) if on else kit.paint((0.230, 0.290, 0.340), 0.25, 0.0, 0.8)
    block("Window", glass, around(0.0, 0.0, 0.38, 0.60), 0.36, 0.485, 0.02, 0.02, root)
    disc("Chip", [(0.105, 0.488), (0.090, 0.500), (0.0, 0.500)], core, root, segments=64)
    block("Wire", core, around(0.0, 0.0, 0.075, 0.42), 0.484, 0.492, 0.01, 0.002, root)
    return root


def make_lit_fader(m, x, y):
    return make_window_fader(m, x, y, True)


PARTS = {f.__name__: f for f in (far_things, bezel, emblem)}
FADERS = {"ivory": make_ivory_fader, "dark": make_window_fader, "lit": make_lit_fader}
