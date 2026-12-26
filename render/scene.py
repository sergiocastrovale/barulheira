"""Builds and renders a pedal in Blender.

    blender -b --factory-startup --python-exit-code 1 -P render/scene.py -- \
        --pedal render/pedals/aperto.json --out DIR --quality draft|final [--parts enclosure knob switch toggle fader led]

Knobs, switches, toggles and LEDs are rendered as separate transparent sprites. In the enclosure
render they stay in the scene but are hidden from the camera, so the paint still shows
their shadows and reflections. The two layers line up when the plugin draws them.
"""

import argparse
import json
import math
import os
import sys

import bmesh
import bpy
from mathutils import Euler, Quaternion, Vector

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import geometry as geo  # noqa: E402

TOP = geo.HEIGHT


# ---------------------------------------------------------------- materials

def material(name, **inputs):
    mat = bpy.data.materials.new(name)
    shader = next(n for n in mat.node_tree.nodes if n.type == "BSDF_PRINCIPLED")
    for key, value in inputs.items():
        shader.inputs[key.replace("_", " ")].default_value = value
    return mat, mat.node_tree, shader


def rgba(color):
    return (*color, 1.0)


def noise_bump(tree, shader, scale, strength, distance=0.01, detail=2.0, socket="Normal"):
    coords = tree.nodes.new("ShaderNodeTexCoord")
    noise = tree.nodes.new("ShaderNodeTexNoise")
    bump = tree.nodes.new("ShaderNodeBump")
    noise.inputs["Scale"].default_value = scale
    noise.inputs["Detail"].default_value = detail
    bump.inputs["Strength"].default_value = strength
    bump.inputs["Distance"].default_value = distance
    tree.links.new(coords.outputs["Object"], noise.inputs["Vector"])
    tree.links.new(noise.outputs[0], bump.inputs["Height"])
    tree.links.new(bump.outputs["Normal"], shader.inputs[socket])


def metallic_paint(finish):
    """Metal flakes that each tilt a little, under a glossy clear coat with faint orange peel. flakes: how many there are in a centimetre."""
    mat, tree, shader = material("Enclosure", Metallic=0.65, Roughness=0.36, Coat_Weight=1.0, Coat_Roughness=0.035)
    nodes, links = tree.nodes, tree.links

    coords = nodes.new("ShaderNodeTexCoord")
    flakes = nodes.new("ShaderNodeTexVoronoi")
    flakes.inputs["Scale"].default_value = finish.get("flakes", 55.0)
    links.new(coords.outputs["Object"], flakes.inputs["Vector"])

    split = nodes.new("ShaderNodeSeparateColor")
    links.new(flakes.outputs["Color"], split.inputs[0])
    ramp = nodes.new("ShaderNodeMapRange")
    ramp.inputs["From Min"].default_value = 0.70
    ramp.inputs["From Max"].default_value = 1.0
    links.new(split.outputs[0], ramp.inputs["Value"])

    mix = nodes.new("ShaderNodeMix")
    mix.data_type = "RGBA"
    colors = [s for s in mix.inputs if s.type == "RGBA"]
    colors[0].default_value = rgba(finish["color"])
    colors[1].default_value = rgba(finish["flake_color"])
    links.new(ramp.outputs[0], next(s for s in mix.inputs if s.type == "VALUE"))
    links.new(next(s for s in mix.outputs if s.type == "RGBA"), shader.inputs["Base Color"])

    # Random tilt per flake: (color - 0.5) * amount + surface normal.
    offset = nodes.new("ShaderNodeVectorMath")
    offset.operation = "SUBTRACT"
    offset.inputs[1].default_value = (0.5, 0.5, 0.5)
    scale = nodes.new("ShaderNodeVectorMath")
    scale.operation = "SCALE"
    scale.inputs["Scale"].default_value = 0.42
    surface = nodes.new("ShaderNodeNewGeometry")
    add = nodes.new("ShaderNodeVectorMath")
    add.operation = "ADD"
    unit = nodes.new("ShaderNodeVectorMath")
    unit.operation = "NORMALIZE"
    links.new(flakes.outputs["Color"], offset.inputs[0])
    links.new(offset.outputs[0], scale.inputs[0])
    links.new(scale.outputs[0], add.inputs[0])
    links.new(surface.outputs["Normal"], add.inputs[1])
    links.new(add.outputs[0], unit.inputs[0])
    links.new(unit.outputs[0], shader.inputs["Normal"])

    noise_bump(tree, shader, 2.2, 0.05, 0.02, detail=1.0, socket="Coat Normal")
    return mat


