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
from heads import RAYS, around, block, disc, edge, flat, hexagon, loft, spun, write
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


def patches(n, spots, places, height=lambda x, y: 0.0):
    """Adds places where a lot of the paint has gone: [x, y, how far around it, how much more]. height: from TOP."""
    coords = n.nodes.new("ShaderNodeTexCoord")
    for x, y, reach, more in places:
        near = n.nodes.new("ShaderNodeVectorMath")
        near.operation = "DISTANCE"
        near.inputs[1].default_value = (x, y, TOP + height(x, y))
        n.links.new(coords.outputs["Object"], near.inputs[0])
        spots = n.math("ADD", spots, n.math("MULTIPLY", n.math("SUBTRACT", 1.0, n.math("DIVIDE", near.outputs["Value"], reach), True), more))
    return spots


def enamel(finish):
    """Stove enamel. wear: how much of it has chipped off, mostly at the edges, down to what is "under" it. chips: size of the chips.
    flake_color: it is a metallic paint with flakes of this color instead."""
    if "flake_color" in finish:
        return scene.metallic_paint(finish)
    mat, tree, shader = material("Enamel", Roughness=finish.get("roughness", 0.30), Coat_Weight=finish.get("coat", 0.35), Coat_Roughness=0.10,
                                 Specular_IOR_Level=finish.get("specular", 0.4), Metallic=finish.get("metallic", 0.0))
    n, color = Nodes(tree), finish["color"]
    paint = n.blend(n.noise(0.5, 4.0), [0.93 * c for c in color], [min(1.0, 1.07 * c) for c in color])
    peel = n.bump(n.noise(finish.get("grain", 9.0), 2.0), finish.get("peel", 0.10), 0.01)
    wear = finish.get("wear", 0.0)
    if wear:
        spots = n.math("ADD", n.math("MULTIPLY", n.rim(), finish.get("edges", 0.24)), n.noise(finish.get("chips", 2.2), 4.0, shift=finish.get("seed", 0.0)))
        spots = patches(n, spots, finish.get("patches", []))
        worn = n.math("MULTIPLY", n.math("SUBTRACT", spots, 0.86 - 0.12 * wear), 60.0, True)
        paint = n.blend(worn, paint, finish.get("under", (0.30, 0.29, 0.28)))
        peel = n.bump(worn, 0.5, 0.015, peel, True)
        n.links.new(n.math("ADD", n.math("MULTIPLY", worn, 0.25), finish.get("roughness", 0.30)), shader.inputs["Roughness"])
    n.links.new(paint, shader.inputs["Base Color"])
    n.links.new(peel, shader.inputs["Normal"])
    return mat


def rubber(color, roughness=0.62, grain=30.0):
    """Moulded, with a fine leather grain."""
    mat, tree, shader = material("Rubber", Base_Color=rgba(color), Roughness=roughness, Specular_IOR_Level=0.35)
    n = Nodes(tree)
    n.links.new(n.bump(n.noise(grain, 4.0), 0.22, 0.008), shader.inputs["Normal"])
    n.links.new(n.blend(n.noise(0.7, 5.0), [0.75 * c for c in color], [min(1.0, 1.35 * c) for c in color]), shader.inputs["Base Color"])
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


def profiled(name, mat, half, line, base, corner, soft, crease=0.12, taper=0.0):
    """A box as wide as 2 * half whose top follows this line of (y, z), from the back to the front. base: how far it goes
    down under TOP. corner: radius of its upright edges, soft: of the upper ones, crease: of those across its top.
    taper: what share of its width is missing at the front."""
    bm = bmesh.new()
    points = [(line[0][0], -base)] + [tuple(p) for p in line] + [(line[-1][0], -base)]
    narrow = lambda y: 1.0 - taper * (line[0][0] - y) / (line[0][0] - line[-1][0])
    left, right = ([bm.verts.new((x * narrow(y), y, TOP + z)) for y, z in points] for x in (-half, half))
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


def kit_finish(b, m):
    import parts as kit

    return vibe.hammered(b["color"]) if b["finish"] == "hammered" else kit.finish(b, m)


