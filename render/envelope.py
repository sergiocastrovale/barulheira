"""Parts of the pedal after an envelope filter: knobs with a silver rim, rockers in the shape of a saddle, and colored fields with round corners."""

import math

import bmesh
import bpy

import geometry as geo
import parts as kit
import scene
from heads import around, block, disc, flat
from scene import TOP


def make_rimmed_knob(m, x, y, r, turn=0.5):
    """A black cylinder with fine ribs. Its flat top has a silver rim, and a line from there to the middle."""
    root, top = scene.empty("Knob", (x, y, TOP)), 1.05
    body = [(0.95 * r, 0.03), (r, 0.08), (r, 0.45), (0.985 * r, top - 0.07), (0.94 * r, top - 0.04)]

    def ribs(angle, i):
        return 1.0 - 0.045 * (0.5 + 0.5 * math.cos(72 * angle)) if i < 4 else 1.0

    disc("Body", body + [(0.5 * r, top - 0.04)], m["black"], root, shape=ribs, segments=864)
    disc("Rim", scene.rounded([(0.955 * r, top - 0.07), (0.955 * r, top - 0.03), (0.88 * r, top), (0.84 * r, top)], 0.012), kit.paint((0.78, 0.78, 0.79), 0.28, 1.0), root)
    disc("Top", [(0.865 * r, top - 0.004), (0.0, top - 0.004)], kit.paint((0.030, 0.031, 0.034), 0.42), root)
    block("Line", m["white"], around(0, 0.43 * r, 0.075 * r, 0.82 * r), top - 0.02, top + 0.003, 0.005, 0.002, root)
    root.rotation_euler.z = math.radians(geo.KNOB_SWEEP * (0.5 - turn))
    return root


def make_rimmed_selector(m, s, position):
    """The same knob with three positions, 45 degrees apart."""
    return make_rimmed_knob(m, s["x"], s["y"], s["r"], 0.5 + 45.0 * (int(position) - 1) / geo.KNOB_SWEEP)


def make_saddle(m, s, right):
    """A rocker of one color. The side that is pressed lies flat, the other one rises to a ridge and falls off behind it."""
    root = scene.empty("Rocker", (s["x"], s["y"], TOP))
    w, h = s["size"]
    block("Opening", m["hole"], around(0, 0, w, h), 0.0, 0.007, 0.02, 0.002, root)
    half, up = 0.465 * w, -1 if right else 1
    line = [(-half, -0.05), (-half, 0.09), (0.0, 0.115), (0.60 * half, 0.36), (0.99 * half, 0.20), (half, -0.05)]
    bm = bmesh.new()
    rows = [[bm.verts.new((up * px, py, pz)) for px, pz in line] for py in (-0.44 * h, 0.44 * h)]
    for i in range(len(line)):
        j = (i + 1) % len(line)
        bm.faces.new((rows[0][i], rows[0][j], rows[1][j], rows[1][i]))
    bm.faces.new(rows[0])
    bm.faces.new(rows[1])
    bmesh.ops.recalc_face_normals(bm, faces=bm.faces)
    bmesh.ops.bevel(bm, geom=[e for e in bm.edges if all(v.co.z > 0 for v in e.verts)], offset=0.022, offset_type="OFFSET", segments=4, profile=0.5, affect="EDGES", clamp_overlap=True)
    mesh = bpy.data.meshes.new("Paddle")
    bm.to_mesh(mesh)
    bm.free()
    mesh.shade_smooth()
    paddle = scene.add_object("Paddle", mesh, kit.paint(s["color"], 0.30, 0.0, 0.35), root)
    paddle.modifiers.new("Smooth", "WEIGHTED_NORMAL")
    return root


def field(p, spec, m, fonts):
    """A printed field. corners: [x, y, radius], counterclockwise. cut: [corner, x, y, radius], a round bite out of the edge behind that corner."""
    corners, points = p["corners"], []
    for i, (x, y, r) in enumerate(corners):
        (ax, ay, _), (bx, by, _) = corners[i - 1], corners[(i + 1) % len(corners)]
        if r:
            before, after = (math.dist((x, y), (ax, ay)), math.dist((x, y), (bx, by)))
            a, b = ((ax - x) / before, (ay - y) / before), ((bx - x) / after, (by - y) / after)
            centre = (x + r * (a[0] + b[0]), y + r * (a[1] + b[1]))
            for k in range(17):
                t = math.pi / 2 * k / 16
                points.append((centre[0] - r * (b[0] * math.cos(t) + a[0] * math.sin(t)), centre[1] - r * (b[1] * math.cos(t) + a[1] * math.sin(t))))
        else:
            points.append((x, y))
        if p.get("cut", [None])[0] == i:
            _, cx, cy, cr = p["cut"]
            reach = math.sqrt(cr ** 2 - (x - cx) ** 2)
            start = math.atan2(reach, x - cx)
            points += [(cx + cr * math.cos(start - 2 * start * k / 24), cy + cr * math.sin(start - 2 * start * k / 24)) for k in range(25)]
    flat("Field", kit.paint(p["color"], p.get("roughness", 0.40), 0.0, p.get("coat", 0.0)), [points], p["z"])


PARTS = {"field": field}
SWITCHES = {"saddle": make_saddle, "rimmed": make_rimmed_selector}
KNOBS = {"rimmed": make_rimmed_knob}
