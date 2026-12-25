"""A box with a bent top and a foot pedal beside it, as in the Uni-Vibe. boxes.py calls this.

Its panel is a black plate over two surfaces: the one with the knobs, which is flat at TOP, and one behind that falls away.
"""

import math

import bmesh
import bpy

import scene
from boxes import Nodes, on_plane, profiled, smooth
from heads import around, block, brushed, disc, flat, hexagon, line, loft, ring, write
from parts import paint, screw
from scene import TOP, material, rgba


def hammered(color, wear=0.30):
    """Paint that dried in small dents, darker in the hollows, worn at the edges."""
    mat, tree, shader = material("Hammered", Roughness=0.46, Metallic=0.25, Specular_IOR_Level=0.45)
    n = Nodes(tree)
    dents = n.math("MULTIPLY", n.math("SUBTRACT", n.noise(9.0, 3.0), 0.32), 2.6, True)
    paint_ = n.blend(dents, [0.62 * c for c in color], [1.22 * c for c in color])
    paint_ = n.blend(n.noise(0.7, 5.0), paint_, [0.92 * c for c in color])
    worn = n.math("MULTIPLY", n.math("SUBTRACT", n.math("ADD", n.math("MULTIPLY", n.rim(), 0.16), n.noise(3.2, 7.0)), 0.80 - 0.10 * wear), 18.0, True)
    n.links.new(n.blend(worn, paint_, (0.30, 0.27, 0.22)), shader.inputs["Base Color"])
    n.links.new(n.bump(dents, 0.55, 0.022), shader.inputs["Normal"])
    return mat


def used_plate(color):
    """Black paint on metal, cloudy from hands and dust, with small chips."""
    mat, tree, shader = material("Used plate", Specular_IOR_Level=0.22)
    n = Nodes(tree)
    clouds = n.math("MULTIPLY", n.math("SUBTRACT", n.noise(3.4, 13.0), 0.42), 3.2, True)
    paint_ = n.blend(clouds, color, [2.5 * c for c in color])
    chips = n.math("MULTIPLY", n.math("SUBTRACT", n.noise(13.0, 5.0, shift=2.0), 0.715), 40.0, True)
    n.links.new(n.blend(chips, paint_, (0.34, 0.32, 0.29)), shader.inputs["Base Color"])
    n.links.new(n.math("ADD", 0.50, n.math("MULTIPLY", clouds, 0.18)), shader.inputs["Roughness"])
    return mat


def desk_box(spec, m):
    b, x = spec["body"], spec["body"]["x"]
    box = profiled("Box", hammered(b["color"]), b["width"] / 2, b["line"], b["base"], b.get("corner", 0.14), b.get("soft", 0.10), b.get("crease", 0.06))
    box.location.x = x
    for side in (-1, 1):
        for y in b["feet"]:
            disc("Rubber foot", scene.rounded([(0.55, 0.0), (0.48, 0.5), (0.0, 0.5)], 0.05), m["dull"], scene.empty("Foot", (x + side * (b["width"] / 2 - 1.0), y, 0.0)))

    # The wedge under the foot plate: as high as "high" says at its near and at its far end.
    f = spec["base"]
    x1, y1, x2, y2 = f["box"]
    near, far = f["high"]
    top = lambda y: near + (far - near) * (y - y1) / (y2 - y1)
    bm, rows = bmesh.new(), []
    outer, wall, soft = [f["corner"]] * 4, 0.42, 0.07
    turns = [math.radians(a) for a in range(0, 91, 15)]
    rows.append((outer, 0.0, lambda y: 0.12))
    rows += [(outer, soft * (1 - math.cos(a)), lambda y, a=a: top(y) - soft + soft * math.sin(a)) for a in turns]
    rows += [(outer, wall, top), (outer, wall, lambda y: top(y) - 0.9)]
    made = [[bm.verts.new((px, py, z(py))) for px, py in ring(f["box"], radii, inset)] for radii, inset, z in rows]
    for low, high in zip(made, made[1:]):
        for i in range(len(low)):
            j = (i + 1) % len(low)
            bm.faces.new((low[i], low[j], high[j], high[i]))
    bm.faces.new(made[-1])
    bmesh.ops.recalc_face_normals(bm, faces=bm.faces)
    mesh = bpy.data.meshes.new("Base")
    bm.to_mesh(mesh)
    bm.free()
    mesh.shade_smooth()
    smooth(scene.add_object("Base", mesh, hammered(b["color"])))


