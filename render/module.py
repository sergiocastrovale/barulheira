"""Parts of the pedal after a module of a synthesizer: a pale panel with fine print, caps with colored pointers, small sockets, round lamps."""

import math

import bmesh
import bpy

import geometry as geo
import heads
import parts as kit
import scene
from heads import disc
from scene import TOP

def flat(name, mat, shapes, height=0.004):
    """Print whose pieces may overlap: each lies a hair above the one before, or the lower one would show in patches."""
    bm = bmesh.new()
    for i, corners in enumerate(shapes):
        bm.faces.new([bm.verts.new((x, y, TOP + height + 0.00005 * (i % 30))) for x, y in corners])
    bmesh.ops.recalc_face_normals(bm, faces=bm.faces)
    mesh = bpy.data.meshes.new(name)
    bm.to_mesh(mesh)
    bm.free()
    return scene.add_object(name, mesh, mat)


MAGENTA, TEAL, PEARL = (0.37, 0.004, 0.085), (0.000, 0.215, 0.225), (0.70, 0.70, 0.69)


# ---------------------------------------------------------------- knobs

def make_pointer_cap(m, x, y, r, color, cap, turn):
    """A black skirt, a body with steps around it for the fingers, and a colored disc whose tongue runs down to the rim. cap: radius of the disc."""
    root, top = scene.empty("Knob", (x, y, TOP)), 0.90
    black, tinted = kit.paint((0.0165, 0.0165, 0.0172), 0.52, 0.0, 0.0, 0.45), kit.paint(color, 0.42, 0.0, 0.08, 0.35)
    disc("Skirt", scene.rounded([(0.985 * r, 0.06), (r, 0.20), (0.93 * r, 0.34), (0.60 * r, 0.40)], 0.03), black, root, segments=256)

    def steps(angle, i):
        away = abs((math.degrees(angle) - 90 + 180) % 360 - 180)            # from the pointer
        return 1.0 if away < 41 or 62 < away < 104 or 128 < away < 170 else 0.925

    disc("Body", [(0.83 * r, 0.34), (0.81 * r, top - 0.08), (0.785 * r, top - 0.02), (0.75 * r, top), (0.0, top)], black, root, shape=lambda a, i: steps(a, i) if i < 4 else 1.0, segments=1440)
    disc("Cap", scene.rounded([(cap * r, top - 0.02), (cap * r, top + 0.075), (0.88 * cap * r, top + 0.095), (0.0, top + 0.095)], 0.02), tinted, root, segments=192)

    # The tongue: over the edge of the body, down its side, out to the rim.
    line = [((cap - 0.05) * r, top + 0.045, 0.108), (0.775 * r, top + 0.045, 0.118), (0.825 * r, top - 0.01, 0.122), (0.860 * r, 0.42, 0.128), (1.005 * r, 0.33, 0.140), (1.015 * r, 0.10, 0.140)]
    bm = bmesh.new()
    rows = [[bm.verts.new((side * half * r, radius, z)) for side in (-1, 1)] for radius, z, half in line]
    for (a, b), (c, d) in zip(rows, rows[1:]):
        bm.faces.new((a, b, d, c))
    bmesh.ops.recalc_face_normals(bm, faces=bm.faces)
    mesh = bpy.data.meshes.new("Mark")
    bm.to_mesh(mesh)
    bm.free()
    tongue = scene.add_object("Mark", mesh, tinted, root)
    thick = tongue.modifiers.new("Thick", "SOLIDIFY")
    thick.thickness, thick.offset = 0.05, 0.0
    round_ = tongue.modifiers.new("Round", "BEVEL")
    round_.width, round_.segments = 0.012, 3
    root.rotation_euler.z = math.radians(geo.KNOB_SWEEP * (0.5 - turn))
    return root


def knob(color, cap):
    return lambda m, x, y, r, turn=0.5: make_pointer_cap(m, x, y, r, color, cap, turn)


