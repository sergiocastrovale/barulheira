"""A treadle on a wedge, as in the wah pedals of the sixties: a chrome casting with a rubber mat, over a black base with a pale
rim. boxes.py calls this. The treadle is built flat at TOP and then turned around the middle of its own surface.
"""

import math

import bmesh
import bpy

import scene
from boxes import Nodes
from heads import around, block, flat, loft, ring, write
from scene import TOP, material, rgba


def chrome():
    """Old plating: it still mirrors, with fine scratches, and in places it is gone."""
    mat, tree, shader = material("Old chrome", Metallic=1.0)
    n = Nodes(tree)
    worn = n.math("MULTIPLY", n.math("SUBTRACT", n.math("ADD", n.math("MULTIPLY", n.noise(1.5, 6.0, shift=3.7), 0.80), n.math("MULTIPLY", n.rim(), 0.06)), 0.455), 30.0, True)
    n.links.new(n.blend(worn, (0.74, 0.735, 0.73), (0.40, 0.385, 0.365)), shader.inputs["Base Color"])
    scratches = n.noise(3.0, 9.0, (2.5, 1.0, 1.0))
    n.links.new(n.math("ADD", n.math("ADD", 0.13, n.math("MULTIPLY", scratches, 0.20)), n.math("MULTIPLY", worn, 0.22)), shader.inputs["Roughness"])
    n.links.new(n.bump(worn, 0.25, 0.012, n.bump(n.noise(1.3, 2.0), 0.10, 0.05), True), shader.inputs["Normal"])
    return mat


def wrinkle(color):
    """Black paint that dried in fine wrinkles, scuffed on its edges."""
    mat, tree, shader = material("Wrinkle paint", Roughness=0.62, Specular_IOR_Level=0.4)
    n = Nodes(tree)
    grain = n.noise(17.0, 5.0)
    scuffed = n.math("MULTIPLY", n.math("SUBTRACT", n.math("ADD", n.math("MULTIPLY", n.rim(), 0.12), n.noise(2.6, 6.0)), 0.72), 12.0, True)
    paint = n.blend(n.noise(0.8, 4.0), [0.7 * c for c in color], [1.4 * c for c in color])
    n.links.new(n.blend(scuffed, paint, (0.10, 0.085, 0.065)), shader.inputs["Base Color"])
    n.links.new(n.bump(grain, 0.55, 0.030), shader.inputs["Normal"])
    return mat


def moulded(color):
    """Smooth black rubber, a little grey from use."""
    mat, tree, shader = material("Mat", Roughness=0.34, Specular_IOR_Level=0.5)
    n = Nodes(tree)
    n.links.new(n.blend(n.math("MULTIPLY", n.noise(1.1, 7.0), 0.9, True), color, [2.6 * c for c in color]), shader.inputs["Base Color"])
    n.links.new(n.math("ADD", 0.20, n.math("MULTIPLY", n.noise(2.0, 6.0), 0.24)), shader.inputs["Roughness"])
    n.links.new(n.bump(n.noise(3.0, 5.0), 0.10, 0.03), shader.inputs["Normal"])
    return mat


def wedge_base(spec, m):
    """The box: as high as "high" says at y of its far and near end, with upright walls and a pale strip around its foot."""
    b = spec["base"]
    x1, y1, x2, y2 = b["box"]
    near, far = b["high"]
    top = lambda y: near + (far - near) * (y - y1) / (y2 - y1)
    soft, corner = b["soft"], b["corner"]
    bm, made = bmesh.new(), []
    rings = [(0.0, lambda y: 0.05), (0.0, lambda y: 0.6 * top(y))]
    for k in range(10):
        a = math.radians(10 * k)
        rings.append((0.05 + soft * (1 - math.cos(a)), lambda y, a=a: top(y) - soft + soft * math.sin(a)))
    for inset, z in rings:
        made.append([bm.verts.new((x, y, z(y))) for x, y in ring(b["box"], [corner] * 4, inset)])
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
    ob = scene.add_object("Base", mesh, wrinkle(b["color"]))
    with bpy.context.temp_override(object=ob, active_object=ob, selected_objects=[ob], selected_editable_objects=[ob]):
        bpy.ops.object.shade_smooth_by_angle(angle=math.radians(40))
    rim = b["rim"]
    pale = material("Rim", Base_Color=rgba(rim["color"]), Roughness=0.38, Subsurface_Weight=0.15)[0]
    block("Rim", pale, (x1 - rim["out"], y1 - rim["out"], x2 + rim["out"], y2 + rim["out"]), 0.0, rim["high"], corner + rim["out"], 0.10)


