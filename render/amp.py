"""Builds and renders the front of an amp or a speaker cabinet in Blender. See scene.py, which has all shared parts.

    render/blender.sh trovoada DIR --quality final
    render/blender.sh 4x12 DIR --quality final
"""

import argparse
import json
import math
import os
import sys

import bmesh
import bpy
from mathutils import Vector

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import geometry as geo  # noqa: E402
import scene  # noqa: E402
from scene import TOP, material, rgba  # noqa: E402

RIM = TOP + geo.RECESS
CORNER = 0.42


# ---------------------------------------------------------------- materials

def covering(color):
    """Vinyl with a coarse leather grain."""
    mat, tree, shader = material("Covering", Base_Color=rgba(color), Roughness=0.44, Coat_Weight=0.25, Coat_Roughness=0.25)
    coords = tree.nodes.new("ShaderNodeTexCoord")
    warp = tree.nodes.new("ShaderNodeTexNoise")
    warp.inputs["Scale"].default_value = 3.0
    cells = tree.nodes.new("ShaderNodeTexVoronoi")
    cells.feature = "DISTANCE_TO_EDGE"
    cells.inputs["Scale"].default_value = 7.5
    mix = tree.nodes.new("ShaderNodeMix")
    mix.data_type = "RGBA"
    next(s for s in mix.inputs if s.type == "VALUE").default_value = 0.12
    colors = [s for s in mix.inputs if s.type == "RGBA"]
    tree.links.new(coords.outputs["Object"], warp.inputs["Vector"])
    tree.links.new(coords.outputs["Object"], colors[0])
    tree.links.new(warp.outputs["Color"], colors[1])
    tree.links.new(next(s for s in mix.outputs if s.type == "RGBA"), cells.inputs["Vector"])
    ramp = tree.nodes.new("ShaderNodeMapRange")
    ramp.interpolation_type = "SMOOTHSTEP"
    ramp.inputs["From Max"].default_value = 0.16
    tree.links.new(cells.outputs["Distance"], ramp.inputs["Value"])
    bump = tree.nodes.new("ShaderNodeBump")
    bump.inputs["Strength"].default_value = 0.55
    bump.inputs["Distance"].default_value = 0.022
    tree.links.new(ramp.outputs[0], bump.inputs["Height"])
    tree.links.new(bump.outputs["Normal"], shader.inputs["Normal"])
    return mat


def brushed_metal(color):
    mat, tree, shader = material("Panel", Base_Color=rgba(color), Metallic=1.0, Roughness=0.36)
    coords = tree.nodes.new("ShaderNodeTexCoord")
    stretch = tree.nodes.new("ShaderNodeMapping")
    stretch.inputs["Scale"].default_value = (0.6, 60.0, 1.0)
    noise = tree.nodes.new("ShaderNodeTexNoise")
    noise.inputs["Scale"].default_value = 1.6
    noise.inputs["Detail"].default_value = 6.0
    bump = tree.nodes.new("ShaderNodeBump")
    bump.inputs["Strength"].default_value = 0.10
    bump.inputs["Distance"].default_value = 0.01
    tree.links.new(coords.outputs["Object"], stretch.inputs[0])
    tree.links.new(stretch.outputs[0], noise.inputs["Vector"])
    tree.links.new(noise.outputs[0], bump.inputs["Height"])
    tree.links.new(bump.outputs["Normal"], shader.inputs["Normal"])
    return mat


def grille_cloth(color):
    """Woven, and thin enough to see the speakers behind it."""
    mat, tree, shader = material("Cloth", Base_Color=rgba(color), Roughness=0.85)
    coords = tree.nodes.new("ShaderNodeTexCoord")
    waves = []
    for direction in ("X", "Y"):
        wave = tree.nodes.new("ShaderNodeTexWave")
        wave.bands_direction = direction
        wave.inputs["Scale"].default_value = 3.4
        tree.links.new(coords.outputs["Object"], wave.inputs["Vector"])
        waves.append(wave.outputs[0])
    weave = tree.nodes.new("ShaderNodeMath")
    weave.operation = "MAXIMUM"
    for socket, wave in zip(weave.inputs, waves):
        tree.links.new(wave, socket)
    bump = tree.nodes.new("ShaderNodeBump")
    bump.inputs["Strength"].default_value = 0.8
    bump.inputs["Distance"].default_value = 0.02
    tree.links.new(weave.outputs[0], bump.inputs["Height"])
    tree.links.new(bump.outputs["Normal"], shader.inputs["Normal"])
    alpha = tree.nodes.new("ShaderNodeMapRange")
    alpha.inputs["To Min"].default_value = 0.10
    alpha.inputs["To Max"].default_value = 0.62
    tree.links.new(weave.outputs[0], alpha.inputs["Value"])
    tree.links.new(alpha.outputs[0], shader.inputs["Alpha"])
    return mat