KNOBS = {name: knob(color, 0.625) for name, color in (("magenta", MAGENTA), ("teal", TEAL), ("pearl", PEARL))}
KNOBS |= {f"small_{name}": knob(color, 0.525) for name, color in (("magenta", MAGENTA), ("teal", TEAL), ("pearl", PEARL))}


# ---------------------------------------------------------------- lamps, buttons, sockets

LIGHTS = {"green": ((0.10, 1.0, 0.16), (0.03, 0.62, 0.06)), "yellow": ((1.0, 0.62, 0.03), (0.80, 0.36, 0.01)), "red": ((1.0, 0.06, 0.03), (0.72, 0.02, 0.01)), "white": ((1.0, 1.0, 0.98), (0.95, 0.95, 0.93))}
MILK = (0.43, 0.405, 0.37)


def lens(name, r, high, state, root):
    """Milky plastic with a light behind it."""
    if state:
        bright, base = LIGHTS[state]
        mat = scene.material("Glow", Base_Color=scene.rgba([0.35 * c for c in base]), Roughness=0.22, Specular_IOR_Level=0.35, Emission_Color=scene.rgba(bright), Emission_Strength=0.95)[0]
    else:
        mat = kit.paint(MILK, 0.16, 0.0, 0.8, 0.5)
    dome = [(r, 0.0), (r, 0.55 * high)] + [(r * math.cos(math.radians(a)), 0.55 * high + 0.45 * high * math.sin(math.radians(a))) for a in range(10, 91, 8)]
    disc(name, dome, mat, root, segments=128)


def make_window(m, s, state):
    """A round lamp in its hole. colors: of its lit states."""
    root = scene.empty("Light", (s["x"], s["y"], TOP))
    disc("Hole", [(1.05 * s["r"], 0.004), (0.0, 0.004)], m["hole"], root)
    lens("Lens", s["r"], s.get("high", 0.14), s["colors"][int(state) - 1] if state else None, root)
    return root


def make_round_button(m, s, down):
    """A round cap in its hole. It stays down while it is on. A pale one has a light in it."""
    root, r = scene.empty("Button", (s["x"], s["y"], TOP)), s["r"]
    disc("Hole", [(1.07 * r, 0.004), (0.0, 0.004)], m["hole"], root)
    high = 0.12 if down else 0.24
    if s.get("lit"):
        lens("Lens", r, high, "white" if down else None, root)
    else:
        black = kit.paint((0.0085, 0.0085, 0.009), 0.40, 0.0, 0.1, 0.4)
        disc("Cap", scene.rounded([(r, 0.0), (r, high), (0.80 * r, high + 0.01)], 0.05) + [(0.72 * r, high - 0.01), (0.0, high - 0.015)], black, root, segments=128)
    return root


def small_sockets(p, spec, m, fonts):
    """Sockets with a milled nut that has two slots. at: [x, y, turn]."""
    r = p["r"]
    for x, y, turn in p["at"]:
        root = scene.empty("Socket", (x, y, TOP))

        def nut(angle, i):
            slot = abs((math.degrees(angle) + 90) % 180 - 90) < 5.5
            return (1.0 - 0.055 * (0.5 + 0.5 * math.cos(44 * angle)) if i in (0, 1, 2) else 1.0) * (0.90 if slot and i in (1, 2, 3) else 1.0)

        disc("Nut", [(r, 0.0), (r, 0.12), (0.95 * r, 0.165), (0.80 * r, 0.175), (0.76 * r, 0.13), (0.72 * r, 0.06)], m["nickel"], root, shape=nut, segments=528)
        disc("Shade", [(0.80 * r, 0.05), (0.0, 0.05)], m["hole"], root)
        disc("Sleeve", scene.rounded([(0.725 * r, 0.03), (0.725 * r, 0.27), (0.56 * r, 0.27), (0.53 * r, 0.02)], 0.035), m["nickel"], root, segments=128)
        disc("Inside", [(0.55 * r, 0.055), (0.0, 0.055)], m["hole"], root)
        root.rotation_euler.z = math.radians(turn)


# ---------------------------------------------------------------- fine print

