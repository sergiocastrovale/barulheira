"""Makes Laranja.ttf: the five letters on the front of the Laranja 120, drawn by us after the style of the lettering on the real amp.

Capitals are the letters. The small ones are the same with an edge of 13 units all around, and the digits 1 to 5 (for A J L N R)
with one of 19, so that three prints on top of each other give a black letter in a white and a black line.

    python3 render/fonts/laranja.py            needs fonttools and shapely
"""

from pathlib import Path

from fontTools.fontBuilder import FontBuilder
from fontTools.pens.ttGlyphPen import TTGlyphPen
from shapely.geometry import Polygon

# Outlines in units, the capitals 345 high. A point with True is a corner, the line is round everywhere else.
C = True
LETTERS = {
    "L": (345, [[(6, 350, C), (196, 350, C), (188, 330), (180, 290), (180, 240), (180, 70), (181, 25), (190, -4), (215, -10), (262, 8), (305, 44), (332, 62), (352, 60), (360, 36, C), (304, -100, C), (6, -100, C), (16, -76), (28, -40), (30, 0), (30, 250), (28, 292), (16, 330)]]),
    "A": (378, [[(80, 345, C), (372, 345, C), (366, 330), (357, 305), (357, 255), (357, 90), (358, 55), (368, 25), (382, 3, C), (255, 3, C), (257, 15), (268, 28), (271, 45), (268, 60), (255, 70), (228, 72), (205, 64), (193, 48), (194, 30), (212, 5, C), (105, 3, C), (107, 12), (125, 30), (137, 52), (137, 74), (122, 85), (90, 88), (50, 105), (22, 137), (14, 172), (24, 210), (50, 236), (90, 243), (152, 236, C), (132, 252), (95, 264), (76, 285), (70, 312), (72, 334)],
                [(258, 262), (269, 235), (270, 160), (262, 150), (218, 150), (211, 160), (222, 195), (244, 250)]]),
    "R": (300, [[(6, 345, C), (205, 345), (255, 334), (290, 303), (304, 255), (298, 208), (276, 170), (237, 135, C), (244, 95), (256, 40), (268, -8, C), (285, 8), (315, 18), (350, 10), (380, -18), (392, -58), (384, -102), (352, -134), (310, -142), (262, -128), (220, -92), (190, -40), (170, 20), (150, 62), (134, 78), (121, 72), (118, 48), (124, 24), (138, 2, C), (6, 2, C), (12, 18), (22, 40), (22, 80), (22, 260), (22, 300), (14, 325)],
                [(112, 272), (165, 272), (194, 262), (200, 238), (184, 204), (150, 172), (122, 160), (107, 172), (105, 200), (105, 255)]]),
    "N": (336, [[(5, 345, C), (122, 345, C), (128, 322, C), (148, 337), (185, 346), (240, 341), (285, 314), (312, 270), (318, 215), (305, 155), (280, 100), (262, 72, C), (330, 72, C), (322, 3, C), (160, 3, C), (160, 40), (180, 95), (204, 160), (216, 215), (210, 248), (188, 262), (155, 254), (130, 226), (122, 190), (122, 60), (126, 25), (136, 3, C), (6, 3, C), (12, 20), (24, 45), (25, 90), (25, 270), (20, 315)]]),
    "J": (208, [[(48, 345, C), (218, 345, C), (210, 328), (200, 300), (200, 250), (200, 60), (194, 0), (172, -60), (132, -108), (80, -136), (26, -138), (-16, -114), (-34, -76), (-26, -36), (6, -10), (44, -10), (74, -36, C), (82, 20), (84, 80), (84, 250), (82, 300), (62, 328)]]),
}
EDGES = {0: str.upper, 13: str.lower, 19: lambda c: str("AJLNR".index(c) + 1)}


def curve(points, steps=12):
    """A closed line through these points: Catmull-Rom between corners."""
    n, line = len(points), []
    for i in range(n):
        p0, p1, p2, p3 = (points[(i + k) % n] for k in (-1, 0, 1, 2))
        if len(p1) > 2:
            p0 = p1
        if len(p2) > 2:
            p3 = p2
        for s in range(steps):
            t = s / steps
            line.append(tuple(0.5 * (2 * b + (c - a) * t + (2 * a - 5 * b + 4 * c - d) * t * t + (3 * b - a - 3 * c + d) * t ** 3) for a, b, c, d in zip(p0[:2], p1[:2], p2[:2], p3[:2])))
    return line


def glyph(outlines, grow):
    shape = Polygon(curve(outlines[0]), [curve(o) for o in outlines[1:]]).buffer(0)
    shape = shape.buffer(-3).buffer(3 + grow)           # no corner is quite sharp
    pen = TTGlyphPen(None)
    for part in getattr(shape, "geoms", [shape]):
        for ring, clockwise in [(part.exterior, True), *((hole, False) for hole in part.interiors)]:
            points = [(round(2 * x), round(2 * y)) for x, y in ring.simplify(0.25).coords[:-1]]
            if ring.is_ccw == clockwise:
                points.reverse()
            pen.moveTo(points[0])
            for p in points[1:]:
                pen.lineTo(p)
            pen.closePath()
    return pen.glyph()


glyphs, wide, names = {".notdef": TTGlyphPen(None).glyph()}, {".notdef": (400, 0)}, {}
for letter, (width, outlines) in LETTERS.items():
    for grow, name in EDGES.items():
        key = f"{letter}.{grow}"
        names[ord(name(letter))], glyphs[key] = key, glyph(outlines, grow)
        wide[key] = (2 * (width + 26), 0)

font = FontBuilder(1000, isTTF=True)
font.setupGlyphOrder(list(glyphs))
font.setupCharacterMap(names)
font.setupGlyf(glyphs)
font.setupHorizontalMetrics({k: (w, glyphs[k].xMin if k != ".notdef" else 0) for k, (w, _) in wide.items()})
font.setupHorizontalHeader(ascent=800, descent=-300)
font.setupNameTable({"familyName": "Laranja", "styleName": "Regular"})
font.setupOS2(sTypoAscender=800, usWinAscent=800, usWinDescent=300)
font.setupPost()
font.save(Path(__file__).with_name("Laranja.ttf"))
