"""A round pedal, like a shallow bowl upside down, with a flat step for the jacks at its far edge and a ribbed rubber
sector under the foot. boxes.py calls this. Heights are measured from TOP, the height that the knobs stand at.
"""

import math

import bmesh
import bpy

import scene
from boxes import Nodes, cast_metal, patches, rubber
from heads import disc, write
from parts import paint
from scene import TOP, material, rgba


def height(b, x, y):
    """Of the surface. b: the "body" of the spec, with "bulge" (radius of the sphere it is cut from), "deck" (distance of
    the knobs from the middle, where the height is 0) and "step" (half its angle in degrees, and where it begins)."""
    r = min(math.hypot(x, y), b["radius"])
    top = lambda d: math.sqrt(b["bulge"] ** 2 - d ** 2) - math.sqrt(b["bulge"] ** 2 - b["deck"] ** 2)
    z = top(r)
    if y > 0 and "step" in b:
        half, start = b["step"]
        beside = (math.radians(half) - abs(math.atan2(x, y))) * r / 0.16       # its side walls are steep, not upright
        z = max(z, z + (top(start) - z) * min(1.0, max(0.0, 0.5 + beside)))
    return z


def hammered(b, surface=height):
    """Hammertone paint: metallic, with dimples that run into each other, dark in the valleys, and chipped at the edges."""
    mat, tree, shader = material("Hammered", Metallic=0.45, Roughness=0.40, Coat_Weight=0.35, Coat_Roughness=0.16, Specular_IOR_Level=0.5)
    n, color = Nodes(tree), b["color"]
    coords, wobble, scatter, cells = (tree.nodes.new(kind) for kind in ("ShaderNodeTexCoord", "ShaderNodeTexNoise", "ShaderNodeVectorMath", "ShaderNodeTexVoronoi"))
    wobble.inputs["Scale"].default_value, wobble.inputs["Detail"].default_value = 2.6, 3.0
    scatter.operation = "MULTIPLY_ADD"
    scatter.inputs[1].default_value = (0.42, 0.42, 0.42)
    cells.feature = "SMOOTH_F1"
    cells.inputs["Scale"].default_value, cells.inputs["Smoothness"].default_value = b.get("dimples", 5.6), 0.35
    tree.links.new(coords.outputs["Object"], wobble.inputs["Vector"])
    tree.links.new(wobble.outputs["Color"], scatter.inputs[0])
    tree.links.new(coords.outputs["Object"], scatter.inputs[2])
    tree.links.new(scatter.outputs[0], cells.inputs["Vector"])
    hill = n.math("SUBTRACT", 1.0, n.math("MULTIPLY", cells.outputs["Distance"], 1.25), True)
    hill = n.math("ADD", n.math("MULTIPLY", hill, 0.75), n.math("MULTIPLY", n.noise(1.6, 3.0), 0.45))
    paint = n.blend(n.math("MULTIPLY", n.math("SUBTRACT", hill, 0.30), 1.9, True), [b.get("dark", 0.55) * c for c in color], [min(1.0, b.get("light", 1.25) * c + 0.01) for c in color])
    relief = n.bump(hill, b.get("relief", 0.60), 0.035)
    wear = b.get("wear", 0.3)
    spots = n.math("ADD", n.math("MULTIPLY", n.rim(), 0.30), n.math("ADD", n.math("MULTIPLY", n.noise(1.1, 2.0, shift=b.get("seed", 0.0)), 0.55), n.math("MULTIPLY", n.noise(5.0, 5.0), 0.45)))
    spots = patches(n, spots, b.get("patches", []), lambda x, y: surface(b, x, y))
    worn = n.math("MULTIPLY", n.math("SUBTRACT", spots, 0.84 - 0.12 * wear), 70.0, True)
    n.links.new(n.blend(worn, paint, b.get("under", (0.40, 0.385, 0.37))), shader.inputs["Base Color"])
    n.links.new(n.bump(worn, 0.5, 0.02, relief, True), shader.inputs["Normal"])
    n.links.new(n.math("ADD", 0.40, n.math("MULTIPLY", worn, 0.12)), shader.inputs["Roughness"])
    return mat


def solid(name, columns, mat, closed):
    """Skin over columns of points, each from the middle outwards or from one end to the other."""
    bm = bmesh.new()
    rows = [[bm.verts.new(p) for p in column] for column in columns]
    for a, b in zip(rows, rows[1:] + rows[:1] if closed else rows[1:]):
        for i in range(len(a) - 1):
            bm.faces.new((a[i], a[i + 1], b[i + 1], b[i]))
    bmesh.ops.remove_doubles(bm, verts=bm.verts, dist=1e-5)
    bmesh.ops.recalc_face_normals(bm, faces=bm.faces)
    mesh = bpy.data.meshes.new(name)
    bm.to_mesh(mesh)
    bm.free()
    mesh.shade_smooth()
    ob = scene.add_object(name, mesh, mat)
    with bpy.context.temp_override(object=ob, active_object=ob, selected_objects=[ob], selected_editable_objects=[ob]):
        bpy.ops.object.shade_smooth_by_angle(angle=math.radians(40))
    return ob