def profile_box(spec, m):
    b = spec["body"]
    surface = kit_finish(b, m) if "finish" in b else enamel(b)
    profiled("Box", surface, spec["width"] / 2, b["line"], b["base"], b.get("corner", 0.5), b.get("soft", 0.25), b.get("crease", 0.12), b.get("taper", 0.0))


def compact_box(spec, m):
    """The lower half of a small pedal whose upper half is a hinged lid, see make_lid()."""
    b = spec["body"]
    profiled("Box", enamel(b), b["width"] / 2, b["line"], b["base"], b.get("corner", 0.3), b.get("soft", 0.16), b.get("crease", 0.12))


SHAPES = {"profile": profile_box, "compact": compact_box}


# ---------------------------------------------------------------- parts

def side_jack(p, spec, m, fonts):
    """A socket in a side wall, of which one sees the nut and the thread. side: -1 left, 1 right. z: from TOP. sunk: how much of it."""
    root = scene.empty("Jack", (p["side"] * (spec["width"] / 2 - p.get("sunk", 0.0)), p["y"], TOP + p["z"]))
    r, metal = p.get("r", 0.72), cast_metal(p.get("color", (0.62, 0.60, 0.56)), 0.30)
    disc("Washer", scene.rounded([(1.02 * r, -0.1), (1.02 * r, 0.06), (0.0, 0.06)], 0.02), metal, root)
    disc("Nut", scene.rounded([(r, 0.05), (r, 0.24), (0.0, 0.24)], 0.03), metal, root, shape=hexagon, segments=192)
    thread = [(0.62 * r + (0.03 if i % 2 else 0.0), 0.20 + 0.025 * i) for i in range(9)]
    disc("Thread", thread + [(0.40 * r, 0.42), (0.40 * r, 0.0)], metal, root)
    root.rotation_euler = (0, math.radians(90 * p["side"]), 0)


def side_plate(p, spec, m, fonts):
    """A steel plate screwed to a side wall, of which one sees the edge. y: from, to. z: from, to, below TOP."""
    x, thick, (y1, y2), (z1, z2) = p["side"] * spec["width"] / 2, p.get("thick", 0.18), p["y"], p["z"]
    steel = cast_metal(p.get("color", (0.55, 0.53, 0.50)), 0.32)
    block("Side plate", steel, (min(x, x + p["side"] * thick) - 0.05, y1, max(x, x + p["side"] * thick), y2), TOP + z1, TOP + z2, 0.03, 0.03)
    for y in (y1 + 0.55, y2 - 0.55):
        root = scene.empty("Side screw", (x + p["side"] * thick, y, TOP + p.get("screw", -1.2)))
        disc("Head", scene.rounded([(0.24, -0.02), (0.22, 0.10), (0.0, 0.13)], 0.03), m["nickel"], root)
        root.rotation_euler = (0, math.radians(90 * p["side"]), 0)


def side_screw(p, spec, m, fonts):
    """The black screw that a lid turns on."""
    root = scene.empty("Hinge", (p["side"] * spec["width"] / 2, p["y"], TOP + p["z"]))
    r = p.get("r", 0.36)
    disc("Head", scene.rounded([(r, -0.05), (r, 0.20), (0.8 * r, 0.30), (0.0, 0.30)], 0.05), m["black"], root)
    root.rotation_euler = (0, math.radians(90 * p["side"]), 0)


def thumb_screw(p, spec, m, fonts):
    """A knurled screw in the front edge, for the battery. "metal": what it is made of, else plastic."""
    root, r, long = scene.empty("Thumbscrew", (p["x"], p["y"], TOP + p["z"])), p.get("r", 0.60), p.get("long", 0.95)
    profile = scene.rounded([(0.93 * r, 0.0), (r, 0.10), (r, long - 0.08), (0.90 * r, long), (0.0, long)], 0.04)
    disc("Grip", profile, m[p.get("metal", "dull")], root, shape=lambda a, i: 1.0 - 0.045 * (0.5 + 0.5 * math.cos(44 * a)) * (2 < i < len(profile) - 8), segments=528)
    root.rotation_euler = (math.radians(90), 0, 0)