def worn_powder_coat(finish):
    """Matt, slightly pebbled paint. Edges and a few scratches are worn down to bare metal."""
    mat, tree, shader = material("Enclosure", Coat_Weight=0.12, Coat_Roughness=0.35)
    nodes, links = tree.nodes, tree.links

    def noise(scale, detail, stretch=(1, 1, 1)):
        coords = nodes.new("ShaderNodeTexCoord")
        mapping = nodes.new("ShaderNodeMapping")
        mapping.inputs["Scale"].default_value = stretch
        node = nodes.new("ShaderNodeTexNoise")
        node.inputs["Scale"].default_value = scale
        node.inputs["Detail"].default_value = detail
        links.new(coords.outputs["Object"], mapping.inputs[0])
        links.new(mapping.outputs[0], node.inputs["Vector"])
        return node.outputs[0]

    def math_node(operation, a, b, clamp=False):
        node = nodes.new("ShaderNodeMath")
        node.operation = operation
        node.use_clamp = clamp
        for socket, value in zip(node.inputs, (a, b)):
            if isinstance(value, (int, float)):
                socket.default_value = value
            else:
                links.new(value, socket)
        return node.outputs[0]

    def blend(factor, a, b):
        node = nodes.new("ShaderNodeMix")
        node.data_type = "RGBA"
        links.new(factor, next(s for s in node.inputs if s.type == "VALUE"))
        for socket, value in zip([s for s in node.inputs if s.type == "RGBA"], (a, b)):
            if isinstance(value, tuple):
                socket.default_value = rgba(value)
            else:
                links.new(value, socket)
        return next(s for s in node.outputs if s.type == "RGBA")

    surface = nodes.new("ShaderNodeNewGeometry")
    split = nodes.new("ShaderNodeSeparateXYZ")
    links.new(surface.outputs["Normal"], split.inputs[0])
    # Normals between "up" and "sideways" only exist on the rounded rim.
    rim = math_node("MULTIPLY", math_node("SUBTRACT", 1.0, split.outputs[2]), split.outputs[2])
    rim = math_node("MULTIPLY", rim, 4.0)
    chips = math_node("SUBTRACT", math_node("ADD", rim, math_node("MULTIPLY", noise(3.4, 10.0), 1.25)), 1.47)
    chips = math_node("MULTIPLY", chips, 14.0, clamp=True)
    scratches = math_node("SUBTRACT", noise(1.4, 3.0, (9.0, 0.35, 1.0)), 0.735)
    scratches = math_node("MULTIPLY", scratches, 30.0, clamp=True)
    worn = math_node("MAXIMUM", chips, math_node("MULTIPLY", scratches, 0.55))

    dark = tuple(c * 0.62 for c in finish["color"])
    paint = blend(noise(0.55, 5.0), dark, tuple(c * 1.35 for c in finish["color"]))
    links.new(blend(worn, paint, (0.36, 0.35, 0.33)), shader.inputs["Base Color"])
    links.new(worn, shader.inputs["Metallic"])
    links.new(math_node("ADD", math_node("MULTIPLY", worn, -0.14), 0.50), shader.inputs["Roughness"])

    pebbles = nodes.new("ShaderNodeBump")
    pebbles.inputs["Strength"].default_value = 0.42
    pebbles.inputs["Distance"].default_value = 0.012
    links.new(noise(15.0, 3.0), pebbles.inputs["Height"])
    step = nodes.new("ShaderNodeBump")
    step.inputs["Strength"].default_value = 0.5
    step.inputs["Distance"].default_value = 0.012
    step.invert = True
    links.new(worn, step.inputs["Height"])
    links.new(pebbles.outputs[0], step.inputs["Normal"])
    links.new(step.outputs[0], shader.inputs["Normal"])
    return mat


def brushed_metal(finish):
    """Bare aluminium, brushed from left to right."""
    import heads
    return heads.brushed(finish["color"], 0.40, 0.10)


FINISHES = {"metallic_paint": metallic_paint, "worn_powder_coat": worn_powder_coat, "brushed_metal": brushed_metal}