def arc(x, y, r, start, end, steps=None):
    """Points on a circle. Degrees counterclockwise from the right."""
    n = steps or max(3, int(abs(end - start) / 5))
    return [(x + r * math.cos(math.radians(start + (end - start) * i / n)), y + r * math.sin(math.radians(start + (end - start) * i / n))) for i in range(n + 1)]


def stroke(points, width, keep=None):
    """A line through these points, in pieces that share their ends. keep: which places are printed at all."""
    left, right = [], []
    for i, (x, y) in enumerate(points):
        (ax, ay), (bx, by) = points[max(0, i - 1)], points[min(len(points) - 1, i + 1)]
        long = math.hypot(bx - ax, by - ay) or 1.0
        nx, ny = -(by - ay) / long * width / 2, (bx - ax) / long * width / 2
        left.append((x + nx, y + ny))
        right.append((x - nx, y - ny))
    return [[left[i], right[i], right[i + 1], left[i + 1]] for i in range(len(points) - 1)
            if math.dist(points[i], points[i + 1]) > 1e-6 and (keep is None or (keep(*points[i]) and keep(*points[i + 1])))]


CLOUD = [(-0.62, 0.02, 0.36, 270, 95), (-0.20, 0.40, 0.44, 175, 40), (0.42, 0.24, 0.40, 110, -20), (0.72, -0.06, 0.28, 60, -90)]


def cloud(x, y, size, turn=0.0):
    """The outline of a small cloud with a flat base."""
    points = [p for cx, cy, r, a, b in CLOUD for p in arc(cx, cy, r, a, b, 12)]
    points += [(points[0][0], -0.34), points[0]] if abs(points[-1][1] - points[0][1]) > 0.02 else [points[0]]
    c, s = math.cos(math.radians(turn)), math.sin(math.radians(turn))
    return [(x + size * (px * c - py * s), y + size * (px * s + py * c)) for px, py in points]


def rosettes(p, spec, m, fonts):
    """Lace around the big knobs: rings, loops, clouds, drops and leaves. at: [x, y]. The one in the middle lies over the others."""
    mat, r, w = kit.paint(p["color"], 0.45), p["r"], p.get("width", 0.02)
    box = p["within"]
    middle = p["at"][1]

    for number, (x, y) in enumerate(p["at"]):
        def keep(px, py):
            return box[0] < px < box[2] and box[1] < py < box[3] and (number == 1 or math.dist((px, py), middle) > 1.004 * r)

        def around(n, make, shift=0.0):
            for i in range(n):
                yield from stroke(make(360 * (i + shift) / n), w, keep)

        def polar(angle, radius):
            return x + radius * math.cos(math.radians(angle)), y + radius * math.sin(math.radians(angle))

        def loop(angle, start, long, wide):
            """A drop that hangs from a ring towards the middle."""
            return [polar(angle + wide * math.sin(2 * math.pi * t / 20) * (1 - 0.35 * math.cos(2 * math.pi * t / 20)), start - long * (0.5 - 0.5 * math.cos(2 * math.pi * t / 20))) for t in range(21)]

        shapes = []
        for radius in (1.0, 0.972, 0.885, 0.868, 0.655, 0.638, 0.505):
            shapes += stroke(arc(x, y, radius * r, 0, 360, 240), w, keep)
        shapes += around(96, lambda a: loop(a, 0.966 * r, 0.070 * r, 1.35))
        # Clouds in a ring, with drops between them.
        shapes += around(18, lambda a: cloud(*polar(a, 0.755 * r), 0.066 * r, a - 90))
        shapes += around(18, lambda a: loop(a, 0.840 * r, 0.075 * r, 1.5), 0.5)
        shapes += around(18, lambda a: loop(a, 0.725 * r, 0.055 * r, 1.2), 0.5)
        shapes += around(18, lambda a: arc(*polar(a, 0.868 * r), 0.075 * r, a + 90, a + 270, 14), 0.5)
        # Leaves inside, and a wave with dots.
        shapes += around(36, lambda a: [polar(a + 5.0 * math.sin(math.pi * t / 12), (0.632 - 0.055 * t / 12) * r) for t in range(13)])
        shapes += around(36, lambda a: [polar(a - 5.0 * math.sin(math.pi * t / 12), (0.632 - 0.055 * t / 12) * r) for t in range(13)])
        shapes += stroke([polar(a, (0.553 + 0.016 * math.sin(math.radians(24 * a))) * r) for a in range(0, 361)], w, keep)
        shapes += around(24, lambda a: arc(*polar(a, 0.532 * r), 0.008 * r, 0, 360, 10), 0.25)
        flat("Lace", mat, shapes, p.get("z", 0.004))


