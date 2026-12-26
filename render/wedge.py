"""The box of a Tone Bender MkII and its knobs. A cast lid, high at the jacks and low at the player, widest above its middle.
boxes.py calls this. Heights are measured from TOP, the height that the knobs stand at.
"""

import math

import scene
from dome import hammered, solid
from heads import disc
from scene import TOP, material, rgba

import geometry as geo


def height(b, x, y):
    """Of the flat top. b: the "body" of the spec, with "deck" (y of the knobs, where the height is 0) and "slope" (degrees)."""
    return (y - b["deck"]) * math.tan(math.radians(b["slope"]))


def outline(b, inward):
    """Points around the box, clockwise from the far edge, always as many. "corners": x and y of those on the right side, and
    the radius that rounds them. inward: how much smaller all around."""
    right = [(x, y, r) for x, y, r in b["corners"]]
    corners = right + [(-x, y, r) for x, y, r in reversed(right)]
    count, ways = len(corners), []
    for (ax, ay, _), (bx, by, _) in zip(corners, corners[1:] + corners[:1]):
        ways.append(math.atan2(by - ay, bx - ax))
    points = []
    for i, (x, y, r) in enumerate(corners):
        into, out = ways[i - 1], ways[i]
        turn = (into - out + math.pi) % (2 * math.pi) - math.pi                  # to the right
        middle = (into + out) / 2 if abs(into - out) < math.pi else (into + out) / 2 + math.pi
        shift = inward / math.cos(turn / 2)                                       # along the line that halves the corner
        x, y = x + shift * math.sin(middle), y - shift * math.cos(middle)
        small = max(r - inward, 0.12)
        back = small * math.tan(turn / 2)
        cx, cy = x - back * math.cos(into) + small * math.sin(into), y - back * math.sin(into) - small * math.cos(into)
        steps = max(12, math.ceil(turn * r / 0.05))
        for k in range(steps + 1):
            a = into + math.pi / 2 - turn * k / steps
            points.append((cx + small * math.cos(a), cy + small * math.sin(a), k == steps))

    # Straight parts need points too, or the paint has no edge to follow.
    dense = []
    for (px, py, last), (qx, qy, _) in zip(points, points[1:] + points[:1]):
        parts = 70 if last else 1
        dense += [(px + (qx - px) * k / parts, py + (qy - py) * k / parts) for k in range(parts)]
    return dense


def wedge_box(spec, m):
    b = spec["body"]
    soft, draft, lip = b["soft"], b["draft"], b["lip"]
    rise = lambda x, y: TOP + height(b, x, y)
    rings = [(0.0, lambda x, y: 0.0), (0.0, lambda x, y: lip[1] - 0.05), (0.02, lambda x, y: lip[1] - 0.01), (0.05, lambda x, y: lip[1]), (lip[0], lambda x, y: lip[1] + 0.01)]
    for k in range(1, 5):
        rings.append((lip[0] + draft * k / 4, lambda x, y, k=k: lip[1] + 0.03 + (rise(x, y) - soft - lip[1] - 0.03) * k / 4))
    for k in range(1, 13):
        a = math.radians(90 * k / 12)
        rings.append((lip[0] + draft + 1.1 * soft * (1 - math.cos(a)), lambda x, y, a=a: rise(x, y) - soft * (1 - math.sin(a))))
    rows = [[(x, y, z(x, y)) for x, y in outline(b, inward)] for inward, z in rings]
    for k in range(1, 31):                                                      # to the line in the middle
        rows.append([(x * (1 - k / 30), y + (max(-6.0, min(6.0, y)) * 0.98 - y) * k / 30) for x, y, _ in rows[len(rings) - 1]])
        rows[-1] = [(x, y, rise(x, y)) for x, y in rows[-1]]
    solid("Box", [list(column) for column in zip(*rows)], hammered(b, height), True)


def bakelite():
    return material("Bakelite", Base_Color=rgba((0.009, 0.009, 0.010)), Roughness=0.24, Specular_IOR_Level=0.5, Coat_Weight=0.3, Coat_Roughness=0.08)[0]


