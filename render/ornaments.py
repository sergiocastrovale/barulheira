"""Print of the pedals after photos that is more than words and lines: our own drawings in the manner of the real ones.

A drawing is a list of (color, corners), the lowest first. Nothing in it needs Blender, only show() does.
"""

import math
import random

import parts as kit
import scene
from heads import flat, line, ring
from module import arc, stroke
from scene import TOP


def show(layers, z=0.004):
    """Puts a drawing on the box. What comes later lies on what came before."""
    kept, height = {}, z
    for color, shapes in layers:
        mat = kept.setdefault(tuple(color), kit.paint(color, 0.45))
        flat("Drawing", mat, shapes, height)
        height += 0.0004


# ---------------------------------------------------------------- shapes

def clip(corners, box):
    """The part of a convex shape that is inside of a box."""
    for axis, limit, way in ((0, box[0], 1), (1, box[1], 1), (0, box[2], -1), (1, box[3], -1)):
        found = []
        for a, b in zip(corners, corners[1:] + corners[:1]):
            ina, inb = way * (a[axis] - limit) >= 0, way * (b[axis] - limit) >= 0
            if ina:
                found.append(a)
            if ina != inb:
                t = (limit - a[axis]) / (b[axis] - a[axis])
                found.append((a[0] + t * (b[0] - a[0]), a[1] + t * (b[1] - a[1])))
        corners = found
    clean = [p for i, p in enumerate(corners) if math.dist(p, corners[i - 1]) > 1e-6]
    return clean if len(clean) > 2 else None


def beside(points, away):
    """The same path further to the left, with sharp corners."""
    found = []
    for i, (x, y) in enumerate(points):
        ways = []
        for a, b in ((i - 1, i), (i, i + 1)):
            if a >= 0 and b < len(points):
                dx, dy = points[b][0] - points[a][0], points[b][1] - points[a][1]
                long = math.hypot(dx, dy)
                ways.append((-dy / long, dx / long))
        nx, ny = sum(w[0] for w in ways) / len(ways), sum(w[1] for w in ways) / len(ways)
        k = away / (nx * nx + ny * ny)
        found.append((x + nx * k, y + ny * k))
    return found


def band(points, width, shift=0.0):
    """A strip along a path, in pieces."""
    left, right = beside(points, shift + width / 2), beside(points, shift - width / 2)
    return [[left[i], right[i], right[i + 1], left[i + 1]] for i in range(len(points) - 1)]


def curve(points, steps=8, closed=False):
    """A smooth line through these points."""
    around = points[-1:] + points + points[:2] if closed else [points[0]] + points + [points[-1]]
    found = []
    for a, b, c, d in zip(around, around[1:], around[2:], around[3:]):
        for k in range(steps):
            t = k / steps
            found.append(tuple(0.5 * (2 * q + (r - p) * t + (2 * p - 5 * q + 4 * r - s) * t * t + (3 * q - p - 3 * r + s) * t ** 3) for p, q, r, s in zip(a, b, c, d)))
    return found + [found[0] if closed else points[-1]]


# ---------------------------------------------------------------- the drawings

def ripples(p):
    """Circles on water that cover each other. at: [x, y, radius], the farthest first. within: where they are printed."""
    layers, step = [], p["step"]
    for x, y, r in p["at"]:
        def hoop(outer, inner):
            a, b = arc(x, y, outer, 0, 360, 72), arc(x, y, inner, 0, 360, 72)
            return [c for c in (clip([a[i], a[i + 1], b[i + 1], b[i]], p["within"]) for i in range(72)) if c]

        whole = clip(arc(x, y, r, 0, 360, 72)[:-1], p["within"])
        if whole:
            layers.append((p["color"], [whole]))
        at = r - step / 2
        while at > 0.10:
            layers.append((p["ground"], hoop(at, max(0.0, at - step / 2)) if at > step else [c for c in [clip(arc(x, y, at, 0, 360, 24)[:-1], p["within"])] if c]))
            at -= step
    return layers


def maze(p):
    """Wide ribbons that bend like the edges of a cube, each with lines along it. paths: from the lowest to the topmost."""
    layers = []
    for path in p["paths"]:
        lines, wide = p["lines"], p["width"]
        pitch = wide / (lines + 0.0)
        layers.append((p["ground"], band(path, wide + 1.3 * pitch)))
        layers.append((p["color"], band(path, wide)))
        layers += [(p["ground"], band(path, 0.42 * pitch, pitch * (k - lines / 2))) for k in range(1, lines)]
    return layers