def border(p, spec, m, fonts):
    """A band between two lines each: arrows that meet, and a diamond where they part."""
    x1, y1, x2, y2 = p["box"]
    step, w, mat = p["step"], p.get("width", 0.02), kit.paint(p["color"], 0.45)
    shapes = [heads.line(x1, y, x2, y, 0.032) for y in (y1, y1 + 0.055, y2 - 0.055, y2)]
    low, high = y1 + 0.075, y2 - 0.075
    half, middle = (high - low) / 2, (low + high) / 2
    first = p["first"] - step * math.ceil((p["first"] - x1) / step)

    def put(points):
        inside = [(min(max(x, x1), x2), y) for x, y in points]
        if len({round(x, 4) for x, _ in inside}) > 1:
            shapes.extend(stroke(inside, w))

    for n in range(int((x2 - x1) / step) + 3):
        x = first + n * step
        put([(x - half * 0.7, middle), (x, high - 0.02), (x + half * 0.7, middle), (x, low + 0.02), (x - half * 0.7, middle)])
        arrows = 11
        for i in range(1, arrows + 1):
            away = step / 2 * i / (arrows + 0.6)
            for side in (-1, 1):
                put([(x + side * (away + 0.02), high), (x + side * (away + 0.02 + half * 0.8), middle), (x + side * (away + 0.02), low)])
    flat("Border", mat, shapes, p.get("z", 0.004))


def dotted(p, spec, m, fonts):
    """Short dashes along a path. path: corners. round: radius at them."""
    points, r = [], p.get("round", 0.0)
    path = p["path"]
    for i, (x, y) in enumerate(path):
        if 0 < i < len(path) - 1 and r:
            a, b = path[i - 1], path[i + 1]
            u, v = ((a[0] - x) / math.dist(a, (x, y)), (a[1] - y) / math.dist(a, (x, y))), ((b[0] - x) / math.dist(b, (x, y)), (b[1] - y) / math.dist(b, (x, y)))
            cx, cy = x + r * (u[0] + v[0]), y + r * (u[1] + v[1])
            points += [(cx - r * (v[0] * math.cos(t) + u[0] * math.sin(t)), cy - r * (v[1] * math.cos(t) + u[1] * math.sin(t))) for t in [math.pi / 2 * k / 12 for k in range(13)]]
        else:
            points.append((x, y))
    shapes, gone, step, long, w = [], 0.0, p["step"], p["dash"], p["width"]
    for (ax, ay), (bx, by) in zip(points, points[1:]):
        length = math.dist((ax, ay), (bx, by))
        t = math.ceil(gone / step) * step - gone
        while t < length:
            x, y = ax + (bx - ax) * t / length, ay + (by - ay) * t / length
            dx, dy = (bx - ax) / length * long / 2, (by - ay) / length * long / 2
            shapes.append(heads.line(x - dx, y - dy, x + dx, y + dy, w))
            t += step
        gone += length
    flat("Dots", kit.paint(p["color"], 0.45), shapes, p.get("z", 0.004))


