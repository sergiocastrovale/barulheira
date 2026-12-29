"""Amp heads that look like a certain make, seen straight from the front. amp.py calls build().

Everything stands on the panel as in scene.py: x goes right, y up, z towards the player. Two pictures come out: one with
everything switched off, and one with everything switched on, from which assemble.py cuts the pictures of the switches.
"""

import math
import os

import bmesh
import bpy
import numpy as np
from mathutils import Matrix, Vector

import geometry as geo
import scene
from scene import TOP, material, rgba

FONTS = os.path.join(scene.HERE, "fonts")
DENSITY = geo.PX_PER_CM * geo.OVERSAMPLE     # of the drawn cloth, in pixels per centimetre


# ---------------------------------------------------------------- meshes

def ring(box, radii, inset=0.0, steps=14):
    """Outline of a rectangle (left, bottom, right, top) with its own radius for each corner: top right, top left, bottom
    left, bottom right. Counterclockwise. Further inside the corners get tighter."""
    left, bottom, right, top = box
    left, bottom, right, top = left + inset, bottom + inset, right - inset, top - inset
    points = []
    for (x, y, sx, sy, start), radius in zip(((right, top, 1, 1, 0), (left, top, -1, 1, 90), (left, bottom, -1, -1, 180), (right, bottom, 1, -1, 270)), radii):
        r = max(radius - inset, 0.004)
        for i in range(steps + 1):
            a = math.radians(start + 90 * i / steps)
            points.append((x - sx * r + r * math.cos(a), y - sy * r + r * math.sin(a)))
    return points


def loft(name, mat, rings, cap=True, parent=None, smooth=35):
    """Skin over a list of (outline, height). The last one is closed."""
    bm = bmesh.new()
    made = [[bm.verts.new((x, y, z)) for x, y in points] for points, z in rings]
    for low, high in zip(made, made[1:]):
        for i in range(len(low)):
            j = (i + 1) % len(low)
            bm.faces.new((low[i], low[j], high[j], high[i]))
    if cap:
        bm.faces.new(made[-1])
    bmesh.ops.recalc_face_normals(bm, faces=bm.faces)
    mesh = bpy.data.meshes.new(name)
    bm.to_mesh(mesh)
    bm.free()
    mesh.shade_smooth()
    ob = scene.add_object(name, mesh, mat, parent)
    with bpy.context.temp_override(object=ob, active_object=ob, selected_objects=[ob], selected_editable_objects=[ob]):
        bpy.ops.object.shade_smooth_by_angle(angle=math.radians(smooth))
    return ob


def edge(box, radii, bottom, top, soft, inset=0.0):
    """Outlines of a block with a round upper edge."""
    turn = [math.radians(a) for a in range(0, 91, 10)]
    return [(ring(box, radii, inset), bottom)] + [(ring(box, radii, inset + soft * (1 - math.cos(a))), top - soft + soft * math.sin(a)) for a in turn]


def block(name, mat, box, bottom, top, radius=0.03, soft=0.03, parent=None):
    return loft(name, mat, edge(box, [radius] * 4, bottom, top, soft), parent=parent)


def around(x, y, width, height):
    return (x - width / 2, y - height / 2, x + width / 2, y + height / 2)


def disc(name, profile, mat, parent, x=0.0, y=0.0, shape=None, segments=96):
    ob = scene.lathe(name, profile, mat, parent, segments, shape)
    ob.location.x, ob.location.y = x, y
    return ob


def hexagon(angle, _):
    return math.cos(math.pi / 6) / math.cos((angle % (math.pi / 3)) - math.pi / 6)


def tube(name, mat, points, radius, smooth=False, parent=None):
    """A round wire through these points."""
    curve = bpy.data.curves.new(name, "CURVE")
    curve.dimensions = "3D"
    curve.bevel_depth = radius
    curve.bevel_resolution = 6
    curve.use_fill_caps = True
    line = curve.splines.new("NURBS" if smooth else "POLY")
    line.points.add(len(points) - 1)
    for point, place in zip(line.points, points):
        point.co = (*place, 1.0)
    line.use_endpoint_u = True
    curve.resolution_u = 16
    curve.materials.append(mat)
    return scene.add_object(name, curve, None, parent)


def flat(name, mat, shapes, height=0.004):
    """Print: filled shapes, each a list of corners."""
    bm = bmesh.new()
    for corners in shapes:
        bm.faces.new([bm.verts.new((x, y, TOP + height)) for x, y in corners])
    bmesh.ops.recalc_face_normals(bm, faces=bm.faces)
    mesh = bpy.data.meshes.new(name)
    bm.to_mesh(mesh)
    bm.free()
    return scene.add_object(name, mesh, mat)


def line(x1, y1, x2, y2, width):
    d = Vector((x2 - x1, y2 - y1)).normalized() * width / 2
    n = Vector((-d.y, d.x))
    return [(x1 - n.x, y1 - n.y), (x2 - n.x, y2 - n.y), (x2 + n.x, y2 + n.y), (x1 + n.x, y1 + n.y)]


# ---------------------------------------------------------------- materials

def suede(color):
    """Rough leather. It is lighter where it was brushed the other way."""
    mat, tree, shader = material("Suede", Roughness=0.95, Specular_IOR_Level=0.10, Sheen_Weight=0.35, Sheen_Roughness=0.5)
    coords, add, fibres = (tree.nodes.new(kind) for kind in ("ShaderNodeTexCoord", "ShaderNodeMath", "ShaderNodeBump"))
    add.operation, last = "ADD", None
    for scale, share, socket in ((0.9, 0.55, 0), (26.0, 0.45, 1)):
        noise, part = tree.nodes.new("ShaderNodeTexNoise"), tree.nodes.new("ShaderNodeMath")
        noise.inputs["Scale"].default_value, noise.inputs["Detail"].default_value = scale, 5.0
        part.operation, part.inputs[1].default_value = "MULTIPLY", share
        tree.links.new(coords.outputs["Object"], noise.inputs["Vector"])
        tree.links.new(noise.outputs[0], part.inputs[0])
        tree.links.new(part.outputs[0], add.inputs[socket])
        last = noise
    ramp = tree.nodes.new("ShaderNodeValToRGB")
    ramp.color_ramp.elements[0].position, ramp.color_ramp.elements[1].position = 0.36, 0.64
    ramp.color_ramp.elements[0].color, ramp.color_ramp.elements[1].color = (rgba([k * c for c in color]) for k in (0.78, 1.16))
    tree.links.new(add.outputs[0], ramp.inputs[0])
    tree.links.new(ramp.outputs[0], shader.inputs["Base Color"])
    fibres.inputs["Strength"].default_value, fibres.inputs["Distance"].default_value = 0.6, 0.02
    tree.links.new(last.outputs[0], fibres.inputs["Height"])
    tree.links.new(fibres.outputs["Normal"], shader.inputs["Normal"])
    return mat


def vinyl(color, scale, strength, warp_by=0.16, gloss=0.40):
    """Leather cloth: wrinkles between soft cells of uneven size."""
    mat, tree, shader = material("Vinyl", Base_Color=rgba(color), Roughness=gloss, Specular_IOR_Level=0.32, Coat_Weight=0.12, Coat_Roughness=0.25)
    nodes, links = tree.nodes, tree.links
    coords = nodes.new("ShaderNodeTexCoord")

    def noise(at, detail):
        node = nodes.new("ShaderNodeTexNoise")
        node.inputs["Scale"].default_value = at
        node.inputs["Detail"].default_value = detail
        links.new(coords.outputs["Object"], node.inputs["Vector"])
        return node

    bend = nodes.new("ShaderNodeMix")
    bend.data_type = "RGBA"
    next(s for s in bend.inputs if s.type == "VALUE").default_value = warp_by
    first, second = [s for s in bend.inputs if s.type == "RGBA"]
    links.new(coords.outputs["Object"], first)
    links.new(noise(scale * 0.45, 3.0).outputs["Color"], second)
    warped = next(s for s in bend.outputs if s.type == "RGBA")

    height = None
    for part, amount in ((1.0, 1.0), (2.3, 0.45)):
        cells = nodes.new("ShaderNodeTexVoronoi")
        cells.feature = "DISTANCE_TO_EDGE"
        cells.inputs["Scale"].default_value = scale * part
        links.new(warped, cells.inputs["Vector"])
        ramp = nodes.new("ShaderNodeMapRange")
        ramp.interpolation_type = "SMOOTHSTEP"
        ramp.inputs["From Max"].default_value = 0.20
        ramp.inputs["To Max"].default_value = amount
        links.new(cells.outputs["Distance"], ramp.inputs["Value"])
        if height is None:
            height = ramp.outputs[0]
        else:
            add = nodes.new("ShaderNodeMath")
            links.new(height, add.inputs[0])
            links.new(ramp.outputs[0], add.inputs[1])
            height = add.outputs[0]
    bump = nodes.new("ShaderNodeBump")
    bump.inputs["Strength"].default_value = strength
    bump.inputs["Distance"].default_value = 0.030
    links.new(height, bump.inputs["Height"])
    links.new(bump.outputs["Normal"], shader.inputs["Normal"])
    # The bottom of the wrinkles is dull and dark.
    shine = nodes.new("ShaderNodeMapRange")
    shine.inputs["From Max"].default_value = 1.45
    shine.inputs["To Min"].default_value = min(1.0, gloss + 0.35)
    shine.inputs["To Max"].default_value = gloss
    links.new(height, shine.inputs["Value"])
    links.new(shine.outputs[0], shader.inputs["Roughness"])
    return mat