def make_materials(finish, print_color=(0.93, 0.94, 0.95)):
    m = {"paint": FINISHES[finish["type"]](finish)}
    m["print"] = material("Print", Base_Color=rgba(print_color), Roughness=0.40, Coat_Weight=0.4, Coat_Roughness=0.05)[0]
    m["chrome"] = material("Chrome", Base_Color=rgba((0.80, 0.81, 0.83)), Metallic=1.0, Roughness=0.07)[0]
    m["pointer"] = material("Pointer", Base_Color=rgba((0.95, 0.95, 0.93)), Roughness=0.35)[0]
    m["ink"] = material("Ink", Base_Color=rgba((0.010, 0.010, 0.012)), Roughness=0.40)[0]

    m["steel"], tree, shader = material("Steel", Base_Color=rgba((0.62, 0.62, 0.63)), Metallic=1.0, Roughness=0.24)
    noise_bump(tree, shader, 30.0, 0.05)

    m["knob"], tree, shader = material("Knob", Base_Color=rgba((0.014, 0.014, 0.016)), Roughness=0.30, Coat_Weight=0.3, Coat_Roughness=0.12)
    noise_bump(tree, shader, 45.0, 0.06)

    m["cap"], tree, shader = material("Spun aluminium", Base_Color=rgba((0.66, 0.66, 0.68)), Metallic=1.0, Roughness=0.30, Anisotropic=0.90)
    tangent = tree.nodes.new("ShaderNodeTangent")
    tangent.direction_type = "RADIAL"
    tangent.axis = "Z"
    tree.links.new(tangent.outputs[0], shader.inputs["Tangent"])

    m["floor"], tree, shader = material("Floor", Base_Color=rgba((0.020, 0.0195, 0.019)), Roughness=0.46)
    noise_bump(tree, shader, 4.0, 0.55, 0.06, detail=10.0)

    lens = dict(Base_Color=rgba((0.40, 0.09, 0.01)), Roughness=0.08, Coat_Weight=1.0, Coat_Roughness=0.02)
    m["led_off"] = material("LED off", **lens)[0]
    m["led_on"] = material("LED on", **lens, Emission_Color=rgba((1.0, 0.17, 0.008)), Emission_Strength=1.25)[0]

    window = dict(Base_Color=rgba((0.02, 0.05, 0.09)), Roughness=0.18, Coat_Weight=0.6, Coat_Roughness=0.04)
    m["window_off"] = material("Window off", **window)[0]
    m["window_on"] = material("Window on", **window, Emission_Color=rgba((0.06, 0.36, 1.0)), Emission_Strength=2.6)[0]
    return m


# ---------------------------------------------------------------- meshes

def add_object(name, mesh, mat, parent=None):
    ob = bpy.data.objects.new(name, mesh)
    bpy.context.scene.collection.objects.link(ob)
    if mat:
        ob.data.materials.append(mat)
    ob.parent = parent
    return ob


def lathe(name, profile, mat, parent=None, segments=128, shape=None):
    """Spins a list of (radius, height) points around Z. shape(angle, i) scales the radius."""
    bm = bmesh.new()
    rings = []
    for i, (r, z) in enumerate(profile):
        if r <= 1e-6:
            rings.append([bm.verts.new((0, 0, z))])
            continue
        ring = []
        for s in range(segments):
            a = 2 * math.pi * s / segments
            k = r * (shape(a, i) if shape else 1.0)
            ring.append(bm.verts.new((k * math.cos(a), k * math.sin(a), z)))
        rings.append(ring)
    for low, high in zip(rings, rings[1:]):
        for s in range(segments):
            n = (s + 1) % segments
            if len(low) == 1:
                bm.faces.new((low[0], high[n], high[s]))
            elif len(high) == 1:
                bm.faces.new((low[s], low[n], high[0]))
            else:
                bm.faces.new((low[s], low[n], high[n], high[s]))
    bmesh.ops.recalc_face_normals(bm, faces=bm.faces)
    mesh = bpy.data.meshes.new(name)
    bm.to_mesh(mesh)
    bm.free()
    mesh.shade_smooth()
    ob = add_object(name, mesh, mat, parent)
    with bpy.context.temp_override(object=ob, active_object=ob, selected_objects=[ob], selected_editable_objects=[ob]):
        bpy.ops.object.shade_smooth_by_angle(angle=math.radians(35))
    return ob


def rounded(profile_corners, radius, steps=5):
    """Rounds the inner corners of a (radius, height) polyline."""
    out = [profile_corners[0]]
    for prev, corner, nxt in zip(profile_corners, profile_corners[1:], profile_corners[2:]):
        p, c, n = Vector(prev), Vector(corner), Vector(nxt)
        r = min(radius, (p - c).length * 0.49, (n - c).length * 0.49)
        a, b = c + (p - c).normalized() * r, c + (n - c).normalized() * r
        for i in range(steps + 1):
            t = i / steps
            q = a.lerp(c, t).lerp(c.lerp(b, t), t)
            out.append((q.x, q.y))
    out.append(profile_corners[-1])
    return out


def make_enclosure(mat, width):
    w, d, h = width, geo.DEPTH, geo.HEIGHT
    corner, draft, edge = 0.75, 0.10, 0.34
    bm = bmesh.new()

    def ring(z, inset):
        verts = []
        r = corner
        for cx, cy, start in ((1, 1, 0), (-1, 1, 90), (-1, -1, 180), (1, -1, 270)):
            for i in range(17):
                a = math.radians(start + 90 * i / 16)
                x = cx * (w / 2 - r) + r * math.cos(a)
                y = cy * (d / 2 - r) + r * math.sin(a)
                k = Vector((x, y))
                n = Vector((math.cos(a), math.sin(a)))
                k -= n * inset
                verts.append(bm.verts.new((k.x, k.y, z)))
        return verts

    rings = [ring(0.0, 0.0), ring(0.35, 0.01)]
    # Seam between the box and its base plate.
    rings += [ring(0.36, 0.05), ring(0.40, 0.05), ring(0.41, 0.012)]
    rings.append(ring(h - edge, draft))
    for i in range(1, 13):
        a = math.radians(90 * i / 12)
        rings.append(ring(h - edge + edge * math.sin(a), draft + edge * (1 - math.cos(a))))
    for low, high in zip(rings, rings[1:]):
        for i in range(len(low)):
            j = (i + 1) % len(low)
            bm.faces.new((low[i], low[j], high[j], high[i]))
    bm.faces.new(rings[-1])
    bmesh.ops.recalc_face_normals(bm, faces=bm.faces)
    mesh = bpy.data.meshes.new("Enclosure")
    bm.to_mesh(mesh)
    bm.free()
    mesh.shade_smooth()
    ob = add_object("Enclosure", mesh, mat)
    normals = ob.modifiers.new("Normals", "WEIGHTED_NORMAL")
    normals.weight = 100
    return ob