# ---------------------------------------------------------------- on the panel

def face(p, spec, m, fonts):
    """The black plate, and the white line around it, which goes around the four screws. x1, x2, near, far: the plate, crease: where
    it is bent, slope: the plane behind that, inset: of the line, notch: radius of its corners."""
    mat, thick = used_plate(p["color"]), 0.05
    x1, x2, near, far, crease = (p[k] for k in ("x1", "x2", "near", "far", "crease"))
    a, r, w = p["inset"], p["notch"], p["width"]

    def corner(cx, cy, first):
        points = [(cx + r * math.cos(math.radians(first + 6 * k)), cy + r * math.sin(math.radians(first + 6 * k))) for k in range(16)]
        return [line(*s, *e, w) for s, e in zip(points, points[1:])]

    def half(y1, y2, end, ways):
        block("Plate", mat, (x1, y1, x2, y2), TOP - 0.02, TOP + thick, 0.03, 0.02)
        away = 1 if end > y1 + 0.5 * (y2 - y1) else -1
        edge_, bend = end - away * a, y1 if away > 0 else y2
        shapes = [line(x1 + a, bend, x1 + a, edge_ - away * r, w), line(x2 - a, bend, x2 - a, edge_ - away * r, w), line(x1 + a + r, edge_, x2 - a - r, edge_, w)]
        flat("Frame", m["print"], shapes, thick + 0.004)
        for cx, first in zip((x1 + a, x2 - a), ways):
            flat("Notch", m["print"], corner(cx, edge_, first), thick + 0.005)
            screw(cx + (0.02 if cx < 0 else -0.02), edge_ + away * -0.02, thick, 0.20, m["nickel"], m, True, 20 + 37 * cx)

    half(near, crease, near, (0, 90))
    on_plane(spec, p["slope"], lambda: half(crease, far, far, (270, 180)))


def sockets(p, spec, m, fonts):
    """Jacks with a white ring around them."""
    for x, y in p["at"]:
        r = p["r"]
        steps = [2 * math.pi * k / 72 for k in range(73)]
        flat("Ring", m["print"], [line(x + r * math.cos(s), y + r * math.sin(s), x + r * math.cos(e), y + r * math.sin(e), 0.045) for s, e in zip(steps, steps[1:])], 0.055)
        root = scene.empty("Jack", (x, y, TOP + 0.05))
        old = paint((0.56, 0.52, 0.45), 0.34, 1.0)
        disc("Washer", scene.rounded([(0.45, 0.0), (0.45, 0.04), (0.0, 0.04)], 0.015), old, root)
        disc("Nut", scene.rounded([(0.40, 0.04), (0.40, 0.17), (0.20, 0.17)], 0.025), old, root, shape=hexagon, segments=192)
        disc("Sleeve", [(0.27, 0.10), (0.27, 0.20), (0.255, 0.215), (0.19, 0.215), (0.175, 0.20), (0.175, 0.02)], m["nickel"], root)
        disc("Hole", [(0.185, 0.19), (0.0, 0.19)], m["hole"], root)


def scales(p, spec, m, fonts):
    """Two rings around a knob with a line every 30 degrees between them, and numbers outside."""
    low, high = p["radii"]
    shapes = []
    for x, y in p["at"]:
        for r in (low, high):
            at = [(x + r * math.cos(2 * math.pi * k / 90), y + r * math.sin(2 * math.pi * k / 90)) for k in range(91)]
            shapes += [line(*s, *e, p["width"]) for s, e in zip(at, at[1:])]
        for k in range(-5, 6):
            c, s = math.sin(math.radians(30 * k)), math.cos(math.radians(30 * k))
            shapes.append(line(x + low * c, y + low * s, x + high * c, y + high * s, p["width"]))
        for text, dx, dy in (("1", -0.92, -0.47), ("3", -0.92, 0.58), ("5", 0.0, 1.16), ("7", 0.92, 0.58), ("9", 0.92, -0.47), ("MIN.", -0.63, -0.87), ("MAX.", 0.76, -0.87)):
            write(text, fonts["narrow"], p["size"], x + dx, y + dy, m["print"], z=TOP + 0.056)
    flat("Scale", m["print"], shapes, 0.055)


