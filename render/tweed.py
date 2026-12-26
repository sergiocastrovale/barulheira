"""Lacquered tweed, the brown cloth of the fifties and a control panel of chrome, for the style "parts". Drawn after photos."""

import bpy
import numpy as np

import heads
from heads import DENSITY, smooth_noise
from scene import material, rgba


def grid(shape):
    return np.mgrid[0:shape[0], 0:shape[1]].astype(float)


def picture(name, box, pixels):
    """An image that lies on the front, and the node that shows it there."""
    left, bottom, right, top = box
    image = bpy.data.images.new(name, pixels.shape[1], pixels.shape[0], alpha=True, float_buffer=True)
    image.colorspace_settings.name, image.alpha_mode = "Non-Color", "CHANNEL_PACKED"
    image.pixels.foreach_set(pixels.astype(np.float32).ravel())
    image.update()

    def node(tree):
        coords, place, shown = (tree.nodes.new(kind) for kind in ("ShaderNodeTexCoord", "ShaderNodeMapping", "ShaderNodeTexImage"))
        place.inputs["Location"].default_value = (-left / (right - left), -bottom / (top - bottom), 0)
        place.inputs["Scale"].default_value = (1 / (right - left), 1 / (top - bottom), 1)
        shown.image, shown.extension = image, "EXTEND"
        tree.links.new(coords.outputs["Object"], place.inputs[0])
        tree.links.new(place.outputs[0], shown.inputs["Vector"])
        return shown

    return node


def twill(shape, rng, pitch=0.205, row_height=0.046, fall=0.86):
    """How much of the light thread one sees, and where it is highest. Its stripes go down to the right, one step for every row."""
    y, x = grid(shape)
    y += 1.3 * smooth_noise(shape, (160, 340), rng)
    x += 1.3 * smooth_noise(shape, (300, 200), rng)
    row = np.floor(y / (row_height * DENSITY)).astype(np.int64)
    across = (y / (row_height * DENSITY)) % 1.0
    steps = row + 0.5 * across                       # the threads bulge, so the steps between them are not as hard as the count says
    phase = x / (pitch * DENSITY) + steps * row_height / fall / pitch
    column, along = np.floor(phase).astype(np.int64), phase % 1.0
    shade = rng.uniform(0.80, 1.16, 8192)[(row * 7919 + column * 104729) % 8192]
    light = np.clip(np.sin(np.pi * np.clip(along / 0.62, 0, 1)) * 1.7, 0, 1)
    return light, np.sin(np.pi * across) ** 0.5, shade


def tweed(spec):
    """The covering of the whole box. "covering" is the light thread, "covering_dark" the one between."""
    w, h = spec["width"] / 2 + 0.2, spec["height"] / 2 + 0.2
    shape = (round(2 * h * DENSITY), round(2 * w * DENSITY))
    rng = np.random.default_rng(11)
    light, thread, shade = twill(shape, rng)
    bright, dark = (np.array(spec[k]) for k in ("covering", "covering_dark"))
    fine = 0.86 + 0.14 * thread
    color = dark * (0.75 + 0.45 * thread)[..., None] * (1 - light[..., None]) + bright * (shade * fine)[..., None] * light[..., None]
    # The lacquer has turned darker in some places than in others.
    age = 1.0 + spec.get("age", 0.10) * (smooth_noise(shape, (210, 420), rng) + 0.6 * smooth_noise(shape, (60, 90), rng))
    pixels = np.ones((*shape, 4))
    pixels[..., :3] = np.clip(color * np.stack([age ** 0.8, age, age ** 1.25], -1), 0, 1)
    pixels[..., 3] = 0.25 + 0.75 * light * thread

    mat, tree, shader = material("Tweed", Roughness=0.46, Specular_IOR_Level=0.35, Coat_Weight=0.12, Coat_Roughness=0.35)
    shown = picture("Tweed", (-w, -h, w, h), pixels)(tree)
    bump = tree.nodes.new("ShaderNodeBump")
    bump.inputs["Strength"].default_value, bump.inputs["Distance"].default_value = 0.65, 0.022
    tree.links.new(shown.outputs["Color"], shader.inputs["Base Color"])
    tree.links.new(shown.outputs["Alpha"], bump.inputs["Height"])
    tree.links.new(bump.outputs["Normal"], shader.inputs["Normal"])
    return mat


def oxblood_weave(shape, rng):
    """Dark brown cloth with pairs of thin pale threads from side to side, and darker posts from top to bottom."""
    y, x = grid(shape)
    y += 1.8 * smooth_noise(shape, (90, 420), rng) + 0.5 * smooth_noise(shape, (12, 40), rng)
    x += 1.6 * smooth_noise(shape, (320, 90), rng)
    pitch, post = 0.37 * DENSITY, 0.62 * DENSITY
    row, v, u = np.floor(y / pitch).astype(np.int64), (y / pitch) % 1.0, (x / post) % 1.0
    fine_x, fine_y = ((np.sin(np.pi * ((a / (0.062 * DENSITY)) % 1.0))) for a in (x, y))
    over = (np.floor(x / (0.062 * DENSITY)) + np.floor(y / (0.062 * DENSITY))) % 2
    speck = rng.uniform(0.55, 1.35, 65536)[(np.floor(x / (0.062 * DENSITY)).astype(np.int64) * 31 + np.floor(y / (0.062 * DENSITY)).astype(np.int64) * 7919) % 65536]
    ground = (0.35 + 0.65 * np.where(over > 0, fine_x, fine_y)) * speck * (1.0 - 0.38 * np.exp(-((u - 0.5) / 0.16) ** 2))
    along = 0.72 + 0.28 * np.sin(2 * np.pi * x / (0.31 * DENSITY) + 1.7 * row)
    glint = rng.uniform(0.70, 1.15, 65536)[(row * 7919 + (x / 7).astype(np.int64) * 31) % 65536]
    upper, lower = (np.exp(-((v - at) / 0.052) ** 2) for at in (0.56, 0.42))
    thread = np.clip(upper * along * glint + 0.62 * lower * (1.4 - along) * glint, 0, 1)
    color = ground[..., None] * np.array([0.043, 0.0165, 0.0125]) * (1 - thread[..., None]) + thread[..., None] * np.array([0.46, 0.225, 0.150])
    return np.clip(0.4 * ground + 0.8 * thread, 0, 1), color


def mirror(p):
    """Chrome in a dark room. "color" is the room and "glow" what shines warm in it, both as they look."""
    x1, y1, x2, y2 = p["box"]
    shape = (round((y2 - y1) * 24), round((x2 - x1) * 24))
    rng = np.random.default_rng(p.get("seed", 3))
    y, x = grid(shape)
    slanted = np.zeros(shape)
    for middle, width, strength in p.get("glows", []):
        at = (x / shape[1] - middle + 0.05 * (y / shape[0] - 0.5)) / width
        slanted += strength * np.exp(-at ** 4)
    room = np.clip(0.22 + 0.16 * smooth_noise(shape, (400, 70), rng) + slanted, 0, 1) * (0.72 + 0.5 * y / shape[0])
    pixels = np.ones((*shape, 4))
    pixels[..., :3] = np.array(p["color"]) * (1 - room[..., None]) + np.array(p["glow"]) * room[..., None]
    mat, tree, shader = material("Mirror", Metallic=p.get("metallic", 0.55), Roughness=p.get("roughness", 0.16), Specular_IOR_Level=0.6)
    tree.links.new(picture("Mirror", p["box"], pixels)(tree).outputs["Color"], shader.inputs["Base Color"])
    return mat


heads.WEAVES.update(oxblood=oxblood_weave)
