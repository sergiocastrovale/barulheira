"""A wide cast box in rough paint, as in the first chorus pedal of the seventies: a sunk metal panel at its far side, and a
hollow for the feet at its near side. boxes.py calls this. The panel lies at TOP, and the rest around it is higher.
"""

import math

import bmesh
import bpy

import heads
import parts
import scene
from boxes import Nodes, smooth
from heads import block, brushed, disc, flat, ring
from scene import TOP, material, rgba


def rough_paint(color):
    """Thick paint that dried in small grains, with pale rubbed places at the edges."""
    mat, tree, shader = material("Rough paint", Roughness=0.62, Specular_IOR_Level=0.35)
    n = Nodes(tree)
    grain, clouds = n.noise(17.0, 5.0), n.noise(1.1, 6.0, shift=3.0)
    base = n.blend(n.math("MULTIPLY", n.math("SUBTRACT", grain, 0.36), 3.2, True), [0.80 * c for c in color], [1.16 * c for c in color])
    base = n.blend(n.math("MULTIPLY", clouds, 0.45), base, [0.82 * c for c in color])
    worn = n.math("MULTIPLY", n.math("SUBTRACT", n.math("ADD", n.math("MULTIPLY", n.rim(), 0.12), n.noise(4.0, 7.0, shift=1.3)), 0.72), 14.0, True)
    n.links.new(n.blend(worn, base, (0.42, 0.41, 0.35)), shader.inputs["Base Color"])
    n.links.new(n.bump(grain, 0.42, 0.018), shader.inputs["Normal"])
    return mat


def inside(x, y, box, radii):
    """How far a point is inside a rectangle with round corners. Radii as in heads.ring()."""
    left, bottom, right, top = box
    cx, cy = (left + right) / 2, (bottom + top) / 2
    r = radii[(0 if x > cx else 1) if y > cy else (3 if x > cx else 2)]
    dx, dy = abs(x - cx) - (right - left) / 2 + r, abs(y - cy) - (top - bottom) / 2 + r
    return r - math.hypot(max(dx, 0.0), max(dy, 0.0)) - min(max(dx, dy), 0.0)


def step(value, width):
    """0 below 0, 1 above width, smooth in between."""
    t = min(1.0, max(0.0, value / width))
    return t * t * (3 - 2 * t)


def console(spec, m):
    b, p = spec["body"], spec["panel"]
    box, radii, soft, high, base = b["box"], b["radii"], b["soft"], b["high"], b["base"]
    left, bottom, right, top = box
    pocket, hollow = [p["box"][0] - 0.12, p["box"][1] - 0.12, p["box"][2] + 0.12, p["box"][3] + 0.12], b["hollow"]

    def height(x, y):
        z = high * step(-inside(x, y, pocket, [k + 0.12 for k in p["radii"]]), b["wall"])
        z = min(z, high - (high - hollow["z"]) * step(inside(x, y, hollow["box"], hollow["radii"]), hollow["soft"]))
        edge = min(1.0, max(0.0, inside(x, y, box, radii)) / soft)
        return z - soft * (1 - math.sqrt(max(0.0, 1 - (1 - edge) ** 2)))

    def dense(low, high_, count, end):
        """Even steps, and finer ones over the last bit at both ends, where the box is round."""
        fine = [end * (1 - math.cos(math.pi / 2 * k / 40)) for k in range(40)]
        middle = [low + end + (high_ - low - 2 * end) * k / count for k in range(count + 1)]
        return [low + f for f in fine] + middle + [high_ - f for f in reversed(fine)]

    def reach(y):
        """Left and right end of the box at this height."""
        ends = []
        for side, upper, lower in ((-1, radii[1], radii[2]), (1, radii[0], radii[3])):
            r, away = (upper, y - (top - upper)) if y > (top + bottom) / 2 else (lower, bottom + lower - y)
            ends.append(side * ((right - left) / 2 - (r - math.sqrt(max(0.0, r * r - max(0.0, away) ** 2)))) + (left + right) / 2)
        return ends

    bm, rows = bmesh.new(), []
    for y in dense(bottom, top, 190, max(radii[2], radii[3])):
        x1, x2 = reach(y)
        rows.append([bm.verts.new((x, y, TOP + height(x, y))) for x in [x1 + (x2 - x1) * (k - left) / (right - left) for k in dense(left, right, 300, 1.0)]])
    for low, up in zip(rows, rows[1:]):
        for i in range(len(low) - 1):
            bm.faces.new((low[i], low[i + 1], up[i + 1], up[i]))
    rim = rows[0] + [r[-1] for r in rows[1:]] + rows[-1][-2::-1] + [r[0] for r in rows[-2:0:-1]]
    foot = [bm.verts.new((v.co.x, v.co.y, TOP - base)) for v in rim]
    for i in range(len(rim)):
        j = (i + 1) % len(rim)
        bm.faces.new((rim[i], foot[i], foot[j], rim[j]))
    bmesh.ops.recalc_face_normals(bm, faces=bm.faces)
    mesh = bpy.data.meshes.new("Console")
    bm.to_mesh(mesh)
    bm.free()
    mesh.shade_smooth()
    smooth(scene.add_object("Console", mesh, rough_paint(b["color"])))
    black = material("Gap", Base_Color=rgba((0.02, 0.02, 0.018)), Roughness=0.9)[0]
    heads.loft("Gap", black, [(ring(pocket, [k + 0.12 for k in p["radii"]]), TOP + 0.001), (ring(pocket, [k + 0.12 for k in p["radii"]]), TOP + 0.002)])
    heads.loft("Panel", brushed(p["color"], 0.44, 0.22), [(ring(p["box"], p["radii"]), TOP - 0.05), (ring(p["box"], p["radii"]), TOP + 0.02), (ring(p["box"], p["radii"], 0.02), TOP + 0.03)])


# ---------------------------------------------------------------- parts and switches

def collars(p, spec, m, fonts):
    """A round metal plate around a footswitch, with a dark opening and two words. at: x, y and the words."""
    metal, z = brushed((0.80, 0.79, 0.76), 0.34, 0.12), p["z"]
    ink = parts.paint(p["ink"], 0.5)
    for x, y, far, near in p["at"]:
        root = scene.empty("Collar", (x, y, TOP + z))
        disc("Plate", scene.rounded([(p["r"], -0.05), (p["r"], 0.05), (0.0, 0.05)], 0.03), metal, root)
        w = p["opening"] / 2
        flat("Opening", ink, [ring((x - w, y - w, x + w, y + w), [0.32] * 4)], z + 0.054)
        for text, dy in ((far, 1), (near, -1)):
            heads.write(text, fonts["plain"], p["size"], x, y + dy * p["word"], ink, 1.02, z=TOP + z + 0.056)


def make_power(m, s, on):
    """A high black rocker with a white dot on its lower half."""
    root = heads.make_rocker(m, s["x"], s["y"], on, False)
    root.scale = (s["size"][0] / 1.15, s["size"][1] / 1.62, 1.0)
    disc("Dot", [(0.075, 0.0), (0.0, 0.01)], m["white"], None, s["x"], s["y"] - 0.17 * s["size"][1]).location.z = TOP + (0.165 if on else 0.285)
    return root


def make_sunk_led(m, s, on):
    """A red light in a metal ring, on the painted part of the box."""
    root = parts.make_led(m, s["x"], s["y"], s["r"], on, s.get("color", (1.0, 0.018, 0.010)))
    root.location.z += s["z"]
    return root


SHAPES = {"console": console}
PARTS = {"collars": collars}
SWITCHES = {"power": make_power, "sunk led": make_sunk_led}