def empty(name, location):
    ob = bpy.data.objects.new(name, None)
    bpy.context.scene.collection.objects.link(ob)
    ob.location = location
    return ob


def make_knob(m, x, y, turn=0.5):
    """turn: 0 is fully left, 1 is fully right."""
    root = empty("Knob", (x, y, TOP))
    flutes = 20
    skirt = rounded([(1.04, 0.02), (1.04, 0.16), (0.90, 0.30)], 0.05)
    lathe("Knob skirt", [(0.0, 0.02)] + skirt + [(0.0, 0.30)], m["knob"], root)

    body = rounded([(0.88, 0.28), (0.82, 1.12), (0.62, 1.12)], 0.09)
    top = len(body) - 6

    def grip(angle, i):
        depth = 0.05 if i < top else 0.0
        return 1.0 - depth * max(0.0, math.cos(flutes * angle)) ** 2

    lathe("Knob body", body + [(0.0, 1.12)], m["knob"], root, segments=360, shape=grip)
    lathe("Knob cap", rounded([(0.66, 1.10), (0.66, 1.16), (0.60, 1.17), (0.0, 1.17)], 0.02), m["cap"], root)

    for name, size, place in (("Pointer top", (0.10, 0.44, 0.014), (0, 0.45, 1.175)),
                              ("Pointer side", (0.085, 0.030, 0.78), (0, 0.855, 0.70)),
                              ("Pointer skirt", (0.085, 0.15, 0.012), (0, 0.955, 0.245))):
        bm = bmesh.new()
        bmesh.ops.create_cube(bm, size=1.0)
        bmesh.ops.scale(bm, vec=size, verts=bm.verts)
        mesh = bpy.data.meshes.new(name)
        bm.to_mesh(mesh)
        bm.free()
        part = add_object(name, mesh, m["ink" if name == "Pointer top" else "pointer"], root)
        part.location = place
        if name == "Pointer side":
            part.rotation_euler.x = math.atan2(0.06, 0.84)
        if name == "Pointer skirt":
            part.rotation_euler.x = -math.atan2(0.14, 0.14)
    root.rotation_euler.z = math.radians(geo.KNOB_SWEEP * (0.5 - turn))
    return root


def make_switch(m, x, y, pressed=False):
    root = empty("Switch", (x, y, TOP))
    lathe("Washer", rounded([(0.0, 0.0), (0.98, 0.0), (0.98, 0.07), (0.0, 0.07)], 0.025), m["steel"], root)

    def hexagon(angle, _):
        return math.cos(math.pi / 6) / math.cos((angle % (math.pi / 3)) - math.pi / 6)

    nut = lathe("Nut", rounded([(0.0, 0.07), (0.90, 0.07), (0.90, 0.30), (0.82, 0.36), (0.0, 0.36)], 0.03), m["chrome"], root, segments=192, shape=hexagon)
    nut.rotation_euler.z = math.radians(11)

    threads = [(0.60, 0.34)]
    for i in range(5):
        threads += [(0.60, 0.36 + i * 0.045), (0.565, 0.3825 + i * 0.045)]
    lathe("Bushing", threads + [(0.60, 0.60), (0.55, 0.62), (0.50, 0.62), (0.50, 0.40)], m["steel"], root)

    drop = -0.16 if pressed else 0.0
    dome = [(0.47, 0.40 + drop), (0.47, 0.92 + drop)]
    dome += [(0.47 - 0.10 * (1 - math.cos(math.radians(a))), 0.92 + drop + 0.10 * math.sin(math.radians(a))) for a in range(15, 91, 15)]
    dome += [(0.37 * (1 - t), 1.02 + drop + 0.09 * math.sin(math.pi / 2 * t)) for t in (0.25, 0.5, 0.75, 1.0)]
    lathe("Plunger", dome, m["chrome"], root)
    return root