def icons(p, spec, m, fonts):
    """Signs in small colored fields. of: [sign, x, y, color]."""
    r, z = p["r"], p.get("z", 0.006)
    for name, x, y, color in p["of"]:
        field = kit.paint({"magenta": p["magenta"], "teal": p["teal"]}[color], 0.42)
        white, w, shapes = kit.paint((0.86, 0.86, 0.86), 0.45), 0.15 * r, []
        if name == "power":
            box = [x - r, y - r, x + r, y + r]
            flat("Field", field, [[tuple(c) for c in heads.ring(box, [0.28 * r] * 4)]], z)
        else:
            flat("Field", field, [arc(x, y, r, 0, 360, 48)[:-1]], z)

        def at(points):
            return [(x + r * a, y + r * b) for a, b in points]

        corner = [(0.46, 0.19), (0.33, 0.19), (0.33, 0.33), (0.19, 0.33), (0.19, 0.46)]
        blocky = [(sx * a, sy * b) for sx, sy, order in ((1, 1, 1), (-1, 1, -1), (-1, -1, 1), (1, -1, -1)) for a, b in corner[::order]]
        if name == "both":
            shapes = stroke(arc(x - 0.24 * r, y, 0.34 * r, 0, 360, 40), w) + stroke(arc(x + 0.24 * r, y, 0.34 * r, 0, 360, 40), w)
        elif name == "one":
            shapes = stroke(arc(x, y, 0.42 * r, 0, 360, 40), 1.1 * w)
        elif name in ("rough both", "rough one"):
            places = (-0.24, 0.24) if name == "rough both" else (0.0,)
            size = 0.80 if name == "rough both" else 1.0
            for dx in places:
                outline = [(dx + size * a, size * b) for a, b in blocky]
                for a, b in zip(outline, outline[1:] + outline[:1]):
                    (ax, ay), (bx, by) = at([a, b])
                    if math.dist((ax, ay), (bx, by)) > 1e-6:
                        more = 0.45 * w / math.dist((ax, ay), (bx, by))
                        shapes.append(heads.line(ax - (bx - ax) * more, ay - (by - ay) * more, bx + (bx - ax) * more, by + (by - ay) * more, 0.9 * w))
        elif name == "drop":
            shapes = [at([(0.0, 0.56)] + [(0.30 * math.cos(math.radians(a)), -0.18 + 0.30 * math.sin(math.radians(a))) for a in range(20, -201, -10)])]
        elif name == "sides":
            shapes = [at([(-0.56, 0.24), (-0.10, -0.20), (-0.56, -0.20)]), at([(0.56, 0.24), (0.56, -0.20), (0.10, -0.20)])]
        elif name == "again":
            shapes = stroke(arc(x, y, 0.44 * r, 55, -205, 40), 0.85 * w) + [at([(0.10, 0.70), (0.10, 0.20), (-0.28, 0.45)])]
        elif name == "room":
            corners = [(0.46 * math.cos(math.radians(a)), 0.50 * math.sin(math.radians(a))) for a in range(30, 391, 60)]
            for a, b in list(zip(corners, corners[1:])) + [((0.0, 0.0), corners[i]) for i in (0, 2, 4)]:
                shapes.append(heads.line(*at([a])[0], *at([b])[0], 0.85 * w))
        elif name == "power":
            shapes = stroke(arc(x, y - 0.06 * r, 0.42 * r, 125, 415, 40), 1.1 * w) + [heads.line(x, y + 0.06 * r, x, y + 0.60 * r, 1.1 * w)]
        flat("Sign", white, shapes, z + 0.002)


def dots(p, spec, m, fonts):
    flat("Spots", kit.paint(p["color"], 0.45), [arc(x, y, p["r"], 0, 360, 48)[:-1] for x, y in p["at"]], p["z"])