LETTERS = {
    "V": [[(0, 1), (0.43, 1), (0.43, 0.86), (0.37, 0.86), (0.535, 0.36), (0.69, 0.86), (0.63, 0.86), (0.63, 1), (1, 1), (1, 0.86), (0.90, 0.86), (0.62, 0), (0.39, 0), (0.10, 0.86), (0, 0.86)]],
    "Z": [[(0.05, 1), (0.97, 1), (0.97, 0.86), (0.44, 0.17), (0.74, 0.17), (0.86, 0.42), (0.97, 0.42), (0.97, 0), (0.02, 0), (0.02, 0.14), (0.55, 0.83), (0.29, 0.83), (0.16, 0.59), (0.05, 0.59)]],
}


def split_o():
    """Cut through at half its height, like with a stencil."""
    halves = []
    for sign in (1, -1):
        arc = lambda rx, ry, back: [(0.5 + rx * math.cos(a), 0.5 + sign * (0.028 + ry * math.sin(a))) for a in [math.pi * (k / 60 if not back else 1 - k / 60) for k in range(61)]]
        halves.append(arc(0.50, 0.472, False) + arc(0.225, 0.27, True))
    return halves


def grown(shape, more):
    """The outline with every side moved out."""
    area = sum(ax * by - bx * ay for (ax, ay), (bx, by) in zip(shape, shape[1:] + shape[:1]))
    way = 1 if area > 0 else -1
    found = []
    for (ax, ay), (bx, by), (cx, cy) in zip(shape[-1:] + shape[:-1], shape, shape[1:] + shape[:1]):
        n1, n2 = (math.hypot(bx - ax, by - ay) or 1.0), (math.hypot(cx - bx, cy - by) or 1.0)
        ux, uy, vx, vy = (by - ay) / n1, (ax - bx) / n1, (cy - by) / n2, (bx - cx) / n2
        sx, sy = ux + vx, uy + vy
        long = max(0.35, (sx * sx + sy * sy) / 2)
        found.append((bx + way * more * sx / long, by + way * more * sy / long))
    return found


def metal_letter(kind, x, y, width, tall, metal, dark, parent, z):
    """x, y: its middle. It lies in a hollow that is a little larger."""
    for shape in split_o() if kind == "O" else LETTERS[kind]:
        placed = [(x + (px - 0.5) * width, y + (py - 0.5) * tall) for px, py in shape]
        hollow = flat("Hollow", dark, [grown(placed, 0.055)], z + 0.002)
        hollow.parent = parent
        letter = loft("Letter", metal, [(placed, TOP + z), (placed, TOP + z + 0.030), (grown(placed, -0.012), TOP + z + 0.040)], parent=parent)
        letter.location.z = 0


