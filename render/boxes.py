"""Pedals that look like a certain real one, each measured on photos of it. heads.py calls build() and renders them.

A pedal lies on its back like in scene.py: x goes right, y away from the player, z up. The knobs stand at the height TOP.
Other surfaces, like the plate under the foot, are planes with their own slope: what has a "plane" is built flat at TOP
first, and is then laid onto it.
"""

import math

import bmesh
import bpy
from mathutils import Matrix

import geometry as geo
import scene
from heads import around, block, disc, edge, hexagon, loft
from scene import TOP, material, rgba


# ---------------------------------------------------------------- planes

def lay(spec, plane, roots):
    """Moves things that were built flat at TOP onto this plane."""
    p = spec["planes"][plane]
    move = Matrix.Translation((0, p["y"], TOP + p["z"])) @ Matrix.Rotation(math.radians(p["angle"]), 4, "X") @ Matrix.Translation((0, -p["y"], -TOP))
    for ob in roots:
        ob.matrix_basis = move @ ob.matrix_basis


def on_plane(spec, plane, make):
    """Calls make(), and lays everything that it creates onto the plane. None: it stays."""
    before = set(bpy.data.objects)
    made = make()
    if plane:
        lay(spec, plane, [ob for ob in bpy.data.objects if ob not in before and ob.parent is None])
    return made


# ---------------------------------------------------------------- materials

class Nodes:
    """Short names for the nodes of a material."""

    def __init__(self, tree):
        self.nodes, self.links = tree.nodes, tree.links

    def put(self, socket, value):
        if isinstance(value, (int, float)):
            socket.default_value = value
        elif isinstance(value, (tuple, list)):
            socket.default_value = rgba(value)
        else:
            self.links.new(value, socket)

    def noise(self, scale, detail=2.0, stretch=(1, 1, 1), shift=0.0):
        coords, mapping, node = (self.nodes.new(kind) for kind in ("ShaderNodeTexCoord", "ShaderNodeMapping", "ShaderNodeTexNoise"))
        mapping.inputs["Scale"].default_value = stretch
        mapping.inputs["Location"].default_value = (shift, 0.7 * shift, 0)
        node.inputs["Scale"].default_value, node.inputs["Detail"].default_value = scale, detail
        self.links.new(coords.outputs["Object"], mapping.inputs[0])
        self.links.new(mapping.outputs[0], node.inputs["Vector"])
        return node.outputs[0]

    def math(self, operation, a, b=0.0, clamp=False):
        node = self.nodes.new("ShaderNodeMath")
        node.operation, node.use_clamp = operation, clamp
        self.put(node.inputs[0], a)
        self.put(node.inputs[1], b)
        return node.outputs[0]

    def blend(self, share, a, b):
        node = self.nodes.new("ShaderNodeMix")
        node.data_type = "RGBA"
        self.put(next(s for s in node.inputs if s.type == "VALUE"), share)
        for socket, value in zip([s for s in node.inputs if s.type == "RGBA"], (a, b)):
            self.put(socket, value)
        return next(s for s in node.outputs if s.type == "RGBA")

    def bump(self, height, strength, distance=0.01, under=None, invert=False):
        node = self.nodes.new("ShaderNodeBump")
        node.inputs["Strength"].default_value, node.inputs["Distance"].default_value, node.invert = strength, distance, invert
        self.links.new(height, node.inputs["Height"])
        if under:
            self.links.new(under, node.inputs["Normal"])
        return node.outputs["Normal"]

    def rim(self):
        """Near 1 on round edges, where a surface looks neither up nor sideways. Not on slopes that look away from the player."""
        surface, split = self.nodes.new("ShaderNodeNewGeometry"), self.nodes.new("ShaderNodeSeparateXYZ")
        self.links.new(surface.outputs["Normal"], split.inputs[0])
        up = split.outputs[2]
        round_ = self.math("MULTIPLY", self.math("MULTIPLY", self.math("SUBTRACT", 1.0, up), up), 4.0, True)
        return self.math("MULTIPLY", round_, self.math("SUBTRACT", 1.0, split.outputs[1], True))