PARTS = {"side_jack": side_jack, "side_plate": side_plate, "side_screw": side_screw, "thumb_screw": thumb_screw}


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


BRIGHT = [0.52 + 0.72 * ray for ray in RAYS]            # polished finer than the caps of amps


def stripe(mat, line_, width, parent):
    """The white line of a knob that points to twelve: over its top and down its side. line_: (radius, height)."""
    bm = bmesh.new()
    rows = [[bm.verts.new((x, radius, z)) for x in (-width / 2, width / 2)] for radius, z in line_]
    for (a, b), (c, d) in zip(rows, rows[1:]):
        bm.faces.new((a, b, d, c))
    bmesh.ops.recalc_face_normals(bm, faces=bm.faces)
    mesh = bpy.data.meshes.new("Line")
    bm.to_mesh(mesh)
    bm.free()
    return scene.add_object("Line", mesh, mat, parent)


def mounted(m, x, y, r, still_name="Still"):
    """Where a knob of a small pedal sits: above the nut of its pot, which one sees from the side."""
    root = scene.empty("Knob", (x, y, TOP))
    disc("Side nut", scene.rounded([(0.62 * r, 0.0), (0.62 * r, 0.24), (0.0, 0.24)], 0.02), m["nickel"], scene.empty("Side", (x, y, TOP)), shape=hexagon, segments=192)
    return root, scene.empty(still_name, (x, y, TOP))


CAP = (0.95, 0.94, 0.92)


def make_flange_knob(m, x, y, r, turn=0.5, cap_color=CAP, body=None, line=None):
    """Tall and black, with ten hollows around it, a wide foot, a turned metal disc on top and a white line. body, line: other colors."""
    root, still = mounted(m, x, y, 1.0)
    plastic, mark = (enamel({"color": c, "roughness": 0.30, "coat": 0.3, "peel": 0.0}) if c else m[usual] for c, usual in ((body, "black"), (line, "white")))
    neck, foot, top, cap = 0.80 * r, 0.42, 1.62, 0.58 * r
    walls = [(r, 0.22), (r, 0.32), (0.90 * r, 0.44), (neck, 0.56), (0.985 * neck, 0.95), (0.97 * neck, 1.30)]
    body = [(0.96 * r, 0.20)] + walls + scene.rounded([(0.97 * neck, 1.31), (0.96 * neck, top), (0.5 * r, top)], 0.07)

    def lobes(angle, i):
        z = body[min(i, len(body) - 1)][1]
        deep = 0.105 * min(1.0, max(0.0, (z - 0.32) / 0.24))
        return 1.0 - deep * (0.5 - 0.5 * math.cos(10 * (angle - math.pi / 2))) ** 1.6

    disc("Body", body + [(cap + 0.02, top), (cap + 0.02, top - 0.03), (0.0, top - 0.03)], plastic, root, shape=lambda a, i: lobes(a, i) if i < len(body) else 1.0, segments=480)
    disc("Cap", scene.rounded([(cap, top - 0.04), (cap, top + 0.012), (0.0, top + 0.012)], 0.012), spun("Cap", cap_color, BRIGHT, still, 0.44), root)
    over = 0.008
    stripe(mark, [(cap + 0.015, top + over), (0.93 * neck, top + over), (0.965 * neck + over, top - 0.05), (0.985 * neck + over, 0.95), (neck + over, 0.57), (0.90 * r + over, 0.45), (r + over, 0.33)], 0.075 * r, root)
    root.rotation_euler.z = math.radians(geo.KNOB_SWEEP * (0.5 - turn))
    return root