def bar(root, m, gloss, r, tail, tall, wide, power=0.85, line=0.60):
    """The bar of a pointer: as high as a wall behind, and down to a point in front, at r. A white line runs along the point, from the
    share "line" of the way. tail: where it begins, tall: how high it is there, wide: half its width there."""
    bottom = 0.10

    def top(t):
        if t < 0.42:
            return tall - 0.10 * t * r
        return bottom + 0.10 + (tall - 0.142 * r + 0.10 * r - bottom - 0.10) * math.sqrt(max(0.0, 1 - ((t - 0.42) / 0.585) ** 2))

    def half(t):
        return 0.018 * r + wide * (1 - t) ** power

    columns = []
    stations = [0.0, 0.004, 0.015, 0.03, 0.05] + [0.05 + 0.90 * k / 60 for k in range(1, 61)] + [0.965, 0.98, 0.99, 0.996, 1.0]
    for t in stations:
        py, w, h = tail + (r - tail) * t, half(t), top(t)
        edge = min(0.10 * r, 0.75 * w, 0.4 * (h - bottom))
        end = math.sqrt(max(0.0, 1 - (1 - min(1.0, t / 0.05)) ** 2)) if t < 0.05 else 1.0      # round at the tail
        w, h = w - 0.06 * r * (1 - end), h - 0.09 * r * (1 - end)
        side = [(w, bottom), (w, h - edge)] + [(w - edge * (1 - math.cos(math.radians(a))), h - edge * (1 - math.sin(math.radians(a)))) for a in range(15, 91, 15)]
        columns.append([(px, py, z) for px, z in side] + [(-px, py, z) for px, z in reversed(side)])
    body = solid("Beak", columns, gloss, False)
    body.parent = root
    for name, column in (("Beak tail", columns[0]), ("Beak tip", columns[-1])):
        cap = scene.bpy.data.meshes.new(name)
        cap.from_pydata(column, [], [list(range(len(column)))])
        scene.add_object(name, cap, gloss, root)

    stripe = []
    for k in range(41):
        t = min(line + (1.005 - line) * k / 40, 1.0)
        py, w = tail + (r - tail) * t, min(0.030 * r, half(t))
        z = top(t) + 0.006
        stripe.append([(-w, py + 0.004 * k / 40, z), (w, py + 0.004 * k / 40, z)])
    stripe.append([(-half(1.0), r + 0.006, bottom + 0.02), (half(1.0), r + 0.006, bottom + 0.02)])
    solid("Line", stripe, m["white"], False).parent = root


def make_beak_knob(m, x, y, r, turn=0.5):
    """A chicken head of black bakelite: a high bar over a ball of a foot. r: from the middle to its tip."""
    root, gloss = scene.empty("Knob", (x, y, TOP)), bakelite()
    ball = [(0.60 * r * math.cos(math.radians(a)), 0.10 + 0.52 * r * math.sin(math.radians(a))) for a in range(0, 56, 5)]
    disc("Foot", [(0.60 * r, 0.0)] + ball + [(0.34 * r, 0.60 * r), (0.335 * r, 0.76 * r), (0.30 * r, 0.80 * r), (0.0, 0.80 * r)], gloss, root, segments=192)
    bar(root, m, gloss, r, -0.95 * r, 0.98 * r, 0.255 * r)
    root.rotation_euler.z = math.radians(geo.KNOB_SWEEP * (0.5 - turn))
    return root


def make_fin_knob(m, x, y, r, turn=0.5):
    """The same bar over a round, shiny shell that is as wide as the bar is long. Its square end stands out at the back. r: of the shell."""
    root, gloss = scene.empty("Knob", (x, y, TOP)), bakelite()
    shell = [(r * math.cos(math.radians(a)), 0.10 + 0.34 * r * math.sin(math.radians(a))) for a in range(0, 91, 5)]
    disc("Shell", [(0.985 * r, 0.0), (r, 0.03)] + shell, gloss, root, segments=192)
    bar(root, m, gloss, 1.04 * r, -1.10 * r, 0.92 * r, 0.30 * r, 0.62, 0.62)
    root.rotation_euler.z = math.radians(geo.KNOB_SWEEP * (0.5 - turn))
    return root


def far_jacks(p, spec, m, fonts):
    """The black collars of sockets in the far wall: one only sees their upper edge."""
    for x in p["at"]:
        root = scene.empty("Socket", (x, spec["height"] / 2 - 0.12, TOP + p["z"]))
        r = p.get("r", 0.50)
        disc("Collar", scene.rounded([(r, 0.0), (r, 0.22), (0.86 * r, 0.30), (0.0, 0.30)], 0.04), m["black"], root)
        root.rotation_euler = (math.radians(-90), 0, 0)


SHAPES = {"wedge": wedge_box}
PARTS = {"far_jacks": far_jacks}
KNOBS = {"beak": make_beak_knob, "fin": make_fin_knob}