def brushed(color, roughness=0.34, streaks=0.16):
    """Metal brushed from left to right."""
    mat, tree, shader = material("Panel", Base_Color=rgba(color), Metallic=1.0, Roughness=roughness)
    nodes, links = tree.nodes, tree.links
    coords = nodes.new("ShaderNodeTexCoord")
    stretch = nodes.new("ShaderNodeMapping")
    stretch.inputs["Scale"].default_value = (0.35, 42.0, 1.0)
    noise = nodes.new("ShaderNodeTexNoise")
    noise.inputs["Scale"].default_value = 1.7
    noise.inputs["Detail"].default_value = 8.0
    noise.inputs["Roughness"].default_value = 0.7
    links.new(coords.outputs["Object"], stretch.inputs[0])
    links.new(stretch.outputs[0], noise.inputs["Vector"])
    bump = nodes.new("ShaderNodeBump")
    bump.inputs["Strength"].default_value = streaks
    bump.inputs["Distance"].default_value = 0.01
    links.new(noise.outputs[0], bump.inputs["Height"])
    links.new(bump.outputs["Normal"], shader.inputs["Normal"])
    tint = nodes.new("ShaderNodeMix")
    tint.data_type = "RGBA"
    links.new(noise.outputs[0], next(s for s in tint.inputs if s.type == "VALUE"))
    for socket, k in zip([s for s in tint.inputs if s.type == "RGBA"], (0.80, 1.16)):
        socket.default_value = rgba([min(1.0, c * k) for c in color])
    links.new(next(s for s in tint.outputs if s.type == "RGBA"), shader.inputs["Base Color"])
    return mat


def smooth_noise(shape, cell, rng):
    """Slow random waves between -1 and 1. cell: their size in pixels, down and across."""
    rows, columns = (max(2, int(n / c) + 2) for n, c in zip(shape, cell))
    coarse = rng.uniform(-1, 1, (rows, columns))
    y, x = np.linspace(0, rows - 1.001, shape[0]), np.linspace(0, columns - 1.001, shape[1])
    y0, x0 = y.astype(int), x.astype(int)
    fy, fx = (3 * t ** 2 - 2 * t ** 3 for t in ((y - y0)[:, None], (x - x0)[None, :]))
    top = coarse[y0][:, x0] * (1 - fx) + coarse[y0][:, x0 + 1] * fx
    low = coarse[y0 + 1][:, x0] * (1 - fx) + coarse[y0 + 1][:, x0 + 1] * fx
    return top * (1 - fy) + low * fy


def black_weave(shape, rng):
    """Flat threads side by side, every second row half a thread further. Returns height and brightness."""
    y, x = np.mgrid[0:shape[0], 0:shape[1]].astype(float)
    y += 1.6 * smooth_noise(shape, (260, 420), rng)
    x += 1.6 * smooth_noise(shape, (300, 300), rng)
    tall, wide = 0.085 * DENSITY, 0.17 * DENSITY
    row = np.floor(y / tall)
    along = (x / wide + 0.5 * (row % 2)) % 1.0
    across = (y / tall) % 1.0
    thread = np.sin(np.pi * across) ** 0.7 * np.clip(np.sin(np.pi * along) * 1.7, 0, 1) ** 0.6
    which = (row * 7919 + np.floor(x / wide + 0.5 * (row % 2)) * 104729).astype(np.int64) % 4096
    shade = rng.uniform(0.75, 1.25, 4096)[which]
    return thread, (0.10 + 0.90 * thread) * shade


def silver_weave(shape, rng):
    """Rows of tinsel, a bright one after two dull ones, over black threads that come through in groups."""
    y, x = np.mgrid[0:shape[0], 0:shape[1]].astype(float)
    y += 1.8 * smooth_noise(shape, (90, 340), rng) + 0.7 * smooth_noise(shape, (12, 60), rng)
    x += 2.2 * smooth_noise(shape, (300, 60), rng)
    tall, wide = 0.27 * DENSITY, 0.31 * DENSITY
    row, column = np.floor(y / tall).astype(np.int64), np.floor(x / wide).astype(np.int64)
    across, along = (y / tall) % 1.0, (x / wide) % 1.0
    tinsel = np.exp(-((across - 0.20) / 0.085) ** 2)                 # the bright thread
    dull = np.exp(-((across - 0.47) / 0.11) ** 2)
    gap = np.exp(-((across - 0.76) / 0.12) ** 2)
    dash = np.clip(np.sin(np.pi * np.clip((along - 0.06) / 0.80, 0, 1)) * 2.6, 0, 1)
    fine = 0.5 + 0.5 * np.sin(2 * np.pi * x / (0.045 * DENSITY))
    glint = rng.uniform(0.62, 1.18, 65536)[(row * 7919 + (x / 9).astype(np.int64) * 31) % 65536]
    level = rng.uniform(0.82, 1.12, 4096)[row % 4096]
    bright = 0.40 + 0.62 * tinsel * glint * level + 0.12 * dull - 0.36 * gap * dash * (0.75 + 0.25 * fine) - 0.10 * fine * (1 - tinsel)
    post = np.exp(-((along - 0.95) / 0.05) ** 2)
    bright += 0.10 * post * (0.4 + rng.uniform(0, 1, 4096)[column % 4096])
    return np.clip(0.4 + 0.6 * tinsel + 0.3 * dull - 0.5 * gap * dash, 0, 1), np.clip(bright, 0.03, 1.15)