def make_ribbed_knob(m, x, y, r, turn=0.5, cap_color=CAP):
    """Its small brother: a straight cylinder with ribs, the same disc and the same line."""
    root, still = mounted(m, x, y, 0.8)
    top, cap = 1.45, 0.74 * r
    body = [(0.95 * r, 0.12), (r, 0.16), (r, 0.7), (0.985 * r, 1.12), (0.985 * r, 1.20)] + scene.rounded([(0.96 * r, 1.24), (0.95 * r, top), (0.5 * r, top)], 0.06)

    def ribs(angle, i):
        if body[min(i, len(body) - 1)][1] > 1.16:
            return 1.0
        return 1.0 - 0.055 * min(1.0, max(0.0, 2.5 * math.cos(24 * (angle - math.pi / 2 - math.pi / 24)) + 0.4))

    disc("Body", body + [(cap + 0.02, top), (cap + 0.02, top - 0.03), (0.0, top - 0.03)], m["black"], root, shape=lambda a, i: ribs(a, i) if i < len(body) else 1.0, segments=576)
    disc("Cap", scene.rounded([(cap, top - 0.04), (cap, top + 0.012), (0.0, top + 0.012)], 0.012), spun("Cap", cap_color, BRIGHT, still, 0.44), root)
    stripe(m["white"], [(cap + 0.015, top + 0.008), (0.91 * r, top + 0.008), (0.96 * r, top - 0.05), (0.975 * r, 1.24), (r + 0.004, 1.10), (r + 0.008, 0.2)], 0.095 * r, root)
    root.rotation_euler.z = math.radians(geo.KNOB_SWEEP * (0.5 - turn))
    return root


def make_peg_knob(m, x, y, r, turn=0.5):
    """Slim and black, a little wider at its foot, with a finely milled ring and an orange cap. A slot in the cap points."""
    root, still = mounted(m, x, y, 0.72)
    orange = enamel({"color": (0.95, 0.255, 0.002), "roughness": 0.24, "coat": 0.5, "peel": 0.0})
    neck, top, cap = 0.88 * r, 1.42, 0.83 * r
    body = [(0.96 * r, 0.10), (r, 0.14), (0.995 * r, 0.30), (neck + 0.01, 1.14), (neck - 0.015, 1.155), (neck - 0.015, 1.17), (neck, 1.18), (neck, 1.36), (neck - 0.02, 1.38), (cap - 0.01, 1.385)]

    def milled(angle, i):
        return 1.0 - 0.022 * (0.5 + 0.5 * math.cos(84 * angle)) if i in (6, 7) else 1.0

    disc("Body", body + [(0.0, 1.385)], m["black"], root, shape=milled, segments=1008)
    dome = [(cap, 1.37), (cap, top)] + [(cap - 0.13 + 0.13 * math.cos(math.radians(a)), top + 0.11 * math.sin(math.radians(a))) for a in range(10, 91, 10)] + [(0.4 * cap, top + 0.125), (0.0, top + 0.13)]
    disc("Cap", dome, orange, root, segments=192)
    over = 0.006
    slot = [(0.30 * cap, top + 0.128 + over), (0.55 * cap, top + 0.121 + over), (cap - 0.13, top + 0.112 + over)] + [(cap - 0.13 + (0.13 + over) * math.cos(math.radians(a)), top + (0.11 + over) * math.sin(math.radians(a))) for a in range(75, -1, -15)] + [(cap + over, 1.38)]
    stripe(m["hole"], slot, 0.085, root)
    stripe(orange, [(neck + 0.012 + over, 1.13), (0.995 * r + over, 0.32)], 0.06, root)
    root.rotation_euler.z = math.radians(geo.KNOB_SWEEP * (0.5 - turn))
    return root


