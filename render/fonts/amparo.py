"""Makes Amparo.ttf: the two names on the front of the Amparo B-15, drawn by us after the style of the lettering on the real amp. It
is one line of the same width everywhere, bent like the chrome names on cars, and its letters hang together. So each name is
one character: A and P as cut into the clear sheet, a and p wider, as printed on the panel.

    python3 render/fonts/amparo.py            needs fonttools and shapely
"""

from pathlib import Path

from fontTools.fontBuilder import FontBuilder
from fontTools.pens.ttGlyphPen import TTGlyphPen
from shapely.affinity import affine_transform
from shapely.geometry import LineString
from shapely.ops import unary_union

# Lines of letters that stand upright, from their left edge. Small letters are 100 high, capitals 190. The third number
# is the radius of a corner.
SLANT, NARROW, TALL, SCALE = 1.08, 0.92, 1.3, 3.0


def loop(left, right, tight=34):
    """The body of a and o. An o goes on from its top, an a from its foot."""
    return [(left + 60, 0), (left, 0, tight), (left, 100, 44), (right, 100, 16), (right, 0, tight), (left + 60, 0)]


AMPARO = [
    [(0, 0), (0, 190, 58), (205, 190, 14), (205, 0)],                                       # A
    [(-90, 100), (640, 100, 14), (640, 0, 26), (930, 0)],                                  # its bar, the last stroke of m and the foot of p
    [(352, 0), (352, 100)], [(496, 0), (496, 100)],                                         # m
    [(785, -62), (785, 100, 24), (940, 100, 16), (940, 0, 34), (860, 0)],                   # p
    loop(1030, 1185), [(1185, 60), (1185, 0, 22), (1290, 0)],                               # a
    [(1320, 0), (1320, 100, 26), (1430, 100, 10), (1430, 84)],                              # r
    loop(1490, 1640, 46),                                                                   # o
    [(1560, 100), (1790, 100)],
]
PORTINHOLA = [
    [(-70, 190), (190, 190, 14), (190, 82, 34), (0, 82)], [(0, 0), (0, 190)],               # P
    loop(262, 402, 46), [(350, 100), (462, 100)],                                           # o
    [(500, 0), (500, 100, 26), (600, 100, 10), (600, 84)],                                  # r
    [(690, 160), (690, 0, 24), (775, 0)], [(640, 100), (770, 100)],                         # t
    [(830, 100), (830, 0)], [(830, 158), (830, 160)],                                       # i
    [(930, 0), (930, 100, 14), (1070, 100, 16), (1070, 0)],                                 # n
    [(1170, 0), (1170, 190)], [(1170, 100), (1310, 100, 16), (1310, 0)],                    # h
    loop(1410, 1550, 46), [(1500, 100), (1615, 100)],                                       # o
    [(1660, 190), (1660, 0, 24), (1760, 0)],                                                # l
    loop(1780, 1935), [(1935, 60), (1935, 0, 22), (2230, 0)],                               # a
]


def bent(points, steps=10):
    """The line with its corners rounded."""
    line = []
    for i, p in enumerate(points):
        if len(p) < 3 or i in (0, len(points) - 1):
            line.append(p[:2])
            continue
        ends = []
        for q in (points[i - 1], points[i + 1]):
            dx, dy = q[0] - p[0], q[1] - p[1]
            far = (dx * dx + dy * dy) ** 0.5
            share = min(p[2] / far, 1.0)
            ends.append((p[0] + share * dx, p[1] + share * dy))
        for k in range(steps + 1):
            t = k / steps
            line.append(tuple((1 - t) ** 2 * a + 2 * t * (1 - t) * b + t * t * c for a, b, c in zip(ends[0], p[:2], ends[1])))
    return line


def glyph(lines, width):
    """The pen is held upright, so the letters are slanted first and get their width afterwards."""
    shape = unary_union([affine_transform(LineString(bent(points)), [NARROW, SLANT, 0, TALL, 0, 0]).buffer(width / 2, 12) for points in lines])
    left = shape.bounds[0]
    pen = TTGlyphPen(None)
    for part in getattr(shape, "geoms", [shape]):
        for ring, clockwise in [(part.exterior, True), *((hole, False) for hole in part.interiors)]:
            points = [(round(SCALE * (x - left)), round(SCALE * y)) for x, y in ring.simplify(0.1).coords[:-1]]
            if ring.is_ccw == clockwise:
                points.reverse()
            pen.moveTo(points[0])
            for p in points[1:]:
                pen.lineTo(p)
            pen.closePath()
    return pen.glyph(), round(SCALE * (shape.bounds[2] - left))


SHORT = AMPARO[:-1] + [[(1560, 100), (1700, 100)]]        # on the panel a printed line goes on from here
glyphs, wide = {".notdef": TTGlyphPen(None).glyph()}, {".notdef": 400}
for name, (lines, width) in {"A": (AMPARO, 21), "P": (PORTINHOLA, 21), "a": (SHORT, 34), "p": (PORTINHOLA, 34)}.items():
    glyphs[name], wide[name] = glyph(lines, width)

font = FontBuilder(1000, isTTF=True)
font.setupGlyphOrder(list(glyphs))
font.setupCharacterMap({ord(name): name for name in glyphs if len(name) == 1})
font.setupGlyf(glyphs)
font.setupHorizontalMetrics({name: (w, 0) for name, w in wide.items()})
font.setupHorizontalHeader(ascent=800, descent=-300)
font.setupNameTable({"familyName": "Amparo", "styleName": "Regular"})
font.setupOS2(sTypoAscender=800, usWinAscent=800, usWinDescent=300)
font.setupPost()
font.save(Path(__file__).with_name("Amparo.ttf"))
