"""Builds and renders the front of a speaker cabinet in Blender, or of an amp with heads.py. See scene.py, which has all
shared parts.

    render/blender.sh marechal_800_2203 DIR --quality final
    render/blender.sh 4x12 DIR --quality final
"""

import argparse
import json
import math
import os
import sys

import bmesh
import bpy

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import geometry as geo  # noqa: E402
import heads  # noqa: E402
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


# ---------------------------------------------------------------- main

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--pedal", required=True)
    parser.add_argument("--out", required=True)
    parser.add_argument("--quality", choices=("draft", "final"), default="draft")
    parser.add_argument("--parts", nargs="+", default=["front"], help="of an amp: front, knob, fader")
    parser.add_argument("--knob-step", type=int, default=1, help="render every Nth knob frame")
    parser.add_argument("--knob-style", help="which knob, where a front has more than one kind")
    args = parser.parse_args(sys.argv[sys.argv.index("--") + 1:])
    with open(args.pedal, encoding="utf-8") as f:
        spec = json.load(f)
    os.makedirs(args.out, exist_ok=True)

    for ob in list(bpy.data.objects):
        bpy.data.objects.remove(ob)

    scene.setup_render(args.quality)
    if "knobs" in spec:
        return heads.build(spec, args.out, args.parts, args.knob_step, args.knob_style)
    m = scene.make_materials({"type": "worn_powder_coat", "color": spec["covering"]})
    piping = material("Piping", Base_Color=rgba(spec["piping"]), Roughness=0.35, Coat_Weight=0.5)[0]
    cover = covering(spec["covering"])

    width, height = spec["width"], spec["height"]
    right, top = width / 2 - geo.FRAME, height / 2 - geo.FRAME
    make_box(cover, width, height)
    make_piping("Edge", piping, outline(width, height, geo.FRAME + 0.05), True, TOP + 0.03)
    floor = bpy.data.meshes.new("Floor")
    floor.from_pydata([(-60, -60, 0), (60, -60, 0), (60, 60, 0), (-60, 60, 0)], [], [(0, 1, 2, 3)])
    scene.add_object("Floor", floor, m["floor"]).visible_camera = False

    m["cone"] = material("Paper", Base_Color=rgba((0.20, 0.19, 0.18)), Roughness=0.7)[0]
    make_plate("Baffle", material("Baffle", Base_Color=rgba((0.004, 0.004, 0.004)), Roughness=0.9)[0], -right, -top, right, top, TOP - 0.64)
    for x, y in spec["speakers"]:
        make_speaker(m, x, y, spec["speaker_radius"])
    make_plate("Cloth", grille_cloth(spec["cloth"]), -right, -top, right, top, TOP - 0.02, 0.01)

    scene.make_lights()
    scene.aim_camera((0, 0, RIM), tuple(v * geo.OVERSAMPLE for v in geo.amp_canvas(spec)))
    scene.render(os.path.join(args.out, "enclosure.png"))


main()