def make_fluted_knob(m, x, y, r, turn=0.5, line=(0.80, 0.62, 0.015)):
    """Black plastic all over, slim and tall with fine flutes, a smooth foot that widens, and a yellow line over its top and down its side. line: another color."""
    root, still = mounted(m, x, y, 0.8)
    satin = material("Satin plastic", Base_Color=rgba((0.011, 0.011, 0.012)), Roughness=0.30, Specular_IOR_Level=0.4)[0]
    bright = enamel({"color": line, "roughness": 0.40, "coat": 0.1, "peel": 0.0})
    neck, top = 0.735 * r, 1.78
    foot = [(0.97 * r, 0.10), (r, 0.14), (r, 0.24), (0.985 * r, 0.30), (0.93 * r, 0.40), (0.86 * r, 0.50), (0.80 * r, 0.58), (0.765 * r, 0.64)]
    walls = [(neck + 0.02 * r * (1 - i / 5), 0.66 + (top - 0.76) * i / 5) for i in range(6)]
    end = scene.rounded([(neck, top - 0.09), (neck, top), (0.0, top)], 0.05)

    def flutes(angle, i):
        return 1.0 - 0.110 * (0.5 + 0.5 * math.cos(18 * (angle - math.pi / 2) + math.pi)) ** 0.7 if len(foot) <= i < len(foot) + len(walls) else 1.0

    disc("Body", foot + walls + end, satin, root, shape=flutes, segments=576)
    stripe(bright, [(0.25 * neck, top + 0.008), (neck - 0.05, top + 0.008), (neck - 0.005, top - 0.03), (neck + 0.012, top - 0.09), (neck + 0.02 * r + 0.012, 0.66), (0.80 * r + 0.012, 0.59)], 0.17, root)
    root.rotation_euler.z = math.radians(geo.KNOB_SWEEP * (0.5 - turn))
    return root


def make_hat_knob(m, x, y, r, turn=0.5):
    """Black, with a wide flat foot, fluted, and with a hollow in its top. It stands on a slope, so it leans away from the player.
    The foot has a white dot. The one on the rim of its top is not on the real knob: from here one could not see the other."""
    root = scene.empty("Knob", (x, y, TOP))
    root.rotation_mode, root.rotation_euler.x = "ZYX", math.radians(-12)
    gloss = material("Bakelite", Base_Color=rgba((0.010, 0.010, 0.011)), Roughness=0.30, Specular_IOR_Level=0.4, Coat_Weight=0.2, Coat_Roughness=0.08)[0]
    neck, top = 0.735 * r, 1.42
    body = [(0.93 * r, 0.16), (r, 0.22), (r, 0.30), (0.97 * r, 0.34), (0.75 * r, 0.40), (neck, 0.44), (neck, 0.50)]
    walls = [(neck - 0.045 * r * i / 4, 0.50 + (top - 0.62) * i / 4) for i in range(1, 5)]
    rim = 0.69 * r
    rest = [(rim, top - 0.05), (rim - 0.02, top - 0.01), (rim - 0.05, top), (rim - 0.10, top), (rim - 0.13, top - 0.02), (rim - 0.14, top - 0.07), (rim - 0.17, top - 0.09), (0.0, top - 0.07)]

    def flutes(angle, i):
        if len(body) - 1 < i <= len(body) + 3 or i == len(body) + 4:
            return 1.0 - 0.06 * max(0.0, math.cos(26 * angle)) ** 0.7
        return 1.0

    disc("Body", body + walls + rest, gloss, root, shape=flutes, segments=624)
    dot = scene.empty("Mark", (0, 0, 0))
    dot.parent = root
    disc("Mark", [(0.062, 0.0), (0.0, 0.004)], m["white"], root, 0.0, 0.90 * r)
    disc("Mark", [(0.050, 0.0), (0.0, 0.004)], m["white"], root, 0.0, rim - 0.075)
    for ob, z in zip([o for o in root.children if o.name.startswith("Mark") and o.type == "MESH"], (0.36, top + 0.003)):
        ob.location.z = z
    root.rotation_euler.z = math.radians(geo.KNOB_SWEEP * (0.5 - turn))
    return root


