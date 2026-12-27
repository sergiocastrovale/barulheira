"""A wah whose box and treadle have cut corners, as JEN built them in Italy around 1970: black wrinkle paint below, and above it
ground aluminium with a ribbed mat from end to end. boxes.py calls this. treadle.py turns the treadle.
"""

import math

import bmesh
import bpy

import scene
import treadle
from boxes import smooth
from casting import bare
from heads import block, loft
from scene import TOP, material, rgba


def cut(box, corner, inset=0.0):
    """A rectangle without its corners."""
    left, bottom, right, top = box[0] + inset, box[1] + inset, box[2] - inset, box[3] - inset
    c = corner - 0.586 * inset
    return [(right, top - c), (right - c, top), (left + c, top), (left, top - c), (left, bottom + c), (left + c, bottom), (right - c, bottom), (right, bottom + c)]


def wedge(spec, m):
    """high: at its near end and at its far one. lean: how much narrower it is above."""
    b = spec["base"]
    near, far = b["high"]
    y1, y2 = b["box"][1], b["box"][3]
    top = lambda y: near + (far - near) * (y - y1) / (y2 - y1)
    bm = bmesh.new()
    for inset, height in ((0.0, lambda y: 0.10), (0.0, lambda y: 0.45), (b["lean"], top)):
        for x, y in cut(b["box"], b["corner"], inset):
            bm.verts.new((x, y, height(y)))
    bmesh.ops.convex_hull(bm, input=bm.verts)
    bmesh.ops.dissolve_limit(bm, angle_limit=math.radians(1.0), verts=bm.verts, edges=bm.edges)
    bmesh.ops.bevel(bm, geom=list(bm.edges), offset=b["soft"], offset_type="OFFSET", segments=5, profile=0.5, affect="EDGES", clamp_overlap=True)
    bmesh.ops.recalc_face_normals(bm, faces=bm.faces)
    mesh = bpy.data.meshes.new("Base")
    bm.to_mesh(mesh)
    bm.free()
    mesh.shade_smooth()
    smooth(scene.add_object("Base", mesh, treadle.wrinkle(b["color"])))


def foot(spec, m, fonts):
    """Returns the empty that the whole treadle hangs on."""
    t = spec["treadle"]
    root = scene.empty("Treadle", (0, 0, 0))
    long, half, soft, deep, edge = t["length"] / 2, t["width"] / 2, t["soft"], t["deep"], t["edge"]
    box = (-half, -long, half, long)
    body = [(cut(box, t["corner"], -0.03), TOP - deep), (cut(box, t["corner"]), TOP - soft)]
    body += [(cut(box, t["corner"], soft * (1 - math.cos(math.radians(a)))), TOP - soft + soft * math.sin(math.radians(a))) for a in range(15, 91, 15)]
    loft("Casting", bare(t["color"]), body, parent=root)

    inner, corner = [box[0] + edge, box[1] + edge, box[2] - edge, box[3] - edge], t["corner"] - 0.30 * edge
    dark = material("Gap", Base_Color=rgba((0.004, 0.004, 0.004)), Roughness=0.8)[0]
    loft("Seat", dark, [(cut(inner, corner, -0.04), TOP - 0.1), (cut(inner, corner, -0.04), TOP + 0.003)], parent=root)
    rubber = treadle.moulded(t["rubber"])
    loft("Mat", rubber, [(cut(inner, corner), TOP - 0.1), (cut(inner, corner), TOP + 0.030)], parent=root)
    pitch = (inner[2] - inner[0]) / t["ribs"]
    for i in range(t["ribs"]):
        x = inner[0] + (i + 0.5) * pitch
        end = max(0.0, corner - (inner[2] - abs(x) - 0.32 * pitch)) + 0.03
        block("Rib", rubber, (x - 0.30 * pitch, inner[1] + end, x + 0.30 * pitch, inner[3] - end), TOP + 0.02, TOP + 0.13, 0.01, 0.035, root)
    return root


SHAPES = {"bevelled": wedge}