def make_toggle(m, x, y, position=-1):
    """Miniature bat-handle toggle switch. position: 1 = up, 0 = middle, -1 = down."""
    root = empty("Toggle", (x, y, TOP))

    def hexagon(angle, _):
        return math.cos(math.pi / 6) / math.cos((angle % (math.pi / 3)) - math.pi / 6)

    lathe("Toggle washer", rounded([(0.0, 0.0), (0.50, 0.0), (0.50, 0.04), (0.0, 0.04)], 0.015), m["steel"], root)
    lathe("Toggle nut", rounded([(0.0, 0.04), (0.46, 0.04), (0.46, 0.20), (0.42, 0.23), (0.0, 0.23)], 0.02), m["chrome"], root, segments=192, shape=hexagon)
    threads = [(0.29, 0.21)]
    for i in range(4):
        threads += [(0.29, 0.23 + i * 0.04), (0.265, 0.25 + i * 0.04)]
    lathe("Toggle bushing", threads + [(0.29, 0.42), (0.26, 0.45), (0.15, 0.45), (0.12, 0.36)], m["steel"], root)
    lever = lathe("Toggle lever", rounded([(0.085, 0.0), (0.085, 0.25), (0.15, 0.95), (0.13, 1.06), (0.0, 1.09)], 0.05), m["chrome"], root)
    lever.location.z = 0.32
    lever.rotation_euler.x = math.radians(-24 * position)
    return root


def make_led(m, x, y, lit=False):
    root = empty("LED", (x, y, TOP))
    lathe("Bezel", rounded([(0.42, 0.0), (0.42, 0.05), (0.34, 0.15), (0.27, 0.15), (0.25, 0.02)], 0.025), m["chrome"], root)
    dome = [(0.25, 0.02), (0.25, 0.12)] + [(0.25 * math.cos(math.radians(a)), 0.12 + 0.17 * math.sin(math.radians(a))) for a in range(10, 91, 10)]
    lathe("Lens", dome, m["led_on" if lit else "led_off"], root)
    return root


def make_fader(m, x, y, lit=False):
    """The cap of a slider with a light in it, like on the M108S."""
    import heads
    root = empty("Fader", (x, y, TOP))
    heads.block("Cap", m["knob"], heads.around(0, 0, 0.78, 0.64), 0.05, 0.40, 0.07, 0.07, root)
    for side in (-1, 1):
        heads.block("Ridge", m["knob"], heads.around(0, 0.235 * side, 0.74, 0.12), 0.36, 0.50, 0.03, 0.04, root)
    heads.block("Window", m["window_on" if lit else "window_off"], heads.around(0, 0, 0.58, 0.15), 0.36, 0.43, 0.04, 0.02, root)
    return root


def make_fader_panel(m, spec, font):
    """The slots, their names, and lines from one to the next with decibels at the ends."""
    import heads
    y, travel, scale = spec["fader_y"], spec["fader_travel"], spec["fader_scale"]
    hole = material("Slot", Base_Color=rgba((0.004, 0.004, 0.005)), Roughness=0.6)[0]
    places = [f["x"] for f in spec["faders"]]

    for f in spec["faders"]:
        reach = travel / 2 + 0.26
        heads.block("Slot", hole, (f["x"] - 0.13, y - reach, f["x"] + 0.13, y + reach), TOP - 0.02, TOP + 0.006, 0.12, 0.002)
        make_text(f["label"], font, 0.52, f["x"], y + travel / 2 + 0.86, m["print"], 1.06)

    lines = []
    for i, mark in enumerate(scale["marks"]):
        level = y + travel * (0.5 - i / (len(scale["marks"]) - 1))
        for x in scale["between"]:
            make_text(mark, font, 0.40, x, level, m["print"], 1.04)
        for a, b in zip(places, places[1:]):
            if not any(a < x < b for x in scale["between"]):
                lines.append(heads.line(a + 0.42, level, b - 0.42, level, 0.036))
    heads.flat("Lines", m["print"], lines, 0.004)


def make_text(body, font, size, x, y, mat, spacing=1.0, align="CENTER"):
    curve = bpy.data.curves.new(body, "FONT")
    curve.body = body
    curve.font = font
    curve.size = size
    curve.space_character = spacing
    curve.align_x = align
    curve.align_y = "CENTER"
    curve.extrude = 0.002
    curve.resolution_u = 8
    ob = add_object(body, curve, None)
    curve.materials.append(mat)
    ob.location = (x, y, TOP + 0.003)
    return ob


