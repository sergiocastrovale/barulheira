"""Boxes, footswitches, levers and lamps of the pedals after photos that boxes.py does not have yet. Heights are measured from TOP."""

import math

import parts as kit
import scene
from boxes import cast_metal, enamel, profiled
from heads import around, block, disc, hexagon, loft, tube
from scene import TOP


# ---------------------------------------------------------------- boxes

def bent(y1, y2, reach, drop):
    """The line of a top from the back to the front that is round at both ends: over this distance it falls by drop."""
    turn = [math.radians(a) for a in range(0, 91, 6)]
    end = [(reach * (1 - math.sin(a)), -drop * (1 - math.cos(a))) for a in reversed(turn)]
    return [(y1 - away, z) for away, z in end] + [(y2 + away, z) for away, z in reversed(end)]


def cast_box(spec, m):
    """Bare or anodised metal. bend: [how far from its far and near edge the top begins to fall, by how much], for one that was drawn as a tube."""
    b = spec["body"]
    line = bent(b["line"][0][0], b["line"][-1][0], *b["bend"]) if "bend" in b else b["line"]
    metal = cast_metal(b["color"], b.get("roughness", 0.40), b.get("grain", 26.0), b.get("depth", 0.10))
    profiled("Box", metal, spec["width"] / 2, line, b["base"], b.get("corner", 0.4), b.get("soft", 0.2), 0.0)


def stepped_box(spec, m):
    """A cast lid whose edge steps back at all four corners. steps: [left, bottom, right, top, height] of the lower parts around it."""
    b, paint = spec["body"], enamel(spec["body"])
    for x1, y1, x2, y2, z in b["steps"]:
        block("Step", paint, (x1, y1, x2, y2), TOP - b["base"], TOP + z, b.get("corner", 0.4), b.get("soft", 0.2))
    block("Lid", paint, b["lid"], TOP - b["base"], TOP, b.get("corner", 0.4), b.get("soft", 0.2))


def flanged_box(spec, m):
    """A folded lid between two upright side walls that stand out a little. walls: [their thickness, how far beyond the lid, height above it]."""
    b, paint = spec["body"], enamel(spec["body"])
    thick, beyond, rise = b["walls"]
    half, (y1, y2) = spec["width"] / 2, (b["line"][-1][0], b["line"][0][0])
    block("Lid", paint, (-half + thick + 0.05, y1 + beyond, half - thick - 0.05, y2 - beyond), TOP - b["base"], TOP, 0.05, b.get("soft", 0.12))
    block("Gap", m["hole"], (-half + 0.1, y1 + beyond + 0.1, half - 0.1, y2 - beyond - 0.1), TOP - b["base"], TOP - 0.25, 0.02, 0.01)
    for side in (-1, 1):
        x = sorted((side * half, side * (half - thick)))
        block("Wall", paint, (x[0], y1, x[1], y2), TOP - b["base"], TOP + rise, 0.10, 0.09)


def cheeked_box(spec, m):
    """A folded sheet between two side walls that follow its line and stand a little above it. cheeks: [their thickness, height above it, finish]."""
    b, (thick, rise, finish) = spec["body"], spec["body"]["cheeks"]
    half, line = spec["width"] / 2, [tuple(p) for p in b["line"]]
    profiled("Sheet", enamel(b), half - thick, line, b["base"], 0.03, 0.03, b.get("crease", 0.12))
    for side in (-1, 1):
        wall = profiled("Cheek", enamel({**b, **finish}), thick / 2, [(y, z + rise) for y, z in line], b["base"], 0.05, 0.05, 0.05)
        wall.location.x = side * (half - thick / 2)


def sleeve_box(spec, m):
    """A painted sheet that is bent around both ends of a box, between two flat side walls in another color. bend: as in cast_box().
    walls: their thickness and how far they stand out."""
    b, half = spec["body"], spec["width"] / 2
    thick, rise = b["walls"]
    line = bent(b["line"][0][0], b["line"][-1][0], *b["bend"])
    profiled("Sheet", enamel(b), half - thick, line, b["base"], 0.03, 0.03, 0.0)
    wall = enamel({**b["wall"], "peel": 0.2})
    for side in (-1, 1):
        ob = profiled("Wall", wall, thick / 2, [(y, z + rise) for y, z in line], b["base"], 0.02, 0.03, 0.0)
        ob.location.x = side * (half - thick / 2)