def round_box(spec, m):
    b = spec["body"]
    radius, soft, columns = b["radius"], b.get("soft", 0.30), []
    for k in range(1440):
        a = 2 * math.pi * k / 1440
        s, c = math.sin(a), math.cos(a)
        at = lambda r: height(b, r * s, r * c)
        end = radius - soft
        slope = math.atan2(at(end - 0.1) - at(end), 0.1)               # the round edge goes on where the bowl ends
        end = radius - soft + soft * math.sin(slope)
        points = [(r * s, r * c, TOP + at(r)) for r in [end * i / 130 for i in range(131)]]
        middle = at(end) - soft * math.cos(slope)
        for i in range(1, 13):
            t = slope + (math.pi / 2 - slope) * i / 12
            r = radius - soft + soft * math.sin(t)
            points.append((r * s, r * c, TOP + middle + soft * math.cos(t)))
        columns.append(points + [(radius * s, radius * c, TOP - b["base"])])
    solid("Box", columns, hammered(b), True)


def drape(ob, b, lift):
    """Lays something flat onto the bowl."""
    bpy.context.view_layer.update()
    mesh = bpy.data.meshes.new_from_object(ob.evaluated_get(bpy.context.evaluated_depsgraph_get()))
    mesh.transform(ob.matrix_world)
    bm = bmesh.new()
    bm.from_mesh(mesh)
    bmesh.ops.triangulate(bm, faces=bm.faces)
    for _ in range(4):
        long = [e for e in bm.edges if e.calc_length() > 0.22]
        if not long:
            break
        bmesh.ops.subdivide_edges(bm, edges=long, cuts=1)
        bmesh.ops.triangulate(bm, faces=bm.faces)
    for v in bm.verts:
        v.co.z = TOP + height(b, v.co.x, v.co.y) + lift
    bm.to_mesh(mesh)
    bm.free()
    bpy.data.objects.remove(ob)
    return mesh


def arcs(p, spec, m, fonts):
    """Words along circles: [text, x and y of the middle of the circle, radius, degrees of the middle of the word from the top,
    size, more]. A negative radius: they stand on the inside, at the bottom of the circle."""
    b = spec["body"]
    for text, cx, cy, radius, degrees, size, more in p["words"]:
        mat = paint(more["color"]) if "color" in more else m["print"]
        ob = write(text, fonts[more.get("font", "plain")], size, 0, 0, None, more.get("spacing", 1.04))
        ob.scale.x, ob.data.offset, ob.data.shear, ob.data.extrude = more.get("stretch", 1.0), more.get("bold", 0.0), more.get("slant", 0.0), 0.0
        mesh = drape(ob, b, 0.0)
        for v in mesh.vertices:
            a = v.co.x / abs(radius) + math.radians(degrees)
            r = radius + v.co.y if radius > 0 else -radius - v.co.y
            x, y = cx + r * math.sin(a), cy + (r if radius > 0 else -r) * math.cos(a)
            v.co = (x, y, TOP + height(b, x, y) + p.get("z", 0.02))
        scene.add_object(text, mesh, mat)


def band(b, name, mat, middle, radius, wide, half, lift):
    """A strip along the bottom of a circle, with round ends."""
    columns, steps = [], 80
    reach = math.radians(half) * radius
    for i in range(steps + 1):
        along = -reach + 2 * reach * i / steps
        beyond = max(0.0, abs(along) - (reach - wide / 2))
        w = math.sqrt(max(0.0, (wide / 2) ** 2 - beyond ** 2))
        a = along / radius
        columns.append([(x, y, TOP + height(b, x, y) + lift) for r in (radius - w + 2 * w * j / 6 for j in range(7)) for x, y in [(middle[0] + r * math.sin(a), middle[1] - r * math.cos(a))]])
    return solid(name, columns, mat, False)