def make_scale(m, x, y, positions=None, font=None):
    """Printed tick marks around a knob, or the names of the positions of a rotary switch."""
    bm = bmesh.new()
    count = len(positions) if positions else 11
    for i in range(count):
        a = math.radians(90 + geo.KNOB_SWEEP / 2 - geo.KNOB_SWEEP * i / (count - 1))
        long = positions or i in (0, 5, 10)
        if positions:
            side = math.cos(a)
            align = "CENTER" if abs(side) < 0.3 else "LEFT" if side > 0 else "RIGHT"
            make_text(positions[i], font, 0.42, x + 1.47 * side, y + 1.60 * math.sin(a), m["print"], 1.12, align)
        inner, outer, half = 1.17, 1.34 if long else 1.28, 0.026 if long else 0.017
        d, n = Vector((math.cos(a), math.sin(a), 0)), Vector((-math.sin(a), math.cos(a), 0))
        bm.faces.new([bm.verts.new(p) for p in (d * inner - n * half, d * outer - n * half, d * outer + n * half, d * inner + n * half)])
    bmesh.ops.recalc_face_normals(bm, faces=bm.faces)
    mesh = bpy.data.meshes.new("Scale")
    bm.to_mesh(mesh)
    bm.free()
    ob = add_object("Scale", mesh, m["print"])
    ob.location = (x, y, TOP + 0.004)


# ---------------------------------------------------------------- light and camera

def softbox(name, location, target, size, strength, color=(1, 1, 1), falloff=True, spin=0.0):
    """A glowing panel that is bright on one side and fades out, like a photo softbox."""
    mesh = bpy.data.meshes.new(name)
    w, h = size[0] / 2, size[1] / 2
    mesh.from_pydata([(-w, -h, 0), (w, -h, 0), (w, h, 0), (-w, h, 0)], [], [(0, 1, 2, 3)])
    mat = bpy.data.materials.new(name)
    tree = mat.node_tree
    tree.nodes.clear()
    out = tree.nodes.new("ShaderNodeOutputMaterial")
    emit = tree.nodes.new("ShaderNodeEmission")
    emit.inputs["Color"].default_value = rgba(color)
    emit.inputs["Strength"].default_value = strength
    if falloff:
        coords = tree.nodes.new("ShaderNodeTexCoord")
        split = tree.nodes.new("ShaderNodeSeparateXYZ")
        tree.links.new(coords.outputs["Object"], split.inputs[0])

        def fade(axis, start, end, peak):
            node = tree.nodes.new("ShaderNodeMapRange")
            node.interpolation_type = "SMOOTHERSTEP"
            node.inputs["From Min"].default_value = start
            node.inputs["From Max"].default_value = end
            node.inputs["To Max"].default_value = peak
            tree.links.new(split.outputs[axis], node.inputs["Value"])
            return node.outputs[0]

        def multiply(a, b):
            node = tree.nodes.new("ShaderNodeMath")
            node.operation = "MULTIPLY"
            tree.links.new(a, node.inputs[0])
            tree.links.new(b, node.inputs[1])
            return node.outputs[0]

        sides = multiply(fade(0, -w, -w * 0.3, 1.0), fade(0, w, w * 0.3, 1.0))
        tree.links.new(multiply(sides, fade(1, h, -h * 0.4, strength)), emit.inputs["Strength"])
    tree.links.new(emit.outputs[0], out.inputs[0])
    ob = add_object(name, mesh, mat)
    ob.location = location
    direction = Vector(target) - Vector(location)
    ob.rotation_euler = (direction.to_track_quat("-Z", "Y") @ Quaternion((0, 0, 1), math.radians(spin))).to_euler()
    ob.visible_camera = False
    ob.visible_shadow = False       # panels must not block the key light
    return ob


def make_lights():
    key = bpy.data.lights.new("Key", "AREA")
    key.shape = "DISK"
    key.size = 4.5
    key.energy = 8600.0
    key.color = (1.0, 0.965, 0.92)
    ob = bpy.data.objects.new("Key", key)
    bpy.context.scene.collection.objects.link(ob)
    ob.location = (-15, 19, 24)
    ob.rotation_euler = (Vector((0, 0, 2)) - ob.location).to_track_quat("-Z", "Y").to_euler()

    softbox("Overhead", (-3.5, 15.0, 26), (-1.0, 4.0, TOP), (40, 20), 3.4, spin=-14)
    softbox("Left strip", (-22, -2, 13), (0, 0, 3), (5, 26), 7.0, (0.82, 0.90, 1.0), falloff=False)
    softbox("Right strip", (23, 3, 10), (0, 0, 3), (4, 24), 5.0, (1.0, 0.93, 0.85), falloff=False)
    softbox("Front strip", (0, -26, 9), (0, 0, 2), (30, 9), 3.2, falloff=False)

    world = bpy.context.scene.world or bpy.data.worlds.new("World")
    bpy.context.scene.world = world
    background = next(n for n in world.node_tree.nodes if n.type == "BACKGROUND")
    background.inputs["Color"].default_value = (0.55, 0.62, 0.75, 1.0)
    background.inputs["Strength"].default_value = 0.16