SHAPES = {"sleeve": sleeve_box, "cast": cast_box, "stepped": stepped_box, "flanged": flanged_box, "cheeked": cheeked_box}


# ---------------------------------------------------------------- switches

def make_hex_stomp(m, s, down):
    """A metal button in a threaded bushing, held by a six-sided nut. nut: from its middle to a corner. washer: under it. turn: of the nut."""
    root, r, nut = scene.empty("Foot", (s["x"], s["y"], TOP)), s["r"], s["nut"]
    steel = cast_metal(s.get("color", (0.66, 0.655, 0.65)), s.get("roughness", 0.24), 14.0, 0.03)
    high, rise = s.get("high", 0.24), s.get("rise", 0.78) - (0.26 if down else 0.0)
    if "washer" in s:
        disc("Washer", scene.rounded([(s["washer"], 0.0), (s["washer"], 0.07), (0.0, 0.07)], 0.025), steel, root, segments=192)
    piece = disc("Nut", scene.rounded([(nut, 0.05), (nut, 0.05 + high), (0.80 * nut, 0.07 + high)], 0.04) + [(1.10 * r, 0.07 + high)], steel, root, shape=lambda a, i: hexagon(a, i) if i < 8 else 1.0, segments=384)
    piece.rotation_euler.z = math.radians(s.get("turn", 0.0))
    disc("Bushing", scene.rounded([(1.36 * r, high), (1.36 * r, high + 0.20), (1.10 * r, high + 0.20)], 0.03) + [(1.06 * r, 0.10)], steel, root)
    disc("Shade", [(1.10 * r, 0.12), (0.0, 0.12)], m["hole"], root)
    disc("Button", scene.rounded([(0.96 * r, 0.12), (r, rise + 0.02), (r, rise + 0.34), (0.0, rise + 0.34)], s.get("round", 0.06)), steel, root, segments=192)
    return root


def make_lever(m, s, position):
    """A small lever in a six-sided nut, whose end is round. positions 3: 0 is the first, else 0 is off. sideways: the first is at the left,
    not at the top. flip: on is the lower one. size: how large all of it is. washer: a round one under the nut."""
    root, chrome = scene.empty("Toggle", (s["x"], s["y"], TOP)), m["chrome"]
    where = 1 - int(position) if s.get("positions") == 3 else (1 if bool(position) != bool(s.get("flip")) else -1)
    if s.get("washer"):
        disc("Washer", scene.rounded([(0.42, 0.0), (0.42, 0.04), (0.0, 0.04)], 0.015), chrome, root)
    nut = disc("Nut", scene.rounded([(0.36, 0.03), (0.36, 0.15), (0.28, 0.17)], 0.02) + [(0.20, 0.17)], m["nickel"], root, shape=lambda a, i: hexagon(a, i) if i < 8 else 1.0, segments=192)
    nut.rotation_euler.z = math.radians(s.get("turn", 0.0))
    disc("Bushing", scene.rounded([(0.225, 0.14), (0.225, 0.30), (0.150, 0.30)], 0.03) + [(0.13, 0.20), (0.0, 0.18)], chrome, root)
    ball = [(0.115 * math.cos(math.radians(a)), 0.74 + 0.115 * math.sin(math.radians(a))) for a in range(-30, 91, 12)]
    lever = disc("Lever", [(0.062, 0.0), (0.095, 0.66)] + ball, m["lever"], root)
    lever.location.z = 0.20
    if s.get("sideways"):
        lever.rotation_euler.y = math.radians(-30 * where)
    else:
        lever.rotation_euler.x = math.radians(-30 * where)
    root.scale = (s.get("size", 1.0),) * 3
    return root


