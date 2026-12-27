"""A wedge of bare cast aluminium with a treadle of the same metal, as in the fuzz and wah pedal of an American maker of the
seventies: a flat head at the toe, with a printed plate and three thumbwheels, and a treadle with two switches at the heel.
boxes.py calls this. The treadle is built flat at TOP, like the one in treadle.py, which also turns it.
"""

import math

import bmesh
import bpy

import scene
import treadle
from boxes import Nodes
from heads import around, block, disc, flat, hexagon, loft, ring, write
from scene import TOP, material, rgba


def bare(color, lengthwise=True):
    """Ground by hand, and dull from many years."""
    mat, tree, shader = material("Bare casting", Metallic=0.72)
    n = Nodes(tree)
    lines = n.noise(1.4, 8.0, (26.0, 0.6, 1.0) if lengthwise else (0.6, 26.0, 1.0))
    spots = n.noise(0.9, 7.0, shift=2.1)
    n.links.new(n.blend(n.math("ADD", n.math("MULTIPLY", lines, 0.5), n.math("MULTIPLY", spots, 0.5)), [0.66 * c for c in color], [min(1.0, 1.22 * c) for c in color]), shader.inputs["Base Color"])
    n.links.new(n.math("ADD", 0.36, n.math("MULTIPLY", spots, 0.22)), shader.inputs["Roughness"])
    n.links.new(n.bump(lines, 0.12, 0.010, n.bump(n.noise(9.0, 4.0), 0.10, 0.012)), shader.inputs["Normal"])
    return mat


def bowed(box, corner, bow, inset=0.0, steps=24):
    """A rectangle whose far side is an arc that comes "bow" further out in its middle than at its corners."""
    left, bottom, right, top = box
    outline = []
    half, middle = (right - left) / 2, (left + right) / 2
    for x, y in ring((left, bottom, right, top), [corner] * 4, inset):
        outline.append((x, y))
    # The far side is one straight line between two corners: it gets points of its own first.
    straight = max(range(len(outline)), key=lambda i: math.dist(outline[i], outline[(i + 1) % len(outline)]) if min(outline[i][1], outline[(i + 1) % len(outline)][1]) > (bottom + top) / 2
                   and abs(outline[i][1] - outline[(i + 1) % len(outline)][1]) < 1e-6 else -1)
    a, b = outline[straight], outline[(straight + 1) % len(outline)]
    outline[straight + 1:straight + 1] = [(a[0] + (b[0] - a[0]) * k / steps, a[1]) for k in range(1, steps)]
    far = lambda x: bow * (1 - ((x - middle) / half) ** 2)
    return [(x, y + far(x) * max(0.0, (y - bottom) / (top - bottom)) ** 6) for x, y in outline]


def wedge_box(spec, m):
    """base: "high" at its near end and where the head begins. The head is flat at TOP, and hollowed out where the treadle ends."""
    b = spec["base"]
    x1, y1, x2, y2 = b["box"]
    near, far = b["high"]
    begins, bow, soft, corner = b["head"], b["bow"], b["soft"], b["corner"]
    metal = bare(b["color"])
    top = lambda y: near + (far - near) * (y - y1) / (begins - y1)
    rings = [(-0.13, lambda y: 0.02), (-0.13, lambda y: 0.20), (-0.02, lambda y: 0.34), (0.0, lambda y: 0.5 * top(y))]
    for k in range(10):
        a = math.radians(10 * k)
        rings.append((0.05 + soft * (1 - math.cos(a)), lambda y, a=a: min(top(y), TOP - 0.1) - soft + soft * math.sin(a)))
    bm, made = bmesh.new(), []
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
    ob = scene.add_object("Base", mesh, metal)
    with bpy.context.temp_override(object=ob, active_object=ob, selected_objects=[ob], selected_editable_objects=[ob]):
        bpy.ops.object.shade_smooth_by_angle(angle=math.radians(40))

    # The head: its near side follows the end of the treadle.
    half = (x2 - x1) / 2
    def head(inset):
        points = ring((x1, begins, x2, y2), [corner, corner, 0.02, 0.02], inset + 0.05)
        near_side = [p for p in points if p[1] < begins + 0.5]
        others = [p for p in points if p[1] >= begins + 0.5]
        low = min(p[1] for p in near_side)
        arc = [(x, low + bow * (1 - (x / half) ** 2)) for x in [(-half + inset + 0.05) + (2 * (half - inset - 0.05)) * k / 40 for k in range(41)]]
        return others + arc
    turn = [math.radians(a) for a in range(0, 91, 10)]
    outlines = [(head(0.0), 0.6)] + [(head(soft * (1 - math.cos(a))), TOP - soft + soft * math.sin(a)) for a in turn]
    loft("Head", metal, outlines)

    p = spec["plate"]
    plate = material("Printed plate", Base_Color=rgba(p["color"]), Metallic=0.35, Roughness=0.42)[0]
    block("Plate", plate, p["box"], TOP - 0.02, TOP + 0.012, 0.18, 0.005)
    hole = material("Slot", Base_Color=rgba((0.003, 0.003, 0.003)), Roughness=0.7)[0]
    for k in spec["knobs"]:
        block("Slot", hole, around(k["x"], k["y"], *p["slot"]), TOP + 0.011, TOP + 0.0125, 0.02, 0.0005)