def aim_camera(centre, pixels, tilt=geo.TILT):
    scene = bpy.context.scene
    data = scene.camera.data if scene.camera else bpy.data.cameras.new("Camera")
    if not scene.camera:
        scene.camera = bpy.data.objects.new("Camera", data)
        scene.collection.objects.link(scene.camera)
        data.type = "ORTHO"
        data.sensor_fit = "HORIZONTAL"
        data.clip_end = 200
    scene.render.resolution_x, scene.render.resolution_y = pixels
    scene.render.resolution_percentage = 100
    data.ortho_scale = pixels[0] / (geo.PX_PER_CM * geo.OVERSAMPLE)
    back = Vector((0, -math.sin(tilt), math.cos(tilt)))
    scene.camera.location = Vector(centre) + back * 60
    scene.camera.rotation_euler = Euler((tilt, 0, 0))


def setup_render(quality):
    scene = bpy.context.scene
    scene.render.engine = "CYCLES"
    prefs = bpy.context.preferences.addons["cycles"].preferences
    device = "CPU"
    for kind in ("OPTIX", "CUDA", "HIP", "METAL", "ONEAPI"):
        try:
            prefs.compute_device_type = kind
            prefs.get_devices()
        except TypeError:
            continue
        cards = [d for d in prefs.devices if d.type == kind]
        if cards:
            # Prefer the discrete card: integrated graphics slow the pair down.
            best = next((d for d in cards if "RX" in d.name or "RTX" in d.name), cards[0])
            for d in prefs.devices:
                d.use = d == best
            device = f"{kind} {best.name}"
            scene.cycles.device = "GPU"
            break
    print("render device:", device)
    scene.cycles.samples = {"draft": 64, "final": 768}[quality]
    scene.cycles.adaptive_threshold = {"draft": 0.05, "final": 0.008}[quality]
    scene.cycles.use_denoising = True
    scene.cycles.denoiser = "OPENIMAGEDENOISE"
    scene.cycles.sample_clamp_indirect = 8.0
    scene.cycles.seed = 7
    scene.render.use_persistent_data = True
    scene.view_settings.view_transform = "Khronos PBR Neutral"
    scene.view_settings.exposure = 0.15
    scene.render.image_settings.file_format = "PNG"
    scene.render.film_transparent = True


def render(path):
    scene = bpy.context.scene
    scene.render.image_settings.color_mode = "RGBA"
    scene.render.filepath = path
    bpy.ops.render.render(write_still=True)


# ---------------------------------------------------------------- main

def tree_of(root):
    return [root, *root.children_recursive]


