"""Parts of the pedal after the Maestro ring modulator: block sliders that go sideways, levers in round nuts, bells and a wave as print."""

import math

import heads
import parts as kit
import scene
from heads import block, disc
from scene import TOP


def make_block_fader(m, x, y):
    """A black plastic block with soft edges, dull on its upper side."""
    root = scene.empty("Fader", (x, y, TOP))
    black = kit.paint((0.017, 0.0165, 0.017), 0.58, 0.0, 0.0, 0.42)
    block("Stem", m["dull"], heads.around(0.0, 0.0, 0.34, 0.13), 0.0, 0.32, 0.03, 0.02, root)
    block("Cap", black, heads.around(0.0, 0.0, 0.95, 0.94), 0.10, 0.88, 0.07, 0.06, root)
    return root


def make_dressed_toggle(m, s, up):
    """A lever whose nut is round, with a milled edge. The lever ends in a ball. size: radius of the nut."""
    root, r = scene.empty("Toggle", (s["x"], s["y"], TOP)), s["size"]
    disc("Nut", scene.rounded([(r, 0.0), (r, 0.17), (0.74 * r, 0.21), (0.70 * r, 0.12)], 0.02), m["nickel"], root, shape=lambda a, i: 1.0 - 0.022 * (0.5 + 0.5 * math.cos(64 * a)) * (i < 7), segments=768)
    disc("Bushing", scene.rounded([(0.70 * r, 0.10), (0.62 * r, 0.24), (0.42 * r, 0.26)], 0.03) + [(0.36 * r, 0.16), (0.0, 0.14)], m["chrome"], root)
    ball = [(0.18 * math.cos(math.radians(a)), 0.98 + 0.18 * math.sin(math.radians(a))) for a in range(-40, 90, 10)]
    lever = disc("Lever", [(0.10, 0.0), (0.135, 0.85)] + ball + [(0.0, 1.16)], m["lever"], root)
    lever.location.z = 0.12
    lever.rotation_euler.x = math.radians(-27 if up else 27)
    return root


def front_jack(p, spec, m, fonts):
    """A socket in the front wall, of which one sees the nut from above."""
    root, r = scene.empty("Jack", (p["x"], p["y"], TOP + p["z"])), p.get("r", 0.42)
    disc("Washer", scene.rounded([(1.28 * r, -0.05), (1.28 * r, 0.06), (0.0, 0.06)], 0.02), m["nickel"], root)
    disc("Nut", scene.rounded([(1.05 * r, 0.05), (1.05 * r, 0.24), (0.0, 0.24)], 0.03), m["nickel"], root, shape=heads.hexagon, segments=192)
    disc("Thread", [(0.72 * r + (0.03 if i % 2 else 0.0), 0.20 + 0.03 * i) for i in range(9)] + [(0.46 * r, 0.44), (0.46 * r, 0.0)], m["nickel"], root)
    root.rotation_euler = (math.radians(90), 0, 0)


BELL = [(0.0, 0.10), (0.02, 0.24), (0.07, 0.36), (0.16, 0.44), (0.32, 0.50), (0.50, 0.565), (0.64, 0.64), (0.76, 0.74), (0.87, 0.87), (0.95, 0.97), (1.0, 1.0)]


def bells(p, spec, m, fonts):
    """Bells that lie on their side, each on its string. bells: [x of the string, x of the crown, x of the mouth, y, half of its height, color]."""
    pale, edge = kit.paint(p["pale"], 0.40), p.get("edge", 0.045)

    def outline(crown, mouth, y, half, grow):
        long = mouth - crown
        upper = [(crown + long * t + grow * (2 * t - 1), y + half * w + grow) for t, w in BELL]
        return upper + [(a, 2 * y - b) for a, b in reversed(upper)]

    def spot(x, y, r):
        return [(x + r * math.cos(math.radians(a)), y + r * math.sin(math.radians(a))) for a in range(0, 360, 12)]

    for start, crown, mouth, y, half, color in p["bells"]:
        heads.flat("Edge", pale, [outline(crown, mouth, y, half, edge)], p["z"])
        heads.flat("String", pale, [heads.line(start, y, crown + 0.05, y, 0.055)], p["z"])
        heads.flat("Clapper", pale, [spot(mouth + 0.15, y, 0.095)], p["z"])
        heads.flat("Bell", kit.paint(color, 0.40), [outline(crown, mouth, y, half, 0.0)], p["z"] + 0.003)


def wave(p, spec, m, fonts):
    """What the pedal does, as a line: a tone that swells three times."""
    x1, x2 = p["x"]
    n, points = 620, []
    for i in range(n + 1):
        t = i / n
        swell = 0.62 - 0.38 * math.cos(2 * math.pi * p["swells"] * t)
        points.append((x1 + (x2 - x1) * t, p["y"] - p["height"] * swell * math.sin(2 * math.pi * p["turns"] * t)))
    half = p["width"] / 2
    left, right = [], []
    for i, (x, y) in enumerate(points):
        (ax, ay), (bx, by) = points[max(0, i - 1)], points[min(n, i + 1)]
        long = math.hypot(bx - ax, by - ay)
        nx, ny = -(by - ay) / long * half, (bx - ax) / long * half
        left.append((x + nx, y + ny))
        right.append((x - nx, y - ny))
    strips = [[left[i], right[i], right[i + 1], left[i + 1]] for i in range(n)]
    heads.flat("Wave", kit.paint(p["color"], 0.45), strips, p["z"])


PARTS = {f.__name__: f for f in (front_jack, bells, wave)}
SWITCHES = {"dressed": make_dressed_toggle}
FADERS = {"block": make_block_fader}