def make_lamp(m, s, on):
    """A lamp in a holder. hidden: only there while it is on, for the second color of one that has two. bezel: [radius, height], black: it is of plastic. off: how the glass looks without light. ribs: it is a small lens with rings."""
    if s.get("hidden") and not on:
        return []
    root, r, color = scene.empty("Light", (s["x"], s["y"], TOP)), s["r"], s["color"]
    off = s.get("off", [0.26 * c for c in color])
    glass = kit.glow(color, s.get("strength", 0.95)) if on else kit.paint(off, 0.10, s.get("metallic", 0.0), 1.0, 0.5)
    base = 0.0
    if "bezel" in s:
        wide, base = s["bezel"]
        holder = kit.paint((0.012, 0.012, 0.013), 0.35) if s.get("black") else m["chrome"]
        disc("Bezel", scene.rounded([(wide, 0.0), (0.96 * wide, base), (1.12 * r, base + 0.04)], 0.4 * base) + [(1.03 * r, 0.4 * base)], holder, root, segments=128)
        disc("Shade", [(1.08 * r, 0.35 * base), (0.0, 0.35 * base)], m["hole"], root)
        base *= 0.4
    else:
        disc("Hole", [(1.14 * r, 0.004), (0.0, 0.004)], m["hole"], root)
    high = s.get("high", 0.55 * r)
    if s.get("ribs"):
        rings = [(r * (1 - k / 5) - (0.05 * r if j else 0.0), base + high * (1 - 0.5 * (1 - k / 5) ** 2) - (0.0 if j else 0.10 * r)) for k in range(5) for j in (0, 1)]
        dome = [(r, 0.0)] + rings + [(0.0, base + high)]
    else:
        dome = [(r, 0.0), (r, base)] + [(r * math.cos(math.radians(a)), base + high * math.sin(math.radians(a))) for a in range(9, 91, 9)]
    disc("Lens", dome, glass, root, segments=128)
    return root


def make_crystal(m, s, on):
    """A big cut glass lens in a milled chrome ring."""
    root, r = scene.empty("Light", (s["x"], s["y"], TOP)), s["r"]
    disc("Ring", scene.rounded([(1.30 * r, 0.0), (1.30 * r, 0.24), (1.10 * r, 0.30)], 0.04) + [(1.03 * r, 0.10)], m["chrome"], root, shape=lambda a, i: 1.0 - 0.016 * (0.5 + 0.5 * math.cos(90 * a)) if i < 7 else 1.0, segments=1080)
    disc("Shade", [(1.06 * r, 0.08), (0.0, 0.08)], m["hole"], root)
    gem = kit.make_gem(m, 0, 0, r, on, s["color"], m["nickel"])
    for ob in list(gem.children):
        if ob.name.startswith("Lens"):
            ob.parent, ob.location.z = root, 0.12
            if not on:
                ob.data.materials.clear()
                ob.data.materials.append(cut_glass(s["off"]))
        else:
            scene.bpy.data.objects.remove(ob)
    return root


def cut_glass(color):
    """Clear glass over a dark socket: each facet shows another part of the room."""
    return kit.paint(color, 0.05, 0.85, 1.0)


def make_dip(m, s, on):
    """One lever of a block of small switches: on is up. size: of its slot. rows: how many blocks of it lie on the panel is up to the print."""
    root, (w, h) = scene.empty("Dip", (s["x"], s["y"], TOP + s.get("z", 0.16))), s["size"]
    block("Slot", m["hole"], around(0, 0, w, h), 0.0, 0.008, 0.02, 0.002, root)
    block("Lever", kit.paint((0.86, 0.86, 0.85), 0.35), around(0, (0.25 if on else -0.25) * h, 0.84 * w, 0.44 * h), 0.0, 0.10, 0.02, 0.02, root)
    return root


def make_cube(m, s, down):
    """A square black button that stands high. size: of its side. eye: it has a small lamp in the middle, which is lit while it is down."""
    root, size = scene.empty("Button", (s["x"], s["y"], TOP + s.get("z", 0.0))), s["size"]
    black, high = kit.paint((0.0095, 0.0095, 0.0100), 0.33, 0.0, 0.12, 0.42), 0.30 if down else 0.46
    block("Hole", m["hole"], around(0, 0, size + 0.08, size + 0.08), 0.0, 0.005, 0.06, 0.002, root)
    block("Button", black, around(0, 0, size, size), 0.0, high, 0.10, 0.07, root)
    if s.get("eye"):
        lit = kit.glow(s.get("color", (1.0, 0.030, 0.012)), 1.1) if down else kit.paint((0.060, 0.003, 0.003), 0.15, 0.0, 0.6)
        disc("Eye", [(0.17 * size, high + 0.004), (0.0, high + 0.004)], m["hole"], root)
        disc("Lamp", [(0.125 * size, high + 0.008), (0.0, high + 0.012)], lit, root)
    return root