def discs(p):
    """Two circles made of lines that grow into each other: the left one is solid at its top, the right one at its bottom."""
    layers, pitch = [], p["pitch"]
    for (x, y, r, solid, thin), color, way in ((p["left"], p["dark"], 1), (p["right"], p["light"], -1)):
        shapes, n = [], round(2 * r / pitch)
        for i in range(n):
            middle = y + way * (r - pitch * (i + 0.5))
            share = min(1.0, max(0.0, way * (middle - thin) / (way * (solid - thin))))
            half = pitch * (0.501 if share == 1.0 else 0.06 + 0.40 * share)
            rows = [middle + half * (k / 3 - 1) for k in range(7)]
            reach = [math.sqrt(max(1e-4, r * r - (v - y) ** 2)) for v in rows]
            shapes.append([(x + a, v) for a, v in zip(reach, rows)] + [(x - a, v) for a, v in reversed(list(zip(reach, rows)))])
        layers.append((color, shapes))
    return layers


def torn(p):
    """Gold leaf with a torn edge: a frame along the edge of the lid, or a plate. box, wide: of the frame. rough: how far the edge wanders."""
    noise, (x1, y1, x2, y2), rough = random.Random(p.get("seed", 1)), p["box"], p["rough"]

    def edge(length, step=0.045):
        """How far the edge is off, on the way along one side."""
        n = max(4, round(length / step))
        slow = [noise.uniform(-1, 1) for _ in range(n // 9 + 3)]
        found, bite = [], 0.0
        for i in range(n + 1):
            k, t = divmod(i / 9, 1.0)
            t = t * t * (3 - 2 * t)
            bite = noise.uniform(1.2, 3.0) if noise.random() < 0.035 else 0.55 * bite
            found.append((i / n, rough * (0.55 * (slow[int(k)] * (1 - t) + slow[int(k) + 1] * t) + 0.30 * noise.uniform(-1, 1) + bite * p.get("bites", 1.0))))
        return found

    if "wide" not in p:                                 # a plate
        low, high = edge(x2 - x1), edge(x2 - x1)
        n = min(len(low), len(high)) - 1
        ends = [(noise.uniform(0, 1.2 * rough), noise.uniform(0, 1.2 * rough)) for _ in range(n + 1)]
        points = [(x1 + (x2 - x1) * i / n, y1 + low[i][1], y2 - high[i][1]) for i in range(n + 1)]
        cells = 24
        columns = [[(x, a + (b - a) * k / cells) for k in range(cells + 1)] for x, a, b in points]
        sides = [edge(y2 - y1, (y2 - y1) / cells), edge(y2 - y1, (y2 - y1) / cells)]
        columns[0] = [(x + max(-0.03, min(0.04, sides[0][k][1])), y) for k, (x, y) in enumerate(columns[0])]
        columns[-1] = [(x - max(-0.03, min(0.04, sides[1][k][1])), y) for k, (x, y) in enumerate(columns[-1])]
        return [(p["color"], [[a[k], b[k], b[k + 1], a[k + 1]] for a, b in zip(columns, columns[1:]) for k in range(cells)])]
    sides, wide = [], p["wide"]
    for a, b, inward in (((x1, y2), (x2, y2), (0, -1)), ((x1, y1), (x2, y1), (0, 1)), ((x1, y1), (x1, y2), (1, 0)), ((x2, y1), (x2, y2), (-1, 0))):
        length = math.dist(a, b)
        rows = [((a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t), max(0.03, wide + away)) for t, away in edge(length)]
        sides.append((p["color"], [[p1, p2, (p2[0] + inward[0] * w2, p2[1] + inward[1] * w2), (p1[0] + inward[0] * w1, p1[1] + inward[1] * w1)] for (p1, w1), (p2, w2) in zip(rows, rows[1:])]))
    return sides


# A chimera, facing right, on a grid of 100: lion in front, goat on its back, snake as its tail.
CHIMERA = [
    # head: brow, nose, open mouth, chin, throat
    [(73, 71), (78, 73), (83, 71), (87, 68), (92, 66), (94, 63), (92, 61), (88, 60), (84, 58)],
    [(84, 58), (87, 56), (91, 55), (91, 52), (88, 50), (83, 50), (79, 47)],
    [(91, 61), (90.5, 58.6)], [(89, 55.5), (89.4, 57.6)],
    [(80, 66), (83, 67.5), (86, 65.5)], [(83, 66.6), (83.6, 65.2)],
    [(74, 71), (71, 77), (77, 75), (79, 73)],
    # mane
    [(71, 76), (65, 78), (67, 73), (60, 74), (63, 68), (56, 68), (60, 62), (53, 60), (58, 56), (53, 52), (59, 50)],
    [(76, 68), (71, 65), (74, 62), (69, 58), (73, 55), (69, 50), (74, 47), (71, 42), (76, 41)],
    [(66, 70), (64, 66)], [(63, 62), (62, 58)], [(65, 56), (64, 52)],
    # chest and the raised leg
    [(79, 47), (81, 42), (86, 40), (93, 36), (97, 30), (96, 25)],
    [(96, 25), (100, 23), (99, 19), (92, 19), (90, 23), (91, 28), (87, 31), (80, 31), (75, 29)],
    [(94.5, 19), (94.5, 21.5)], [(97, 19), (97, 21.5)],
    # the leg it stands on
    [(70, 38), (69, 30), (70, 20), (69, 10), (67, 6), (68, 3), (77, 3), (78, 7), (75, 10), (76, 20), (77, 30)],
    [(71, 3), (71, 5.5)], [(74, 3), (74, 5.5)],
    # belly and ribs
    [(69, 29), (60, 26), (50, 26), (41, 28)], [(60, 40), (62, 35), (61, 30)], [(55, 38), (57, 34), (56, 30)],
    # back, haunch, hind legs
    [(56, 50), (50, 49)], [(35, 50), (27, 51), (20, 48), (16, 41), (15, 33), (18, 26), (14, 20), (13, 13), (11, 6), (12, 3), (21, 3), (22, 7), (19, 9), (21, 15), (26, 21), (31, 25), (34, 31), (33, 38)],
    [(15, 3), (15, 5.5)], [(18, 3), (18, 5.5)],
    [(41, 28), (39, 22), (35, 17), (36, 11), (33, 6), (34, 3), (43, 3), (44, 7), (41, 9), (42, 16), (47, 21), (49, 26)],
    [(37, 3), (37, 5.5)], [(40, 3), (40, 5.5)],
    # goat: neck, face, beard, horns, ear
    [(33, 50), (34, 57), (32, 64), (33, 70), (36, 73)], [(47, 49), (45, 54), (44, 59), (45, 62)],
    [(40, 74), (44, 72), (48, 68), (51, 65), (50, 62.5), (47, 62), (43, 61)], [(46, 62), (45, 58), (46.5, 54), (49, 58), (49, 62)],
    [(36, 73), (36, 80), (31, 84), (25, 83), (22, 79)], [(40, 74), (41, 82), (34, 89), (25, 87), (22, 79)],
    [(36.5, 76), (40, 77)], [(34.5, 82), (38.5, 84.5)], [(30.5, 84), (32, 88.5)], [(27, 83.5), (26.5, 87.5)],
    [(34, 71), (29, 70), (26, 66), (31, 65)], [(42, 69), (44.5, 69)],
]
SNAKE = [(17, 45), (10, 43), (4, 47), (3, 54), (8, 58), (12, 62), (10, 67), (3, 68), (-2, 71), (-1, 76), (3, 77)]
SNAKE_HEAD = [[(3, 74.8), (6, 74), (11, 75), (13.5, 77), (10, 79.4), (5, 79.8), (3, 79.2)], [(13.5, 77), (16.5, 77)], [(16.5, 77), (19, 78.4)], [(16.5, 77), (19, 75.4)], [(8.4, 77.6), (9.4, 77.6)]]


def chimera(p):
    """Drawn with one pen, as if on a vase."""
    x, y, size, pen = p["x"], p["y"], p["size"] / 100, p["pen"]
    put = lambda points: [(x + size * a, y + size * b) for a, b in points]
    shapes = []
    for points in CHIMERA + SNAKE_HEAD:
        shapes += stroke(curve(put(points)), pen)
    body, n = curve(put(SNAKE)), 0
    n = len(body) - 1
    for side in (-1, 1):
        left = [beside(body, side * size * (2.8 - 0.6 * i / n))[i] for i in range(n + 1)]
        shapes += stroke(left, pen)
    for i in range(4, n - 4, 5):
        a, b = beside(body, size * 1.1)[i], beside(body, -size * 1.1)[i + 2]
        shapes += stroke([a, b], 0.6 * pen)
    return [(p["color"], shapes[k::3]) for k in range(3)]


def supply(p):
    """The sign for the polarity of a power supply. kind "wide": both signs in circles, "small": only plus, beside the plug."""
    x, y, s, w = p["x"], p["y"], p["size"], p.get("pen", 0.035)
    dot = arc(x, y, 0.16 * s, 0, 360, 24)[:-1]
    if p.get("kind") == "small":
        plug = stroke(arc(x, y, 0.42 * s, 40, 320, 40), 1.6 * w)
        return [(p["color"], shapes) for shapes in (plug, stroke(arc(x, y, 0.20 * s, 0, 360, 30), 1.4 * w), [line(x, y, x + 0.42 * s, y, w)], [line(x + 0.62 * s, y, x + 0.92 * s, y, w)], [line(x + 0.77 * s, y - 0.15 * s, x + 0.77 * s, y + 0.15 * s, w)])]
    far = 1.05 * s
    signs = [stroke(arc(x + side * far, y, 0.30 * s, 0, 360, 36), w) for side in (-1, 1)]
    signs += [stroke(arc(x, y, 0.36 * s, 50, 310, 36), w), [dot], [line(x - far + 0.30 * s, y, x - 0.36 * s, y, w)], [line(x, y, x + far - 0.30 * s, y, w)]]
    signs += [[line(x - far - 0.17 * s, y, x - far + 0.17 * s, y, w)], [line(x - far, y - 0.17 * s, x - far, y + 0.17 * s, w)], [line(x + far - 0.17 * s, y, x + far + 0.17 * s, y, w)]]
    return [(p["color"], shapes) for shapes in signs]


def gauges(p):
    """A ring around each knob, open at the bottom, with lines that point inwards. at: [x, y]. r: of the ring. long: of the lines."""
    shapes, far = [], p.get("reach", 140)
    for x, y in p["at"]:
        shapes += stroke(arc(x, y, p["r"], 90 - far, 90 + far, 90), p["pen"])
        for k in range(p["marks"]):
            a = math.radians(90 + far - 2 * far * k / (p["marks"] - 1))
            shapes.append(line(x + p["r"] * math.cos(a), y + p["r"] * math.sin(a), x + (p["r"] - p["long"]) * math.cos(a), y + (p["r"] - p["long"]) * math.sin(a), p["pen"]))
    return [(p["color"], shapes[k::2]) for k in (0, 1)]


def badge(p):
    """A sign made of boxes with round corners that melt together: [left, bottom, right, top, radius]. rims: [how much smaller, color]."""
    return [(color, [[tuple(c) for c in ring((x1, y1, x2, y2), [r] * 4, inset)]]) for inset, color in p["rims"] for x1, y1, x2, y2, r in p["boxes"]]


def spiral(p):
    """A line that winds outwards from its middle, wider towards its end. r: to its end. part_at: a height, keep: "above" or "below", if only that part is printed."""
    count, points = int(48 * p["turns"]), []
    for i in range(count + 1):
        t = i / count
        a, far, half = -2 * math.pi * p["turns"] * t, 0.06 * p["r"] + 0.94 * p["r"] * t - p["pen"] / 2 * t, p["pen"] * (0.32 + 0.18 * t)
        points.append([(p["x"] + (far + side * half) * math.cos(a), p["y"] + (far + side * half) * math.sin(a)) for side in (-1, 1)])
    strip, ends = [[a[0], a[1], b[1], b[0]] for a, b in zip(points, points[1:])], []
    for end in (points[0], points[-1]):
        ends.append([tuple(c) for c in arc(*[sum(v) / 2 for v in zip(*end)], math.dist(*end) / 2, 0, 360, 20)[:-1]][::-1])
    layers = [strip[0::2], strip[1::2], ends]
    if "part_at" in p:
        low, high = (p["part_at"], 99.0) if p["keep"] == "above" else (-99.0, p["part_at"])
        layers = [[part for part in (clip(shape, (-99.0, low, 99.0, high)) for shape in shapes) if part] for shapes in layers]
    return [(p["color"], shapes) for shapes in layers if shapes]


def puff(x, y, r, lumps, turn=0.0):
    """A small cloud: a disc whose edge is made of bows."""
    points = []
    for i in range(12 * lumps):
        a = 2 * math.pi * i / (12 * lumps)
        points.append((x + r * (0.80 + 0.26 * abs(math.sin(lumps * a / 2 + turn))) * math.cos(a), y + 0.82 * r * (0.80 + 0.26 * abs(math.sin(lumps * a / 2 + turn))) * math.sin(a)))
    return points


def works(p):
    """A factory by night that smokes. ground: [left, right, height], houses: [x, y of the roof, width], chimneys: [x, top, width], smoke: [x, y, radius, bows]."""
    x1, x2, floor = p["ground"]
    houses = [[(x - w / 2, floor), (x + w / 2, floor), (x + w / 2, top), (x - w / 2, top)] for x, top, w in p["houses"]]
    chimneys = [[(x - 0.62 * w, floor), (x + 0.62 * w, floor), (x + 0.42 * w, top), (x - 0.42 * w, top)] for x, top, w in p["chimneys"]]
    rims = [[(x - 0.60 * w, top - 0.12), (x + 0.60 * w, top - 0.12), (x + 0.60 * w, top), (x - 0.60 * w, top)] for x, top, w in p["chimneys"]]
    windows = [[(x + dx - 0.055, y - 0.07), (x + dx + 0.055, y - 0.07), (x + dx + 0.055, y + 0.07), (x + dx - 0.055, y + 0.07)]
               for x, top, w in p["houses"] for y in [top - 0.24 - 0.30 * k for k in range(int((top - floor - 0.3) / 0.30))] for dx in [(k - (int(w / 0.26) - 1) / 2) * 0.24 for k in range(int(w / 0.26))]]
    steps = [0.08 * math.sin(0.55 * k) + 0.05 * math.sin(1.3 * k + 1.0) for k in range(41)]
    earth = [[(x1 + (x2 - x1) * k / 40, p["low"]), (x1 + (x2 - x1) * (k + 1) / 40, p["low"]), (x1 + (x2 - x1) * (k + 1) / 40, floor + steps[k + 1]), (x1 + (x2 - x1) * k / 40, floor + steps[k])] for k in range(40)]
    edge = [[(a, y + 0.09), (b, z + 0.09), (b, z), (a, y)][::-1] for (_, _, (b, z), (a, y)) in earth]
    layers = [(p["walls"], [s]) for s in chimneys + rims + houses] + [(p["light"], windows[k::2]) for k in (0, 1)]
    for x, y, r, lumps in p["smoke"]:
        layers += [(p["ink"], [puff(x, y, r + 0.09, lumps)]), (p["cloud"], [puff(x, y, r, lumps)])]
    return layers + [(p["earth"], earth[k::2]) for k in (0, 1)] + [(p["ink"], edge[k::2]) for k in (0, 1)]


HALVED = {                                              # width, upper half, lower half: corners x, y, or [x, y of the middle, radius, from, to] in degrees
    "a": (1.0, [[(0.0, 0.53), [0.5, 0.5, 0.5, 176, 90], [0.7, 0.7, 0.3, 90, 0], (1.0, 0.53)]], [[(1.0, 0.47), (1.0, 0.0), [0.5, 0.5, 0.5, 270, 184]]]),
    "m": (1.5, [[(0.0, 0.53), (0.0, 1.0), [0.38, 0.65, 0.35, 90, 0], (0.73, 0.53)], [(0.77, 0.53), (0.77, 1.0), [1.15, 0.65, 0.35, 90, 0], (1.5, 0.53)]],
          [[(x, 0.47), (x + 0.45, 0.47), (x + 0.45, 0.0), (x, 0.0)] for x in (0.0, 0.525, 1.05)]),
    "n": (1.0, [[(0.0, 0.53), (0.0, 1.0), [0.55, 0.55, 0.45, 90, 0], (1.0, 0.53)]], [[(x, 0.47), (x + 0.46, 0.47), (x + 0.46, 0.0), (x, 0.0)] for x in (0.0, 0.54)]),
    "t": (0.76, [[(0.0, 0.53), (0.0, 1.25), (0.45, 1.25), (0.45, 1.0), (0.76, 1.0), (0.76, 0.76), (0.45, 0.76), (0.45, 0.53)]], [[(0.0, 0.47), (0.45, 0.47), (0.76, 0.24), (0.76, 0.0), [0.4, 0.4, 0.4, 270, 180]]]),
    "e": (1.0, [[(0.0, 0.53), [0.5, 0.5, 0.5, 176, 4]]], [[(0.0, 0.47), (0.60, 0.47), (0.90, 0.20), [0.5, 0.5, 0.5, 323, 184]]]),
    "l": (0.45, [[(0.0, 0.53), (0.0, 1.28), (0.45, 1.28), (0.45, 0.53)]], [[(0.0, 0.47), (0.45, 0.47), (0.45, 0.0), (0.0, 0.0)]]),
    "r": (0.82, [[(0.0, 0.53), (0.0, 1.0), (0.45, 1.0), (0.45, 0.53)], [(0.49, 0.53), (0.49, 1.0), [0.49, 0.67, 0.33, 90, 0], (0.82, 0.53)]], [[(0.0, 0.47), (0.45, 0.47), (0.45, 0.0), (0.0, 0.0)]]),
    "i": (0.45, [[(0.0, 0.53), (0.0, 1.0), (0.45, 1.0), (0.45, 0.53)], [[0.225, 1.19, 0.14, 360, 15]]], [[(0.0, 0.47), (0.45, 0.47), (0.45, 0.0), (0.0, 0.0)]]),
    "o": (1.0, [[(0.0, 0.53), [0.5, 0.5, 0.5, 176, 4]]], [[(1.0, 0.47), [0.5, 0.5, 0.5, 356, 184]]]),
    "c": (0.88, [[(0.0, 0.53), [0.5, 0.5, 0.5, 176, 40], (0.55, 0.53)]], [[(0.0, 0.47), (0.55, 0.47), [0.5, 0.5, 0.5, 320, 184]]]),
}
HALVED["\u00e9"] = (HALVED["e"][0], HALVED["e"][1] + [[(0.34, 1.07), (0.52, 1.36), (0.86, 1.36), (0.56, 1.07)]], HALVED["e"][2])


def halved(p):
    """Fat letters that a thin line cuts in two. rows: [text, x of the middle, y of the foot, height, width of a letter that is as high as wide]."""
    shapes = []
    for text, x, y, high, wide in p["rows"]:
        at = x - (sum(HALVED[c][0] for c in text) + 0.07 * (len(text) - 1)) * wide / 2
        for c in text:
            width, *halves = HALVED[c]
            for piece in halves[0] + halves[1]:
                points = []
                for corner in piece:
                    points += [tuple(q) for q in arc(*corner, 24)] if len(corner) == 5 else [corner]
                shapes.append([(at + px * wide, y + py * high) for px, py in points][::-1])
            at += (width + 0.07) * wide
    return [(p["color"], shapes)]


DRAWINGS = {f.__name__: f for f in (works, ripples, maze, discs, torn, chimera, supply, gauges, badge, spiral, halved)}


def drawing(p, spec, m, fonts):
    """of: which one."""
    show(DRAWINGS[p["of"]](p), p.get("z", 0.004))


def parted(p, spec, m, fonts):
    """Words of which only what is above or below a line is printed. words: like those of "prints". y: of the line. keep: "above" or "below"."""
    import bmesh
    import bpy

    before = set(bpy.data.objects)
    kit.prints({"words": p["words"], "color": p["color"], "z": p["z"]}, spec, m, fonts)
    bpy.context.view_layer.update()
    for ob in [ob for ob in bpy.data.objects if ob not in before]:
        mesh = bpy.data.meshes.new_from_object(ob.evaluated_get(bpy.context.evaluated_depsgraph_get()))
        mesh.transform(ob.matrix_world)
        bm = bmesh.new()
        bm.from_mesh(mesh)
        bmesh.ops.bisect_plane(bm, geom=[*bm.verts, *bm.edges, *bm.faces], plane_co=(0, p["y"], TOP), plane_no=(0, 1 if p["keep"] == "below" else -1, 0), clear_outer=True)
        bm.to_mesh(mesh)
        bm.free()
        scene.add_object(ob.name, mesh, ob.data.materials[0])
        bpy.data.objects.remove(ob)


PARTS = {"drawing": drawing, "parted": parted}