# ---------------------------------------------------------------- meshes

def outline(width, height, inset, steps=12):
    """A rectangle with round corners, counterclockwise. Further inside the corners get tighter."""
    r = max(CORNER - inset, 0.10)
    w, h = width / 2 - inset, height / 2 - inset
    points = []
    for cx, cy, start in ((1, 1, 0), (-1, 1, 90), (-1, -1, 180), (1, -1, 270)):
        for i in range(steps + 1):
            a = math.radians(start + 90 * i / steps)
            points.append((cx * (w - r) + r * math.cos(a), cy * (h - r) + r * math.sin(a)))
    return points


def make_box(mat, width, height):
    """The covered frame. It is round on its outer and inner edges, and goes down to the front inside."""
    bm = bmesh.new()
    soft = 0.16
    rings = [(TOP - 0.75, 0.05), (TOP - 0.70, 0.0)]
    rings += [(RIM - soft + soft * math.sin(math.radians(a)), soft * (1 - math.cos(math.radians(a)))) for a in range(0, 91, 10)]
    rings += [(RIM - soft + soft * math.cos(math.radians(a)), geo.FRAME - soft + soft * math.sin(math.radians(a))) for a in range(0, 91, 10)]
    rings.append((TOP - 0.05, geo.FRAME))
    made = [[bm.verts.new((x, y, z)) for x, y in outline(width, height, inset)] for z, inset in rings]
    for low, high in zip(made, made[1:]):
        for i in range(len(low)):
            j = (i + 1) % len(low)
            bm.faces.new((low[i], low[j], high[j], high[i]))
    bm.faces.new(list(reversed(made[0])))
    bmesh.ops.recalc_face_normals(bm, faces=bm.faces)
    mesh = bpy.data.meshes.new("Box")
    bm.to_mesh(mesh)
    bm.free()
    mesh.shade_smooth()
    return scene.add_object("Box", mesh, mat)


def make_plate(name, mat, left, bottom, right, top, z, thickness=0.05):
    bm = bmesh.new()
    bmesh.ops.create_cube(bm, size=1.0)
    bmesh.ops.scale(bm, vec=(right - left, top - bottom, thickness), verts=bm.verts)
    bmesh.ops.translate(bm, vec=((left + right) / 2, (bottom + top) / 2, z - thickness / 2), verts=bm.verts)
    mesh = bpy.data.meshes.new(name)
    bm.to_mesh(mesh)
    bm.free()
    ob = scene.add_object(name, mesh, mat)
    bevel = ob.modifiers.new("Bevel", "BEVEL")
    bevel.width = 0.015
    return ob


def make_piping(name, mat, points, closed, z, radius=0.065):
    curve = bpy.data.curves.new(name, "CURVE")
    curve.dimensions = "3D"
    curve.bevel_depth = radius
    curve.bevel_resolution = 5
    line = curve.splines.new("POLY")
    line.points.add(len(points) - 1)
    for point, (x, y) in zip(line.points, points):
        point.co = (x, y, z, 1.0)
    line.use_cyclic_u = closed
    ob = scene.add_object(name, curve, None)
    curve.materials.append(mat)
    return ob


def make_speaker(m, x, y, radius):
    root = scene.empty("Speaker", (x, y, TOP - 0.22))
    ring = scene.rounded([(radius * 1.05, 0.0), (radius * 1.05, 0.12), (radius * 0.93, 0.12), (radius * 0.93, 0.02)], 0.04)
    scene.lathe("Basket", ring, m["steel"], root)
    roll = [(radius * (0.93 - 0.08 * i / 8), 0.02 + 0.07 * math.sin(math.pi * i / 8)) for i in range(9)]
    cone = [(radius * (0.85 - 0.60 * i / 10), 0.02 - 0.34 * (i / 10) ** 0.8) for i in range(11)]
    scene.lathe("Cone", roll + cone, m["cone"], root)
    cap = [(radius * 0.25 * math.cos(math.radians(a)), -0.32 + radius * 0.09 * math.sin(math.radians(a))) for a in range(0, 91, 9)]
    scene.lathe("Dust cap", cap, m["knob"], root)
    return root