def make_tyre_knob(m, x, y, r, turn=0.5):
    """Wide and black, like a thick ring of rubber with spokes on its top. The line that points is at the bottom of its hollow."""
    root = scene.empty("Knob", (x, y, TOP))
    black = material("Tyre", Base_Color=rgba((0.034, 0.036, 0.040)), Roughness=0.50, Specular_IOR_Level=0.35)[0]      # no grain: that would triple the size of its pictures
    tall, hole, floor = 1.48 * r, 0.49 * r, 1.12 * r
    outside = [(0.955 * r, 0.03), (0.975 * r, 0.08), (0.985 * r, 0.30), (0.965 * r, 0.33), (0.985 * r, 0.36)]
    top = [(r, tall - 0.10), (0.992 * r, tall - 0.03), (0.965 * r, tall), (hole + 0.06, tall + 0.015), (hole + 0.01, tall - 0.02), (hole - 0.02, tall - 0.10)]
    disc("Body", outside + top + [(hole - 0.03, floor), (0.0, floor)], black, root, segments=240)
    # 24 places, but the maker's sign takes three of them.
    for k in range(24):
        angle = 15.0 * k
        if 180.0 < angle < 240.0:
            continue
        spoke = block("Spoke", black, around(0.0, (0.90 * r + hole + 0.04) / 2, 0.050 * r, 0.90 * r - hole - 0.04), tall - 0.03, tall + 0.055, 0.02, 0.022, root)
        spoke.rotation_euler.z = math.radians(angle)
    for k, (long, middle) in enumerate(((0.17, 0.70), (0.22, 0.72), (0.27, 0.74))):
        sign = block("Sign", black, around(0.0, middle * r, 0.115 * r, long * r), tall - 0.03, tall + 0.040, 0.04, 0.02, root)
        sign.rotation_euler.z = math.radians(199.0 + 11.0 * k)
    block("Line", m["white"], around(0.0, 0.25 * r, 0.062 * r, 0.44 * r), floor - 0.02, floor + 0.02, 0.01, 0.004, root)
    root.rotation_euler.z = math.radians(geo.KNOB_SWEEP * (0.5 - turn))
    return root


KNOBS = {"tyre": make_tyre_knob, "hat": make_hat_knob, "peg": make_peg_knob, "grip": make_grip_knob, "flange": make_flange_knob, "ribbed": make_ribbed_knob, "fluted": make_fluted_knob}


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


def make_bulb(m, s, on):
    """A bare light emitting diode that sticks out of its hole."""
    import parts as kit

    root, r, color = scene.empty("Light", (s["x"], s["y"], TOP)), s["r"], s["color"]
    disc("Hole", [(1.18 * r, 0.004), (0.0, 0.004)], m["hole"], root)
    dome = [(r, 0.0), (r, 0.6 * r)] + [(r * math.cos(math.radians(a)), 0.6 * r + r * math.sin(math.radians(a))) for a in range(9, 91, 9)]
    disc("Lens", dome, kit.glow(color) if on else kit.paint([0.26 * c for c in color], 0.12, 0.0, 1.0), root)
    return root


def arrow(x, y, long, width=0.145, head=0.36):
    """The outline of an arrow whose tip is at x and points to the left."""
    thick, w = 1.42 * width * 0.82, width / 2
    half = [(x + long, w), (x + thick + w, w), (x + head + thick / 2, head - thick / 2 + w), (x + head - thick / 4, head - thick / 4 + w), (x, 0.0)]
    return [(px, y + py) for px, py in half] + [(px, y - py) for px, py in reversed(half[:-1])]