def make_tile(m, s, down):
    """A flat white push button. size: width, height."""
    root, (w, h) = scene.empty("Button", (s["x"], s["y"], TOP)), s["size"]
    high = 0.07 if down else 0.30
    block("Hole", m["hole"], around(0, 0, w + 0.07, h + 0.07), 0.0, 0.005, 0.03, 0.002, root)
    block("Button", kit.paint(s.get("color", (0.80, 0.78, 0.70)), 0.34, 0.0, 0.10, 0.36), around(0, 0, w, h), 0.0, high, 0.05, 0.035, root)
    return root


def make_ingot(m, s, down):
    """A long metal button in a dark slot, that stays down when pressed. size: width, height."""
    root, (w, h) = scene.empty("Button", (s["x"], s["y"], TOP + s.get("z", 0.016))), s["size"]
    high = 0.05 if down else 0.46
    block("Slot", m["hole"], around(0, 0, w + 0.12, h + 0.12), 0.0, 0.006, 0.03, 0.002, root)
    block("Button", cast_metal((0.42, 0.40, 0.37) if not down else (0.25, 0.24, 0.22), 0.34, 30.0, 0.06), around(0, 0, w, h), 0.0, high, 0.03, 0.03, root)
    return root


def make_ivory(m, s, down):
    """A round button of pale plastic, a little hollow on top, that stays down when pressed."""
    root, r, high = scene.empty("Button", (s["x"], s["y"], TOP)), s["r"], s.get("high", 0.66) - (0.30 if down else 0.0)
    disc("Hole", [(1.10 * r, 0.004), (0.0, 0.004)], m["hole"], root)
    disc("Button", scene.rounded([(r, 0.0), (0.97 * r, high), (0.0, high - 0.06)], 0.14 * r), kit.paint(s["color"], 0.32, 0.0, 0.15, 0.40), root, segments=192)
    return root


def make_side_plug(m, s, on):
    """A cable in a socket of a side wall, or none. side: -1 left, 1 right. z: of the middle of the socket, from TOP. The cable goes
    down to the floor right behind the plug."""
    if not on:
        return []
    root = scene.empty("Plug", (s["x"], s["y"], TOP + s["z"]))
    black, r = kit.paint((0.0110, 0.0110, 0.0120), 0.40, 0.0, 0.08, 0.40), s.get("r", 0.52)
    disc("Collar", scene.rounded([(0.50 * r, -0.10), (0.92 * r, 0.02), (0.92 * r, 0.20), (0.0, 0.20)], 0.03), m["nickel"], root)
    disc("Barrel", scene.rounded([(0.98 * r, 0.18), (r, 0.30), (r, 1.32), (0.80 * r, 1.46), (0.0, 1.46)], 0.05), black, root,
         shape=lambda a, i: 1.0 - 0.035 * (0.5 + 0.5 * math.cos(24 * a)), segments=480)
    tube("Cable", black, [(0.0, 0.0, 1.36), (0.0, 0.0, 1.66), (0.55 * s["side"], 0.0, 1.98), (2.2 * s["side"], 0.0, 2.10)], 0.30, True, root)
    root.rotation_euler = (0, math.radians(90 * s["side"]), 0)
    return root


def make_upright(m, s, down):
    """A slide switch that stands: a ribbed black button in a slot, up or down, between two round screws. size: of the slot."""
    root = scene.empty("Upright", (s["x"], s["y"], TOP + s.get("z", 0.0)))
    w, h = s["size"]
    black = scene.material("Upright", Base_Color=scene.rgba((0.012, 0.012, 0.013)), Roughness=0.34, Specular_IOR_Level=0.5)[0]
    block("Slot", m["hole"], around(0, 0, w, h), 0.0, 0.008, 0.02, 0.003, root)
    at, long = (-0.25 if down else 0.25) * h, 0.46 * h
    block("Button", black, around(0, at, w - 0.06, long), 0.0, 0.62, 0.02, 0.03, root)
    for i in range(6):
        block("Rib", black, around(0, at + (i - 2.5) * long / 6.6, w - 0.10, 0.045), 0.60, 0.67, 0.008, 0.012, root)
    return root