def fuse(p, spec, m, fonts):
    """The black cap of a fuse holder, with a word and an arrow."""
    r = p["r"]
    root = scene.empty("Fuse", (p["x"], p["y"], TOP + 0.05))
    disc("Collar", scene.rounded([(r, 0.0), (r, 0.07), (0.86 * r, 0.12), (0.0, 0.12)], 0.02), m["black"], root)
    disc("Cap", scene.rounded([(0.80 * r, 0.08), (0.74 * r, 0.62), (0.0, 0.62)], 0.05), m["dull"], root, shape=lambda a, i: 1.0 - (0.035 if i < 9 else 0.0) * max(0.0, math.cos(26 * a)) ** 2, segments=416)
    turn = math.radians(p["turn"])
    cream, z = paint((0.55, 0.49, 0.40), 0.5), 0.05 + 0.626
    word = write("FUSE", fonts["narrow"], 0.62 * r, p["x"] + 0.24 * r * math.sin(turn), p["y"] - 0.24 * r * math.cos(turn), cream, z=TOP + z)
    word.rotation_euler.z = turn
    arc = [(p["x"] + 0.50 * r * math.cos(t), p["y"] + 0.50 * r * math.sin(t)) for t in [turn + math.radians(20 + 8 * k) for k in range(17)]]
    flat("Arrow", cream, [line(*s, *e, 0.05 * r) for s, e in zip(arc, arc[1:])], z)
    (ax, ay), (bx, by) = arc[-1], arc[-3]
    d = math.hypot(ax - bx, ay - by)
    ux, uy = (ax - bx) / d, (ay - by) / d
    flat("Head", cream, [[(ax + 0.22 * r * ux, ay + 0.22 * r * uy), (ax - 0.10 * r * uy, ay + 0.10 * r * ux), (ax + 0.10 * r * uy, ay - 0.10 * r * ux)]], z)


def din(p, spec, m, fonts):
    """A socket with five holes in a flange with two screws."""
    x, y, r, half = p["x"], p["y"], p["r"], p["half"]
    old = paint((0.52, 0.48, 0.41), 0.36, 1.0)
    end, outline = 0.20, []
    lean = math.acos((r * 1.16 - end) / (half - end))
    for side in (0, 1):
        turn = math.pi * side
        outline += [(x + 1.16 * r * math.cos(turn + t), y + 1.16 * r * math.sin(turn + t)) for t in [lean + (math.pi - 2 * lean) * k / 24 for k in range(25)]]
        outline += [(x - math.cos(turn) * (half - end) + end * math.cos(turn + t), y - math.sin(turn) * (half - end) + end * math.sin(turn + t)) for t in [math.pi - lean + 2 * lean * k / 12 for k in range(13)]]
    loft("Flange", old, [(outline, TOP + 0.04), (outline, TOP + 0.10)])
    root = scene.empty("Socket", (x, y, TOP + 0.10))
    disc("Rim", [(r, 0.0), (r, 0.10), (0.97 * r, 0.12), (0.84 * r, 0.12), (0.82 * r, 0.02)], old, root)
    disc("Inside", [(0.83 * r, 0.05), (0.0, 0.05)], paint((0.030, 0.030, 0.032), 0.5), root)
    block("Key", old, around(0, 0.72 * r, 0.22 * r, 0.26 * r), 0.0, 0.11, 0.01, 0.01, root)
    for k in range(5):
        t = math.radians(180 + 45 * k)
        disc("Pin", [(0.085 * r / 0.6, 0.056), (0.0, 0.056)], m["hole"], root, 0.46 * r * math.cos(t), 0.46 * r * math.sin(t))
    for side in (-1, 1):
        screw(x + side * (half - end), y, 0.10, 0.14, m["nickel"], m, True, 12 + 30 * side)