def enamel(finish):
    """Stove enamel. wear: how much of it has chipped off, mostly at the edges, down to what is "under" it."""
    mat, tree, shader = material("Enamel", Roughness=finish.get("roughness", 0.30), Coat_Weight=finish.get("coat", 0.35), Coat_Roughness=0.10,
                                 Specular_IOR_Level=finish.get("specular", 0.4), Metallic=finish.get("metallic", 0.0))
    n, color = Nodes(tree), finish["color"]
    paint = n.blend(n.noise(0.5, 4.0), [0.93 * c for c in color], [min(1.0, 1.07 * c) for c in color])
    peel = n.bump(n.noise(finish.get("grain", 9.0), 2.0), finish.get("peel", 0.10), 0.01)
    wear = finish.get("wear", 0.0)
    if wear:
        spots = n.math("ADD", n.math("MULTIPLY", n.rim(), 0.24), n.noise(2.2, 4.0, shift=finish.get("seed", 0.0)))
        worn = n.math("MULTIPLY", n.math("SUBTRACT", spots, 0.86 - 0.12 * wear), 60.0, True)
        paint = n.blend(worn, paint, finish.get("under", (0.30, 0.29, 0.28)))
        peel = n.bump(worn, 0.5, 0.015, peel, True)
        n.links.new(n.math("ADD", n.math("MULTIPLY", worn, 0.25), finish.get("roughness", 0.30)), shader.inputs["Roughness"])
    n.links.new(paint, shader.inputs["Base Color"])
    n.links.new(peel, shader.inputs["Normal"])
    return mat


def cast_metal(color, roughness=0.36, grain=26.0, depth=0.10):
    """Plated metal that has gone a little dull and spotty."""
    mat, tree, shader = material("Cast metal", Metallic=1.0)
    n = Nodes(tree)
    n.links.new(n.blend(n.noise(9.0, 9.0), [0.84 * c for c in color], [min(1.0, 1.12 * c) for c in color]), shader.inputs["Base Color"])
    n.links.new(n.math("ADD", n.math("MULTIPLY", n.noise(12.0, 6.0), 0.16), roughness - 0.08), shader.inputs["Roughness"])
    n.links.new(n.bump(n.noise(grain, 3.0), depth, 0.01), shader.inputs["Normal"])
    return mat


# ---------------------------------------------------------------- shapes

def smooth(ob, angle=35):
    with bpy.context.temp_override(object=ob, active_object=ob, selected_objects=[ob], selected_editable_objects=[ob]):
        bpy.ops.object.shade_smooth_by_angle(angle=math.radians(angle))
    normals = ob.modifiers.new("Normals", "WEIGHTED_NORMAL")
    normals.weight, normals.keep_sharp = 100, True


def profiled(name, mat, half, line, base, corner, soft, crease=0.12):
    """A box as wide as 2 * half whose top follows this line of (y, z), from the back to the front. base: how far it goes
    down under TOP. corner: radius of its upright edges, soft: of the upper ones, crease: of those across its top."""
    bm = bmesh.new()
    points = [(line[0][0], -base)] + [tuple(p) for p in line] + [(line[-1][0], -base)]
    left, right = ([bm.verts.new((x, y, TOP + z)) for y, z in points] for x in (-half, half))
    bm.faces.new(left)
    bm.faces.new(list(reversed(right)))
    for i in range(len(points)):
        j = (i + 1) % len(points)
        bm.faces.new((left[j], left[i], right[i], right[j]))
    bmesh.ops.recalc_face_normals(bm, faces=bm.faces)

    def upright(e):
        d = e.verts[0].co - e.verts[1].co
        return abs(d.x) < 1e-5 and abs(d.y) < 1e-5

    bmesh.ops.bevel(bm, geom=[e for e in bm.edges if upright(e)], offset=corner, offset_type="OFFSET", segments=12, profile=0.5, affect="EDGES")
    bm.normal_update()
    top = {f for f in bm.faces if f.normal.z > 0.25}
    across = [e for e in bm.edges if all(f in top for f in e.link_faces) and e.calc_face_angle(0) > math.radians(8)]
    if crease and across:
        bmesh.ops.bevel(bm, geom=across, offset=crease, offset_type="OFFSET", segments=6, profile=0.5, affect="EDGES")
        bm.normal_update()
        top = {f for f in bm.faces if f.normal.z > 0.25}
    rim = [e for e in bm.edges if len(e.link_faces) == 2 and sum(f in top for f in e.link_faces) == 1 and min(v.co.z for v in e.verts) > TOP - base + 0.01]
    bmesh.ops.bevel(bm, geom=rim, offset=soft, offset_type="OFFSET", segments=8, profile=0.5, affect="EDGES", clamp_overlap=True)
    mesh = bpy.data.meshes.new(name)
    bm.to_mesh(mesh)
    bm.free()
    mesh.shade_smooth()
    ob = scene.add_object(name, mesh, mat)
    smooth(ob)
    return ob


def profile_box(spec, m):
    b = spec["body"]
    profiled("Box", enamel(b), spec["width"] / 2, b["line"], b["base"], b.get("corner", 0.5), b.get("soft", 0.25), b.get("crease", 0.12))


SHAPES = {"profile": profile_box}


# ---------------------------------------------------------------- parts