def aged_weave(shape, rng, cell=(0.29, 0.44), colors=((0.225, 0.137, 0.064), (0.020, 0.012, 0.007), (0.54, 0.43, 0.265)), glitter=0.45):
    """The same kind of cloth when tinsel and threads have turned brown: a net of bright threads, and a dark comb in each of its cells."""
    y, x = np.mgrid[0:shape[0], 0:shape[1]].astype(float)
    y += 1.6 * smooth_noise(shape, (90, 340), rng) + 0.6 * smooth_noise(shape, (12, 50), rng)
    x += 1.8 * smooth_noise(shape, (300, 60), rng)
    tall, wide = (size * DENSITY for size in cell)
    row, column = np.floor(y / tall).astype(np.int64), np.floor(x / wide).astype(np.int64)
    across, along = (y / tall) % 1.0, (x / wide) % 1.0
    piece = rng.uniform(0.72, 1.15, 65536)
    level = np.maximum(np.exp(-((across - 0.10) / 0.085) ** 2) * piece[(row * 7919 + column * 31) % 65536],
                       0.80 * np.exp(-((along - 0.95) / 0.040) ** 2) * piece[(column * 6151 + (row // 2) * 17) % 65536])
    glint = (rng.uniform(0, 1, 65536)[(row * 7919 + (x / 7).astype(np.int64) * 31) % 65536] > 0.965) * np.exp(-((across - 0.10) / 0.06) ** 2)
    dash = np.clip(np.sin(np.pi * np.clip((along - 0.06) / 0.82, 0, 1)) * 2.6, 0, 1) * np.clip(1.25 * np.exp(-((across - 0.57) / 0.25) ** 4), 0, 1)
    comb = 0.5 + 0.5 * np.sin(2 * np.pi * x / (wide / 11))
    dark = dash * (0.62 + 0.38 * comb)
    stain = 1.0 + 0.16 * smooth_noise(shape, (400, 700), rng)
    ground, shade, thread = (np.array(c) for c in colors)
    color = ground * (0.86 + 0.14 * comb)[..., None]
    color = color + (shade - color) * dark[..., None]
    color = color + (thread - color) * np.clip(level, 0, 1)[..., None]
    return np.clip(0.45 + 0.55 * level - 0.4 * dark, 0, 1), np.clip(color * stain[..., None] + glitter * glint[..., None], 0.004, 1.0)


def plum_weave(shape, rng):
    """The same net in black and dark plum, fine and dull, as on blonde amps of the nineties."""
    return aged_weave(shape, rng, (0.21, 0.27), ((0.034, 0.016, 0.024), (0.006, 0.004, 0.006), (0.105, 0.060, 0.080)), 0.10)


def slate_weave(shape, rng):
    """That of the late eighties: a tight net of grey threads over black ones, without tinsel."""
    return aged_weave(shape, rng, (0.20, 0.26), ((0.100, 0.102, 0.110), (0.012, 0.012, 0.014), (0.300, 0.305, 0.320)), 0.0)


WEAVES = {"black": black_weave, "silver": silver_weave, "aged": aged_weave, "plum": plum_weave, "slate": slate_weave}


def cloth(kind, color, box, roughness=0.85):
    """Grille cloth, drawn thread by thread at the size of the picture."""
    left, bottom, right, top = box
    shape = (round((top - bottom) * DENSITY), round((right - left) * DENSITY))
    height, bright = WEAVES[kind](shape, np.random.default_rng(5))
    pixels = np.ones((*shape, 4), np.float32)
    pixels[..., :3] = np.clip((bright if bright.ndim == 3 else bright[..., None]) * np.array(color), 0, 1)
    pixels[..., 3] = height
    image = bpy.data.images.new("Cloth", shape[1], shape[0], alpha=True, float_buffer=True)
    image.colorspace_settings.name = "Non-Color"
    image.alpha_mode = "CHANNEL_PACKED"
    image.pixels.foreach_set(pixels.ravel())
    image.update()

    mat, tree, shader = material("Cloth", Roughness=roughness, Specular_IOR_Level=0.25)
    coords = tree.nodes.new("ShaderNodeTexCoord")
    place = tree.nodes.new("ShaderNodeMapping")
    place.inputs["Location"].default_value = (-left / (right - left), -bottom / (top - bottom), 0)
    place.inputs["Scale"].default_value = (1 / (right - left), 1 / (top - bottom), 1)
    picture = tree.nodes.new("ShaderNodeTexImage")
    picture.image = image
    picture.extension = "EXTEND"
    bump = tree.nodes.new("ShaderNodeBump")
    bump.inputs["Strength"].default_value = 0.55
    bump.inputs["Distance"].default_value = 0.02
    tree.links.new(coords.outputs["Object"], place.inputs[0])
    tree.links.new(place.outputs[0], picture.inputs["Vector"])
    tree.links.new(picture.outputs["Color"], shader.inputs["Base Color"])
    tree.links.new(picture.outputs["Alpha"], bump.inputs["Height"])
    tree.links.new(bump.outputs["Normal"], shader.inputs["Normal"])
    flat("Cloth", mat, [[(left, bottom), (right, bottom), (right, top), (left, top)]], -0.06)
    return mat


def spun(name, color, rays, still, roughness=0.30):
    """Turned metal, which shines in rays from its middle. They stay in place while the knob turns.
    rays: how bright it is on the way round, counterclockwise from the right. still: does not turn."""
    mat, tree, shader = material(name, Metallic=1.0, Roughness=roughness)
    coords = tree.nodes.new("ShaderNodeTexCoord")
    coords.object = still
    angle = tree.nodes.new("ShaderNodeTexGradient")
    angle.gradient_type = "RADIAL"
    ramp = tree.nodes.new("ShaderNodeValToRGB")
    elements = ramp.color_ramp.elements
    ramp.color_ramp.interpolation = "EASE"
    stops = [*rays, rays[0]]
    for i, bright in enumerate(stops):
        element = elements[0] if i == 0 else elements[-1] if i == len(stops) - 1 else elements.new(i / (len(stops) - 1))
        element.color = rgba([min(1.0, c * bright) for c in color])
    tree.links.new(coords.outputs["Object"], angle.inputs[0])
    tree.links.new(angle.outputs[0], ramp.inputs[0])
    tree.links.new(ramp.outputs[0], shader.inputs["Base Color"])
    return mat


RAYS = (0.62, 0.95, 1.30, 0.80, 0.50, 0.78, 0.60, 0.92, 1.25, 0.75, 0.48, 0.80)


def make_materials(spec):
    m = {"print": material("Print", Base_Color=rgba(spec["print"]), Roughness=0.45)[0]}
    m["black"] = material("Black plastic", Base_Color=rgba((0.010, 0.010, 0.011)), Roughness=0.22, Coat_Weight=0.5, Coat_Roughness=0.10)[0]
    m["corner"] = material("Corner", Base_Color=rgba((0.007, 0.007, 0.008)), Roughness=0.16, Specular_IOR_Level=0.30)[0]
    m["dull"] = material("Dull plastic", Base_Color=rgba((0.012, 0.012, 0.013)), Roughness=0.45)[0]
    m["hole"] = material("Hole", Base_Color=rgba((0.002, 0.002, 0.002)), Roughness=0.9)[0]
    m["nickel"] = material("Nickel", Base_Color=rgba((0.74, 0.72, 0.69)), Metallic=1.0, Roughness=0.24)[0]
    m["bright"], tree, shader = material("Bright metal", Metallic=1.0, Roughness=0.17)
    coords, split, ramp = (tree.nodes.new(kind) for kind in ("ShaderNodeTexCoord", "ShaderNodeSeparateXYZ", "ShaderNodeValToRGB"))
    span = tree.nodes.new("ShaderNodeMapRange")
    span.inputs["From Min"].default_value, span.inputs["From Max"].default_value = -1.1, 1.0
    for at, grey in ((0.0, 0.50), (0.38, 0.86), (0.52, 0.44), (0.60, 0.58), (1.0, 0.92)):
        element = ramp.color_ramp.elements[0] if at == 0 else ramp.color_ramp.elements[-1] if at == 1 else ramp.color_ramp.elements.new(at)
        element.color = (grey, grey * 1.01, grey * 1.03, 1)
    tree.links.new(coords.outputs["Object"], split.inputs[0])
    tree.links.new(split.outputs[1], span.inputs["Value"])
    tree.links.new(span.outputs[0], ramp.inputs[0])
    tree.links.new(ramp.outputs[0], shader.inputs["Base Color"])
    m["chrome"] = material("Chrome", Base_Color=rgba((0.84, 0.85, 0.87)), Metallic=1.0, Roughness=0.10)[0]
    m["lever"] = material("Lever", Base_Color=rgba((0.80, 0.80, 0.81)), Metallic=0.75, Roughness=0.34)[0]
    m["brass"] = material("Brass", Base_Color=rgba((0.86, 0.62, 0.26)), Metallic=1.0, Roughness=0.24)[0]
    m["skirt"] = material("Skirt", Base_Color=rgba((0.013, 0.013, 0.014)), Roughness=0.33, Coat_Weight=0.25, Coat_Roughness=0.16)[0]
    m["fluted"] = material("Fluted", Base_Color=rgba(spec.get("knob_body", (0.013, 0.013, 0.014))), Roughness=0.32, Coat_Weight=0.3, Coat_Roughness=0.14)[0]
    m["white"] = material("White", Base_Color=rgba((0.88, 0.88, 0.86)), Roughness=0.4)[0]
    m["piping"] = material("Piping", Base_Color=rgba(spec.get("piping", (0.8, 0.8, 0.8))), Roughness=0.36, Coat_Weight=0.4)[0]
    m["paddle"] = material("Paddle", Base_Color=rgba((0.012, 0.012, 0.013)), Roughness=0.50, Specular_IOR_Level=0.35)[0]
    m["rocker"] = material("Dark rocker", Base_Color=rgba((0.10, 0.006, 0.006)), Roughness=0.42, Specular_IOR_Level=0.4)[0]
    m["red"] = material("Red lens", Base_Color=rgba((0.26, 0.010, 0.010)), Roughness=0.12, Coat_Weight=1.0, Coat_Roughness=0.04)[0]
    m["red lit"] = material("Red light", Base_Color=rgba((0.20, 0.004, 0.003)), Roughness=0.15, Specular_IOR_Level=0.35,
                            Emission_Color=rgba((1.0, 0.018, 0.010)), Emission_Strength=0.85)[0]
    return m


class Lettering:
    """Fonts by the names that the specs use."""

    FILES = {"narrow": os.path.join(scene.HERE, "..", "ui", "fonts", "BarlowCondensed-SemiBold.ttf"), "wide": "Jost-Bold.ttf", "slanted": "Arimo-MediumItalic.ttf",
             "round script": "Norican-Regular.ttf", "sharp script": "Yesteryear-Regular.ttf", "brush script": "KaushanScript-Regular.ttf",
             "plain": "Arimo-Bold.ttf", "sans": "Arimo-Medium.ttf", "heavy": "ArchivoBlack-Regular.ttf", "extended": "Michroma-Regular.ttf", "square": "Square-Black.ttf",
             "deco": "Deco-Bold.ttf", "old": "SortsMillGoudy-Regular.ttf", "soft": "Caprasimo-Regular.ttf", "sign script": "Damion-Regular.ttf", "tall": "MedulaOne-Regular.ttf",
             "rounded": "BrunoAce-Regular.ttf", "hand": "Mansalva-Regular.ttf", "light": "Jost-Regular.ttf", "copperplate": "PinyonScript-Regular.ttf",
             "bold script": "LeckerliOne-Regular.ttf", "wide serif": "GoblinOne-Regular.ttf", "block serif": "Bevan-Regular.ttf", "laranja": "Laranja.ttf", "amparo": "Amparo.ttf",
             "sign": "DDIN-Regular.ttf", "bold sign": "DDIN-Bold.ttf",
             "curled": "MysteryQuest-Regular.ttf", "fair": "Milonga-Regular.ttf", "cut": "Gugi-Regular.ttf", "stencil": "KeaniaOne-Regular.ttf",
             "round brush": "Pacifico-Regular.ttf", "friendly": "Nunito-ExtraBold.ttf", "humanist": "Cabin-Medium.ttf"}

    def __init__(self):
        self.loaded = {}

    def __getitem__(self, name):
        if name not in self.loaded:
            self.loaded[name] = bpy.data.fonts.load(os.path.join(FONTS, self.FILES[name]))
        return self.loaded[name]


def write(text, font, size, x, y, mat, spacing=1.0, align="CENTER", z=TOP + 0.004):
    """Printed letters."""
    curve = bpy.data.curves.new(text, "FONT")
    curve.body, curve.font, curve.size = text, font, size
    curve.space_character = spacing
    curve.align_x, curve.align_y = align, "CENTER"
    curve.extrude, curve.resolution_u = 0.002, 16
    ob = scene.add_object(text, curve, None)
    if mat:
        curve.materials.append(mat)
    ob.location = (x, y, z)
    return ob


def script(text, font, size, x, y, mat, z, depth, grow=0.0, spacing=1.0, turn=0.0, parent=None):
    """Joined letters with a round edge. grow: how far they reach over the outline of the font.

    Each stroke is a body of its own, because a font curve leaves holes where two of them overlap. A wire along the
    outline makes it round, and wider without any spikes."""
    root = scene.empty(text, (x, y, z))
    root.rotation_euler.z = math.radians(turn)
    root.parent = parent

    def outlines(body):
        ob = write(body, font, size, 0, 0, None, spacing)
        bpy.context.view_layer.update()
        curve = ob.evaluated_get(bpy.context.evaluated_depsgraph_get()).to_curve(bpy.context.evaluated_depsgraph_get())
        found = []
        for spline in curve.splines:
            # Sharp corners stay corners: straight pieces, short enough to look round.
            points, count = [], len(spline.bezier_points)
            for i in range(count):
                p, q = spline.bezier_points[i], spline.bezier_points[(i + 1) % count]
                for step in range(12):
                    t, u = step / 12, 1 - step / 12
                    points.append((u ** 3 * p.co + 3 * u * u * t * p.handle_right + 3 * u * t * t * q.handle_left + t ** 3 * q.co).xy)
            found.append([points[i] for i in range(len(points)) if (points[i] - points[i - 1]).length > 1e-5])
        bpy.data.objects.remove(ob)
        return found

    def area(points):
        return sum(p.x * q.y - q.x * p.y for p, q in zip(points, points[1:] + points[:1]))

    def contains(points, spot):
        crossings = sum((p.y > spot.y) != (q.y > spot.y) and spot.x < (q.x - p.x) * (spot.y - p.y) / (q.y - p.y) + p.x for p, q in zip(points, points[1:] + points[:1]))
        return crossings % 2 == 1

    # Holes run the other way round than strokes. The biggest shape is always a stroke.
    everything = outlines(text)
    way = area(max(everything, key=lambda points: abs(area(points))))
    holes = [points for points in everything if area(points) * way < 0]

    for i, stroke in enumerate(points for points in everything if area(points) * way > 0):
        for filled in (True, False):
            if not filled and grow <= 0:
                continue
            curve = bpy.data.curves.new("Stroke", "CURVE")
            curve.dimensions = "2D" if filled else "3D"
            for points in [stroke] + [hole for hole in holes if contains(stroke, hole[0])]:
                spline = curve.splines.new("POLY")
                spline.points.add(len(points) - 1)
                spline.points.foreach_set("co", [v for p in points for v in (p.x, p.y, 0.0, 1.0)])
                spline.use_cyclic_u = True
            if filled:
                curve.fill_mode, curve.extrude = "BOTH", depth
            else:
                curve.bevel_depth, curve.bevel_resolution = grow, 8
            curve.materials.append(mat)
            ob = scene.add_object("Stroke", curve, None, root)
            ob.location.z = 0.0015 * i          # two surfaces at the same height would shade each other
            if not filled:
                ob.scale.z = depth / grow
    return root


# ---------------------------------------------------------------- the cabinet

def make_cabinet(spec, mat):
    """The covered box around the front. The frame may be as wide as it wants on each side."""
    w, h, frame = spec["width"] / 2, spec["height"] / 2, spec["frame"]
    rim, corner, soft = TOP + spec["recess"], spec["corner"], spec["soft"]
    outer, inner = (-w, -h, w, h), opening(spec)
    deep = spec.get("deep", 1.6)
    rings = [(ring(outer, [corner] * 4, 0.04), rim - deep)] + edge(outer, [corner] * 4, rim - deep + 0.1, rim, soft)
    turn, lip = [math.radians(a) for a in range(0, 91, 10)], spec.get("lip", 0.10)
    hole = spec.get("hole_corner", 0.10)
    rings += [(ring(inner, [hole] * 4, -lip * (1 - math.sin(a))), rim - lip + lip * math.cos(a)) for a in turn]
    rings.append((ring(inner, [hole] * 4), TOP - 0.12))
    loft("Box", mat, rings, cap=False)


def opening(spec):
    left, bottom, right, top = spec["frame"]
    w, h = spec["width"] / 2, spec["height"] / 2
    return (left - w, bottom - h, w - right, h - top)


def make_plastic_corners(spec, m):
    """Black corners with a brass screw."""
    w, h, size, rise = spec["width"] / 2 + 0.05, spec["height"] / 2 + 0.05, spec["corner_size"], 0.13
    rim = TOP + spec["recess"]
    for sx in (-1, 1):
        for sy in (-1, 1):
            box = (min(sx * w, sx * (w - size[0])), min(sy * h, sy * (h - size[1])), max(sx * w, sx * (w - size[0])), max(sy * h, sy * (h - size[1])))
            radii = [0.10] * 4
            outer = {(1, 1): 0, (-1, 1): 1, (-1, -1): 2, (1, -1): 3}[sx, sy]
            radii[outer], radii[(outer + 2) % 4] = spec["corner"] + 0.05, 0.42
            soft = spec["soft"]
            turn = [math.radians(a) for a in range(0, 91, 6)]
            # Outside it follows the round edge of the box, on the box it ends in a thin edge. Both are as wide, so it looks domed.
            rings = [(ring(box, radii), rim - 1.4), (ring(box, radii), rim - soft)]
            rings += [(ring(box, radii, soft * (1 - math.cos(a))), rim + rise - (soft + rise) * (1 - math.sin(a))) for a in turn]
            loft("Corner", m["corner"], rings, smooth=60)
            x, y = sx * (w - 0.66 * size[0]), sy * (h - 0.66 * size[1])
            screw = scene.empty("Screw", (x, y, rim + rise))
            disc("Dish", [(0.21, 0.004), (0.17, 0.006), (0.0, 0.006)], m["dull"], screw)
            dome = [(0.165 * math.cos(math.radians(a)), 0.006 + 0.06 * math.sin(math.radians(a))) for a in range(0, 91, 10)]
            disc("Head", dome, m["brass"], screw)
            slot = block("Slot", m["hole"], around(0, 0, 0.27, 0.035), 0.03, 0.069, 0.01, 0.002, screw)
            slot.rotation_euler.z = math.radians(37 * sx + 60 * sy)


def make_metal_corners(spec, m):
    """Nickel corners at the bottom, rounded where they lie on the covering."""
    w, h, (wide, tall) = spec["width"] / 2 + 0.03, spec["height"] / 2 + 0.03, spec["corner_size"]
    rim, soft = TOP + spec["recess"], spec["soft"]
    for sx in (-1, 1):
        box = (min(sx * w, sx * (w - wide)), -h, max(sx * w, sx * (w - wide)), -h + tall)
        radii = [0.06] * 4
        outer = 2 if sx < 0 else 3
        radii[outer], radii[(outer + 2) % 4] = spec["corner"] + 0.03, 0.30
        rings = [(ring(box, radii), rim - 1.4), (ring(box, radii), rim - soft)]
        rings += [(ring(box, radii, soft * (1 - math.cos(math.radians(a)))), rim + 0.05 - (soft + 0.05) * (1 - math.sin(math.radians(a)))) for a in range(0, 91, 6)]
        loft("Corner", m["nickel"], rings, smooth=60)
        nail = scene.empty("Nail", (sx * (w - 0.62 * wide), -h + 0.66 * tall, rim + 0.05))
        disc("Head", [(0.10 * math.cos(math.radians(a)), 0.03 * math.sin(math.radians(a))) for a in range(0, 91, 15)], m["chrome"], nail)


# ---------------------------------------------------------------- controls

def make_capped_knob(m, x, y, r, color, turn=0.5):
    """A black fluted body with a metal cap and a line on it."""
    root, still = scene.empty("Knob", (x, y, TOP)), scene.empty("Still", (x, y, TOP))
    body = scene.rounded([(r, 0.03), (r, 0.30), (0.90 * r, 0.62), (0.5 * r, 0.62)], 0.05)
    top = len(body) - 6

    def grip(angle, i):
        return 1.0 - (0.085 if i < top else 0.0) * max(0.0, math.cos(13 * angle)) ** 2

    disc("Body", body + [(0.0, 0.62)], m["fluted"], root, shape=grip, segments=416)
    cap = 0.80 * r
    disc("Cap", scene.rounded([(cap, 0.58), (cap, 0.72), (cap - 0.02, 0.735), (0.0, 0.735)], 0.012), spun("Cap", color, RAYS, still), root)
    block("Line", m["hole"], around(0, 0.62 * cap, 0.105 * r, 0.50 * cap), 0.70, 0.742, 0.01, 0.002, root)
    block("Mark", m["white"], around(0, 0.955 * r, 0.05 * r, 0.10 * r), 0.30, 0.50, 0.005, 0.002, root)
    root.rotation_euler.z = math.radians(geo.KNOB_SWEEP * (0.5 - turn))
    return root


def make_skirted_knob(m, x, y, r, color, font, turn=0.5, first=1):
    """A skirt with numbers up to 10, and a silver middle, or a black one without a color. The number at the top counts."""
    root, still = scene.empty("Knob", (x, y, TOP)), scene.empty("Still", (x, y, TOP))
    neck, low, high = 0.56 * r, 0.10, 0.42
    skirt = scene.rounded([(r, 0.02), (r, low), (neck, high), (0.3 * r, high)], 0.03)
    disc("Skirt", skirt + [(0.0, high)], m["skirt"], root, segments=160)
    body = scene.rounded([(neck, high - 0.03), (0.52 * r, 1.0), (0.3 * r, 1.0)], 0.04)
    top = len(body) - 6
    disc("Body", body + [(0.0, 1.0)], m["skirt"], root, shape=lambda a, i: 1.0 - (0.055 if i < top else 0.0) * max(0.0, math.cos(12 * a)) ** 2, segments=384)
    cap = 0.40 * r
    dome = [(cap, 0.98)] + [(cap * math.cos(math.radians(a)), 1.02 + 0.05 * math.sin(math.radians(a))) for a in range(0, 91, 10)]
    if color:
        disc("Cap", dome, spun("Cap", color, RAYS, still), root)

    slope = math.atan2(high - low, r - neck)
    middle = 0.5 * (r + neck) + 0.015 * r
    for n in range(first, 11):
        angle = math.radians(geo.KNOB_SWEEP * ((n - first) / (10 - first) - 0.5))
        out = Vector((-math.sin(angle), math.cos(angle), 0))
        digit = write(str(n), font, (0.40 if first else 0.33) * r, 0, 0, m["white"], 0.86, z=0)
        digit.parent = root
        digit.location = out * middle + Vector((0, 0, low + (r - middle) * math.tan(slope) + 0.012))
        # It lies on the slope and has its top outside.
        lean = Vector((0, 0, math.cos(slope))) + out * math.sin(slope)
        up = (out - lean * out.dot(lean)).normalized()
        digit.rotation_euler = Matrix(list(zip(up.cross(lean), up, lean))).to_euler()
    root.rotation_euler.z = math.radians(geo.KNOB_SWEEP * (0.5 - turn))
    return root


def make_rocker(m, x, y, on, lamp, width=1.15, height=1.62, window=False):
    """A switch that tips over. The upper half is 0, the lower half 1. lamp: red, and lit when it is on. window: only a small red one in its
    lower half."""
    root = scene.empty("Rocker", (x, y, TOP))
    loft("Bezel", m["black"], edge(around(0, 0, width, height), [0.07] * 4, 0, 0.13, 0.05) + [
        (ring(around(0, 0, width - 0.24, height - 0.30), [0.04] * 4), 0.13), (ring(around(0, 0, width - 0.24, height - 0.30), [0.04] * 4), -0.02)], parent=root)
    block("Well", m["hole"], around(0, 0, width - 0.20, height - 0.26), 0.0, 0.01, 0.02, 0.002, root)
    w, h = (width - 0.30) / 2, (height - 0.38) / 2
    high, mid, low = 0.36, 0.20, 0.10
    profile = [(-h, low), (0.02, mid), (h, high)] if on else [(-h, high), (-0.02, mid), (h, low)]
    bm = bmesh.new()
    rows = [[bm.verts.new((sx * w, py, z)) for sx in (-1, 1)] for py, z in profile]
    floor = [[bm.verts.new((sx * w, py, -0.02)) for sx in (-1, 1)] for py, _ in profile]
    for a, b in ((0, 1), (1, 2)):
        bm.faces.new((rows[a][0], rows[a][1], rows[b][1], rows[b][0]))
        for s in (0, 1):
            bm.faces.new((rows[a][s], rows[b][s], floor[b][s], floor[a][s]))
    for a in (0, 2):
        bm.faces.new((rows[a][0], rows[a][1], floor[a][1], floor[a][0]))
    bmesh.ops.recalc_face_normals(bm, faces=bm.faces)
    mesh = bpy.data.meshes.new("Paddle")
    bm.to_mesh(mesh)
    bm.free()
    paddle = scene.add_object("Paddle", mesh, m["rocker lit" if on else "rocker"] if lamp else m["paddle"], root)
    rounding = paddle.modifiers.new("Bevel", "BEVEL")
    rounding.width, rounding.segments = 0.03, 3
    if window:
        glass = block("Window", m["red lit" if on else "red"], around(0, 0, 0.30, 0.34), 0.0, 0.03, 0.02, 0.008, root)
        glass.location = (0, -0.22, (0.16 if on else 0.245))
        glass.rotation_euler.x = math.atan2(mid - (low if on else high), h)
    return root


def lit_rocker():
    """Red plastic with a glow lamp behind its upper half."""
    mat, tree, shader = material("Rocker light", Base_Color=rgba((0.30, 0.006, 0.005)), Roughness=0.35, Specular_IOR_Level=0.4)
    coords = tree.nodes.new("ShaderNodeTexCoord")
    stretch = tree.nodes.new("ShaderNodeMapping")
    stretch.inputs["Location"].default_value = (0.0, -0.42, 0.0)
    stretch.inputs["Scale"].default_value = (1.25, 1.35, 0.0)
    glow = tree.nodes.new("ShaderNodeTexGradient")
    glow.gradient_type = "SPHERICAL"
    ramp = tree.nodes.new("ShaderNodeValToRGB")
    ramp.color_ramp.elements[0].color = (0.20, 0.002, 0.002, 1)
    ramp.color_ramp.elements[1].color = (1.0, 0.17, 0.05, 1)
    for at, color in ((0.30, (0.52, 0.004, 0.003, 1)), (0.68, (0.92, 0.016, 0.010, 1))):
        ramp.color_ramp.elements.new(at).color = color
    split = tree.nodes.new("ShaderNodeSeparateXYZ")
    half = tree.nodes.new("ShaderNodeMapRange")            # the lower half is pressed in, and darker
    half.inputs["From Min"].default_value, half.inputs["From Max"].default_value = 0.0, 0.04
    half.inputs["To Min"].default_value, half.inputs["To Max"].default_value = 0.42, 0.86
    tree.links.new(coords.outputs["Object"], stretch.inputs[0])
    tree.links.new(coords.outputs["Object"], split.inputs[0])
    tree.links.new(split.outputs[1], half.inputs["Value"])
    tree.links.new(stretch.outputs[0], glow.inputs[0])
    tree.links.new(glow.outputs[0], ramp.inputs[0])
    tree.links.new(ramp.outputs[0], shader.inputs["Emission Color"])
    tree.links.new(half.outputs[0], shader.inputs["Emission Strength"])
    return mat


def make_black_jack(m, x, y, r=0.54):
    root = scene.empty("Jack", (x, y, TOP))
    disc("Washer", scene.rounded([(r, 0.0), (r, 0.06), (0.0, 0.06)], 0.02), m["dull"], root)
    disc("Nut", scene.rounded([(0.84 * r, 0.06), (0.84 * r, 0.20), (0.5 * r, 0.20)], 0.03) + [(0.42 * r, 0.16), (0.42 * r, 0.02)], m["black"], root, shape=lambda a, i: hexagon(a, i) if i < 8 else 1.0)
    disc("Sleeve", [(0.40 * r, 0.10), (0.38 * r, 0.14), (0.30 * r, 0.14), (0.28 * r, 0.02)], m["black"], root)
    disc("Hole", [(0.44 * r, 0.05), (0.0, 0.05)], m["hole"], root)
    return root


def make_nickel_jack(m, x, y, r=0.40):
    root = scene.empty("Jack", (x, y, TOP))
    disc("Washer", scene.rounded([(r, 0.0), (r, 0.05), (0.0, 0.05)], 0.02), m["nickel"], root)
    disc("Nut", scene.rounded([(0.80 * r, 0.05), (0.80 * r, 0.16), (0.55 * r, 0.16)], 0.03) + [(0.48 * r, 0.12), (0.48 * r, 0.02)], m["chrome"], root)
    disc("Hole", [(0.50 * r, 0.055), (0.0, 0.055)], m["hole"], root)
    return root


def make_plug(m, x, y, end):
    """An angled plug in a jack. Its cable leaves at the lower left and hangs down to this point."""
    root = scene.empty("Plug", (x, y, TOP))
    disc("Plug", scene.rounded([(0.40, 0.10), (0.40, 0.52), (0.30, 0.56), (0.0, 0.56)], 0.06), m["nickel"], root)
    dx, dy = end[0] - x, end[1] - y
    first = Vector((-0.66, -0.75, 0)).normalized()
    tube("Sleeve", m["nickel"], [(*(first * 0.30).xy, 0.32), (*(first * 0.62).xy, 0.32)], 0.19, parent=root)
    tube("Relief", m["dull"], [(*(first * 0.60).xy, 0.32), (*(first * 0.86).xy, 0.32)], 0.145, parent=root)
    tube("Cable", m["dull"], [(*(first * 0.80).xy, 0.32), (*(first * 1.20).xy, 0.32), (dx, -1.35, 0.24), (dx, min(dy, -1.9), 0.24)], 0.115, True, root)
    return root


def make_push_button(m, x, y, on):
    root = scene.empty("Button", (x, y, TOP))
    disc("Ring", scene.rounded([(0.36, 0.0), (0.36, 0.08), (0.27, 0.12)], 0.02) + [(0.25, 0.11), (0.25, 0.0)], m["nickel"], root)
    top = 0.10 if on else 0.30
    disc("Cap", scene.rounded([(0.225, 0.0), (0.225, top), (0.0, top)], 0.04), m["black"], root)
    return root


def make_light(m, x, y, r, on):
    root = scene.empty("Light", (x, y, TOP))
    disc("Ring", scene.rounded([(1.55 * r, 0.0), (1.55 * r, 0.05), (1.05 * r, 0.10)], 0.02) + [(1.0 * r, 0.02)], m["black"], root)
    dome = [(r, 0.02)] + [(r * math.cos(math.radians(a)), 0.05 + 0.7 * r * math.sin(math.radians(a))) for a in range(0, 91, 10)]
    disc("Lens", dome, m["red lit" if on else "red"], root)
    return root


def make_slide_switch(m, x, y, on, button=None, size=1.0, frame="white"):
    """on: also 0.5, for one that stops in the middle. button: the color of a plain one in an opening without a frame."""
    root = scene.empty("Slide", (x, y, TOP))
    root.scale = (size,) * 3
    if button:
        block("Well", m["hole"], around(0, 0, 0.42, 0.88), 0.0, 0.006, 0.02, 0.002, root)
        block("Slider", material("Button", Base_Color=rgba(button), Roughness=0.35, Specular_IOR_Level=0.45)[0], around(0, 0.17 if on else -0.17, 0.38, 0.50), 0.0, 0.24, 0.03, 0.03, root)
        return root
    loft("Edge", m[frame], [(ring(around(0, 0, 0.50, 0.96), [0.02] * 4), 0.0), (ring(around(0, 0, 0.50, 0.96), [0.02] * 4), 0.03),
                              (ring(around(0, 0, 0.42, 0.88), [0.02] * 4), 0.03), (ring(around(0, 0, 0.42, 0.88), [0.02] * 4), 0.004)], parent=root)
    block("Well", m["hole"], around(0, 0, 0.42, 0.88), 0.0, 0.006, 0.02, 0.002, root)
    at = 0.38 * on - 0.19
    block("Slider", m["dull"], around(0, at, 0.38, 0.44), 0.0, 0.20, 0.03, 0.03, root)
    for i in range(4):
        block("Rib", m["skirt"], around(0, at - 0.135 + 0.09 * i, 0.34, 0.035), 0.19, 0.235, 0.01, 0.012, root)
    return root


def make_jewel(m, x, y, r, on):
    """A cut glass lens in a chrome socket."""
    root = scene.empty("Jewel", (x, y, TOP))
    disc("Socket", scene.rounded([(1.42 * r, 0.0), (1.42 * r, 0.06), (1.20 * r, 0.16), (1.02 * r, 0.24)], 0.04) + [(0.98 * r, 0.20), (0.98 * r, 0.05)], m["nickel"], root)
    bm = bmesh.new()
    rows = []
    for k, (radius, z) in enumerate(((0.98, 0.12), (0.92, 0.26), (0.68, 0.40), (0.34, 0.47))):
        rows.append([bm.verts.new((radius * r * math.cos(2 * math.pi * (i + 0.5 * (k % 2)) / 12), radius * r * math.sin(2 * math.pi * (i + 0.5 * (k % 2)) / 12), z)) for i in range(12)])
    for k, (low, high) in enumerate(zip(rows, rows[1:])):
        for i in range(12):
            j = (i + 1) % 12
            if k % 2 == 0:
                bm.faces.new((low[i], low[j], high[i]))
                bm.faces.new((low[j], high[j], high[i]))
            else:
                bm.faces.new((low[i], high[j], high[i]))
                bm.faces.new((low[i], low[j], high[j]))
    bm.faces.new(rows[-1])
    bmesh.ops.recalc_face_normals(bm, faces=bm.faces)
    mesh = bpy.data.meshes.new("Lens")
    bm.to_mesh(mesh)
    bm.free()
    scene.add_object("Lens", mesh, m["jewel lit" if on else "red"], root)
    return root


def lit_jewel(r, color=(1.0, 0.012, 0.008)):
    """Coloured glass with a bulb behind it."""
    mat, tree, shader = material("Jewel light", Base_Color=rgba([0.30 * c for c in color]), Roughness=0.07, Coat_Weight=1.0, Coat_Roughness=0.02)
    surface = tree.nodes.new("ShaderNodeNewGeometry")
    facing = tree.nodes.new("ShaderNodeSeparateXYZ")
    ramp = tree.nodes.new("ShaderNodeValToRGB")
    ramp.color_ramp.elements[0].color = (*(0.30 * c for c in color), 1)
    ramp.color_ramp.elements[1].color = (*(min(1.0, c + 0.04) for c in color), 1)
    ramp.color_ramp.elements.new(0.80).color = (*(0.62 * c for c in color), 1)
    tree.links.new(surface.outputs["Normal"], facing.inputs[0])
    tree.links.new(facing.outputs[2], ramp.inputs[0])
    tree.links.new(ramp.outputs[0], shader.inputs["Emission Color"])
    shader.inputs["Emission Strength"].default_value = 0.72
    return mat


# ---------------------------------------------------------------- the two makes

def marshall(spec, m, fonts):
    """A big script on black cloth, over a gold panel. Labels stand over the knobs, and lines below join them to groups."""
    left, bottom, right, top = opening(spec)
    edge_y = bottom + spec["panel_height"]
    make_cabinet(spec, vinyl(spec["covering"], 4.6, 0.75))
    make_plastic_corners(spec, m)
    cloth("black", spec["cloth"], (left - 0.1, edge_y - 0.05, right + 0.1, top + 0.1))
    block("Panel", brushed(spec["panel"]), (left + 0.10, bottom - 0.05, right - 0.10, edge_y), TOP - 0.10, TOP, 0.02, 0.02)
    block("Shade", m["hole"], (left - 0.1, bottom - 0.1, right + 0.1, edge_y - 0.01), TOP - 0.3, TOP - 0.09, 0.02, 0.01)

    # The piping bends inwards where it meets the panel.
    r, gap, z = 0.42, 0.16, TOP + 0.06
    path = [(right - gap - 0.20, edge_y - 0.24), (right - gap - 0.06, edge_y + 0.04), (right - gap, edge_y + 0.42)]
    path += [(right - gap - r + r * math.cos(math.radians(a)), top - gap - r + r * math.sin(math.radians(a))) for a in range(0, 91, 9)]
    path += [(-x, y) for x, y in reversed(path)]
    tube("Edge", m["piping"], [(x, y, z) for x, y in path], 0.095)

    logo = spec["logo"]
    letters = material("Letters", Base_Color=rgba(logo["color"]), Roughness=0.30, Coat_Weight=0.5, Coat_Roughness=0.1)[0]
    script(logo["text"], fonts["round script"], logo["size"], logo.get("x", 0), (edge_y + top) / 2 + logo.get("dy", 0), letters, TOP + 0.12, 0.09, logo["grow"], logo.get("spacing", 1.0))

    y, size = spec["knob_y"], spec["label_size"]
    r, print_ = spec["knob_radius"], m["print"]
    ticks = []
    for k in spec["knobs"]:
        x, reach = k["x"], r + spec["number_gap"]
        write(k["label"], fonts["narrow"], size, x, y + spec["label_dy"], print_, 1.02)
        for n in range(11):
            a = math.radians(90 + geo.KNOB_SWEEP / 2 - geo.KNOB_SWEEP * n / 10)
            c, s = math.cos(a), math.sin(a)
            if n % 2:
                ticks.append(line(x + (reach - 0.07) * c, y + (reach - 0.07) * s, x + (reach + 0.10) * c, y + (reach + 0.10) * s, 0.032))
            else:
                write(str(n), fonts["narrow"], spec["number_size"], x + reach * c, y + reach * s, print_, 0.96)
    for group in spec.get("groups", []):
        low, xs = y + spec["group_dy"], group["x"]
        ticks += [line(x, low - 0.017, x, group.get("up", {}).get(str(x), y - r), 0.035) for x in xs]
        if len(xs) > 1:
            ticks.append(line(xs[0], low, xs[-1], low, 0.035))
        if "label" in group:
            write(group["label"], fonts["narrow"], size, group["label_x"], low - 0.03 - size / 2, print_, 1.02)
    flat("Print", print_, ticks)
    for t in spec["texts"]:
        write(t["text"], fonts[t.get("font", "narrow")], t.get("size", size), t["x"], t["y"], print_, t.get("spacing", 1.02), t.get("align", "CENTER"))
    return [make_capped_knob(m, k["x"], y, r, spec["knob_cap"]) for k in spec["knobs"]]


def fender(spec, m, fonts):
    """A black panel with a white line around it over silver cloth, and a badge on the cloth. The knobs have the numbers."""
    left, bottom, right, top = opening(spec)
    edge_y = top - spec["panel_height"]
    make_cabinet(spec, vinyl(spec["covering"], 8.5, 0.55, 0.10, 0.42))
    if "corner_size" in spec:
        make_metal_corners(spec, m)
    cloth(spec.get("weave", "silver"), spec["cloth"], (left - 0.1, bottom - 0.1, right + 0.1, edge_y + 0.05), 0.55)
    face = material("Panel", Base_Color=rgba(spec["panel"]), Roughness=0.36, Specular_IOR_Level=0.16)[0]
    block("Panel", face, (left - 0.05, edge_y, right + 0.05, top + 0.05), TOP - 0.10, TOP, 0.02, 0.02)

    y, r, print_ = spec["knob_y"], spec["knob_radius"], m["print"]
    l, b, rr, t, w = left + 0.10, edge_y + 0.09, right - 0.10, top - 0.13, 0.075
    marks = [line(l + w, b, rr - w, b, w), line(l + w, t, rr - w, t, w), line(l + w / 2, b - w / 2, l + w / 2, t + w / 2, w), line(rr - w / 2, b - w / 2, rr - w / 2, t + w / 2, w)]
    marks += [line(x, b + w / 2, x, t - w / 2, w) for x in spec.get("dividers", [])]
    for k in spec["knobs"]:
        x = k["x"]
        # A drop from the line above points at the number.
        marks.append([(x - 0.34, t - w / 2), (x - 0.13, t - 0.07), (x - 0.045, t - 0.17), (x - 0.028, y + r + 0.05), (x + 0.028, y + r + 0.05), (x + 0.045, t - 0.17), (x + 0.13, t - 0.07), (x + 0.34, t - w / 2)])
        write(k["label"], fonts["wide"], spec["label_size"], x, y + spec["label_dy"], print_, 1.03)
    flat("Print", print_, marks)
    for t in spec["texts"]:
        if "grow" in t:
            script(t["text"], fonts["brush script"], t["size"], t["x"], t["y"], print_, TOP + 0.003, 0.003, t["grow"], turn=t["turn"])
        else:
            write(t["text"], fonts["wide"], t.get("size", spec["label_size"]), t["x"], t["y"], print_, 1.03)

    # The badge: shiny letters on black ones that are a little bigger.
    badge = spec["badge"]
    root = scene.empty("Badge", (badge["x"], badge["y"], TOP))
    back = material("Badge back", Base_Color=rgba((0.008, 0.008, 0.009)), Roughness=0.35)[0]
    for mat, grow, z, depth in ((back, badge["border"], 0.04, 0.05), (m["bright"], badge["grow"], 0.13, 0.07)):
        script(badge["text"], fonts["sharp script"], badge["size"], 0, 0, mat, z, depth, grow, badge.get("spacing", 1.0), parent=root)
    root.rotation_euler.z = math.radians(badge["turn"])
    return [make_skirted_knob(m, k["x"], y, r, spec["knob_cap"], fonts["wide"]) for k in spec["knobs"]]


STYLES = {"marshall": marshall, "fender": fender}


def make_switch(m, s, on):
    kind, x, y = s["kind"], s["x"], s["y"]
    if kind == "rocker":
        return [make_rocker(m, x, y, on, s.get("lamp", False))]
    if kind == "jacks":
        # Off is the upper one.
        plugged = y - s["apart"] / 2 if on else y + s["apart"] / 2
        return [make_plug(m, x, plugged, s["cable_low" if on else "cable"])]
    if kind == "button":
        return [make_push_button(m, x, y, on)]
    if kind == "light":
        return [make_light(m, x, y, s["r"], on)]
    if kind == "slide":
        return [make_slide_switch(m, x, y, on)]
    return [make_jewel(m, x, y, s["r"], on)]


# ---------------------------------------------------------------- light

def make_lights(spec):
    """The front is seen without any tilt, so what lights metal stands behind the camera, which sees through it."""
    key = bpy.data.lights.new("Key", "AREA")
    key.shape, key.size, key.energy, key.color = "DISK", 7.0, 6800.0, (1.0, 0.97, 0.93)
    ob = bpy.data.objects.new("Key", key)
    bpy.context.scene.collection.objects.link(ob)
    ob.location = (-13, 21, 27)
    ob.rotation_euler = (Vector((0, 0, 2)) - ob.location).to_track_quat("-Z", "Y").to_euler()
    front = spec.get("front_light", 1.0)
    scene.softbox("Front", (0, 1.0, 30), (0, 0, TOP), (90, 34), 1.55 * front, (1.0, 0.98, 0.95), spin=-5)
    scene.softbox("Top", (0, 24, 15), (0, 0, TOP), (46, 7), 4.2, (1.0, 0.98, 0.95), falloff=False)
    scene.softbox("Left strip", (-27, -2, 13), (0, 0, 3), (5, 24), 5.0, (0.86, 0.92, 1.0), falloff=False)
    scene.softbox("Right strip", (28, 3, 11), (0, 0, 3), (4, 22), 4.0, (1.0, 0.94, 0.88), falloff=False)
    world = bpy.context.scene.world or bpy.data.worlds.new("World")
    bpy.context.scene.world = world
    background = next(n for n in world.node_tree.nodes if n.type == "BACKGROUND")
    background.inputs["Color"].default_value = (0.62, 0.66, 0.74, 1.0)
    background.inputs["Strength"].default_value = 0.20


def build(spec, out, parts, step=1, style=None):
    """parts: "front" renders the amp, "knob" its knob in all positions, "fader" the cap of its sliders.
    style: which knob, where a front has more than one kind."""
    import boxes
    import parts as kit
    import bevelled
    import casting
    import treadle
    import vibe

    m, fonts = make_materials(spec), Lettering()
    m["rocker lit"], m["jewel lit"] = lit_rocker(), lit_jewel(0.4)
    if "shape" in spec:
        knobs = boxes.build(spec, m, fonts)
        if "treadle" in spec:
            pedal = {"plate": vibe.foot_plate, "casting": casting.foot, "bevelled": bevelled.foot}.get(spec["treadle"].get("kind"), treadle.treadle)(spec, m, fonts)
            treadle.turn(spec, pedal, 0.5)
    elif spec["style"] == "parts":
        knobs = kit.build(spec, m, fonts)
    else:
        knobs = STYLES[spec["style"]](spec, m, fonts)
        for j in spec.get("jacks", []):
            (make_black_jack if spec["style"] == "marshall" else make_nickel_jack)(m, j["x"], j["y"])

    def put(s, state):
        def make():
            made = kit.make_switch(m, s, state, fonts)
            return make_switch(m, s, bool(state)) if made is None else made

        return boxes.on_plane(spec, s.get("plane"), make)

    for s in spec.get("dead", []):
        put(s, s.get("on", False))
    (scene.make_lights if "shape" in spec else lambda: make_lights(spec))()

    # Every picture shows one state of all switches. In the first they are off, in the second on. In the third are the last
    # position of those with three. Those that would cover others tell with "pass" in which one they are.
    states = {k: [ob for s in spec["switches"] for root in put(s, k if s.get("positions") == 3 else k == s.get("pass", 1)) for ob in scene.tree_of(root)]
              for k in range(geo.pictures_of(spec))}
    controls = {ob for root in knobs for ob in scene.tree_of(root)}
    size = tuple(v * geo.OVERSAMPLE for v in geo.amp_canvas(spec))
    tilt = geo.tilt_of(spec)

    if "front" in parts:
        for ob in controls:
            ob.visible_camera = False
            # What points somewhere throws no shadow, because it turns.
            ob.hide_render = ob.name.startswith(("Beak", "Line", "Mark", "Side"))
        for k, name in zip(states, geo.VIEWS):
            for shown, objects in states.items():
                for ob in objects:
                    ob.hide_render = shown != k
            scene.aim_camera((0, 0, TOP), size, tilt)
            scene.render(os.path.join(out, name))

    if "treadle" in parts:
        settings = bpy.context.scene.render
        x, y, right, bottom = geo.treadle_area(spec)
        scene.aim_camera((0, 0, TOP), size, tilt)
        settings.use_border = settings.use_crop_to_border = True
        settings.border_min_x, settings.border_max_x = x / size[0], right / size[0]
        settings.border_min_y, settings.border_max_y = 1 - bottom / size[1], 1 - y / size[1]
        for frame in range(0, spec["treadle"]["frames"], step):
            treadle.turn(spec, pedal, frame / (spec["treadle"]["frames"] - 1))
            scene.render(os.path.join(out, f"treadle_{frame:02d}.png"))
        settings.use_border = False

    if "knob" in parts:
        style = style or spec["knob_style"]
        fitting = [(knob, geo.knob_of(spec, k)[1]) for knob, k in zip(knobs, spec["knobs"]) if geo.knob_of(spec, k)[0] == style]
        # The one that has the size of the shared picture, if there is one.
        knob, radius = next((f for f in fitting if f[1] == geo.KNOB_RADII[style]), fitting[len(fitting) // 2])
        everything = [ob for ob in bpy.data.objects if ob.type in {"MESH", "FONT", "CURVE"} and not ob.name.startswith(("Front", "Top", "Left strip", "Right strip"))]
        for shown, objects in states.items():
            for ob in objects:
                ob.hide_render = shown > 0
        chosen = set(scene.tree_of(knob))
        for ob in everything:
            ob.visible_camera = ob in chosen
            # The same knobs stand on several amps, so they reflect none of them.
            ob.visible_glossy = ob.visible_diffuse = ob in chosen
        for ob in chosen:
            ob.visible_camera, ob.hide_render = True, False
        x, y, _ = knob.location
        pixels = geo.knob_frame(style, radius)
        bpy.context.scene.render.dither_intensity = 0.0         # its noise would double the size of the files
        for frame in range(0, geo.KNOB_FRAMES, step):
            if style == "wheel":
                knob.rotation_euler.x = math.radians(geo.WHEEL_SWEEP * frame / (geo.KNOB_FRAMES - 1))
            else:
                knob.rotation_euler.z = math.radians(geo.knob_angle(style, frame / (geo.KNOB_FRAMES - 1)))
            scene.aim_camera((x, y, TOP + geo.KNOB_LIFT), (pixels, pixels), tilt)
            os.makedirs(os.path.join(out, style), exist_ok=True)
            scene.render(os.path.join(out, style, f"knob_{frame:03d}.png"))
        bpy.context.scene.render.dither_intensity = 1.0

    if "fader" in parts:
        style = spec.get("fader_style")
        cap = kit.make_fader(m, spec["faders"][2]["x"], spec["faders"][2]["y"], style)
        chosen = set(scene.tree_of(cap))
        for ob in bpy.data.objects:
            if ob.type in {"MESH", "FONT", "CURVE"}:
                ob.visible_camera = ob in chosen
        scene.aim_camera((*cap.location.xy, TOP + geo.FADER_MID), (geo.FADER_PX, geo.FADER_PX), tilt)
        scene.render(os.path.join(out, "fader.png"))
        for ob in chosen:
            ob.hide_render = True