def emblem_clouds(p, spec, m, fonts):
    """Clouds and rain in a square."""
    x1, y1, x2, y2 = p["box"]
    ink, pale = kit.paint(p["color"], 0.45), kit.paint(p["pale"], 0.45)
    s, z = x2 - x1, p.get("z", 0.004)
    flat("Square", ink, [[(x1, y1), (x2, y1), (x2, y2), (x1, y2)]], z)
    flat("Edge", pale, heads_frame([x1 + 0.075 * s, y1 + 0.075 * s, x2 - 0.075 * s, y2 - 0.075 * s], 0.035 * s), z + 0.002)
    full = [(0.50, 0.70, 0.185), (0.29, 0.45, 0.145), (0.71, 0.45, 0.145)]
    for u, v, size in full:
        flat("Cloud", pale, [cloud(x1 + u * s, y1 + v * s, size * s)[:-1]], z + 0.002)
        flat("Curl", ink, stroke([(x1 + u * s + size * s * (0.05 + 0.055 * t / 3 * math.cos(t / 2.2)), y1 + v * s + size * s * (0.10 + 0.055 * t / 3 * math.sin(t / 2.2))) for t in range(0, 15)], 0.022 * s), z + 0.004)
    drops = [heads.line(x1 + u * s + 0.018 * s, y1 + v * s + 0.045 * s, x1 + u * s - 0.018 * s, y1 + v * s - 0.045 * s, 0.032 * s) for u, v in ((0.22, 0.26), (0.36, 0.20), (0.50, 0.26), (0.64, 0.20), (0.78, 0.26), (0.50, 0.475))]
    flat("Rain", pale, drops, z + 0.002)


def heads_frame(box, width):
    x1, y1, x2, y2 = box
    return [heads.line(x1, y1, x2, y1, width), heads.line(x1, y2, x2, y2, width), heads.line(x1, y1 - width / 2, x1, y2 + width / 2, width), heads.line(x2, y1 - width / 2, x2, y2 + width / 2, width)]


def dreamer(p, spec, m, fonts):
    """Somebody whose head is a cloud, down to the shoulders. x: the middle. y: the lower edge. size: height."""
    x, y, s, z = p["x"], p["y"], p["size"], p.get("z", 0.004)
    ink, pale = kit.paint(p["color"], 0.45), kit.paint(p["pale"], 0.45)

    def at(points):
        return [(x + s * a, y + s * b) for a, b in points]

    coat = [(-0.50, 0.0), (-0.47, 0.12), (-0.38, 0.22), (-0.20, 0.29), (-0.13, 0.33), (0.13, 0.33), (0.20, 0.29), (0.38, 0.22), (0.47, 0.12), (0.50, 0.0)]
    flat("Coat", ink, [at(coat)], z)
    flat("Shirt", pale, [at([(-0.105, 0.33), (0.105, 0.33), (0.0, 0.10)])], z + 0.002)
    flat("Tie", ink, [at([(-0.035, 0.31), (0.035, 0.31), (0.018, 0.26), (-0.018, 0.26)]), at([(-0.018, 0.26), (0.018, 0.26), (0.042, 0.15), (0.0, 0.10), (-0.042, 0.15)])], z + 0.004)
    flat("Lapels", pale, stroke(at([(-0.135, 0.32), (-0.19, 0.20), (-0.02, 0.02)]), 0.016 * s) + stroke(at([(0.135, 0.32), (0.19, 0.20), (0.02, 0.02)]), 0.016 * s), z + 0.004)
    cx, cy = x, y + 0.60 * s
    flat("Head", ink, [cloud(cx, cy, 0.46 * s)[:-1]], z + 0.006)
    inner = cloud(cx, cy + 0.006 * s, 0.40 * s)[:-1]
    flat("Face", pale, [inner], z + 0.008)
    marks = [arc(cx - 0.085 * s, cy + 0.045 * s, 0.024 * s, 0, 360, 20)[:-1], arc(cx + 0.105 * s, cy + 0.045 * s, 0.024 * s, 0, 360, 20)[:-1]]
    marks += stroke(arc(cx + 0.01 * s, cy + 0.02 * s, 0.075 * s, 205, 335, 14), 0.020 * s)
    marks += stroke(arc(cx - 0.17 * s, cy + 0.13 * s, 0.055 * s, 60, 200, 12), 0.016 * s) + stroke(arc(cx + 0.16 * s, cy + 0.14 * s, 0.060 * s, 130, -20, 12), 0.016 * s)
    flat("Smile", ink, marks, z + 0.010)


PARTS = {f.__name__: f for f in (small_sockets, rosettes, border, dotted, dots, icons, emblem_clouds, dreamer)}
SWITCHES = {"window": make_window, "round": make_round_button}