def show_only(root, everything):
    """Camera sees only this control. The rest still lights and reflects in it."""
    chosen = set(tree_of(root)) if root else set()
    for ob in everything:
        ob.visible_camera = ob in chosen


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--pedal", required=True)
    parser.add_argument("--out", required=True)
    parser.add_argument("--quality", choices=("draft", "final"), default="draft")
    parser.add_argument("--parts", nargs="+", default=["enclosure", "knob", "switch", "toggle", "fader", "led"])
    parser.add_argument("--knob-step", type=int, default=1, help="render every Nth knob frame")
    parser.add_argument("--knob-first", type=int, default=0, help="first knob frame, to split work between processes")
    args = parser.parse_args(sys.argv[sys.argv.index("--") + 1:])

    with open(args.pedal, encoding="utf-8") as f:
        spec = json.load(f)
    os.makedirs(args.out, exist_ok=True)

    for ob in list(bpy.data.objects):
        bpy.data.objects.remove(ob)

    setup_render(args.quality)
    m = make_materials(spec["finish"], *([spec["print"]] if "print" in spec else []))
    title_font = bpy.data.fonts.load(os.path.join(HERE, "..", "ui", "fonts", "Righteous-Regular.ttf"))
    label_font = bpy.data.fonts.load(os.path.join(HERE, "..", "ui", "fonts", "BarlowCondensed-SemiBold.ttf"))

    make_enclosure(m["paint"], geo.WIDTHS[spec["size"]])
    floor = bpy.data.meshes.new("Floor")
    floor.from_pydata([(-60, -60, 0), (60, -60, 0), (60, 60, 0), (-60, 60, 0)], [], [(0, 1, 2, 3)])
    add_object("Floor", floor, m["floor"]).visible_camera = False     # it lights and reflects, assemble.py draws the shadow

    knobs = [make_knob(m, k["x"], k["y"]) for k in spec["knobs"]]
    switches = [make_switch(m, s["x"], s["y"]) for s in spec["switches"]]
    leds = [make_led(m, s.get("led_x", s["x"]), s["led_y"]) for s in spec["switches"]]
    leds += [make_led(m, l["x"], l["y"]) for l in spec.get("lights", [])]
    faders = [make_fader(m, f["x"], spec["fader_y"]) for f in spec.get("faders", [])]
    if faders:
        make_fader_panel(m, spec, label_font)
    toggles = [make_toggle(m, t["x"], t["y"]) for t in spec.get("toggles", [])]

    for k in spec["knobs"]:
        make_scale(m, k["x"], k["y"], k.get("positions"), label_font)
        make_text(k["label"], label_font, 0.52, k["x"], k["y"] + k.get("label_dy", -1.48), m["print"], 1.12)
    for s in spec["switches"]:
        if "label" in s:
            make_text(s["label"], label_font, 0.52, s.get("led_x", s["x"]) - math.copysign(1.35, s["x"]), s["led_y"], m["print"], 1.12)
    for l in spec.get("lights", []):
        make_text(l["label"], label_font, 0.52, l["x"], l["y"] - 1.0, m["print"], 1.12)
    for t in spec.get("toggles", []):
        make_text(t["label"], label_font, t.get("label_size", 0.52), t["x"] + t["label_dx"], t["y"] + t["label_dy"], m["print"], 1.12)
        for i, position in enumerate(t.get("positions", [])):
            if position:
                make_text(position, label_font, 0.38, t["x"] + 0.85, t["y"] + 0.62 * (1 - i), m["print"], 1.12, "LEFT")
    title_x, title_y = spec.get("title_x", 0), spec.get("title_y", -1.55)
    title_size = spec.get("title_size", 1.55)
    make_text(spec["title"], title_font, title_size, title_x, title_y, m["print"], 1.02)
    make_text(spec["subtitle"], label_font, spec.get("subtitle_size", 0.6), title_x, title_y - 0.56 * title_size - 0.12, m["print"], 1.08)

    make_lights()
    everything = [ob for ob in bpy.data.objects if ob.type in {"MESH", "FONT"} and ob.visible_camera]
    controls = {ob for root in knobs + switches + leds + toggles + faders for ob in tree_of(root)}
    scale = geo.OVERSAMPLE

    if "enclosure" in args.parts:
        for ob in everything:
            ob.visible_camera = ob not in controls
        moving = [ob for root in faders for ob in tree_of(root)]
        for ob in moving:
            ob.hide_render = True           # their shadows would stay behind
        aim_camera(geo.CENTRE, tuple(v * scale for v in geo.canvas(spec["size"])))
        render(os.path.join(args.out, "enclosure.png"))
        for ob in moving:
            ob.hide_render = False

    def sprite(root, height, pixels, filename):
        show_only(root, everything)
        x, y, z = root.location
        aim_camera((x, y, z + height), (pixels, pixels))
        render(os.path.join(args.out, filename))

    if "knob" in args.parts and knobs:
        knob = knobs[1]
        for frame in range(args.knob_first, geo.KNOB_FRAMES, args.knob_step):
            knob.rotation_euler.z = math.radians(geo.KNOB_SWEEP * (0.5 - frame / (geo.KNOB_FRAMES - 1)))
            sprite(knob, geo.KNOB_MID, geo.KNOB_PX, f"knob_{frame:03d}.png")
        knob.rotation_euler.z = 0

    if "switch" in args.parts:
        sprite(switches[0], geo.SWITCH_MID, geo.SWITCH_PX, "switch_up.png")
        s = spec["switches"][0]
        for ob in tree_of(switches[0]):
            ob.hide_render = True
        down = make_switch(m, s["x"], s["y"], pressed=True)
        everything += [ob for ob in tree_of(down) if ob.type == "MESH"]
        sprite(down, geo.SWITCH_MID, geo.SWITCH_PX, "switch_down.png")

    if "toggle" in args.parts and toggles:
        sprite(toggles[0], geo.TOGGLE_MID, geo.TOGGLE_PX, "toggle_down.png")
        t, shown = spec["toggles"][0], toggles[0]
        for position, name in ((0, "toggle_middle.png"), (1, "toggle_up.png")):
            for ob in tree_of(shown):
                ob.hide_render = True
            shown = make_toggle(m, t["x"], t["y"], position)
            everything += [ob for ob in tree_of(shown) if ob.type == "MESH"]
            sprite(shown, geo.TOGGLE_MID, geo.TOGGLE_PX, name)

    if "fader" in args.parts and faders:
        # They also move over the slot, so the picture has nothing of what is under it.
        middle = len(faders) // 2
        sprite(faders[middle], geo.FADER_MID, geo.FADER_PX, "fader_dark.png")
        for ob in tree_of(faders[middle]):
            ob.hide_render = True
        lit = make_fader(m, spec["faders"][middle]["x"], spec["fader_y"], lit=True)
        everything += [ob for ob in tree_of(lit) if ob.type in {"MESH", "CURVE"}]
        sprite(lit, geo.FADER_MID, geo.FADER_PX, "fader_lit.png")

    if "led" in args.parts:
        sprite(leds[0], geo.LED_MID, geo.LED_PX, "led_off.png")
        s = spec["switches"][0]
        for ob in tree_of(leds[0]):
            ob.hide_render = True
        lit = make_led(m, s["x"], s["led_y"], lit=True)
        everything += [ob for ob in tree_of(lit) if ob.type == "MESH"]
        sprite(lit, geo.LED_MID, geo.LED_PX, "led_on.png")


if __name__ == "__main__":
    main()