def make_fader_slot(m, x, y, travel):
    """The slot of a slider and the scale beside it."""
    half = travel / 2 + 0.20
    make_plate("Slot edge", m["steel"], x - 0.13, y - half - 0.05, x + 0.13, y + half + 0.05, TOP + 0.02, 0.03)
    make_plate("Slot", m["ink"], x - 0.075, y - half, x + 0.075, y + half, TOP + 0.03, 0.03)
    for i in range(9):
        height, reach = y + travel * (i / 8 - 0.5), 0.44 if i in (0, 4, 8) else 0.34
        for side in (-1, 1):
            near, far = sorted((x + side * 0.22, x + side * reach))
            make_plate("Mark", m["print"], near, height - 0.018, far, height + 0.018, TOP + 0.006, 0.01)


def make_fader(m, x, y):
    """The cap of a slider."""
    root = scene.empty("Fader", (x, y, TOP))

    def block(name, mat, width, depth, bottom, top, bevel, slope=1.0):
        bm = bmesh.new()
        bmesh.ops.create_cube(bm, size=1.0)
        bmesh.ops.scale(bm, vec=(width, depth, top - bottom), verts=bm.verts)
        bmesh.ops.translate(bm, vec=(0, 0, (bottom + top) / 2), verts=bm.verts)
        for v in bm.verts:
            if v.co.z > (bottom + top) / 2:
                v.co.y *= slope
        mesh = bpy.data.meshes.new(name)
        bm.to_mesh(mesh)
        bm.free()
        ob = scene.add_object(name, mesh, mat, root)
        if bevel:
            rounding = ob.modifiers.new("Bevel", "BEVEL")
            rounding.width, rounding.segments = bevel, 4
            mesh.shade_smooth()
        return ob

    block("Stem", m["steel"], 0.09, 0.22, 0.0, 0.16, 0.0)
    block("Fader cap", m["knob"], 0.74, 0.62, 0.14, 0.56, 0.05, 0.62)
    block("Fader line", m["pointer"], 0.70, 0.055, 0.50, 0.566, 0.0)
    return root