def foot(spec, m, fonts):
    """The treadle: a thick plate with an arched toe, a mat with ribs along it, and a switch with a nut on either side of the heel."""
    t = spec["treadle"]
    root = scene.empty("Treadle", (0, 0, 0))
    long, half, bow = t["length"] / 2, t["width"] / 2, t["bow"]
    box, soft, deep = (-half, -long, half, long - bow), t["soft"], t["deep"]
    metal = bare(t["color"])
    body = [(bowed(box, t["corner"], bow, -0.05 + 0.017 * k), TOP - deep + (deep - soft) * k / 3) for k in range(4)]
    body += [(bowed(box, t["corner"], bow, soft * (1 - math.cos(math.radians(a)))), TOP - soft + soft * math.sin(math.radians(a))) for a in range(9, 91, 9)]
    loft("Casting", metal, body, parent=root)

    edge = t["edge"]
    inner = (box[0] + edge, box[1] + edge, box[2] - edge, box[3] - edge)
    rust = material("Seat", Base_Color=rgba((0.050, 0.022, 0.008)), Roughness=0.9)[0]
    loft("Seat", rust, [(bowed(inner, 0.12, bow, -0.03), TOP - 0.1), (bowed(inner, 0.12, bow, -0.03), TOP + 0.003)], parent=root)
    black = treadle.moulded(t["rubber"])
    loft("Mat", black, [(bowed(inner, 0.12, bow), TOP - 0.1), (bowed(inner, 0.12, bow), TOP + 0.030)], parent=root)
    count = t["ribs"]
    pitch = (inner[2] - inner[0]) / count
    middle = half - edge
    for i in range(count):
        x = inner[0] + (i + 0.5) * pitch
        far = inner[3] + bow * (1 - (x / middle) ** 2) - 0.02
        block("Rib", black, (x - 0.32 * pitch, inner[1] + 0.02, x + 0.32 * pitch, far), TOP + 0.02, TOP + 0.085, 0.01, 0.02, root)

    steel = material("Steel", Base_Color=rgba((0.62, 0.59, 0.55)), Metallic=1.0, Roughness=0.30)[0]
    for s in t["buttons"]:
        x, y = s["x"], s["y"]
        disc("Rust", [(0.44, TOP + 0.09), (0.0, TOP + 0.09)], rust, root, x, y)
        disc("Nut", [(r, z + TOP) for r, z in scene.rounded([(0.36, 0.05), (0.36, 0.24), (0.0, 0.24)], 0.03)], steel, root, x, y, hexagon, 192)
        disc("Thread", [(0.235, TOP + 0.2), (0.235, TOP + 0.36), (0.0, TOP + 0.36)], steel, root, x, y)
        disc("Button", [(r, z + TOP) for r, z in scene.rounded([(0.215, 0.3), (0.215, 0.72), (0.0, 0.76)], 0.05)], steel, root, x, y)
    return root


def make_wheel_knob(m, x, y, r, turn=0.5):
    """The edge of a black wheel that lies in a slot, with the numbers 0 to 10 on it. r: half of what one sees of it. Nothing of
    it shows below the panel."""
    from heads import Lettering
    import geometry as geo

    big, wide = geo.WHEEL_RADIUS, 0.50 * r
    root = scene.empty("Knob", (x, y, TOP + 0.013 - math.sqrt(big * big - r * r)))

    def above(name, color, roughness):
        """Clear below the panel, so that only the part in the slot is in the picture."""
        mat, tree, shader = material(name, Base_Color=rgba(color), Roughness=roughness, Specular_IOR_Level=0.4)
        n = Nodes(tree)
        place, split, clear, mix = (tree.nodes.new(kind) for kind in ("ShaderNodeNewGeometry", "ShaderNodeSeparateXYZ", "ShaderNodeBsdfTransparent", "ShaderNodeMixShader"))
        tree.links.new(place.outputs["Position"], split.inputs[0])
        tree.links.new(n.math("GREATER_THAN", split.outputs["Z"], TOP + 0.013), mix.inputs[0])
        out = next(node for node in tree.nodes if node.type == "OUTPUT_MATERIAL")
        tree.links.new(clear.outputs[0], mix.inputs[1])
        tree.links.new(shader.outputs[0], mix.inputs[2])
        tree.links.new(mix.outputs[0], out.inputs["Surface"])
        return mat

    black, white = above("Wheel", (0.012, 0.012, 0.013), 0.38), above("Number", (0.80, 0.79, 0.75), 0.5)
    drum = disc("Wheel", [(big, -wide), (big, wide), (0.0, wide)], black, root, segments=192)
    drum.rotation_euler.y = math.radians(90)
    font = Lettering()["sans"]
    for k in range(11):
        angle = -math.radians(geo.WHEEL_SWEEP) * k / 10
        ob = write(str(k), font, 0.52 * r, 0, 0, white)
        ob.data.offset = 0.004
        ob.parent = root
        ob.rotation_euler.x = angle
        ob.location = (0, -math.sin(angle) * (big + 0.002), math.cos(angle) * (big + 0.002))
    root.rotation_euler.x = math.radians(geo.WHEEL_SWEEP * turn)
    return root


SHAPES = {"casting": wedge_box}
KNOBS = {"wheel": make_wheel_knob}
