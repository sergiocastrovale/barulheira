"""Amp heads put together from parts: the style "parts" of heads.py. A spec lists what lies on its front, from back to front,
under "front", and every entry names one of the functions in PARTS. Boxes are [left, bottom, right, top], and lengths are
centimetres. "z" is how far something lies above the panel.
"""

import math

import bpy
import numpy as np
from mathutils import Vector

import boxes
import classics
import geometry as geo
import heads
import scene
import tweed
from heads import DENSITY, around, block, disc, edge, flat, line, loft, ring, script, smooth_noise, tube, write
from scene import TOP, material, rgba


def paint(color, roughness=0.4, metallic=0.0, coat=0.0, specular=0.4):
    return material("Paint", Base_Color=rgba(color), Roughness=roughness, Metallic=metallic, Coat_Weight=coat, Coat_Roughness=0.08, Specular_IOR_Level=specular)[0]


def glow(color, strength=0.85):
    return material("Glow", Base_Color=rgba([0.2 * c for c in color]), Roughness=0.15, Specular_IOR_Level=0.35, Emission_Color=rgba(color), Emission_Strength=strength)[0]


def veneer(color, along=True):
    """Polished dark wood with long grain, from left to right or upright."""
    mat, tree, shader = material("Veneer", Roughness=0.34, Coat_Weight=0.35, Coat_Roughness=0.16, Specular_IOR_Level=0.4)
    nodes, links = tree.nodes, tree.links
    coords = nodes.new("ShaderNodeTexCoord")
    layers = []
    for scale, detail, stretch in ((0.9, 4.0, 0.05), (2.6, 9.0, 0.02)):
        turned, noise = nodes.new("ShaderNodeMapping"), nodes.new("ShaderNodeTexNoise")
        turned.inputs["Scale"].default_value = (stretch, 1.0, 1.0) if along else (1.0, stretch, 1.0)
        noise.inputs["Scale"].default_value, noise.inputs["Detail"].default_value = scale, detail
        noise.inputs["Roughness"].default_value, noise.inputs["Distortion"].default_value = 0.62, 0.35
        links.new(coords.outputs["Object"], turned.inputs[0])
        links.new(turned.outputs[0], noise.inputs["Vector"])
        layers.append(noise.outputs[0])
    both = nodes.new("ShaderNodeMath")
    both.operation = "MULTIPLY"
    for layer, socket in zip(layers, both.inputs):
        links.new(layer, socket)
    ramp = nodes.new("ShaderNodeValToRGB")
    for element, (place, k) in zip(ramp.color_ramp.elements, ((0.12, 0.30), (0.42, 1.45))):
        element.position, element.color = place, rgba([min(1.0, c * k) for c in color])
    links.new(both.outputs[0], ramp.inputs[0])
    links.new(ramp.outputs[0], shader.inputs["Base Color"])
    return mat


def hardwood(spec):
    """A box of oiled wood with a curly figure. The grain runs along each board: upright at the sides, from left to right above and below."""
    color, (left, _, right, _) = spec["covering"], heads.opening(spec)
    mat, tree, shader = material("Hardwood", Roughness=0.30, Coat_Weight=0.45, Coat_Roughness=0.12, Specular_IOR_Level=0.4)
    nodes, links = tree.nodes, tree.links

    def math_node(operation, *inputs):
        node = nodes.new("ShaderNodeMath")
        node.operation = operation
        for socket, value in zip(node.inputs, inputs):
            if isinstance(value, (int, float)):
                socket.default_value = value
            else:
                links.new(value, socket)
        return node.outputs[0]

    coords, parted = nodes.new("ShaderNodeTexCoord"), nodes.new("ShaderNodeSeparateXYZ")
    links.new(coords.outputs["Object"], parted.inputs[0])
    x, y = parted.outputs[0], parted.outputs[1]
    side = math_node("MAXIMUM", math_node("LESS_THAN", x, left), math_node("GREATER_THAN", x, right))
    swap = lambda one, other: math_node("ADD", math_node("MULTIPLY", one, math_node("SUBTRACT", 1.0, side)), math_node("MULTIPLY", other, side))
    board = nodes.new("ShaderNodeCombineXYZ")
    links.new(swap(x, y), board.inputs[0])                  # along the grain
    links.new(swap(y, x), board.inputs[1])
    links.new(math_node("ADD", parted.outputs[2], math_node("MULTIPLY", side, 7.0)), board.inputs[2])

    def noise(stretch, scale, detail, distortion):
        turned, layer = nodes.new("ShaderNodeMapping"), nodes.new("ShaderNodeTexNoise")
        turned.inputs["Scale"].default_value = stretch
        links.new(board.outputs[0], turned.inputs[0])
        links.new(turned.outputs[0], layer.inputs["Vector"])
        for name, value in (("Scale", scale), ("Detail", detail), ("Roughness", 0.6), ("Distortion", distortion)):
            layer.inputs[name].default_value = value
        return layer.outputs[0]

    stripes, pores, figure = noise((0.05, 1.0, 1.0), 1.6, 4.0, 0.4), noise((0.06, 1.0, 1.0), 9.0, 6.0, 0.2), noise((1.0, 0.16, 0.16), 1.5, 2.0, 0.8)
    tone = math_node("ADD", math_node("ADD", math_node("MULTIPLY", stripes, 0.50), math_node("MULTIPLY", pores, 0.22)), math_node("MULTIPLY", figure, 0.28))
    ramp = nodes.new("ShaderNodeValToRGB")
    for element, (place, k) in zip(ramp.color_ramp.elements, ((0.36, 0.34), (0.64, 2.1))):
        element.position, element.color = place, rgba([min(1.0, c * k) for c in color])
    links.new(tone, ramp.inputs[0])
    links.new(ramp.outputs[0], shader.inputs["Base Color"])
    return mat


def finish(p, m):
    """What a part is made of."""
    color, kind = p.get("color"), p.get("finish", "plain")
    if kind == "brushed":
        mat = heads.brushed(color, p.get("roughness", 0.34), p.get("streaks", 0.16))
        if "metallic" in p:                             # less: brighter where nothing bright is reflected
            next(n for n in mat.node_tree.nodes if n.type == "BSDF_PRINCIPLED").inputs["Metallic"].default_value = p["metallic"]
        return mat
    if kind == "metal":
        return paint(color, p.get("roughness", 0.25), 1.0)
    if kind == "veneer":
        return veneer(color, p.get("along", True))
    if kind == "covering":                              # the same as the box
        return m["covering"]
    if kind == "mirror":
        return tweed.mirror(p)
    if kind == "bark":
        return bark(color, *p.get("grain", ()))
    if kind == "vinyl":
        return heads.vinyl(color, *p.get("grain", (8.5, 0.55, 0.10, 0.42)))
    return paint(color, p.get("roughness", 0.36), 0.0, p.get("coat", 0.0), p.get("specular", 0.3))


def bark(color, rows=5.4, columns=8.8, strength=0.9, gloss=0.42, dark=1.0):
    """Vinyl pressed like a coarse weave: wavy rows from left to right with fine notches. rows and columns: per centimetre. dark: how
    much of the light the valleys lose."""
    mat, tree, shader = material("Bark", Base_Color=rgba(color), Roughness=gloss, Specular_IOR_Level=0.42, Coat_Weight=0.10, Coat_Roughness=0.3)
    nodes, links = tree.nodes, tree.links

    def calc(kind, a, b=0.0, c=0.0):
        node = nodes.new("ShaderNodeMath")
        node.operation = kind
        for socket, value in zip(node.inputs, (a, b, c)):
            if isinstance(value, (int, float)):
                socket.default_value = value
            else:
                links.new(value, socket)
        return node.outputs[0]

    coords = nodes.new("ShaderNodeTexCoord").outputs["Object"]
    split = nodes.new("ShaderNodeSeparateXYZ")
    links.new(coords, split.inputs[0])
    x, y, z = split.outputs

    def noise(scale, squeeze, detail, shift=0.0):
        """Around 0. squeeze: how much longer its spots are from left to right."""
        place, node = nodes.new("ShaderNodeCombineXYZ"), nodes.new("ShaderNodeTexNoise")
        for socket, value in zip(place.inputs, (calc("DIVIDE", x, squeeze), y, calc("ADD", z, shift))):
            links.new(value, socket)
        links.new(place.outputs[0], node.inputs["Vector"])
        node.inputs["Scale"].default_value, node.inputs["Detail"].default_value = scale, detail
        return calc("SUBTRACT", node.outputs[0], 0.5)

    def ridges(along, per_centimetre):
        return calc("MULTIPLY_ADD", calc("SINE", calc("MULTIPLY", along, 2 * math.pi * per_centimetre)), 0.5, 0.5)

    # Front and sides alike: the depth counts as height as well as width.
    across = calc("ADD", calc("ADD", y, z), calc("ADD", calc("MULTIPLY", noise(0.55, 2.0, 1.0), 0.40), calc("MULTIPLY", noise(3.4, 2.6, 3.0, 7.0), 0.26)))
    along = calc("ADD", calc("ADD", x, z), calc("MULTIPLY", noise(5.5, 2.0, 2.0, 21.0), 0.15))
    row, notch = calc("POWER", ridges(across, rows), 0.8), ridges(along, columns)
    height = calc("MULTIPLY", row, calc("ADD", calc("MULTIPLY_ADD", notch, 0.56, 0.24), calc("MULTIPLY", noise(7.0, 2.2, 3.0, 40.0), 1.5)))

    bump = nodes.new("ShaderNodeBump")
    bump.inputs["Strength"].default_value, bump.inputs["Distance"].default_value = strength, 0.035
    links.new(height, bump.inputs["Height"])
    links.new(bump.outputs["Normal"], shader.inputs["Normal"])
    links.new(calc("SUBTRACT", gloss + 0.35, calc("MULTIPLY", height, 0.35)), shader.inputs["Roughness"])

    # The valleys are dark.
    shade = nodes.new("ShaderNodeCombineColor")
    for socket, value in zip(shade.inputs, color):
        links.new(calc("MULTIPLY", calc("MAXIMUM", calc("MULTIPLY_ADD", height, 1.9 * dark, 1.0 - 0.9 * dark), 0.05), value), socket)
    links.new(shade.outputs[0], shader.inputs["Base Color"])
    links.new(calc("MINIMUM", calc("MULTIPLY_ADD", height, 0.75, 0.05), 0.5), shader.inputs["Specular IOR Level"])
    return mat