def make_half_moon(m, s, on):
    """A half disc of chrome with a lever that swings from its left to its right, as on organs with a rotating speaker."""
    root = scene.empty("Half moon", (s["x"], s["y"], TOP + s.get("z", 0.0)))
    r = s["r"]
    arc = lambda q, n=48: [(q * math.cos(math.pi * i / n), q * math.sin(math.pi * i / n)) for i in range(n + 1)]
    loft("Half disc", m["nickel"], [(arc(r), 0.0), (arc(r), 0.30), (arc(0.96 * r), 0.36)], parent=root)
    loft("Slot", m["hole"], [([(x, y + 0.10 * r) for x, y in arc(0.80 * r)], 0.36), ([(x, y + 0.10 * r) for x, y in arc(0.79 * r)], 0.368)], parent=root)
    lever = scene.empty("Lever", (0, 0.10 * r, 0.36))
    lever.parent = root
    block("Arm", m["nickel"], around(0, 0.44 * r, 0.20 * r, 0.88 * r), 0.0, 0.16, 0.05, 0.04, lever)
    block("Grip", scene.material("Grip", Base_Color=scene.rgba((0.012, 0.012, 0.013)), Roughness=0.3)[0], around(0, 0.98 * r, 0.34 * r, 0.42 * r), 0.0, 0.42, 0.10, 0.08, lever)
    lever.rotation_euler.z = math.radians(-42 if on else 42)
    return root


SWITCHES = {"half moon": make_half_moon, "upright": make_upright, "tile": make_tile, "ingot": make_ingot, "side plug": make_side_plug, "ivory": make_ivory, "cube": make_cube, "hex stomp": make_hex_stomp, "round lever": make_lever, "lamp": make_lamp, "crystal": make_crystal, "dip": make_dip}


# ---------------------------------------------------------------- what does nothing

def far_nuts(p, spec, m, fonts):
    """Sockets in the far wall: a black washer and a nut, of which one sees the upper edge. at: x of each. z: of their middle."""
    y, metal = p.get("y", spec["body"]["line"][0][0] if "line" in spec["body"] else 0.0), cast_metal((0.55, 0.54, 0.52), 0.34)
    for x in p["at"]:
        root, r = scene.empty("Socket", (x, y, TOP + p["z"])), p.get("r", 0.80)
        disc("Washer", scene.rounded([(r, -0.05), (0.97 * r, 0.10), (0.0, 0.10)], 0.03), m["black"] if p.get("black", True) else m["nickel"], root, segments=128)
        disc("Nut", scene.rounded([(0.84 * r, 0.08), (0.84 * r, 0.28), (0.0, 0.28)], 0.03), metal, root, shape=hexagon, segments=192)
        root.rotation_euler = (math.radians(-90), 0, 0)


def side_nut(p, spec, m, fonts):
    """The same in a side wall. side: -1 left, 1 right."""
    root, r = scene.empty("Socket", (p["side"] * spec["width"] / 2, p["y"], TOP + p["z"])), p.get("r", 0.80)
    disc("Washer", scene.rounded([(r, -0.05), (0.97 * r, 0.16), (0.0, 0.16)], 0.04), m["black"], root, segments=128)
    disc("Nut", scene.rounded([(0.84 * r, 0.14), (0.84 * r, 0.36), (0.0, 0.36)], 0.04), m["nickel"], root, shape=hexagon, segments=192)
    root.rotation_euler = (0, math.radians(90 * p["side"]), 0)


def lump(p, spec, m, fonts):
    """A block of plastic. box, bottom and top: from TOP."""
    block("Lump", kit.paint(p["color"], p.get("roughness", 0.38), 0.0, p.get("coat", 0.1)), p["box"], TOP + p.get("bottom", 0.0), TOP + p["top"], p.get("corner", 0.04), p.get("soft", 0.03))


def lamp(p, spec, m, fonts):
    """A lamp that is always on, or always off if "on" is false. Like a switch of the kind "lamp"."""
    make_lamp(m, p, p.get("on", True))


def readout(p, spec, m, fonts):
    """A dark window for a number, which the plugin draws. Its place goes into the layout under the name in "id"."""
    left, low, right, high = p["box"]
    block("Rim", kit.paint((0.0060, 0.0060, 0.0065), 0.30, 0.0, 0.3), (left, low, right, high), TOP - 0.05, TOP + 0.05, 0.06, 0.04)
    block("Window", kit.paint(p.get("color", (0.0105, 0.0095, 0.0050)), 0.42, specular=0.12), (left + 0.10, low + 0.10, right - 0.10, high - 0.10), TOP, TOP + 0.053, 0.03, 0.001)


PARTS = {f.__name__: f for f in (far_nuts, side_nut, lump, lamp, readout)}