def make_lid(m, s, down):
    """The upper half of a small pedal. It turns on two screws, and the whole of it is the switch. Built flat, and its
    plane gives it the slope. "emblem": raised letters on the rubber. "print", "shapes" and "arrows" [x of the tip, y, length]: its print. "plates": on which it may lie."""
    import parts as kit

    before = set(bpy.data.objects)
    b, (left, bottom, right, top) = s["body"], s["box"]
    profiled("Lid", enamel(b), (right - left) / 2, [[top, 0.0], [bottom, 0.0]], b["base"], b.get("corner", 0.26), b.get("soft", 0.14), 0.0)
    pad, black = s["pad"], rubber(s.get("rubber", (0.024, 0.024, 0.027)))
    block("Seam", m["hole"], [pad[0] - 0.05, pad[1] - 0.05, pad[2] + 0.05, pad[3] + 0.05], TOP - 0.02, TOP + 0.006, 0.20, 0.002)
    block("Pad", black, pad, TOP - 0.02, TOP + 0.13, 0.18, 0.10)
    e = s["emblem"]
    for text, x, size, font, stretch in e["words"]:
        ob = write(text, fonts_of(m)[font], size, x, e["y"], black, e.get("spacing", 1.0), z=TOP + 0.13)
        ob.data.extrude, ob.data.bevel_depth, ob.data.offset, ob.scale.x = 0.05, 0.02, e.get("bold", 0.0), stretch
    x1, y1, x2, y2 = e["frame"]
    for box in ((x1, y1, x2, y1 + 0.09), (x1, y2 - 0.09, x2, y2), (x1, y1, x1 + 0.09, y2), (x2 - 0.09, y1, x2, y2)):
        block("Emblem", black, box, TOP + 0.10, TOP + 0.20, 0.02, 0.02)
    for p in s.get("plates", []):
        block("Plate", kit.paint(p["color"], p.get("roughness", 0.3), p.get("metal", 0.0)), p["box"], TOP - 0.01, TOP + p["z"], 0.10, 0.015)
    kit.prints({"z": s.get("print_z", 0.004), "words": s["print"], "shapes": s.get("shapes", [])}, None, m, fonts_of(m))
    if s.get("arrows"):
        flat("Arrows", m["print"], [arrow(*a) for a in s["arrows"]], s.get("print_z", 0.004) + 0.002)
    made = [ob for ob in bpy.data.objects if ob not in before and ob.parent is None]
    if down:
        tip = Matrix.Translation((0, s["hinge"], TOP - 0.5)) @ Matrix.Rotation(math.radians(1.1), 4, "X") @ Matrix.Translation((0, -s["hinge"], 0.5 - TOP))
        bpy.context.view_layer.update()
        for ob in made:
            ob.matrix_basis = tip @ ob.matrix_basis
    return made


def fonts_of(m, kept={}):
    from heads import Lettering

    return kept.setdefault("fonts", Lettering())


def make_slider(m, s, right):
    """A small black slide switch without a frame, that goes from left to right. size: of its opening."""
    root = scene.empty("Slider", (s["x"], s["y"], TOP))
    w, h = s["size"]
    block("Well", m["hole"], around(0, 0, w, h), 0.0, 0.006, 0.03, 0.002, root)
    body, long = material("Slider", Base_Color=rgba((0.020, 0.020, 0.022)), Roughness=0.42, Specular_IOR_Level=0.5)[0], 0.60 * w
    at = (0.5 * (w - long) - 0.03) * (1 if right else -1)
    block("Button", body, around(at, 0, long, h - 0.05), 0.0, 0.16, 0.03, 0.03, root)
    for i in range(6):
        block("Rib", body, around(at + (i - 2.5) * long / 6.4, 0, 0.055, h - 0.09), 0.15, 0.27, 0.01, 0.02, root)
    return root


SWITCHES = {"plate": make_plate_switch, "slider": make_slider, "bulb": make_bulb, "lid": make_lid}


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


import bevelled
import casting
import console
import dome                                             # these need what is defined above
import echo
import envelope
import hardware
import knobs
import module
import ornaments
import ringmod
import synth
import treadle
import vibe
import wedge

SHAPES |= dome.SHAPES | wedge.SHAPES | treadle.SHAPES | vibe.SHAPES | echo.SHAPES
PARTS |= dome.PARTS | echo.PARTS | envelope.PARTS | module.PARTS | ringmod.PARTS | synth.PARTS | wedge.PARTS | vibe.PARTS
SWITCHES |= dome.SWITCHES | vibe.SWITCHES | echo.SWITCHES | envelope.SWITCHES | module.SWITCHES | ringmod.SWITCHES
KNOBS |= wedge.KNOBS | echo.KNOBS | envelope.KNOBS | module.KNOBS
SHAPES |= hardware.SHAPES | bevelled.SHAPES | casting.SHAPES | console.SHAPES
PARTS |= hardware.PARTS | ornaments.PARTS | console.PARTS
SWITCHES |= hardware.SWITCHES | console.SWITCHES
KNOBS |= knobs.KNOBS | casting.KNOBS