# ---------------------------------------------------------------- cloth and sheet metal, drawn thread by thread

def grid(shape):
    return np.mgrid[0:shape[0], 0:shape[1]].astype(float)


def cells(y, x, tall, wide, shift=0.0):
    """Row and column of a pattern, and where in its cell each pixel is. shift: of every second row."""
    row = np.floor(y / tall)
    along = x / wide + shift * (row % 2)
    return row.astype(np.int64), np.floor(along).astype(np.int64), (y / tall) % 1.0, along % 1.0


def shades(row, column, rng, low, high):
    return rng.uniform(low, high, 4096)[(row * 7919 + column * 104729) % 4096]


def bump(at, middle, width):
    return np.exp(-((at - middle) / width) ** 2)


def twill_weave(shape, rng):
    """Dark grey basket weave with pale threads that run up to the right."""
    y, x = grid(shape)
    y += 1.2 * smooth_noise(shape, (200, 260), rng)
    row, column, v, u = cells(y, x, 0.15 * DENSITY, 0.19 * DENSITY, 0.5)
    slant = bump((u - 0.55 * v) % 1.0, 0.36, 0.20) * np.sin(np.pi * v) ** 0.5
    bright = 0.10 + 0.90 * slant * shades(row, column, rng, 0.55, 1.35)
    return slant, bright


def wicker_weave(shape, rng):
    """Black ribbons over and under each other, with fine threads in them."""
    y, x = grid(shape)
    y += 1.6 * smooth_noise(shape, (120, 300), rng)
    x += 1.6 * smooth_noise(shape, (300, 120), rng)
    row, column, v, u = cells(y, x, 0.27 * DENSITY, 0.25 * DENSITY)
    over = (row + column) % 2 == 0
    fine_x, fine_y = 0.5 + 0.5 * np.sin(2 * np.pi * x / (0.045 * DENSITY)), 0.5 + 0.5 * np.sin(2 * np.pi * y / (0.045 * DENSITY))
    height = np.where(over, np.sin(np.pi * v) ** 0.6, np.sin(np.pi * u) ** 0.6)
    bright = height * np.where(over, 0.60 + 0.40 * fine_y, 0.32 + 0.35 * fine_x) * shades(row, column, rng, 0.7, 1.25)
    return height, 0.06 + bright


def cane_weave(shape, rng):
    """Open weave of thick tan threads. One looks through it into the dark."""
    y, x = grid(shape)
    y += 2.2 * smooth_noise(shape, (60, 260), rng)
    x += 2.2 * smooth_noise(shape, (260, 60), rng)
    row, column, v, u = cells(y, x, 0.21 * DENSITY, 0.225 * DENSITY)
    across, down = np.clip(1.25 * bump(v, 0.5, 0.30), 0, 1), np.clip(1.25 * bump(u, 0.5, 0.27), 0, 1)
    over = (row + column) % 2 == 0
    height = np.maximum(across * np.where(over, 1.0, 0.72), down * np.where(over, 0.72, 1.0))
    tone = np.where(across >= down, shades(row, 0 * row, rng, 0.72, 1.12), shades(0 * column, column, rng, 0.62, 1.0))
    solid = np.clip((np.maximum(across, down) - 0.42) * 5, 0, 1)
    rows = 1.0 + 0.10 * smooth_noise(shape, (30, 900), rng)
    return height, 0.10 + 0.90 * solid * height ** 0.8 * tone * rows


def caning_weave(shape, rng):
    """Seat of a chair: pairs of upright and level strips, and two diagonal ones that leave a hole with eight corners in each square."""
    y, x = grid(shape)
    size = 0.64 * DENSITY
    y, x = (y + 1.8 * smooth_noise(shape, (300, 500), rng)) / size, (x + 1.8 * smooth_noise(shape, (500, 300), rng)) / size
    height, bright = np.zeros(shape), np.full(shape, 0.02)

    def strips(across, along, offset, half, level, low, high):
        """across: place across the strips, one per unit. half: half of their width."""
        nonlocal height, bright
        place = across - offset
        number = np.round(place)
        off = np.abs(place - number) / half
        inside = off < 1
        fine = 0.90 + 0.10 * np.sin(17.0 * off * (place > number) + 11.0 * off + 5.0 * number)
        shine = (1.0 - 0.45 * off ** 4) * fine * shades(number.astype(int), np.floor(along / 3.0).astype(int), rng, low, high)
        shadow = np.clip((off - 1) / 0.45, 0, 1)
        bright = np.where(inside, shine, bright * np.where(level > 1, 0.45 + 0.55 * shadow, 1.0))
        height = np.where(inside, level * 0.25 + 0.15 * (1 - off ** 2), height)

    for offset in (-0.125, 0.125):
        strips(x, y, offset, 0.080, 1, 0.70, 0.95)
    for offset in (-0.125, 0.125):
        strips(y, x, offset, 0.080, 2, 0.74, 1.0)
    strips(x + y, x - y, 0.5, 0.115, 3, 0.68, 1.02)
    strips(x - y, x + y, 0.5, 0.115, 4, 0.78, 1.10)
    return np.clip(height, 0, 1), bright


def diamond_weave(shape, rng):
    """Black cloth with crossing double lines, pale green outside and dark red inside."""
    y, x = grid(shape)
    y += 1.5 * smooth_noise(shape, (220, 420), rng)
    x += 1.5 * smooth_noise(shape, (300, 300), rng)
    row, column, v, u = cells(y, x, 0.085 * DENSITY, 0.12 * DENSITY, 0.5)
    ground = np.sin(np.pi * v) ** 0.7 * np.sin(np.pi * u) ** 0.5
    color = (0.018 + 0.030 * ground * shades(row, column, rng, 0.6, 1.3))[..., None] * np.array([1.0, 1.0, 1.02])
    wide, tall, stitch = 1.72 * DENSITY, 2.55 * DENSITY, 0.6 + 0.4 * np.sin(2 * np.pi * y / (0.10 * DENSITY))
    for way in (1, -1):
        at = (x / wide + way * y / tall) % 1.0
        for middle, tone in ((0.455, (0.46, 0.74, 0.62)), (0.500, (0.42, 0.030, 0.13)), (0.540, (0.50, 0.70, 0.60))):
            thread = np.clip(1.5 * bump(at, middle, 0.0125), 0, 1) * stitch
            color = color * (1 - thread[..., None]) + thread[..., None] * np.array(tone)
    return ground, color


def brick_weave(shape, rng):
    """Rows of pale thread, and short upright ones between them."""
    y, x = grid(shape)
    y += 2.0 * smooth_noise(shape, (80, 300), rng)
    x += 2.0 * smooth_noise(shape, (300, 80), rng)
    row, column, v, u = cells(y, x, 0.27 * DENSITY, 0.18 * DENSITY)
    fine = 0.5 + 0.5 * np.sin(2 * np.pi * x / (0.05 * DENSITY))
    rows = np.clip(1.3 * bump(v, 0.22, 0.13), 0, 1) * (0.80 + 0.20 * fine) * shades(row, 0 * row, rng, 0.85, 1.1)
    posts = 0.85 * bump(u, 0.5, 0.13) * bump(v, 0.70, 0.22) * shades(row, column, rng, 0.6, 1.1)
    thread = np.maximum(rows, posts)[..., None]
    ground = 0.75 + 0.25 * fine[..., None]
    return np.maximum(rows, 0.7 * posts), ground * np.array([0.30, 0.095, 0.060]) * (1 - thread) + thread * np.array([0.86, 0.50, 0.34])