def make_seesaw(m, s, right):
    """A rocker, half red and half white. The side that is pressed lies deeper."""
    root = scene.empty("Rocker", (s["x"], s["y"], TOP + 0.05))
    w, h = s["size"]
    block("Opening", m["hole"], around(0, 0, w, h), 0.0, 0.008, 0.02, 0.002, root)
    block("Inside", paint((0.26, 0.21, 0.07), 0.5), around(0.45 * w, 0, 0.08 * w, 0.94 * h), 0.0, 0.010, 0.01, 0.002, root)
    lever = scene.empty("Lever", (0, 0, 0))
    lever.parent = root
    half = 0.47 * w
    for side, color in ((-1, (0.42, 0.012, 0.030)), (1, (0.72, 0.70, 0.64))):
        bm = bmesh.new()
        shape = [(0.0, -0.40), (0.0, 0.26), (side * half * 0.90, 0.40), (side * half, 0.36), (side * half, -0.40)]
        rows = [[bm.verts.new((px, py, pz)) for px, pz in shape] for py in (-0.45 * h, 0.45 * h)]
        for i in range(len(shape)):
            j = (i + 1) % len(shape)
            bm.faces.new((rows[0][i], rows[0][j], rows[1][j], rows[1][i]))
        bm.faces.new(rows[0])
        bm.faces.new(rows[1])
        bmesh.ops.recalc_face_normals(bm, faces=bm.faces)
        outer = [e for e in bm.edges if all(v.co.z > 0 for v in e.verts) and not all(abs(v.co.x) < 1e-6 for v in e.verts)]
        bmesh.ops.bevel(bm, geom=outer, offset=0.035, offset_type="OFFSET", segments=5, profile=0.5, affect="EDGES", clamp_overlap=True)
        mesh = bpy.data.meshes.new("Half")
        bm.to_mesh(mesh)
        bm.free()
        mesh.shade_smooth()
        smooth(scene.add_object("Half", mesh, paint(color, 0.24, 0.0, 0.4), lever))
    lever.rotation_euler.y = math.radians(11 if right else -11)
    return root


# ---------------------------------------------------------------- the foot pedal

def foot_plate(spec, m, fonts):
    """A metal plate with a window, in which a ribbed mat lies. Returns the empty that everything hangs on."""
    t = spec["treadle"]
    root = scene.empty("Treadle", (0, 0, 0))
    x, half, long, thick = t["x"], t["width"] / 2, t["length"] / 2, 0.16
    metal = brushed((0.70, 0.685, 0.65), 0.46, 0.10)
    next(node for node in metal.node_tree.nodes if node.type == "BSDF_PRINCIPLED").inputs["Metallic"].default_value = 0.55   # dull from use
    side = paint((0.66, 0.65, 0.62), 0.30, 1.0)
    plate = block("Plate", side, (x - half, -long, x + half, long), TOP - thick, TOP, t["corner"], 0.05, root)
    plate.data.materials.append(metal)
    for polygon in plate.data.polygons:
        if polygon.normal.z > 0.99:
            polygon.material_index = 1
    block("Under", m["dull"], (x - half + 0.12, -long + 0.12, x + half - 0.12, long - 0.12), TOP - thick - 0.7, TOP - thick, 0.05, 0.02, root)

    x1, y1, x2, y2 = t["mat"]
    dark, worn = paint((0.012, 0.012, 0.013), 0.75), material("Worn rubber", Roughness=0.80, Specular_IOR_Level=0.25)
    n = Nodes(worn[1])
    n.links.new(n.blend(n.math("MULTIPLY", n.math("SUBTRACT", n.noise(3.0, 8.0), 0.25), 1.8, True), (0.125, 0.113, 0.096), (0.300, 0.268, 0.222)), worn[2].inputs["Base Color"])
    block("Edge", paint((0.10, 0.085, 0.06), 0.6), (x1 - 0.035, y1 - 0.035, x2 + 0.035, y2 + 0.035), TOP - 0.02, TOP + 0.003, t["mat_corner"] + 0.03, 0.002, root)
    block("Mat", dark, (x1, y1, x2, y2), TOP - 0.02, TOP + 0.012, t["mat_corner"], 0.004, root)
    count = t["ridges"]
    pitch = (y2 - y1) / count
    for i in range(count):
        y = y1 + (i + 0.5) * pitch
        # Shorter in the round corners.
        near = min(y - y1, y2 - y)
        cut = 0.05 + (t["mat_corner"] - math.sqrt(max(0.0, t["mat_corner"] ** 2 - (t["mat_corner"] - near) ** 2)) if near < t["mat_corner"] else 0.0)
        block("Ridge", worn[0], (x1 + cut, y - 0.27 * pitch, x2 - cut, y + 0.27 * pitch), TOP, TOP + 0.13, 0.03, 0.06, root)

    for sx, sy in ((-1, -1), (1, -1), (-1, 1), (1, 1)):
        held = screw(x + sx * (half - t["screws"][0]), sy * (long - t["screws"][1]), 0.0, 0.19, m["nickel"], m, True, 30 * sx + 50 * sy)
        held.parent = root
    text, tx, ty, size = t["word"]
    word = write(text, fonts["sans"], size, tx, ty, m["hole"], 1.06)
    word.parent = root
    return root


SHAPES = {"desk": desk_box}
PARTS = {f.__name__: f for f in (face, sockets, scales, fuse, din)}
SWITCHES = {"seesaw": make_seesaw}