def treadle(spec, m, fonts):
    """Returns the empty that the whole treadle hangs on."""
    t = spec["treadle"]
    root = scene.empty("Treadle", (0, 0, 0))
    long, half = t["length"] / 2, t["width"] / 2
    plated, rubber, dark = chrome(), moulded(t["rubber"]), material("Gap", Base_Color=rgba((0.002, 0.002, 0.002)), Roughness=0.8)[0]
    soft, deep = t["soft"], t["deep"]
    body = [(ring((-half, -long, half, long), [t["corner"]] * 4, -0.06 + 0.02 * k), TOP - deep + (deep - soft) * k / 3) for k in range(4)]
    body += [(ring((-half, -long, half, long), [t["corner"]] * 4, soft * (1 - math.cos(math.radians(a)))), TOP - soft + soft * math.sin(math.radians(a))) for a in range(9, 91, 9)]
    loft("Casting", plated, body, parent=root)

    mat = t["mat"]
    x1, y1, x2, y2 = mat["box"]
    block("Seat", dark, (x1 - 0.05, y1 - 0.05, x2 + 0.05, y2 + 0.05), TOP - 0.1, TOP + 0.004, 0.20, 0.003, root)
    floor, up = 0.035, 0.085
    block("Mat", rubber, (x1, y1, x2, y2), TOP - 0.1, TOP + floor, 0.16, 0.03, root)
    for bar in ((x1, y2 - 0.13, x2, y2), (x1, y1, x2, y1 + 0.13), (x1, y1, x1 + 0.09, y2), (x2 - 0.09, y1, x2, y2)):
        block("Border", rubber, bar, TOP, TOP + up, 0.05, 0.03, root)

    def ridge(ax, ay, bx, by, wide=0.075):
        box = (ax - wide / 2, ay, ax + wide / 2, by) if ax == bx else (ax, ay - wide / 2, bx, ay + wide / 2)
        block("Ridge", rubber, box, TOP, TOP + up, 0.01, 0.022, root)

    px, py1, py2 = mat["panel"]
    sy1, sy2 = mat["sides"]
    ends = (y1 + 0.27, y2 - 0.27)
    count = mat["ridges"] // 2
    for i in range(-count, count + 1):
        x = i * mat["pitch"]
        inner = abs(x) < px
        ridge(x, py2 if inner else sy2, x, ends[1])
        ridge(x, ends[0], x, py1 if inner else sy1)
    for side in (-1, 1):
        a, b = sorted((side * (px + 0.13), side * count * mat["pitch"]))
        for y in (sy1, sy2):
            ridge(a, y, b, y)
    for bar in ((-px, py2, px, py2), (-px, py1, px, py1)):
        ridge(*bar, 0.09)
    for x in (-px, px):
        ridge(x, py1, x, py2, 0.09)
    block("Panel", rubber, (-px, py1, px, py2), TOP, TOP + floor + 0.022, 0.02, 0.01, root)

    metal, tree, shader = material("Letters", Metallic=1.0, Roughness=0.34)
    n = Nodes(tree)
    spots = n.math("MULTIPLY", n.math("SUBTRACT", n.noise(5.5, 9.0), 0.56), 9.0, True)
    n.links.new(n.blend(spots, (0.78, 0.77, 0.75), (0.36, 0.33, 0.29)), shader.inputs["Base Color"])
    n.links.new(n.bump(n.noise(9.0, 6.0), 0.12, 0.02), shader.inputs["Normal"])
    for kind, x, y, width, tall in t["letters"]:
        metal_letter(kind, x, y, width, tall, metal, dark, root, floor + 0.024)
    for x, y, pitch, size, text in t["columns"]:
        for i, letter in enumerate(text):
            ob = write(letter, fonts["wide"], size, x, y - i * pitch, rubber, z=TOP + floor)
            ob.data.extrude, ob.data.offset, ob.data.bevel_depth = 0.030, 0.004, 0.008
            ob.parent = root
    return root


def turn(spec, root, at):
    """at: 0 with the heel down, 1 with the toe down."""
    t = spec["treadle"]
    angle = math.radians(t["angles"][0] + (t["angles"][1] - t["angles"][0]) * at)
    y, z = t["pivot"]
    root.rotation_euler.x = angle
    # Its own point (0, axis, TOP) goes to the pivot.
    axis = t.get("axis", 0.0)
    root.location = (0, y - axis * math.cos(angle) + TOP * math.sin(angle), z - axis * math.sin(angle) - TOP * math.cos(angle))


SHAPES = {"treadle": wedge_base}