# ---------------------------------------------------------------- main

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--pedal", required=True)
    parser.add_argument("--out", required=True)
    parser.add_argument("--quality", choices=("draft", "final"), default="draft")
    args = parser.parse_args(sys.argv[sys.argv.index("--") + 1:])
    with open(args.pedal, encoding="utf-8") as f:
        spec = json.load(f)
    os.makedirs(args.out, exist_ok=True)

    for ob in list(bpy.data.objects):
        bpy.data.objects.remove(ob)

    scene.setup_render(args.quality)
    fonts = os.path.join(scene.HERE, "..", "ui", "fonts")
    title_font = bpy.data.fonts.load(os.path.join(fonts, "Righteous-Regular.ttf"))
    label_font = bpy.data.fonts.load(os.path.join(fonts, "BarlowCondensed-SemiBold.ttf"))
    m = scene.make_materials({"type": "worn_powder_coat", "color": spec["covering"]}, spec.get("print", (0.012, 0.010, 0.008)))
    piping = material("Piping", Base_Color=rgba(spec["piping"]), Roughness=0.35, Coat_Weight=0.5)[0]
    cover = covering(spec["covering"])

    width, height = spec["width"], spec["height"]
    right, top = width / 2 - geo.FRAME, height / 2 - geo.FRAME
    make_box(cover, width, height)
    make_piping("Edge", piping, outline(width, height, geo.FRAME + 0.05), True, TOP + 0.03)
    floor = bpy.data.meshes.new("Floor")
    floor.from_pydata([(-60, -60, 0), (60, -60, 0), (60, 60, 0), (-60, 60, 0)], [], [(0, 1, 2, 3)])
    scene.add_object("Floor", floor, m["floor"]).visible_camera = False

    controls = []
    if "panel_height" in spec:
        edge = -top + spec["panel_height"]
        if "cloth" in spec:
            make_plate("Behind", material("Behind", Base_Color=rgba((0.004, 0.004, 0.004)), Roughness=0.9)[0], -right, edge, right, top, TOP - 0.10)
            make_plate("Front", grille_cloth(spec["cloth"]), -right, edge, right, top, TOP - 0.01, 0.01)
        else:
            make_plate("Front", cover, -right, edge, right, top, TOP - 0.01)
        make_plate("Panel", brushed_metal(spec["panel"]), -right + 0.06, -top + 0.06, right - 0.06, edge, TOP)
        make_piping("Line", piping, [(-right, edge), (right, edge)], False, TOP + 0.02)

        controls += [scene.make_knob(m, k["x"], k["y"]) for k in spec["knobs"]]
        controls += [scene.make_toggle(m, t["x"], t["y"]) for t in spec["toggles"]]
        controls.append(scene.make_led(m, spec["lamp"]["x"], spec["lamp"]["y"]))
        faders = [make_fader(m, f["x"], f["y"]) for f in spec.get("faders", [])]
        controls += faders
        size = spec.get("label_size", 0.50)
        for k in spec["knobs"]:
            scene.make_scale(m, k["x"], k["y"], k.get("positions"), label_font)
            scene.make_text(k["label"], label_font, size, k["x"], k["y"] - 1.45, m["print"], 1.12)
        for t in spec["toggles"]:
            scene.make_text(t["label"], label_font, size, t["x"], t["y"] - 1.45, m["print"], 1.12)
            names = t.get("positions", [])
            for i, position in enumerate(names):
                scene.make_text(position, label_font, 0.80 * size, t["x"] + 0.72, t["y"] + 0.62 * (1 - 2 * i / (len(names) - 1)), m["print"], 1.10, "LEFT")
        for t in spec.get("texts", []):
            scene.make_text(t["text"], label_font, t.get("size", 0.50), t["x"], t["y"], m["print"], 1.22)
        for f in spec.get("faders", []):
            make_fader_slot(m, f["x"], f["y"], spec["fader_travel"])
            scene.make_text(f["label"], label_font, 0.80 * size, f["x"], f["y"] - spec["fader_travel"] / 2 - 0.72, m["print"], 1.04)

        letters = material("Letters", Base_Color=rgba(spec.get("letters", (0.86, 0.66, 0.34))), Metallic=1.0, Roughness=0.22)[0]
        size = spec.get("title_size", 2.7)
        title = scene.make_text(spec["title"], title_font, size, 0, (edge + top) / 2 + (0.11 if size > 2 else 0.18) * size, letters, 1.02)
        title.data.extrude, title.data.bevel_depth = 0.05, 0.015
        title.location.z = TOP + 0.05
        scene.make_text(spec["subtitle"], label_font, min(0.62, 0.30 * size), 0, (edge + top) / 2 - (0.574 if size > 2 else 0.47) * size, piping, 1.22)
    else:
        m["cone"], tree, shader = material("Paper", Base_Color=rgba((0.20, 0.19, 0.18)), Roughness=0.7)
        make_plate("Baffle", material("Baffle", Base_Color=rgba((0.004, 0.004, 0.004)), Roughness=0.9)[0], -right, -top, right, top, TOP - 0.64)
        for x, y in spec["speakers"]:
            make_speaker(m, x, y, spec["speaker_radius"])
        make_plate("Cloth", grille_cloth(spec["cloth"]), -right, -top, right, top, TOP - 0.02, 0.01)

    scene.make_lights()
    hidden = {ob for root in controls for ob in scene.tree_of(root)}
    for ob in bpy.data.objects:
        if ob in hidden:
            ob.visible_camera = False
    # The caps of sliders travel, so they must not leave their shadows on the panel.
    caps = [ob for ob in bpy.data.objects if ob.parent and ob.parent.name.startswith("Fader")]
    for ob in caps:
        ob.hide_render = True
    scene.aim_camera((0, 0, RIM), tuple(v * geo.OVERSAMPLE for v in geo.amp_canvas(spec)))
    scene.render(os.path.join(args.out, "enclosure.png"))

    if caps:
        for ob in scene.tree_of(faders[0]):
            ob.hide_render = False
        scene.show_only(faders[0], list(bpy.data.objects))
        x, y, z = faders[0].location
        scene.aim_camera((x, y, z + geo.FADER_MID), (geo.FADER_PX, geo.FADER_PX))
        scene.render(os.path.join(args.out, "fader.png"))


main()