def side_jack(p, spec, m, fonts):
    """A socket in a side wall, of which one sees the nut and the thread. side: -1 left, 1 right. z: from TOP."""
    root = scene.empty("Jack", (p["side"] * spec["width"] / 2, p["y"], TOP + p["z"]))
    r, metal = p.get("r", 0.72), cast_metal(p.get("color", (0.62, 0.60, 0.56)), 0.30)
    disc("Washer", scene.rounded([(1.02 * r, -0.1), (1.02 * r, 0.06), (0.0, 0.06)], 0.02), metal, root)
    disc("Nut", scene.rounded([(r, 0.05), (r, 0.24), (0.0, 0.24)], 0.03), metal, root, shape=hexagon, segments=192)
    thread = [(0.62 * r + (0.03 if i % 2 else 0.0), 0.20 + 0.025 * i) for i in range(9)]
    disc("Thread", thread + [(0.40 * r, 0.42), (0.40 * r, 0.0)], metal, root)
    root.rotation_euler = (0, math.radians(90 * p["side"]), 0)


PARTS = {"side_jack": side_jack}


# ---------------------------------------------------------------- knobs and switches

def make_grip_knob(m, x, y, r, tall=2.05, turn=0.5):
    """A tall black knob with wide ribs that end under its flat top, and a short white line at the rim of it."""
    root = scene.empty("Knob", (x, y, TOP))
    profile = scene.rounded([(0.93 * r, 0.10), (0.97 * r, tall - 0.16), (0.97 * r, tall), (0.5 * r, tall)], 0.06)
    low = [(0.88 * r, 0.06), (0.93 * r, 0.10)]

    def grip(angle, i):
        z = body[i][1]
        if z > tall - 0.14:
            return 1.0
        ribs = max(0.0, abs(math.sin(6 * angle)) - 0.30) / 0.70         # narrow grooves between wide ribs
        return 0.945 + 0.055 * min(1.0, 2.6 * ribs) + 0.03 * (z < tall - 0.18)

    body = low + profile[1:]
    # Straight walls need points on the way, because their shape changes near the top.
    walls = [i for i, (a, b) in enumerate(zip(body, body[1:])) if b[1] - a[1] > 0.6][0]
    a, b = body[walls], body[walls + 1]
    body = body[:walls + 1] + [(a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t) for t in (0.3, 0.6, 0.9, 0.95)] + body[walls + 1:]
    disc("Body", body + [(0.0, tall)], m["fluted"], root, shape=lambda a, i: grip(a, min(i, len(body) - 1)), segments=432)
    block("Line", m["white"], around(0, 0.80 * r, 0.085 * r, 0.24 * r), tall - 0.05, tall + 0.006, 0.01, 0.003, root)
    root.rotation_euler.z = math.radians(geo.KNOB_SWEEP * (0.5 - turn))
    return root


KNOBS = {"grip": make_grip_knob}


def make_plate_switch(m, s, down):
    """A square metal button in a raised frame."""
    root = scene.empty("Foot", (s["x"], s["y"], TOP))
    metal = cast_metal(s["color"], 0.50, 40.0, 0.22)
    w, h, rim, rise = *s["size"], s.get("rim", 0.31), 0.34
    outer, inner = around(0, 0, w, h), around(0, 0, w - 2 * rim, h - 2 * rim)
    rings = edge(outer, [0.22] * 4, -0.05, rise, 0.09)
    rings += [([(x, y) for x, y in loop], z) for loop, z in reversed(edge(inner, [0.08] * 4, 0.02, rise, -0.05))]
    loft("Frame", metal, rings, cap=False, parent=root)
    block("Gap", m["hole"], around(0, 0, w - rim, h - rim), 0.0, 0.03, 0.02, 0.002, root)
    block("Button", metal, around(0, 0, w - 2 * rim - 0.12, h - 2 * rim - 0.12), 0.0, 0.42 if down else 0.66, 0.10, 0.09, root)
    return root


SWITCHES = {"plate": make_plate_switch}


# ---------------------------------------------------------------- everything together

def build(spec, m, fonts):
    import parts as kit

    floor = bpy.data.meshes.new("Floor")
    floor.from_pydata([(-60, -60, 0), (60, -60, 0), (60, 60, 0), (-60, 60, 0)], [], [(0, 1, 2, 3)])
    scene.add_object("Floor", floor, material("Floor", Base_Color=rgba((0.020, 0.0195, 0.019)), Roughness=0.46)[0]).visible_camera = False
    SHAPES[spec["shape"]](spec, m)
    for p in spec["front"]:
        make = PARTS.get(p["part"]) or kit.PARTS[p["part"]]
        on_plane(spec, p.get("plane"), lambda: make(p, spec, m, fonts))
    return kit.furnish(spec, m, fonts)