def foot_rubber(p, spec, m, fonts):
    """Ribs from top to bottom inside of an outline: a round tip, two straight sides, and an arc at the bottom. A strip of the
    painted metal shows through a slot in it, with the maker's name."""
    b, black = spec["body"], rubber(p.get("color", (0.014, 0.014, 0.016)), 0.42, 40.0)
    pitch, thick = p["pitch"], p["thick"]
    (tip_y, tip_r), (low_x, low_y), (deep_y, deep_r) = p["tip"], p["corner"], p["bottom"]
    slot = p["slot"]
    centre = (0.0, tip_y - tip_r)

    # The side touches the round tip: from there it goes straight to the corner.
    dx, dy = low_x - centre[0], low_y - centre[1]
    far, toward = math.hypot(dx, dy), math.atan2(dy, dx)
    touch = toward + math.acos(tip_r / far)
    tx, ty = centre[0] + tip_r * math.cos(touch), centre[1] + tip_r * math.sin(touch)

    def limits(x):
        x = abs(x)
        top = centre[1] + math.sqrt(tip_r ** 2 - x ** 2) if x < tx else ty + (low_y - ty) * (x - tx) / (low_x - tx)
        return deep_y + deep_r - math.sqrt(deep_r ** 2 - x ** 2), top

    def hole(x):
        """Where the slot is at this x. Beyond its ends it has no height."""
        sx, sy = slot["middle"]
        reach = math.radians(slot["half"]) * slot["radius"]
        inner, outer = slot["radius"] - slot["wide"] / 2, slot["radius"] + slot["wide"] / 2
        x = min(max(x, sx - outer * math.sin(reach / slot["radius"])), sx + outer * math.sin(reach / slot["radius"]))
        low, high = sy - math.sqrt(outer ** 2 - (x - sx) ** 2), sy - math.sqrt(inner ** 2 - (x - sx) ** 2)
        end = 1.0 - min(1.0, max(0.0, (outer * math.sin(reach / slot["radius"]) - abs(x - sx)) / (0.7 * slot["wide"])))
        shrink = 0.5 * (high - low) * (1 - math.sqrt(1 - end ** 2))
        return low + shrink, high - shrink

    def rib(x, low, high):
        """low and high are functions of x, so that the ends follow the outline."""
        across = [(-0.5, -0.17), (-0.47, -0.03), (-0.36, 0.025), (-0.18, 0.045), (0.0, 0.05), (0.18, 0.045), (0.36, 0.025), (0.47, -0.03), (0.5, -0.17)]
        rows = max(2, math.ceil((high(x) - low(x)) / 0.2))
        columns = []
        for k in range(rows + 3):
            share, end = min(max(k - 1, 0), rows) / rows, k in (0, rows + 2)
            points = []
            for w, z in across:
                px = x + pitch * w
                y = low(px) + (high(px) - low(px)) * share
                points.append((px, y, TOP + height(b, px, y) + (0.0 if end else thick + z)))
            columns.append(points)
        solid("Rib", columns, black, False)

    count = math.floor(low_x / pitch - 0.5)
    for i in range(-count, count + 1):
        x = i * pitch
        low, high = lambda v: limits(v)[0], lambda v: limits(v)[1]
        if max(hole(x + side * pitch / 2)[1] - hole(x + side * pitch / 2)[0] for side in (-1, 1)) > 0.02:
            rib(x, low, lambda v: hole(v)[0])
            rib(x, lambda v: hole(v)[1], high)
        else:
            rib(x, low, high)

    band(b, "Slot", paint(slot["color"], 0.4), slot["middle"], slot["radius"], slot["wide"] + 0.16, slot["half"] + 1.5, 0.012)
    arcs({"words": [[slot["text"], *slot["middle"], -(slot["radius"] + slot.get("dy", 0.0)), 0.0, slot["size"], {"color": [0.01, 0.01, 0.01], **slot.get("more", {})}]], "z": 0.02}, spec, m, fonts)


def make_stomp(m, s, down):
    """A metal button on a black shaft, in a threaded bushing. z: of the surface it is mounted in. ring: a milled nut around it,
    which holds it from above. bushing: its color. worn: what shows on the button where feet have rubbed it."""
    root, r = scene.empty("Foot", (s["x"], s["y"], TOP + s.get("z", 0.0))), s["r"]
    brass, steel = cast_metal(s.get("bushing", (0.60, 0.50, 0.30)), 0.34), cast_metal(s.get("color", (0.62, 0.62, 0.63)), 0.34, 14.0, 0.05)
    rise = s.get("rise", 0.95) - (0.28 if down else 0.0)
    disc("Hole", [(1.42 * r, 0.02), (0.0, 0.02)], m["hole"], root)
    if "ring" in s:
        disc("Ring", scene.rounded([(s["ring"] * r, 0.0), (s["ring"] * r, 0.13), (0.98 * r, 0.13)], 0.03), steel, root, shape=lambda a, i: 1.0 - 0.018 * (0.5 + 0.5 * math.cos(72 * a)) * (i < 6), segments=864)
    disc("Bushing", scene.rounded([(1.22 * r, 0.0), (1.22 * r, 0.34), (0.98 * r, 0.34), (0.98 * r, 0.0)], 0.03), brass, root)
    disc("Shaft", [(0.80 * r, 0.05), (0.80 * r, rise), (0.0, rise)], m["black"], root)
    disc("Button", scene.rounded([(0.95 * r, rise - 0.02), (r, rise + 0.03), (r, rise + 0.36), (0.0, rise + 0.36)], s.get("round", 0.045)), brass if "worn" in s else steel, root)
    if "worn" in s:
        disc("Worn", [(0.70 * r, rise + 0.361), (0.66 * r, rise + 0.366), (0.0, rise + 0.366)], cast_metal(s["worn"], 0.42, 14.0, 0.05), root)
    return root


SHAPES = {"round": round_box}
PARTS = {"arcs": arcs, "foot_rubber": foot_rubber}
SWITCHES = {"stomp": make_stomp}