def grid_weave(shape, rng):
    """Black cloth with fine white lines both ways."""
    y, x = grid(shape)
    y += 1.6 * smooth_noise(shape, (120, 260), rng)
    x += 1.6 * smooth_noise(shape, (260, 120), rng)
    row, column, v, u = cells(y, x, 0.30 * DENSITY, 0.30 * DENSITY)
    fine = np.sin(np.pi * ((y / (0.05 * DENSITY)) % 1.0)) * np.sin(np.pi * ((x / (0.05 * DENSITY)) % 1.0))
    lines = np.maximum(bump(v, 0.5, 0.062) * shades(row, column // 3, rng, 0.55, 1.1), bump(u, 0.5, 0.062) * shades(row // 3, column, rng, 0.50, 1.0))
    return lines, 0.012 + 0.020 * fine + 0.46 * lines


def dash_weave(shape, rng):
    """Black cloth with short silver dashes, each of two rows of fine stitches. Every row begins a little further on, and they lean."""
    y, x = grid(shape)
    y += 1.3 * smooth_noise(shape, (90, 340), rng)
    x += 1.3 * smooth_noise(shape, (300, 90), rng)
    tall, wide = 0.150 * DENSITY, 0.270 * DENSITY
    row, _, v, _ = cells(y, x, tall, wide)
    along = x / wide - 0.40 * row - 0.16 * v
    column, u = np.floor(along).astype(np.int64), along % 1.0
    dash = np.clip(9 * (0.38 - np.abs(u - 0.5)), 0, 1) * np.clip(7 * (0.36 - np.abs(v - 0.5)), 0, 1)
    stitch = (0.5 + 0.5 * np.cos(2 * np.pi * 6 * u)) * (0.5 - 0.5 * np.cos(4 * np.pi * (v - 0.14) / 0.72))
    bright = 0.045 + dash * (0.46 + 0.62 * stitch) * shades(row, column, rng, 0.72, 1.18)
    return 0.3 + 0.7 * dash * (0.6 + 0.4 * stitch), bright


def knot_weave(shape, rng):
    """Black cloth with upright rows of small pale knots, a little untidy."""
    y, x = grid(shape)
    y += 1.5 * smooth_noise(shape, (90, 300), rng) + 0.8 * smooth_noise(shape, (14, 40), rng)
    x += 1.6 * smooth_noise(shape, (300, 90), rng) + 0.8 * smooth_noise(shape, (10, 30), rng)
    tall, wide = 0.112 * DENSITY, 0.172 * DENSITY
    row, column, v, u = cells(y, x, tall, wide)
    knot = np.clip(6 * (0.27 - np.abs(u - 0.5)), 0, 1) * np.clip(6 * (0.40 - np.abs(v - 0.5)), 0, 1)
    slant = 0.5 + 0.5 * np.cos(2 * np.pi * (2.2 * (u - 0.5) + 1.3 * (v - 0.5)))
    bright = 0.050 + knot * (0.26 + 0.74 * slant) * shades(row, column, rng, 0.55, 1.20)
    return 0.3 + 0.7 * knot * (0.5 + 0.5 * slant), bright


def rib_weave(shape, rng):
    """Thick pale cords from left to right with dark gaps between them, and a glitter of metal thread."""
    y, x = grid(shape)
    y += 1.6 * smooth_noise(shape, (70, 420), rng)
    row, column, v, u = cells(y, x, 0.200 * DENSITY, 0.075 * DENSITY, 0.5)
    cord = np.clip(1.35 * bump(v, 0.5, 0.27), 0, 1)
    twist = 0.78 + 0.22 * np.sin(2 * np.pi * (u + 0.7 * v))
    tone = shades(row, column, rng, 0.62, 1.12) * twist
    glitter = np.where(shades(row, column + 57, rng, 0.0, 1.0) > 0.93, 1.45, 1.0)
    ground = np.array([0.060, 0.045, 0.034])
    return cord, ground * (1 - cord[..., None]) + (cord * tone * glitter)[..., None] * np.array([0.70, 0.58, 0.40])


def squiggle_weave(shape, rng):
    """Black cloth with a fine zigzag in it, and thin gold threads that wander over it in wide bends."""
    y, x = grid(shape)
    zigzag = 0.5 + 0.5 * np.sin(2 * np.pi * (y / (0.105 * DENSITY) + 0.9 * np.abs((x / (0.30 * DENSITY)) % 1.0 - 0.5) * 2))
    fine = 0.5 + 0.5 * np.sin(2 * np.pi * x / (0.045 * DENSITY))
    ground = 0.010 + 0.034 * zigzag * (0.55 + 0.45 * fine)
    gold = np.zeros(shape)
    wide, tall = shape[1] / DENSITY, shape[0] / DENSITY
    reach = np.arange(-3, 4)
    across, down = np.meshgrid(reach, reach)
    step = 1.0 / DENSITY
    for _ in range(int(2.6 * wide * tall)):
        count = int(rng.uniform(1.5, 5.0) / step)
        bend = rng.choice((-1, 1)) * rng.uniform(0.1, 1.0) + 0.9 * np.interp(np.arange(count), np.linspace(0, count, 9), rng.normal(0, 1, 9))
        way = rng.uniform(0, 2 * np.pi) + np.cumsum(bend) * step
        px = (rng.uniform(-1, wide + 1) + np.cumsum(np.cos(way)) * step) * DENSITY + np.interp(np.arange(count), np.arange(0, count + 9, 9), rng.normal(0, 0.5, count // 9 + 2)[:len(np.arange(0, count + 9, 9))])
        py = (rng.uniform(-1, tall + 1) + np.cumsum(np.sin(way)) * step) * DENSITY
        light = np.repeat(rng.uniform(0.25, 1.0, count // 4 + 1), 4)[:count] * rng.uniform(0.6, 1.0)
        cx, cy = np.round(px).astype(int), np.round(py).astype(int)
        for i, j in zip(across.ravel(), down.ravel()):
            u, v = cx + i, cy + j
            inside = (u >= 0) & (u < shape[1]) & (v >= 0) & (v < shape[0])
            np.maximum.at(gold, (v[inside], u[inside]), (light * np.exp(-((u - px) ** 2 + (v - py) ** 2) / (0.011 * DENSITY) ** 2))[inside])
    gold = gold[..., None]
    return np.maximum(0.35 * zigzag, gold[..., 0]), ground[..., None] * (1 - gold) + gold * np.array([0.72, 0.54, 0.13])


heads.WEAVES.update(squiggles=squiggle_weave, ribs=rib_weave, knots=knot_weave, dashes=dash_weave, twill=twill_weave, wicker=wicker_weave, cane=cane_weave, caning=caning_weave, diamond=diamond_weave, brick=brick_weave, grid=grid_weave)


def hex_holes(y, x):
    """How far each pixel is from the edge of the next hole, in centimetres. Above 0 is metal."""
    pitch, best = 0.66, None
    for dy, dx in ((0.0, 0.0), (pitch * math.sqrt(3) / 2, pitch / 2)):
        v = (y - dy + pitch * math.sqrt(3) / 2) % (pitch * math.sqrt(3)) - pitch * math.sqrt(3) / 2
        u = np.abs((x - dx + pitch / 2) % pitch - pitch / 2)
        away = np.maximum(u, 0.5 * u + math.sqrt(3) / 2 * np.abs(v)) - 0.275
        best = away if best is None else np.minimum(best, away)
    return best


def diamond_holes(y, x):
    wide, tall, best = 1.10, 0.62, None
    for dy, dx in ((0.0, 0.0), (tall / 2, wide / 2)):
        v, u = np.abs((y - dy + tall / 2) % tall - tall / 2), np.abs((x - dx + wide / 2) % wide - wide / 2)
        away = (u / (0.375 * wide) + v / (0.36 * tall) - 1.0) * 0.17
        best = away if best is None else np.minimum(best, away)
    return best


def round_holes(y, x):
    pitch, best = 0.46, None
    for dy, dx in ((0.0, 0.0), (pitch * math.sqrt(3) / 2, pitch / 2)):
        v = (y - dy + pitch * math.sqrt(3) / 2) % (pitch * math.sqrt(3)) - pitch * math.sqrt(3) / 2
        u = (x - dx + pitch / 2) % pitch - pitch / 2
        away = np.hypot(u, v) - 0.175
        best = away if best is None else np.minimum(best, away)
    return best


def fin_holes(y, x):
    """Holes like the fin of a shark, in rows that are shifted by half: a round back and a hollow front."""
    wide, tall = 2.10, 1.22
    row = np.round(y / tall)
    y = y - row * tall
    x = (x - 0.5 * wide * (row % 2) + 0.5 * wide) % wide - 0.5 * wide
    return np.maximum(np.hypot(0.80 * x + 0.12, y + 0.10) - 0.50, 0.66 - np.hypot(0.80 * x + 0.46, y + 0.44))


HOLES = {"hex": hex_holes, "diamond": diamond_holes, "round": round_holes, "fin": fin_holes}


def mesh(p, spec, m, fonts):
    """Sheet metal with holes, and the dark inside of the amp behind it. bars: [x1, y1, x2, y2, width], where it has no holes. fine: how
    much smaller the holes are."""
    left, bottom, right, top = p["box"]
    shape = (round((top - bottom) * DENSITY), round((right - left) * DENSITY))
    y, x = grid(shape)
    y, x = bottom + (y + 0.5) / DENSITY, left + (x + 0.5) / DENSITY
    fine = p.get("fine", 1.0)
    metal = HOLES[p["holes"]](y * fine, x * fine) / fine
    for x1, y1, x2, y2, width in p.get("bars", []):
        dx, dy = x2 - x1, y2 - y1
        t = np.clip(((x - x1) * dx + (y - y1) * dy) / (dx * dx + dy * dy), 0, 1)
        metal = np.maximum(metal, width / 2 - np.hypot(x - x1 - t * dx, y - y1 - t * dy))
    rim = p.get("rim", 0.25)
    metal = np.maximum(metal, rim - np.minimum(np.minimum(x - left, right - x), np.minimum(y - bottom, top - y)))
    pixels = np.ones((*shape, 4), np.float32)
    pixels[..., 0] = np.clip(metal * DENSITY + 0.5, 0, 1)               # where there is metal
    pixels[..., 1] = np.clip(metal / 0.055, 0, 1) ** 0.5                 # its edges are round
    image = bpy.data.images.new("Holes", shape[1], shape[0], alpha=True, float_buffer=True)
    image.colorspace_settings.name = "Non-Color"
    image.pixels.foreach_set(pixels.ravel())
    image.update()

    mat, tree, shader = material("Mesh", Base_Color=rgba(p["color"]), Roughness=p.get("roughness", 0.42), Specular_IOR_Level=0.45)
    coords, place, picture, split, relief = (tree.nodes.new(kind) for kind in ("ShaderNodeTexCoord", "ShaderNodeMapping", "ShaderNodeTexImage", "ShaderNodeSeparateColor", "ShaderNodeBump"))
    place.inputs["Location"].default_value = (-left / (right - left), -bottom / (top - bottom), 0)
    place.inputs["Scale"].default_value = (1 / (right - left), 1 / (top - bottom), 1)
    picture.image, picture.extension = image, "EXTEND"
    relief.inputs["Strength"].default_value, relief.inputs["Distance"].default_value = 0.9, 0.05
    tree.links.new(coords.outputs["Object"], place.inputs[0])
    tree.links.new(place.outputs[0], picture.inputs["Vector"])
    tree.links.new(picture.outputs["Color"], split.inputs[0])
    tree.links.new(split.outputs[0], shader.inputs["Alpha"])
    tree.links.new(split.outputs[1], relief.inputs["Height"])
    tree.links.new(relief.outputs["Normal"], shader.inputs["Normal"])
    flat("Mesh", mat, [[(left, bottom), (right, bottom), (right, top), (left, top)]], p.get("z", 0.0))
    flat("Inside", m["hole"], [[(left, bottom), (right, bottom), (right, top), (left, top)]], -1.45 + p.get("deeper", 0.0))


def tubes(p, spec, m, fonts):
    """Tubes and transformers that stand behind the mesh: [x, bottom, top, radius, kind], glass, steel or box."""
    z = TOP - 0.95 + p.get("deeper", 0.0)
    glass = material("Glass", Base_Color=rgba((0.16, 0.16, 0.17)), Metallic=0.9, Roughness=0.16)[0]
    steel = paint((0.12, 0.12, 0.13), 0.35, 1.0)
    warm = glow((1.0, 0.30, 0.06), 0.55)
    for x, low, high, radius, kind in p["at"]:
        if kind == "box":
            block("Transformer", steel, (x - radius, low, x + radius, high), z - 0.45, z + 0.50, 0.08, 0.06)
            continue
        tube("Tube", glass if kind == "glass" else steel, [(x, low, z), (x, high, z)], radius)
        if kind == "glass":
            tube("Heater", warm, [(x, low + 0.25, z + radius), (x, low + 0.55 * (high - low), z + radius)], 0.028)


# ---------------------------------------------------------------- panels, boards and trims

def cloth(p, spec, m, fonts):
    heads.cloth(p["weave"], p.get("color", (1, 1, 1)), p["box"], p.get("roughness", 0.85))


def panel(p, spec, m, fonts):
    """A plate of any material. radii: top right, top left, bottom left, bottom right."""
    z = TOP + p.get("z", 0.0)
    loft("Panel", finish(p, m), edge(p["box"], p.get("radii", [0.02] * 4), z - p.get("thick", 0.10), z, p.get("soft", 0.02)))


def board(p, spec, m, fonts):
    """A covered board with a hole in it, through which one sees the panel. outer: the radii of its corners, if its edge is
    round as well."""
    z, soft, turn = TOP + p["z"], p.get("soft", 0.16), [math.radians(a) for a in range(0, 91, 10)]
    if "outer" in p:
        rings = edge(p["box"], p["outer"], z - p.get("deep", 1.6), z, p["round"])
    else:
        rings = [(ring(p["box"], [0.02] * 4), z - 0.4), (ring(p["box"], [0.02] * 4), z)]
    rings += [(ring(p["hole"], p["radii"], -soft * (1 - math.sin(a))), z - soft + soft * math.cos(a)) for a in turn]
    rings.append((ring(p["hole"], p["radii"]), TOP - 0.08))
    loft("Board", finish({"finish": "vinyl", **p}, m), rings, cap=False)


def piping(p, spec, m, fonts):
    """A cord along these points, or around a box. A rope is twisted from two threads."""
    if "box" in p:
        points = ring(p["box"], [p.get("corner", 0.10)] * 4, steps=8)
        points = points + points[:1]
    else:
        points = p["points"]
    z, r, mat = TOP + p["z"], p["radius"], paint(p["color"], 0.42, 0.0, 0.3)
    if not p.get("rope"):
        return tube("Piping", mat, [(x, y, z) for x, y in points], r)
    dark = paint([0.42 * c for c in p["color"]], 0.5)
    tube("Core", dark, [(x, y, z) for x, y in points], 0.62 * r)
    along, twist = [], 0.0
    for (x1, y1), (x2, y2) in zip(points, points[1:]):
        length = math.hypot(x2 - x1, y2 - y1)
        steps = max(1, round(length / 0.035))
        for i in range(steps):
            t = i / steps
            along.append((x1 + t * (x2 - x1), y1 + t * (y2 - y1), -(y2 - y1) / length, (x2 - x1) / length, twist + t * length))
        twist += length
    for phase in (0.0, math.pi):
        wave = [(2 * math.pi * s / (2.6 * r * 2) + phase, x, y, nx, ny) for x, y, nx, ny, s in along]
        tube("Thread", mat, [(x + 0.42 * r * math.cos(a) * nx, y + 0.42 * r * math.cos(a) * ny, z + 0.42 * r * math.sin(a)) for a, x, y, nx, ny in wave], 0.58 * r)


def frame_line(box, radius, width, gaps=()):
    """The outline of a box as print. gaps: [from, to] on its upper edge, for a word. Or the same by the name of the edge."""
    outer, inner = (ring(box, [radius] * 4, grow, steps=8) for grow in (-width / 2, width / 2))
    found, middle = [], ((box[0] + box[2]) / 2, (box[1] + box[3]) / 2)
    gaps = gaps if isinstance(gaps, dict) else {"top": gaps}
    for i in range(len(outer)):
        j = (i + 1) % len(outer)
        if math.dist(outer[i], outer[j]) < 1e-6:
            continue
        level, sheer = (abs(outer[i][k] - outer[j][k]) < 1e-6 for k in (1, 0))
        side = ("top" if outer[i][1] > middle[1] else "bottom") if level else ("right" if outer[i][0] > middle[0] else "left") if sheer else None
        if gaps.get(side):
            along, at = (0, {"top": box[3], "bottom": box[1]}[side]) if level else (1, {"right": box[2], "left": box[0]}[side])
            ends = sorted((outer[i][along], outer[j][along]))
            edges = [ends[0]] + [v for gap in sorted(gaps[side]) for v in gap] + [ends[1]]
            found += [line(a, at, b, at, width) if level else line(at, a, at, b, width) for a, b in zip(edges[::2], edges[1::2])]
        else:
            found.append([outer[i], outer[j], inner[j], inner[i]])
    return found


def arch(text, font, size, x, y, radius, mat, gap, z):
    """Letters that stand on a circle around this point, centred at its top."""
    made = [write(c, font, size, x, y, mat, z=z) for c in text]
    bpy.context.view_layer.update()
    wide = [ob.dimensions.x for ob in made]
    along = -(sum(wide) + gap * (len(made) - 1)) / 2
    for ob, w in zip(made, wide):
        a = (along + w / 2) / radius
        ob.location.x, ob.location.y, ob.rotation_euler.z = x + radius * math.sin(a), y + radius * math.cos(a), -a
        along += w + gap


def rounded(points, closed, steps=8):
    """A smooth line through these points."""
    n, line_ = len(points), []
    for i in range(n if closed else n - 1):
        a, b, c, d = (points[(i + k) % n if closed else min(max(i + k, 0), n - 1)] for k in (-1, 0, 1, 2))
        for step in range(steps):
            t = step / steps
            line_.append([0.5 * (2 * b[k] + (c[k] - a[k]) * t + (2 * a[k] - 5 * b[k] + 4 * c[k] - d[k]) * t * t + (3 * b[k] - a[k] - 3 * c[k] + d[k]) * t ** 3) for k in (0, 1)])
    return line_ if closed else line_ + [points[-1]]


def sector(x, y, inner, outer, start, end):
    """A piece of a ring. Angles in degrees clockwise from the top."""
    turn = [math.radians(a) for a in np.linspace(start, end, max(2, math.ceil(abs(end - start) / 3)))]
    return [(x + outer * math.sin(a), y + outer * math.cos(a)) for a in turn] + [(x + inner * math.sin(a), y + inner * math.cos(a)) for a in reversed(turn)]


def prints(p, spec, m, fonts):
    """Printed lines: "lines" are [x1, y1, x2, y2, width], "frames" boxes with round corners, "words" text. A word with an "arc" bends
    around the point given for it, with that radius. "arcs" are [x, y, inner radius, outer radius, from, to], "shapes" and "paths" filled
    and drawn with these "points", in the order of the list, one on top of the other. A "round" one has no corners."""
    mat, z = paint(p["color"], 0.45) if "color" in p else m["print"], p.get("z", 0.004)
    for f in p.get("frames", []):
        flat("Frame", mat, frame_line(f["box"], f.get("radius", 0.2), f.get("width", 0.05), f.get("gaps", ())), z)
    if p.get("lines"):
        flat("Lines", mat, [line(*l) for l in p["lines"]], z)
    if p.get("arcs"):
        flat("Arcs", mat, [sector(*a) for a in p["arcs"]], z)
    for i, s in enumerate(p.get("shapes", []) + p.get("paths", [])):
        points, closed = s["points"], s.get("closed", "width" not in s)
        points = rounded(points, closed) if s.get("round") else points
        lines = [line(*a, *b, s["width"]) for a, b in zip(points, points[1:] + (points[:1] if closed else []))] if "width" in s else [points]
        flat("Shape", paint(s["color"], s.get("roughness", 0.45), 0.0, 0.0, s.get("specular", 0.3)) if "color" in s else mat, lines, z + 0.0003 * (i + 1))
    for w in p.get("words", []):
        text, x, y, size = w[:4]
        more = w[4] if len(w) > 4 else {}
        color = paint(more["color"], 0.45) if "color" in more else mat
        font = fonts[more.get("font", p.get("font", "narrow"))]
        if "arc" in more:
            arch(text, font, size, x, y, more["arc"], color, more.get("gap", 0.12 * size), TOP + z + 0.001)
            continue
        ob = write(text, font, size, x, y, color, more.get("spacing", 1.02), more.get("align", "CENTER"), TOP + z + 0.001)
        ob.scale.x = more.get("stretch", 1.0)
        ob.data.shear, ob.data.offset = more.get("slant", 0.0), more.get("bold", 0.0)
        ob.rotation_euler.z = math.radians(more.get("turn", 0.0))


def letters(p, spec, m, fonts):
    """Thick letters with a round edge. grow: how much bolder than the font."""
    root = script(p["text"], fonts[p["font"]], p["size"], p["x"], p["y"], finish({"roughness": 0.30, "coat": 0.4, **p}, m), TOP + p["z"], p.get("depth", 0.08), p.get("grow", 0.03), p.get("spacing", 1.0), p.get("turn", 0.0))
    root.scale.x = p.get("stretch", 1.0)
    return root


def plate(p, spec, m, fonts):
    """A name plate with an edge, held by screws."""
    x1, y1, x2, y2 = p["box"]
    z, wide, corner = p["z"], p.get("edge", 0.10), p.get("corner", 0.12)
    panel({"box": p["box"], "radii": [corner] * 4, "thick": 0.3, "soft": 0.04, "z": z, "color": p["edge_color"], "finish": p.get("edge_finish", "plain"), "roughness": 0.3}, spec, m, fonts)
    inner = [x1 + wide, y1 + wide, x2 - wide, y2 - wide]
    panel({"box": inner, "radii": [max(0.02, corner - wide)] * 4, "thick": 0.02, "soft": 0.008, "z": z + 0.012, "color": p["color"], "finish": p.get("finish", "plain"), "roughness": p.get("roughness", 0.4)}, spec, m, fonts)
    for sx, sy in p.get("screws", []):
        screw(sx, sy, z + 0.012, 0.12, finish({"finish": "metal", "color": p["screw_color"]}, m) if "screw_color" in p else m["dull"], m)


def oval(p, spec, m, fonts):
    """An oval name plate: a metal edge around brushed metal."""
    x, y, wide, tall = p["x"], p["y"], p["width"] / 2, p["height"] / 2

    def ellipse(grow):
        return [(x + (wide + grow) * math.cos(a), y + (tall + grow) * math.sin(a)) for a in np.linspace(0, 2 * math.pi, 97)[:-1]]

    z = TOP + p["z"]
    loft("Oval", m["black"], [(ellipse(0.0), z - 0.3), (ellipse(0.0), z), (ellipse(-0.05), z + 0.03)])
    loft("Rim", paint((0.80, 0.80, 0.80), 0.25, 1.0), [(ellipse(-0.07), z), (ellipse(-0.07), z + 0.05), (ellipse(-0.10), z + 0.06)])
    loft("Ring", m["black"], [(ellipse(-0.17), z), (ellipse(-0.17), z + 0.065)])
    loft("Face", heads.brushed(p["color"], 0.38, 0.12), [(ellipse(-0.24), z), (ellipse(-0.24), z + 0.07)])


def screw(x, y, z, r, mat, m, cross=True, turn=25.0):
    """cross: with two slots, or "slot" for one."""
    root = scene.empty("Screw", (x, y, TOP + z))
    disc("Head", [(r, 0.0)] + [(r * math.cos(math.radians(a)), 0.02 + 0.30 * r * math.sin(math.radians(a))) for a in range(0, 91, 15)], mat, root)
    if cross:
        for k in (0,) if cross == "slot" else (0, 90):
            slot = block("Slot", m["hole"], around(0, 0, 1.15 * r, 0.20 * r), 0.02, 0.026 + 0.30 * r, 0.005, 0.002, root)
            slot.rotation_euler.z = math.radians(turn + k)
    return root


def screws(p, spec, m, fonts):
    """At these points. With a washer if it has a color."""
    for x, y in p["at"]:
        if "washer" in p:
            disc("Washer", scene.rounded([(1.75 * p["r"], 0.0), (1.75 * p["r"], 0.06), (0.9 * p["r"], 0.02)], 0.02), paint(p["washer"], 0.25, 1.0), scene.empty("Washer", (x, y, TOP + p["z"])))
        screw(x, y, p["z"] + 0.02, p["r"], finish(p, m) if "color" in p else m["dull"], m, p.get("cross", True), 17 * x + 31 * y)


def vent(p, spec, m, fonts):
    """A black plastic grille with four columns of slots."""
    x1, y1, x2, y2 = p["box"]
    z = p["z"]
    panel({"box": p["box"], "radii": [0.10] * 4, "z": z + 0.10, "thick": 0.2, "soft": 0.05, "color": (0.012, 0.012, 0.013), "roughness": 0.45}, spec, m, fonts)
    panel({"box": [x1 + 0.22, y1 + 0.22, x2 - 0.22, y2 - 0.22], "radii": [0.04] * 4, "z": z + 0.104, "thick": 0.02, "soft": 0.004, "color": (0.0025, 0.0025, 0.003), "roughness": 0.8}, spec, m, fonts)
    bar = paint((0.014, 0.014, 0.015), 0.42)
    for i in range(1, p["rows"]):
        y = y1 + 0.22 + i * (y2 - y1 - 0.44) / p["rows"]
        block("Bar", bar, (x1 + 0.22, y - 0.055, x2 - 0.22, y + 0.055), TOP + z + 0.05, TOP + z + 0.16, 0.01, 0.03)
    for i in range(1, 4):
        x = x1 + i * (x2 - x1) / 4
        block("Bar", bar, (x - 0.10, y1 + 0.2, x + 0.10, y2 - 0.2), TOP + z + 0.05, TOP + z + 0.165, 0.01, 0.03)


def tread(p, spec, m, fonts):
    """Polished steel plate with raised diamonds, whose rows lean to the right and to the left by turns. Its edges cut them."""
    left, bottom, right, top = p["box"]
    z, (long, wide), (across, down), lean = TOP + p.get("z", 0.0), p.get("size", (0.68, 0.19)), p.get("pitch", (1.66, 0.80)), math.radians(p.get("lean", 46))
    panel({"finish": "mirror", **p}, spec, m, fonts)
    steel = paint(p.get("diamonds", (0.62, 0.62, 0.66)), p.get("shine", 0.17), 1.0)
    outline = [(u, (1 - abs(u)) ** 0.85 * (1 + 0.5 * abs(u))) for u in np.linspace(-1, 1, 17)]
    outline += [(-u, -v) for u, v in outline[1:-1]]

    def ring_of(x, y, turn, k, j):
        c, s = math.cos(turn), math.sin(turn)
        places = [(x + k * long * u * c - j * wide * v * s, y + k * long * u * s + j * wide * v * c) for u, v in outline]
        return [(min(max(a, left), right), min(max(b, bottom), top)) for a, b in places]

    for row in range(math.ceil((top - bottom) / down) + 2):
        y, turn = bottom + p.get("from", 0.2) + (row - 0.5) * down, lean if row % 2 else -lean
        for column in range(math.ceil((right - left) / across) + 2):
            x = left + (column - 0.5 * (row % 2) + 0.25) * across
            if left - 0.3 < x < right + 0.3 and bottom - 0.3 < y < top + 0.3:
                loft("Diamond", steel, [(ring_of(x, y, turn, 1.0, 1.0), z - 0.01), (ring_of(x, y, turn, 0.97, 0.72), z + 0.040), (ring_of(x, y, turn, 0.88, 0.10), z + 0.095)], smooth=50)


def cap(p, spec, m, fonts):
    """A round knob that nobody can turn here. at: its middle."""
    r, h = p["r"], p["high"]
    dome = [(math.cos(math.radians(a)) ** 0.7 * r * 0.96, h - 0.5 * r + 0.5 * r * math.sin(math.radians(a))) for a in range(0, 91, 6)]
    disc("Cap", [(r, 0.02), (r, 0.12), (0.96 * r, 0.16)] + dome, finish(p, m), scene.empty("Dead knob", (*p["at"], TOP)), segments=128)


def stars(p, spec, m, fonts):
    """A black plate with short points that stands behind each knob and does not turn. at: its middles, "points": where these are, in
    degrees clockwise from the top, "wide": how many degrees each takes at its foot."""
    r, tip, half = p["r"], p["tip"], p["wide"] / 2
    outline = []
    for a in p["points"]:
        outline += [(r, a - half), (tip, a), (r, a + half)]
    line_ = []
    for (r1, a1), (r2, a2) in zip(outline, outline[1:] + [(outline[0][0], outline[0][1] + 360)]):
        steps = max(1, math.ceil((a2 - a1) / 4)) if r1 == r2 else 1
        line_ += [(r1 + (r2 - r1) * k / steps, a1 + (a2 - a1) * k / steps) for k in range(steps)]
    for x, y in p["at"]:
        ring_ = [(x + r1 * math.sin(math.radians(a)), y + r1 * math.cos(math.radians(a))) for r1, a in line_]
        loft("Star", finish(p, m), [(ring_, TOP), (ring_, TOP + p.get("high", 0.05))])


def slots(p, spec, m, fonts):
    """A metal plate with groups of upright slots: [from, to, how many]."""
    panel({"finish": "brushed", **p}, spec, m, fonts)
    low, high = p["reach"]
    for first, last, count in p["groups"]:
        step = (last - first) / (count - 1)
        shapes = [ring(around(first + i * step, (low + high) / 2, p["wide"], high - low), [p["wide"] / 2] * 4, steps=8) for i in range(count)]
        flat("Lit", paint((0.42, 0.42, 0.43), 0.30, 1.0), [[(x + 0.02, y - 0.02) for x, y in s] for s in shapes], p.get("z", 0.0) + 0.002)
        flat("Slots", m["hole"], shapes, p.get("z", 0.0) + 0.004)


def handle(p, spec, m, fonts):
    """A rubber handle with a pattern of diamonds between two smooth ends, on chrome posts."""
    root = scene.empty("Handle", (p["x"], p["y"], TOP + p["z"]))
    half, tall = p["length"] / 2, p["width"]
    rubber = paint((0.010, 0.010, 0.011), 0.42, 0.0, 0.15)
    loft("Strap", rubber, edge(around(0, 0, 2 * half, tall), [0.14] * 4, 0.0, 0.42, 0.16), parent=root)
    end = p.get("end", 0.9)
    for s in (-1, 1):
        loft("End", rubber, edge(around(s * (half - end / 2), 0, end, tall + 0.05), [0.16] * 4, 0.0, 0.48, 0.14), parent=root)
        for v in (-1, 1):
            x, y = p["posts"][0] * s, p["posts"][1] * v
            tube("Post", m["chrome"], [(x, y * 0.6, 0.20), (x, y * 0.92, 0.20)], 0.10, parent=root)
            ball = disc("Ball", [(0.24 * math.cos(math.radians(a)), 0.22 + 0.24 * math.sin(math.radians(a))) for a in range(-50, 91, 10)], m["chrome"], root, x, y)
            ball.name = "Ball"
    # The pattern is cut into the rubber.
    shapes, step = [], p.get("step", 0.46)
    inner, low = half - end - 0.05, tall / 2 - 0.10
    k = -inner - 2 * low
    while k < inner + 2 * low:
        for way in (1, -1):
            a, b = Vector((k, -low * way)), Vector((k + 2 * low * 0.75, low * way))
            t1, t2 = max(0.0, (-inner - a.x) / (b.x - a.x)), min(1.0, (inner - a.x) / (b.x - a.x))
            if t2 > t1:
                shapes.append((a.lerp(b, t1), a.lerp(b, t2)))
        k += step
    for i, (a, b) in enumerate(shapes):
        tube("Cut", m["hole"], [(a.x, a.y, 0.405), (b.x, b.y, 0.405)], 0.022, parent=root)
    if "text" in p:
        word = write(p["text"], fonts["old"], 0.62 * tall, 0, 0, paint((0.030, 0.030, 0.032), 0.35), 1.1, z=0.425)
        word.parent = root
    root.rotation_euler.z = math.radians(p.get("turn", 0.0))


PARTS = {f.__name__: f for f in (mesh, tubes, cloth, panel, board, piping, prints, letters, plate, oval, screws, vent, tread, slots, stars, cap, handle)}


# ---------------------------------------------------------------- corners of the box

def make_corners(spec, m):
    """Protectors that follow the round edge of the box. where: "all" or "bottom" or "top"."""
    p = spec["corners"]
    w, h, (wide, tall), rise = spec["width"] / 2 + 0.04, spec["height"] / 2 + 0.04, p["size"], p.get("rise", 0.08)
    rim, soft, mat = TOP + spec["recess"], spec["soft"], finish(p, m)
    for sy in {"all": (-1, 1), "bottom": (-1,), "top": (1,)}[p.get("where", "all")]:
        for sx in (-1, 1):
            box = (min(sx * w, sx * (w - wide)), min(sy * h, sy * (h - tall)), max(sx * w, sx * (w - wide)), max(sy * h, sy * (h - tall)))
            radii = [0.08] * 4
            outer = {(1, 1): 0, (-1, 1): 1, (-1, -1): 2, (1, -1): 3}[sx, sy]
            radii[outer], radii[(outer + 2) % 4] = spec["corner"] + 0.04, p.get("inner", 0.40)
            turn = [math.radians(a) for a in range(0, 91, 6)]
            rings = [(ring(box, radii), rim - 1.4), (ring(box, radii), rim - soft)]
            rings += [(ring(box, radii, soft * (1 - math.cos(a))), rim + rise - (soft + rise) * (1 - math.sin(a))) for a in turn]
            loft("Corner", mat, rings, smooth=60)
            for nx, ny in p.get("nails", []):
                screw(sx * (w - nx), sy * (h - ny), spec["recess"] + rise, p.get("nail", 0.12), finish({"finish": "metal", "color": p.get("nail_color", (0.7, 0.7, 0.7))}, m), m, p.get("cross", False))


# ---------------------------------------------------------------- knobs

def make_pointer_knob(m, x, y, r, mat, mark, turn=0.5):
    """A chicken head: a round foot, and a beak that points at the number. r: from the middle to its tip."""
    root = scene.empty("Knob", (x, y, TOP))
    disc("Foot", scene.rounded([(0.74 * r, 0.0), (0.74 * r, 0.14), (0.0, 0.18)], 0.04), mat, root)
    wide, tail, tip = 0.30 * r, 0.72 * r, 0.055 * r

    def outline(k, inset):
        a = [(-(wide - inset) * math.cos(t), -tail + wide - (wide - inset) * math.sin(t)) for t in np.linspace(0, math.pi, 15)]
        b = [((tip - 0.3 * inset) * math.cos(t), r - tip - inset * 1.5 + (tip - 0.3 * inset) * math.sin(t)) for t in np.linspace(0, math.pi, 7)]
        return [(px * k, py * k) for px, py in a + b]

    rings = [(outline(1.0, 0.0), 0.12), (outline(0.99, 0.0), 0.60)]
    rings += [(outline(0.985, 0.10 * r * (1 - math.cos(math.radians(a)))), 0.60 + 0.20 * math.sin(math.radians(a))) for a in range(15, 91, 15)]
    loft("Beak", mat, rings, parent=root, smooth=50)
    block("Line", mark, around(0, 0.50 * r, 0.075 * r, 0.62 * r), 0.70, 0.812, 0.01, 0.004, root)
    root.rotation_euler.z = math.radians(geo.KNOB_SWEEP * (0.5 - turn))
    return root


def make_round_knob(m, x, y, r, turn=0.5):
    """A black knob with a grip and a white line."""
    root = scene.empty("Knob", (x, y, TOP))
    body = scene.rounded([(r, 0.02), (r, 0.14), (0.93 * r, 0.20), (0.88 * r, 0.72), (0.4 * r, 0.72)], 0.05)

    def grip(angle, i):
        return 1.0 - (0.045 if 8 < i < len(body) - 4 else 0.0) * max(0.0, math.cos(18 * angle)) ** 2

    disc("Body", body + [(0.0, 0.72)], m["fluted"], root, shape=grip, segments=432)
    block("Line", m["white"], around(0, 0.50 * r, 0.085 * r, 0.72 * r), 0.60, 0.732, 0.01, 0.003, root)
    side = block("Side", m["white"], around(0, 0.945 * r, 0.085 * r, 0.10 * r), 0.10, 0.225, 0.005, 0.003, root)
    side.name = "Side"
    root.rotation_euler.z = math.radians(geo.KNOB_SWEEP * (0.5 - turn))
    return root


def make_metal_knob(m, x, y, r, turn=0.5):
    """A disc of turned aluminium with a black ring on it and a silver middle."""
    root, still = scene.empty("Knob", (x, y, TOP)), scene.empty("Still", (x, y, TOP))
    disc("Disc", scene.rounded([(r, 0.0), (r, 0.14), (0.0, 0.20)], 0.03), heads.spun("Disc", (0.66, 0.66, 0.67), heads.RAYS, still), root, segments=192)
    ring_ = scene.rounded([(0.60 * r, 0.10), (0.56 * r, 0.62), (0.3 * r, 0.62)], 0.04)
    disc("Ring", ring_ + [(0.0, 0.62)], m["fluted"], root, shape=lambda a, i: 1.0 - (0.05 if i < len(ring_) - 6 else 0.0) * max(0.0, math.cos(14 * a)) ** 2, segments=392)
    disc("Cap", scene.rounded([(0.42 * r, 0.58), (0.42 * r, 0.68), (0.0, 0.68)], 0.015), heads.spun("Cap", (0.86, 0.80, 0.74), heads.RAYS[3:] + heads.RAYS[:3], still), root)
    block("Line", m["hole"], around(0, 0.24 * r, 0.07 * r, 0.34 * r), 0.60, 0.688, 0.01, 0.002, root)
    block("Mark", m["hole"], around(0, 0.80 * r, 0.075 * r, 0.32 * r), 0.10, 0.20, 0.01, 0.002, root)
    root.rotation_euler.z = math.radians(geo.KNOB_SWEEP * (0.5 - turn))
    return root


def make_silver_knob(m, x, y, r, turn=0.5):
    """A black foot, and a high silver middle with a black line."""
    root, still = scene.empty("Knob", (x, y, TOP)), scene.empty("Still", (x, y, TOP))
    foot = scene.rounded([(r, 0.0), (r, 0.22), (0.80 * r, 0.40), (0.4 * r, 0.40)], 0.05)
    disc("Foot", foot + [(0.0, 0.40)], m["fluted"], root, shape=lambda a, i: 1.0 - (0.05 if i < len(foot) - 6 else 0.0) * max(0.0, math.cos(16 * a)) ** 2, segments=384)
    disc("Cap", scene.rounded([(0.62 * r, 0.36), (0.58 * r, 0.80), (0.0, 0.84)], 0.05), heads.spun("Cap", (0.88, 0.88, 0.88), heads.RAYS, still), root)
    block("Line", m["hole"], around(0, 0.36 * r, 0.10 * r, 0.42 * r), 0.60, 0.850, 0.01, 0.002, root)
    block("Mark", m["white"], around(0, 0.86 * r, 0.07 * r, 0.20 * r), 0.20, 0.385, 0.005, 0.002, root)
    root.rotation_euler.z = math.radians(geo.KNOB_SWEEP * (0.5 - turn))
    return root


def dot(name, m, x, y, r, z, root):
    return disc(name, [(r, z - 0.05), (r, z), (0.0, z + 0.3 * r)], m["white"], root, x, y, segments=32)


def make_saucer_knob(m, x, y, r, turn=0.5):
    """A wide black skirt with a white dot, and a grip with grooves whose top is smooth and a little domed."""
    root = scene.empty("Knob", (x, y, TOP))
    disc("Skirt", scene.rounded([(r, 0.0), (r, 0.10), (0.70 * r, 0.42), (0.5 * r, 0.46)], 0.05) + [(0.0, 0.46)], m["skirt"], root, segments=192)
    grip = scene.rounded([(0.70 * r, 0.40), (0.67 * r, 0.96), (0.54 * r, 1.12)], 0.05)
    grooves = len(grip) - 3
    disc("Grip", grip + [(0.0, 1.12)], m["fluted"], root, shape=lambda a, i: 1.0 - (0.085 if i < grooves else 0.0) * max(0.0, math.cos(16 * a)) ** 2, segments=512)
    disc("Cap", [(0.54 * r, 1.10)] + [(0.52 * r * math.sin(math.radians(a)), 1.10 + 0.09 * math.cos(math.radians(a))) for a in range(90, -1, -9)], m["black"], root, segments=128)
    mark = dot("Mark", m, 0, 0.83 * r, 0.052 * r, 0.30, root)
    mark.rotation_euler.x = math.radians(-40)
    root.rotation_euler.z = math.radians(geo.KNOB_SWEEP * (0.5 - turn))
    return root


def make_stud_knob(m, x, y, r, turn=0.5):
    """The same, small: a narrow rim with a dot around a grip with fine grooves."""
    root = scene.empty("Knob", (x, y, TOP))
    disc("Rim", scene.rounded([(r, 0.0), (r, 0.12), (0.80 * r, 0.24), (0.5 * r, 0.24)], 0.04) + [(0.0, 0.24)], m["skirt"], root, segments=128)
    grip = scene.rounded([(0.80 * r, 0.20), (0.75 * r, 0.76), (0.58 * r, 0.88)], 0.04)
    grooves = len(grip) - 3
    disc("Grip", grip + [(0.0, 0.88)], m["fluted"], root, shape=lambda a, i: 1.0 - (0.10 if i < grooves else 0.0) * max(0.0, math.cos(14 * a)) ** 2, segments=448)
    disc("Cap", [(0.58 * r, 0.86)] + [(0.56 * r * math.sin(math.radians(a)), 0.86 + 0.05 * math.cos(math.radians(a))) for a in range(90, -1, -9)], m["black"], root, segments=96)
    dot("Mark", m, 0, 0.885 * r, 0.075 * r, 0.235, root)
    root.rotation_euler.z = math.radians(geo.KNOB_SWEEP * (0.5 - turn))
    return root


def reflecting(name, stops, still, scale, bend=0.0):
    """Polished metal and what it mirrors, from the bottom of the picture to its top. It stays in place while the knob turns.
    stops: (place from 0 to 1, colour). scale: height of the whole, in cm. bend: how much the bands follow the round edge."""
    mat, tree, shader = material(name, Metallic=0.55, Roughness=0.12, Specular_IOR_Level=0.5)
    coords, split, square, scaled, add = (tree.nodes.new(k) for k in ("ShaderNodeTexCoord", "ShaderNodeSeparateXYZ", "ShaderNodeMath", "ShaderNodeMath", "ShaderNodeMath"))
    coords.object = still
    square.operation, scaled.operation, add.operation = "POWER", "MULTIPLY_ADD", "MULTIPLY_ADD"
    square.inputs[1].default_value = 2.0
    scaled.inputs[1].default_value, scaled.inputs[2].default_value = 1.0 / scale, 0.5
    add.inputs[1].default_value = bend / scale ** 2
    ramp = tree.nodes.new("ShaderNodeValToRGB")
    ramp.color_ramp.interpolation = "B_SPLINE"
    elements = ramp.color_ramp.elements
    for i, (place, color) in enumerate(stops):
        element = elements[0] if i == 0 else elements[-1] if i == len(stops) - 1 else elements.new(place)
        element.position, element.color = place, rgba(color)
    link = tree.links.new
    link(coords.outputs["Object"], split.inputs[0])
    link(split.outputs["Y"], scaled.inputs[0])
    link(split.outputs["X"], square.inputs[0])
    link(square.outputs[0], add.inputs[0])
    link(scaled.outputs[0], add.inputs[2])
    link(add.outputs[0], ramp.inputs["Fac"])
    link(ramp.outputs["Color"], shader.inputs["Base Color"])
    return mat


def make_knurled_knob(m, x, y, r, turn=0.5):
    """Chrome: a wall with crossed grooves, a round shoulder and a flat polished top. The hole of its screw shows where it stands."""
    root, still, top, rows = scene.empty("Knob", (x, y, TOP)), scene.empty("Still", (x, y, TOP)), 1.20, 12
    wall = [((1.0 - 0.065 * k / (rows - 1)) * r, 0.05 + 0.85 * k / (rows - 1)) for k in range(rows)]
    disc("Wall", wall + [(0.90 * r, 0.93)], m["nickel"], root, shape=lambda a, i: 1.0 - (0.045 * abs(math.sin(30 * a + math.pi / 2 * (i % 2))) if i < rows else 0.0), segments=720)
    grey, warm = lambda v: (v, v, 1.05 * v), lambda v: (v, 0.88 * v, 0.78 * v)
    shoulder = reflecting("Shoulder", [(0.0, grey(0.75)), (0.10, grey(0.62)), (0.20, grey(0.13)), (0.40, grey(0.20)), (0.60, grey(0.52)), (0.76, grey(0.95)), (0.86, grey(0.90)), (0.93, grey(0.16)), (1.0, grey(0.34))], still, 1.9 * r, 0.55)
    cap = reflecting("Cap", [(0.0, warm(0.42)), (0.20, warm(0.26)), (0.36, warm(0.012)), (0.52, warm(0.20)), (0.66, warm(0.015)), (0.82, warm(0.09)), (1.0, grey(0.01))], still, 1.2 * r, -0.15)
    round_ = [((0.60 + 0.345 * math.cos(math.radians(a))) * r, top - 0.30 + 0.30 * math.sin(math.radians(a))) for a in range(0, 86, 5)]
    disc("Shoulder", [(0.93 * r, top - 0.36)] + round_, shoulder, root, segments=192)
    disc("Rim", [(0.632 * r, top - 0.002), (0.615 * r, top + 0.006), (0.595 * r, top - 0.004)], paint((0.06, 0.06, 0.07), 0.2, 0.8), root, segments=192)
    disc("Cap", [(0.605 * r, top - 0.001), (0.40 * r, top + 0.010), (0.0, top + 0.016)], cap, root, segments=192)
    ball = [(0.12 * r * math.cos(math.radians(a)), 0.12 * r * math.sin(math.radians(a))) for a in range(-80, 81, 10)] + [(0.0, 0.12 * r)]
    rim = disc("Screw rim", [(0.155 * r * c / 0.12, h) for c, h in ((0.12, -0.02), (0.12, 0.004), (0.09, 0.012), (0.075, 0.0))], m["chrome"], root, 0.0, 0.80 * r)
    hole = disc("Hole", ball, m["hole"], root, 0.0, 0.80 * r)
    rim.location.z, hole.location.z = top - 0.055, top - 0.085
    root.rotation_euler.z = math.radians(geo.KNOB_SWEEP * (0.5 - turn))
    return root


def make_knob(m, style, x, y, r, fonts, turn=0.5):
    if style in ("gold", "silver"):
        return heads.make_capped_knob(m, x, y, r, {"gold": (0.92, 0.64, 0.28), "silver": (0.80, 0.79, 0.76)}[style], turn)
    if style == "skirt":
        return heads.make_skirted_knob(m, x, y, r, (0.86, 0.86, 0.88), fonts["wide"], turn)
    if style == "dial":
        return heads.make_skirted_knob(m, x, y, r, None, fonts["plain"], turn, 0)
    if style == "pointer":
        return make_pointer_knob(m, x, y, r, m["fluted"], m["white"], turn)
    if style == "cream":
        return make_pointer_knob(m, x, y, r, paint((0.78, 0.70, 0.52), 0.34, 0.0, 0.3), m["hole"], turn)
    if style in boxes.KNOBS:
        return boxes.KNOBS[style](m, x, y, r, turn=turn)
    if style in classics.KNOBS:
        return classics.KNOBS[style](m, x, y, r, turn)
    return {"round": make_round_knob, "metal": make_metal_knob, "midget": make_silver_knob, "knurled": make_knurled_knob, "saucer": make_saucer_knob, "stud": make_stud_knob}[style](m, x, y, r, turn)


# ---------------------------------------------------------------- switches and lights

def make_toggle(m, x, y, position, size=1.0, nut=None):
    """A small lever. position: 1 = up, 0 = middle, -1 = down. nut: the material of a large one that covers the washer."""
    root = scene.empty("Toggle", (x, y, TOP))
    disc("Washer", scene.rounded([(0.36, 0.0), (0.36, 0.04), (0.0, 0.04)], 0.015), m["nickel"], root)
    disc("Nut", scene.rounded([(0.33, 0.04), (0.33, 0.16), (0.0, 0.18)], 0.02), m["chrome"], root, shape=heads.hexagon, segments=192)
    if nut:
        disc("Cover", scene.rounded([(0.47, 0.0), (0.47, 0.20), (0.40, 0.25), (0.24, 0.25)], 0.03), nut, root, shape=heads.hexagon, segments=192)
    disc("Bushing", scene.rounded([(0.20, 0.14), (0.20, 0.30), (0.13, 0.30)], 0.03) + [(0.10, 0.22), (0.0, 0.22)], m["nickel"], root)
    lever = disc("Lever", scene.rounded([(0.065, 0.0), (0.12, 0.72), (0.105, 0.86), (0.0, 0.88)], 0.05), m["lever"], root)
    lever.location.z = 0.20
    lever.rotation_euler.x = math.radians(-31 * position)
    root.scale = (size,) * 3
    return root


def make_led(m, x, y, r, on, color, bare=False):
    """bare: without the metal ring around it."""
    root = scene.empty("Light", (x, y, TOP))
    if not bare:
        disc("Ring", scene.rounded([(1.5 * r, 0.0), (1.5 * r, 0.05), (1.05 * r, 0.09)], 0.02) + [(1.0 * r, 0.02)], m["nickel"], root)
    dome = [(r, 0.02)] + [(r * math.cos(math.radians(a)), 0.05 + 0.7 * r * math.sin(math.radians(a))) for a in range(0, 91, 10)]
    disc("Lens", dome, glow(color) if on else paint([0.16 * c for c in color], 0.12, 0.0, 1.0), root)
    return root


def make_gem(m, x, y, r, on, color, socket):
    """The jewel of heads.py in another colour."""
    root = heads.make_jewel({**m, "nickel": socket}, x, y, r, False)
    lens = next(ob for ob in scene.tree_of(root) if ob.name.startswith("Lens"))
    lens.data.materials.clear()
    lens.data.materials.append(heads.lit_jewel(r, color) if on else paint([0.20 * c for c in color], 0.10, 0.0, 1.0))
    return root


def make_key(m, x, y, on, color, width, height):
    """A small square push button."""
    root = scene.empty("Key", (x, y, TOP))
    loft("Edge", m["black"], edge(around(0, 0, width + 0.14, height + 0.14), [0.05] * 4, 0.0, 0.06, 0.03), parent=root)
    block("Cap", paint(color, 0.35), around(0, 0, width, height), 0.0, 0.09 if on else 0.30, 0.04, 0.04, root)
    return root


def make_sign(m, s, on, fonts):
    """A clear sheet with a name cut into it. Lamps below shine into its lower edge, and the light comes out where it is cut."""
    left, bottom, right, top = s["box"]
    z, thick, color = TOP + s["z"], 0.10, s["color"]
    root = scene.empty("Sign", (0, 0, 0))
    clear = material("Clear", Base_Color=rgba([0.35 + 0.3 * c for c in color]), Roughness=0.05, Alpha=0.03, Specular_IOR_Level=0.5)[0]
    cut = glow(color, s.get("strength", 1.0)) if on else paint([0.30 + 0.12 * c for c in color], 0.25)
    rim = glow([0.45 * c for c in color], 0.4) if on else paint([0.12 + 0.10 * c for c in color], 0.2)
    loft("Sheet", clear, edge(s["box"], [0.03] * 4, z - thick, z, 0.015), parent=root)
    for x1, y1, x2, y2 in ((left, top, right, top), (left, bottom, left, top), (right, bottom, right, top)):
        tube("Edge", rim if x1 == x2 else cut, [(x1, y1, z - 0.03), (x2, y2, z - 0.03)], 0.022 if x1 == x2 else 0.034, parent=root)
    name = script(s["text"], fonts[s["font"]], s["size"], s["at"][0], s["at"][1], cut, z + 0.012, 0.006, s.get("grow", 0.0), s.get("spacing", 1.0), parent=root)
    name.scale.x = s.get("stretch", 1.0)
    for x1, y1, x2, y2, width in s.get("lines", []):
        tube("Cut", cut, [(x1, y1, z + 0.010), (x2, y2, z + 0.010)], width / 2, parent=root)
    for x, y in s.get("screws", []):
        head = screw(x, y, s["z"], 0.13, m["nickel"], m)
        head.parent = root
    return root


def make_hanging_plug(m, x, y, s):
    """An angled plug whose cable hangs down over the front of the amp."""
    root = scene.empty("Plug", (x, y, TOP))
    disc("Plug", scene.rounded([(0.33, 0.08), (0.33, 0.50), (0.24, 0.54), (0.0, 0.54)], 0.06), m["nickel"], root)
    dx, end, over = s["hang"][0] - x, s["hang"][1] - y, s["hang"][2]
    tube("Sleeve", m["nickel"], [(0, -0.22, 0.32), (0.2 * dx, -0.56, 0.32)], 0.165, parent=root)
    tube("Cable", m["dull"], [(0.18 * dx, -0.50, 0.32), (0.5 * dx, -0.95, 0.34), (dx, -1.6, over), (dx, 0.5 * (end - 1.6), over), (dx, end, over)], 0.105, True, root)
    return root


def make_switch(m, s, on, fonts):
    """on: whether it is on, or which of three positions it has."""
    kind, x, y = s["kind"], s["x"], s["y"]
    if kind in boxes.SWITCHES or kind in classics.SWITCHES:
        made = (boxes.SWITCHES.get(kind) or classics.SWITCHES[kind])(m, s, on)
        return made if isinstance(made, list) else [made]
    color = s.get("color", (1.0, 0.018, 0.010))
    if kind == "toggle":
        up = -1 if s.get("flip") else 1
        painted = {**m, "lever": paint(s["tip"], 0.30, 0.0, 0.5)} if "tip" in s else m
        root = make_toggle(painted, x, y, (1 - int(on)) if s.get("positions") == 3 else (up if on else s.get("rest", -up)), s.get("size", 1.0), m[s["nut"]] if "nut" in s else None)
        root.rotation_euler.z = math.radians(s.get("turn", 0.0))        # for a lever that goes sideways
        return [root]
    if kind == "knob":                                  # one that does nothing here
        return [make_knob(m, s["style"], x, y, s["r"], fonts, s.get("turn", 0.5))]
    if kind == "rotary":
        return [make_silver_knob(m, x, y, s["r"], (0.28, 0.5, 0.72)[int(on)])]
    if kind == "led":
        if s.get("lit_only") and not on:                # another lamp at the same place is drawn when it is dark
            return []
        root = make_led(m, x, y, s["r"], on, color, s.get("bare", False))
        root.location.z += s.get("rise", 0.0)           # for one that sits on a button
        return [root]
    if kind == "gem":
        return [make_gem(m, x, y, s["r"], on, color, m[s.get("socket", "nickel")])]
    if kind == "key":
        roots = [make_key(m, x, y, on, s["cap"], *s["size"])]
        if "led" in s:
            roots.append(make_led(m, *s["led"], on, color, "led_on_cap" in s))
            roots[-1].location.z += (0.07 if on else 0.28) if "led_on_cap" in s else 0.0
        return roots
    if kind == "pull":
        return [make_led(m, x, y, s["r"], on, color, s.get("bare", False))]
    if kind == "plug":
        return [make_hanging_plug(m, x, y, s)] if on else []
    if kind == "rocker":
        root = heads.make_rocker(m, x, y, on, s.get("lamp", False), window=s.get("window", False))
        root.scale = (s.get("size", 1.0),) * 3
        return [root]
    if kind == "sign":
        return [make_sign(m, s, on, fonts)]
    if kind == "slide":
        at = 0.5 * int(on) if s.get("positions") == 3 else bool(on) != bool(s.get("flip"))
        return [heads.make_slide_switch(m, x, y, at, s.get("button"), s.get("size", 1.0), s.get("frame", "white"))]
    return None


# ---------------------------------------------------------------- everything together

def make_dial(spec, k, m, fonts):
    """The scale around a knob: numbers, ticks or dots."""
    scale = {**spec.get("scale", {}), **k.get("scale", {})}
    kind, r, x, y = scale.get("kind", "none"), scale.get("radius", geo.knob_of(spec, k)[1]), k["x"], k.get("y", spec.get("knob_y"))
    if kind == "none":
        return
    mat, shapes = m["print"], []
    low, high = scale.get("from", 0), scale.get("to", 10)
    for n in scale.get("at", range(low, high + 1)):
        a = math.radians(90 + geo.KNOB_SWEEP / 2 - geo.KNOB_SWEEP * (n - low) / (high - low))
        c, s, reach = math.cos(a), math.sin(a), r + scale.get("gaps", {}).get(str(n), scale["gap"])
        if kind == "dots":
            shapes.append([(x + reach * c + scale["size"] * math.cos(t), y + reach * s + scale["size"] * math.sin(t)) for t in np.linspace(0, 2 * math.pi, 17)[:-1]])
        elif kind == "ticks" or n % scale.get("every", 1):
            shapes.append(line(x + (reach - 0.06) * c, y + (reach - 0.06) * s, x + (reach + 0.07) * c, y + (reach + 0.07) * s, 0.032))
        else:
            write(str(n), fonts[scale.get("font", "narrow")], scale["size"], x + reach * c, y + reach * s, mat, 0.96, z=TOP + 0.013)
            if scale.get("ticks"):
                shapes.append(line(x + (r + 0.03) * c, y + (r + 0.03) * s, x + (r + scale["ticks"]) * c, y + (r + scale["ticks"]) * s, 0.034))
    if shapes:
        flat("Scale", mat, shapes, 0.013)


def build(spec, m, fonts):
    grain = spec.get("grain", (8.5, 0.55, 0.10, 0.42))
    m["covering"] = {"suede": lambda: heads.suede(spec["covering"]), "tweed": lambda: tweed.tweed(spec), "bark": lambda: bark(spec["covering"], *spec["grain"]), "hardwood": lambda: hardwood(spec)}.get(spec.get("cover"), lambda: heads.vinyl(spec["covering"], *grain))()
    if spec.get("box", True):                           # one without a box is only its chassis
        heads.make_cabinet(spec, m["covering"])
    if "corners" in spec:
        make_corners(spec, m)
    for p in spec["front"]:
        PARTS[p["part"]](p, spec, m, fonts)
    return furnish(spec, m, fonts)


def furnish(spec, m, fonts):
    """Everything that is on every front: knobs with their print, jacks and the slots of sliders."""
    for k in spec["knobs"]:
        if k.get("label"):
            write(k["label"], fonts[spec.get("label_font", "narrow")], k.get("label_size", spec["label_size"]), k["x"], k.get("y", spec.get("knob_y")) + k.get("label_dy", spec["label_dy"]), m["print"], 1.02, z=TOP + 0.013)
        make_dial(spec, k, m, fonts)
    for j in spec.get("jacks", []):
        if j.get("hex"):
            classics.make_hex_jack(m, j["x"], j["y"], j.get("r", 0.49), j.get("turn", 30.0), classics.worn(m) if j.get("worn") else m[j.get("washer", "dull")])
        elif j.get("black"):
            heads.make_black_jack(m, j["x"], j["y"], j.get("r", 0.45))
        else:
            heads.make_nickel_jack(m, j["x"], j["y"], j.get("r", 0.36))
    for f in spec.get("faders", []):
        slot, half = spec["fader_travel"] / 2 + spec.get("slot_more", 0.16), spec.get("slot_width", 0.17) / 2
        across, along = (slot, half) if spec.get("fader_sideways") else (half, slot)
        block("Slot", m["hole"], (f["x"] - across, f["y"] - along, f["x"] + across, f["y"] + along), TOP - 0.02, TOP + 0.012, 0.35 * half, 0.004)
    return [make_knob(m, style, k["x"], k.get("y", spec.get("knob_y")), radius, fonts) for k in spec["knobs"] for style, radius in [geo.knob_of(spec, k)]]


def make_fader(m, x, y, style=None):
    """The cap of a slider: a black block with a ridge, unless the front has a style of its own."""
    if style:
        import ringmod
        import synth

        return (synth.FADERS | ringmod.FADERS)[style](m, x, y)
    root = scene.empty("Fader", (x, y, TOP))
    block("Cap", m["fluted"], around(0, 0, 0.80, 0.46), 0.05, 0.34, 0.05, 0.05, root)
    block("Ridge", m["fluted"], around(0, 0, 0.76, 0.13), 0.30, 0.52, 0.03, 0.04, root)
    block("Line", m["white"], around(0, 0, 0.74, 0.035), 0.48, 0.525, 0.005, 0.002, root)
    return root
