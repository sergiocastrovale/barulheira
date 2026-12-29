"""Knobs of the pedals after photos that boxes.py does not have yet: turned aluminium, smooth black, white, lilac, oxblood and more."""

import math

import bmesh
import bpy
import geometry as geo
import parts as kit
import scene
from classics import make_chicken_knob
from boxes import BRIGHT, Nodes, make_flange_knob, make_fluted_knob, make_ribbed_knob, stripe
from heads import RAYS, Lettering, around, block, disc, edge, loft, spun, write
from scene import TOP, material, rgba

GOLD = (0.93, 0.66, 0.33)


def turned(root, style, turn):
    root.rotation_euler.z = math.radians(geo.knob_angle(style, turn))
    return root


def scored(color, roughness=0.34):
    """A metal face with fine straight scratches, all one way. Not all metal, or it would be as dark as the room that it reflects."""
    mat, tree, shader = material("Scored", Metallic=0.40, Roughness=roughness)
    n = Nodes(tree)
    lines = n.noise(1.6, 7.0, (30.0, 0.5, 1.0))
    n.links.new(n.blend(lines, [0.80 * c for c in color], [min(1.0, 1.14 * c) for c in color]), shader.inputs["Base Color"])
    n.links.new(n.bump(lines, 0.10, 0.008), shader.inputs["Normal"])
    return mat


def paler(mat, metallic=0.5):
    """The same metal, less like a mirror."""
    next(n for n in mat.node_tree.nodes if n.type == "BSDF_PRINCIPLED").inputs["Metallic"].default_value = metallic
    return mat


def make_domed_knob(m, x, y, r, turn=0.5):
    """Slim and black. Its lower half has ribs, its upper half is smooth and ends in a low dome with a short white mark near the rim."""
    root, top = scene.empty("Knob", (x, y, TOP)), 1.36
    satin = kit.paint((0.0125, 0.0120, 0.0135), 0.30, 0.0, 0.18, 0.42)
    low = [(0.97 * r, 0.04), (r, 0.09), (r, 0.50), (0.985 * r, 0.60)]
    dome = [(0.94 * r, 0.66), (0.925 * r, top - 0.10), (0.90 * r, top - 0.03), (0.84 * r, top + 0.02), (0.70 * r, top + 0.055), (0.45 * r, top + 0.085), (0.0, top + 0.10)]
    disc("Body", low + dome, satin, root, shape=lambda a, i: 1.0 - 0.050 * (0.5 + 0.5 * math.cos(40 * a)) if i < 4 else 1.0, segments=640)
    stripe(m["white"], [(0.53 * r, top + 0.083), (0.70 * r, top + 0.064), (0.84 * r, top + 0.029), (0.885 * r, top - 0.006)], 0.155 * r, root)
    return turned(root, "domed", turn)


def make_hoop_knob(m, x, y, r, turn=0.5):
    """The lower one of two knobs on the same axis: a black ring with ribs, a flat top and a short white mark."""
    root, top = scene.empty("Knob", (x, y, TOP)), 0.56
    satin = kit.paint((0.0125, 0.0120, 0.0135), 0.34, 0.0, 0.18, 0.42)
    wall = [(0.98 * r, 0.04), (r, 0.10), (0.985 * r, top - 0.10), (0.965 * r, top - 0.03)]
    disc("Body", wall + [(0.93 * r, top), (0.60 * r, top + 0.01), (0.0, top + 0.01)], satin, root, shape=lambda a, i: 1.0 - 0.045 * (0.5 + 0.5 * math.cos(44 * a)) if i < 3 else 1.0, segments=704)
    stripe(m["white"], [(0.72 * r, top + 0.012), (0.93 * r, top + 0.006)], 0.115 * r, root)
    return turned(root, "hoop", turn)


def make_pin_knob(m, x, y, r, turn=0.5):
    """The upper one: slim and high, with ribs and a white line from its middle to its edge."""
    root, top = scene.empty("Knob", (x, y, TOP)), 1.62
    satin = kit.paint((0.0125, 0.0120, 0.0135), 0.30, 0.0, 0.18, 0.42)
    body = [(0.96 * r, 0.57), (r, 0.62), (0.97 * r, top - 0.12)] + scene.rounded([(0.95 * r, top - 0.08), (0.93 * r, top), (0.0, top + 0.03)], 0.06)
    disc("Body", body, satin, root, shape=lambda a, i: 1.0 - 0.06 * (0.5 + 0.5 * math.cos(24 * a)) if i < 3 else 1.0, segments=480)
    stripe(m["white"], [(0.12 * r, top + 0.034), (0.80 * r, top + 0.016)], 0.20 * r, root)
    return turned(root, "pin", turn)


def make_collar_knob(m, x, y, r, turn=0.5):
    """The lower one of the crown: a wide black ring with fine ribs, a polished edge and a white dot."""
    root, top = scene.empty("Knob", (x, y, TOP)), 0.56
    satin = kit.paint((0.0130, 0.0130, 0.0140), 0.30, 0.0, 0.18, 0.42)
    wall = [(0.98 * r, 0.04), (r, 0.10), (0.99 * r, top - 0.12), (0.975 * r, top - 0.05)]
    disc("Body", wall + [(0.95 * r, top), (0.92 * r, top + 0.01), (0.0, top)], satin, root, shape=lambda a, i: 1.0 - 0.020 * (0.5 + 0.5 * math.cos(72 * a)) if i < 3 else 1.0, segments=1152)
    block("Dot", m["white"], around(0, 0.885 * r, 0.085 * r, 0.085 * r), top - 0.05, top + 0.016, 0.04 * r, 0.003, root)
    return turned(root, "collar", turn)


def make_crown_knob(m, x, y, r, turn=0.5):
    """The upper one of two on the same axis: a plain black cylinder with a white dot near its edge."""
    root, top = scene.empty("Knob", (x, y, TOP)), 1.50
    satin = material("Satin plastic", Base_Color=rgba((0.0135, 0.0135, 0.0145)), Roughness=0.34, Specular_IOR_Level=0.42)[0]
    disc("Body", [(0.99 * r, 0.57)] + scene.rounded([(r, 0.60), (0.965 * r, top), (0.0, top + 0.01)], 0.07), satin, root, segments=192)
    block("Dot", m["white"], around(0, 0.70 * r, 0.13 * r, 0.13 * r), top - 0.05, top + 0.014, 0.05 * r, 0.003, root)
    return turned(root, "crown", turn)


def aluminium(style, color):
    """A thick disc of solid metal: a scored face, a polished edge, and a black line from halfway out to the rim."""
    def make(m, x, y, r, turn=0.5):
        root, top = scene.empty("Knob", (x, y, TOP)), 1.02
        side = kit.paint([0.80 * c for c in color], 0.22, 0.60)
        disc("Wall", [(0.95 * r, 0.05), (0.985 * r, 0.09), (0.985 * r, top - 0.10), (0.925 * r, top - 0.02), (0.915 * r, top)], side, root, segments=192)
        disc("Face", [(0.920 * r, top - 0.004), (0.0, top - 0.004)], scored(color), root, segments=192)
        block("Line", m["hole"], around(0, 0.665 * r, 0.085 * r, 0.50 * r), top - 0.04, top + 0.003, 0.004, 0.002, root)
        return turned(root, style, turn)

    return make


def make_lobed_knob(m, x, y, r, turn=0.5):
    """Shiny black plastic: a wide round foot, a body with seven hollows for the fingers, and a cream line on its arched top."""
    root, foot, neck, top = scene.empty("Knob", (x, y, TOP)), 0.42, 0.86 * r, 1.72
    gloss = material("Gloss", Base_Color=rgba((0.0075, 0.0075, 0.0085)), Roughness=0.13, Specular_IOR_Level=0.5, Coat_Weight=0.4, Coat_Roughness=0.04)[0]
    cream = kit.paint((0.78, 0.68, 0.45), 0.45)
    body = [(0.975 * r, 0.03), (r, 0.08), (r, 0.20), (0.97 * r, 0.30), (0.92 * r, foot), (neck + 0.02 * r, foot + 0.10)]
    walls = [(neck - 0.03 * r * k / 4, foot + 0.12 + (top - 0.30 - foot - 0.12) * k / 4) for k in range(5)]
    crown = [(0.79 * r, top - 0.15), (0.73 * r, top - 0.07), (0.62 * r, top - 0.02), (0.40 * r, top + 0.01), (0.0, top + 0.02)]
    points = body + walls + crown

    def hollows(angle, i):
        deep = {len(body) - 1: 0.5}.get(i, 1.0 if len(body) <= i < len(body) + len(walls) else {len(body) + len(walls): 0.9, len(body) + len(walls) + 1: 0.45, len(body) + len(walls) + 2: 0.12}.get(i, 0.0))
        return 1.0 - 0.135 * deep * (0.5 - 0.5 * math.cos(7 * (angle - math.pi / 2))) ** 1.7

    disc("Body", points, gloss, root, shape=hollows, segments=560)
    over = 0.008
    stripe(cream, [(0.10 * r, top + 0.018 + over), (0.40 * r, top + 0.01 + over), (0.62 * r, top - 0.02 + over), (0.73 * r, top - 0.07 + over), (0.79 * r + over, top - 0.15)], 0.070 * r, root)
    return turned(root, "lobed", turn)


def make_jet_knob(m, x, y, r, turn=0.5):
    """Shiny black plastic like a lens, with seven shallow hollows at its rim, a thin cream line from its middle, and a dot on the foot."""
    root, top = scene.empty("Knob", (x, y, TOP)), 1.40 * r
    gloss = material("Gloss", Base_Color=rgba((0.0075, 0.0075, 0.0085)), Roughness=0.12, Specular_IOR_Level=0.5, Coat_Weight=0.4, Coat_Roughness=0.04)[0]
    cream = kit.paint((0.82, 0.74, 0.55), 0.45)
    disc("Foot", scene.rounded([(r, 0.03), (r, 0.20), (0.0, 0.24)], 0.05), gloss, root, segments=192)
    walls = [(0.90 * r, 0.20 + (top - 0.40) * k / 4) for k in range(5)]
    crown = [(0.875 * r, top - 0.11), (0.83 * r, top - 0.055), (0.74 * r, top - 0.018), (0.50 * r, top + 0.008), (0.25 * r, top + 0.018), (0.0, top + 0.02)]

    def hollows(angle, i):
        deep = 1.0 if i < len(walls) else (0.9, 0.55, 0.15)[i - len(walls)] if i < len(walls) + 3 else 0.0
        return 1.0 - 0.085 * deep * (0.5 - 0.5 * math.cos(7 * (angle - math.pi / 2))) ** 1.5

    disc("Body", walls + crown, gloss, root, shape=hollows, segments=560)
    stripe(cream, [(0.0, top + 0.028), (0.25 * r, top + 0.026), (0.50 * r, top + 0.016), (0.66 * r, top - 0.002)], 0.048 * r, root)
    disc("Dot", [(0.055 * r, 0.0), (0.055 * r, 0.03), (0.0, 0.03)], cream, root, segments=24).location = (0.0, 0.955 * r, 0.215)
    return turned(root, "jet", turn)


def make_oxblood_knob(m, x, y, r, turn=0.5):
    """Dark red bakelite, as on old radios: a smooth cap over a milled skirt, with a pointed nose that carries a bright mark. r: without the nose."""
    root, top = scene.empty("Knob", (x, y, TOP)), 1.18
    red = material("Oxblood", Base_Color=rgba((0.060, 0.0085, 0.0060)), Roughness=0.17, Specular_IOR_Level=0.5, Coat_Weight=0.5, Coat_Roughness=0.05)[0]
    dull = kit.paint((0.046, 0.0070, 0.0050), 0.34)
    skirt = [(0.97 * r, 0.05), (r, 0.10), (r, 0.52), (0.975 * r, 0.56), (0.90 * r, 0.58)]
    disc("Skirt", skirt, dull, root, shape=lambda a, i: 1.0 - 0.030 * (0.5 + 0.5 * math.cos(80 * a)) if i < 3 else 1.0, segments=960)
    cap = [(0.90 * r, 0.50), (0.895 * r, top - 0.18)] + [(0.895 * r - 0.16 + 0.16 * math.cos(math.radians(a)), top - 0.18 + 0.16 * math.sin(math.radians(a))) for a in range(12, 91, 13)]
    disc("Cap", cap + [(0.40 * r, top + 0.005), (0.0, top + 0.015)], red, root, segments=192)
    tip = 1.265 * r

    def nose(inset):
        flank = [(0.34 * r, 0.90 * r), (0.17 * r, 1.03 * r), (0.085 * r, 1.14 * r), (0.060 * r, tip)]
        right = [(px - inset, py - 0.5 * inset) for px, py in flank]
        return right + [(-px, py) for px, py in reversed(right)]

    loft("Beak", red, [(nose(0.0), 0.08), (nose(0.0), 0.44), (nose(0.02), 0.52), (nose(0.05), 0.545)], parent=root, smooth=50)
    block("Line", kit.paint((0.74, 0.70, 0.64), 0.30, 0.6), around(0, 1.10 * r, 0.075 * r, 0.33 * r), 0.42, 0.62, 0.02, 0.02, root)
    return turned(root, "oxblood", turn)


def make_lilac_knob(m, x, y, r, turn=0.5):
    """Coloured metal with a milled edge. A dark groove runs around its turned face, and a white bar from near the middle to the rim."""
    root, still, top = scene.empty("Knob", (x, y, TOP)), scene.empty("Still", (x, y, TOP)), 1.12
    color = (0.74, 0.42, 0.72)
    side = kit.paint([0.80 * c for c in color], 0.24, 0.6)
    wall = [(0.96 * r, 0.05), (r, 0.10), (r, top - 0.18), (0.985 * r, top - 0.12), (0.93 * r, top - 0.02), (0.90 * r, top)]
    disc("Wall", wall + [(0.5 * r, top)], side, root, shape=lambda a, i: 1.0 - 0.028 * (0.5 + 0.5 * math.cos(96 * a)) if i < 3 else 1.0, segments=1152)
    disc("Face", [(0.915 * r, top + 0.003), (0.0, top + 0.003)], paler(spun("Face", color, BRIGHT, still, 0.36)), root, segments=192)
    groove = kit.paint((0.050, 0.014, 0.050), 0.45)
    disc("Groove", [(0.735 * r, top + 0.005), (0.690 * r, top + 0.005)], groove, root, segments=192)
    block("Line", kit.paint((0.90, 0.87, 0.90), 0.40), around(0, 0.52 * r, 0.185 * r, 0.80 * r), top - 0.03, top + 0.010, 0.01, 0.003, root)
    return turned(root, "lilac", turn)


def make_snow_knob(m, x, y, r, turn=0.5):
    """Small and white, milled at its foot, with a turned disc let into its top, and a short nose with a black notch. r: without the nose."""
    root, still, top = scene.empty("Knob", (x, y, TOP)), scene.empty("Still", (x, y, TOP)), 1.10
    white = kit.paint((0.80, 0.80, 0.79), 0.32, 0.0, 0.2)
    disc("Skirt", [(0.97 * r, 0.04), (r, 0.09), (r, 0.44), (0.96 * r, 0.50), (0.90 * r, 0.52)], white, root, shape=lambda a, i: 1.0 - 0.045 * (0.5 + 0.5 * math.cos(48 * a)) if i < 3 else 1.0, segments=768)
    disc("Cap", scene.rounded([(0.90 * r, 0.45), (0.885 * r, top), (0.0, top)], 0.05), white, root, segments=192)
    disc("Inlay", scene.rounded([(0.735 * r, top - 0.03), (0.735 * r, top + 0.012), (0.0, top + 0.012)], 0.010), spun("Inlay", (0.95, 0.95, 0.94), BRIGHT, still, 0.42), root, segments=192)

    def nose(inset):
        right = [(0.30 * r - inset, 0.84 * r), (0.20 * r - inset, 1.08 * r), (0.15 * r - inset, 1.20 * r - inset)]
        return right + [(-px, py) for px, py in reversed(right)]

    loft("Beak", white, [(nose(0.0), 0.06), (nose(0.0), 0.62), (nose(0.03), 0.68)], parent=root, smooth=50)
    block("Line", m["hole"], around(0, 1.05 * r, 0.10 * r, 0.33 * r), 0.55, 0.690, 0.005, 0.002, root)
    return turned(root, "snow", turn)


def make_smooth_knob(m, x, y, r, turn=0.5):
    """A plain black cylinder, a little narrower at its top, with a short white mark near the edge."""
    root, top = scene.empty("Knob", (x, y, TOP)), 1.32
    satin = material("Satin plastic", Base_Color=rgba((0.0135, 0.0135, 0.0145)), Roughness=0.34, Specular_IOR_Level=0.42)[0]
    disc("Body", scene.rounded([(r, 0.04), (0.955 * r, top), (0.0, top + 0.01)], 0.09), satin, root, segments=192)
    block("Line", m["white"], around(0, 0.715 * r, 0.070 * r, 0.30 * r), top - 0.05, top + 0.014, 0.012, 0.003, root)
    return turned(root, "smooth", turn)


def make_drum_knob(m, x, y, r, turn=0.5):
    """Black rubber with straight ribs down its side, a flat face and a thin line from its middle to the rim."""
    root, top = scene.empty("Knob", (x, y, TOP)), 1.62
    black, face = kit.paint((0.0115, 0.0110, 0.0105), 0.42), kit.paint((0.029, 0.0275, 0.025), 0.50, 0.0, 0.0, 0.35)
    wall = [(0.99 * r, 0.04), (r, 0.10), (0.975 * r, 0.80), (0.950 * r, top - 0.12), (0.945 * r, top - 0.05)]
    disc("Body", wall + [(0.90 * r, top - 0.01), (0.88 * r, top)], black, root, shape=lambda a, i: 1.0 - 0.045 * (0.5 + 0.5 * math.cos(56 * a)) ** 1.4 if i < 5 else 1.0, segments=896)
    disc("Face", [(0.89 * r, top - 0.002), (0.0, top + 0.004)], face, root, segments=192)
    block("Line", kit.paint((0.80, 0.77, 0.70), 0.45), around(0, 0.44 * r, 0.052 * r, 0.88 * r), top - 0.03, top + 0.012, 0.006, 0.002, root)
    return turned(root, "drum", turn)


def make_barrel_knob(m, x, y, r, turn=0.5):
    """Cream plastic, tall, with fine sharp ribs all the way up, a flat face, and a thin black line from near its middle to the rim."""
    root, top = scene.empty("Knob", (x, y, TOP)), 1.50
    cream = kit.paint((0.80, 0.715, 0.545), 0.34, 0.0, 0.25, 0.42)
    wall = [(1.03 * r, 0.03), (1.03 * r, 0.10), (1.0 * r, 0.70), (0.975 * r, top - 0.05)]
    disc("Body", wall + [(0.955 * r, top - 0.005), (0.93 * r, top), (0.0, top + 0.006)], cream, root, shape=lambda a, i: 1.0 - 0.050 * abs(math.sin(21 * a)) if i < 4 else 1.0, segments=1008)
    block("Line", m["hole"], around(0, 0.52 * r, 0.050 * r, 0.80 * r), top - 0.02, top + 0.012, 0.004, 0.002, root)
    return turned(root, "barrel", turn)


def make_bar_knob(m, x, y, r, turn=0.5):
    """A black round foot like a cone, and across it a thick bar for thumb and finger, with a white line on its pointing end."""
    root, top = scene.empty("Knob", (x, y, TOP)), 1.46
    black = kit.paint((0.0105, 0.0105, 0.0115), 0.34, 0.0, 0.12, 0.42)
    disc("Foot", scene.rounded([(r, 0.03), (0.985 * r, 0.26), (0.86 * r, 0.80), (0.0, 0.86)], 0.07), black, root, segments=192)
    half = 0.455 * r

    def ends(reach, inset):
        """The bar with ends that follow the round foot."""
        a = math.asin(min(1.0, (half - inset) / reach))
        far = [((reach - inset) * math.sin(a * (1 - k / 6)), (reach - inset) * math.cos(a * (1 - k / 6))) for k in range(13)]
        return far + [(-px, -py) for px, py in far]

    turns = [math.radians(a) for a in range(0, 91, 15)]
    rings = [(ends(0.99 * r, 0.0), 0.20)] + [(ends(0.965 * r, 0.06 * (1 - math.cos(a))), top - 0.06 + 0.06 * math.sin(a)) for a in turns]
    loft("Beak", black, rings, parent=root, smooth=50)
    block("Line", m["white"], around(0, 0.585 * r, 0.115 * r, 0.70 * r), top - 0.04, top + 0.008, 0.01, 0.003, root)
    return turned(root, "bar", turn)


def make_coin_knob(m, x, y, r, turn=0.5, color=(0.85, 0.62, 0.010), style="lemon"):
    """Black rubber with fine ribs, a flat coloured disc on top with a black line, and a white mark on the edge in front of it."""
    root, top = scene.empty("Knob", (x, y, TOP)), 1.34
    black = kit.paint((0.0085, 0.0085, 0.0090), 0.42, 0.0, 0.0, 0.42)
    wall = [(r, 0.04), (r, 0.10), (0.975 * r, 0.55), (0.930 * r, top - 0.10), (0.900 * r, top - 0.03)]
    disc("Body", wall + [(0.86 * r, top), (0.82 * r, top)], black, root, shape=lambda a, i: 1.0 - 0.050 * (0.5 + 0.5 * math.cos(30 * a)) ** 1.6 if i < 4 else 1.0, segments=960)
    disc("Cap", scene.rounded([(0.80 * r, top - 0.03), (0.80 * r, top + 0.030), (0.0, top + 0.030)], 0.015), kit.paint(color, 0.46, 0.0, 0.0, 0.30), root, segments=192)
    block("Line", m["hole"], around(0, 0.43 * r, 0.075 * r, 0.72 * r), top - 0.02, top + 0.036, 0.005, 0.002, root)
    block("Mark", m["white"], around(0, 0.88 * r, 0.090 * r, 0.17 * r), top - 0.12, top + 0.036, 0.010, 0.004, root)
    return turned(root, style, turn)


def make_cherry_knob(m, x, y, r, turn=0.5):
    """Dark red with fine ribs all the way down, a smooth face, and a white pointer on its side that reaches beyond it."""
    root, top = scene.empty("Knob", (x, y, TOP)), 1.26
    red = kit.paint((0.320, 0.0330, 0.0360), 0.44, 0.0, 0.0, 0.36)
    wall = [(r, 0.05), (r, 0.12), (0.985 * r, 0.60), (0.955 * r, top - 0.16), (0.935 * r, top - 0.08)]
    disc("Body", wall + [(0.900 * r, top - 0.02), (0.870 * r, top), (0.0, top + 0.02)], red, root, shape=lambda a, i: 1.0 - 0.052 * (0.5 + 0.5 * math.cos(52 * a)) ** 1.5 if i < 5 else 1.0, segments=1040)
    block("Pointer", m["white"], around(0, 1.05 * r, 0.090 * r, 0.32 * r), 0.10, top - 0.10, 0.010, 0.006, root)
    return turned(root, "cherry", turn)


def make_pebble_knob(m, x, y, r, turn=0.5, color=(0.60, 0.61, 0.60)):
    """A smooth black skirt with a flat cap, pale grey or of another color, that hides most of it, and a short black line at the edge of the cap."""
    root, top = scene.empty("Knob", (x, y, TOP)), 1.30
    black, grey = kit.paint((0.0095, 0.0100, 0.0110), 0.34, 0.0, 0.10, 0.42), kit.paint(color, 0.52, 0.0, 0.0, 0.28)
    wall = [(r, 0.03), (r, 0.10), (0.985 * r, 0.62), (0.930 * r, 0.76), (0.900 * r, top - 0.18), (0.880 * r, top - 0.16)]
    disc("Body", wall + [(0.0, top - 0.16)], black, root, shape=lambda a, i: 1.0 - 0.024 * (0.5 + 0.5 * math.cos(60 * a)) if 2 < i < 5 else 1.0, segments=960)
    disc("Cap", scene.rounded([(0.850 * r, top - 0.20), (0.835 * r, top), (0.0, top)], 0.035), grey, root, segments=192)
    block("Line", m["hole"], around(0, 0.560 * r, 0.135 * r, 0.56 * r), top - 0.02, top + 0.006, 0.004, 0.002, root)
    return turned(root, "pebble", turn)


def make_ivory_knob(m, x, y, r, turn=0.5):
    """A tall chicken head of cream plastic with a black line."""
    cream = kit.paint((0.80, 0.745, 0.58), 0.22, 0.0, 0.4, 0.45)
    return turned(make_chicken_knob(m, x, y, r, 0.5, cream, "hole", 2.35, 0.055), "ivory", turn)
def make_canary_knob(m, x, y, r, turn=0.5):
    """Black and slim with a few ribs, a wide smooth foot, and a flat yellow cap with a thin black line from its middle to its edge."""
    root, top, neck = scene.empty("Knob", (x, y, TOP)), 1.62, 0.70 * r
    black = kit.paint((0.0100, 0.0100, 0.0108), 0.36, 0.0, 0.10, 0.42)
    yellow = kit.paint((0.86, 0.76, 0.115), 0.38, 0.0, 0.10, 0.30)
    foot = [(0.985 * r, 0.03), (r, 0.10), (r, 0.30), (0.970 * r, 0.40), (0.900 * r, 0.44), (0.790 * r, 0.46)]
    walls = [(neck + 0.045 * r, 0.50), (neck, top - 0.12), (neck - 0.02, top - 0.07)]

    def ribs(angle, i):
        return 1.0 + 0.045 * max(0.0, math.cos(8 * (angle - math.pi / 2))) ** 24 if len(foot) <= i < len(foot) + 2 else 1.0

    disc("Body", foot + walls + [(0.0, top - 0.07)], black, root, shape=ribs, segments=720)
    disc("Cap", scene.rounded([(0.665 * r, top - 0.10), (0.655 * r, top), (0.0, top)], 0.03), yellow, root, segments=192)
    block("Line", m["hole"], around(0, 0.325 * r, 0.062 * r, 0.63 * r), top - 0.02, top + 0.005, 0.004, 0.002, root)
    return turned(root, "canary", turn)


def make_ruby_knob(m, x, y, r, turn=0.5):
    """Bright red plastic: a smooth round foot, a tall body with fine ribs and two flat sides, and a cream line across its flat top and down its front."""
    root, top, wide = scene.empty("Knob", (x, y, TOP)), 1.55, 0.80 * r
    red = kit.paint((0.560, 0.0165, 0.0210), 0.34, 0.0, 0.15, 0.40)
    cream = kit.paint((0.86, 0.79, 0.58), 0.45)
    disc("Foot", scene.rounded([(r, 0.03), (0.985 * r, 0.34), (0.60 * r, 0.42)], 0.05) + [(0.0, 0.42)], red, root, segments=192)

    def flats(a, i):
        """Round in front and behind, flat on both sides, and ribs all around but for the rim of the top."""
        side = min(1.0, 0.74 / max(1e-6, abs(math.cos(a))))
        return side * (1.0 - (0.035 * (0.5 + 0.5 * math.cos(44 * a)) if i < 3 else 0.0))

    disc("Body", [(wide, 0.36), (0.985 * wide, 0.90), (0.955 * wide, top - 0.10), (0.930 * wide, top - 0.03), (0.890 * wide, top), (0.0, top)], red, root, shape=flats, segments=880)
    block("Line", cream, around(0, 0.45 * r, 0.115 * r, 0.62 * r), top - 0.03, top + 0.012, 0.006, 0.003, root)
    block("Front", cream, around(0, 0.785 * r, 0.115 * r, 0.075 * r), 0.42, top + 0.006, 0.006, 0.003, root)
    block("Foot line", cream, around(0, 0.90 * r, 0.115 * r, 0.21 * r), 0.30, 0.435, 0.006, 0.003, root)
    return turned(root, "ruby", turn)


def make_onyx_knob(m, x, y, r, turn=0.5):
    """Turned aluminium, anodised black: a flat face with a sheen like a record, a polished edge, and a thin white line at its rim."""
    root, still, top = scene.empty("Knob", (x, y, TOP)), scene.empty("Still", (x, y, TOP)), 1.05
    side = kit.paint((0.016, 0.016, 0.018), 0.30, 0.35, 0.0, 0.5)
    disc("Wall", [(0.94 * r, 0.04), (0.985 * r, 0.09), (0.985 * r, top - 0.09), (0.940 * r, top - 0.015), (0.925 * r, top)], side, root, shape=lambda a, i: 1.0 - 0.014 * (0.5 + 0.5 * math.cos(72 * a)) if i in (1, 2) else 1.0, segments=864)
    disc("Face", [(0.930 * r, top - 0.004), (0.0, top - 0.004)], spun("Onyx", (0.050, 0.051, 0.056), BRIGHT, still, 0.34), root, segments=192)
    block("Line", m["white"], around(0, 0.690 * r, 0.070 * r, 0.40 * r), top - 0.04, top + 0.003, 0.004, 0.002, root)
    return turned(root, "onyx", turn)


def make_trimmer(m, x, y, r, turn=0.5):
    """What one turns with a screwdriver: a brass screw in a round hole of the box. A white dot shows which end of the slot points."""
    root, brass = scene.empty("Knob", (x, y, TOP)), kit.paint((0.86, 0.62, 0.30), 0.30, 1.0)
    disc("Well", [(r, 0.004), (0.0, 0.004)], m["hole"], root)
    disc("Collar", scene.rounded([(r, 0.0), (r, 0.06), (0.86 * r, 0.06), (0.84 * r, 0.0)], 0.015), m["nickel"], root, segments=96)
    disc("Screw", scene.rounded([(0.80 * r, 0.0), (0.80 * r, 0.10), (0.0, 0.13)], 0.03), brass, root, segments=96)
    block("Line", m["hole"], around(0, 0, 0.17 * r, 1.42 * r), 0.09, 0.136, 0.005, 0.002, root)
    disc("Mark", [(0.105 * r, 0.139), (0.0, 0.139)], m["white"], root, 0.0, 0.50 * r)
    return turned(root, "trimmer", turn)


def make_nib_knob(m, x, y, r, turn=0.5):
    """Old black bakelite: a milled rim, a smooth cap that rises to a low dome, and a pointed nose with a worn edge. r: without the nose."""
    root, top = scene.empty("Knob", (x, y, TOP)), 1.30
    black = kit.paint((0.0130, 0.0125, 0.0125), 0.36, 0.0, 0.12, 0.45)
    disc("Rim", [(0.97 * r, 0.04), (r, 0.09), (r, 0.34), (0.97 * r, 0.40), (0.90 * r, 0.43)], black, root, shape=lambda a, i: 1.0 - 0.034 * (0.5 + 0.5 * math.cos(72 * a)) if i < 3 else 1.0, segments=864)
    disc("Cap", [(0.91 * r, 0.38), (0.88 * r, 0.62), (0.84 * r, 0.88), (0.77 * r, 1.05), (0.64 * r, 1.17), (0.44 * r, 1.25), (0.22 * r, 1.29), (0.0, top)], black, root, segments=192)

    def nose(inset):
        right = [(0.33 * r - inset, 0.80 * r), (0.21 * r - inset, 1.00 * r), (0.09 * r - 0.6 * inset, 1.20 * r), (0.028 * r, 1.30 * r - inset)]
        return right + [(-px, py) for px, py in reversed(right)]

    loft("Beak", black, [(nose(0.0), 0.06), (nose(0.0), 0.60), (nose(0.03), 0.66)], parent=root, smooth=50)
    block("Line", kit.paint((0.62, 0.61, 0.58), 0.45), around(0, 1.08 * r, 0.042 * r, 0.36 * r), 0.60, 0.672, 0.004, 0.002, root)
    return turned(root, "nib", turn)


def make_notched_knob(m, x, y, r, turn=0.5):
    """A slim black peg over a wide flat foot, with a groove across its rounded top that ends in a pale mark. r: of the foot."""
    root, top = scene.empty("Knob", (x, y, TOP)), 1.75
    black = kit.paint((0.0110, 0.0110, 0.0115), 0.24, 0.0, 0.25, 0.48)
    disc("Foot", [(0.985 * r, 0.03), (r, 0.07), (r, 0.20), (0.965 * r, 0.26), (0.84 * r, 0.28)], black, root, segments=192)
    disc("Peg", [(0.84 * r, 0.26), (0.80 * r, top - 0.30), (0.77 * r, top - 0.14), (0.69 * r, top - 0.04), (0.55 * r, top), (0.0, top + 0.02)], black, root, segments=192)
    block("Groove", m["hole"], around(0, 0.10 * r, 0.075 * r, 1.12 * r), top - 0.02, top + 0.026, 0.004, 0.002, root)
    stripe(kit.paint((0.70, 0.70, 0.68), 0.45), [(0.38 * r, top + 0.032), (0.56 * r, top + 0.014), (0.70 * r, top - 0.03), (0.775 * r, top - 0.13)], 0.10 * r, root)
    return turned(root, "notched", turn)


def make_engraved_knob(m, x, y, r, turn=0.5):
    """A wide flat aluminium skirt with engraved numbers, a high milled black rim and a spun cap. The number at the lower left counts,
    where the front has a dot. r: of the skirt."""
    root, still, top = scene.empty("Knob", (x, y, TOP)), scene.empty("Still", (x, y, TOP)), 0.95
    black = kit.paint((0.0125, 0.0125, 0.0130), 0.34, 0.0, 0.15, 0.45)
    disc("Skirt", [(0.985 * r, 0.03), (r, 0.06), (r, 0.10), (0.985 * r, 0.125), (0.60 * r, 0.165), (0.0, 0.165)], spun("Skirt", (0.74, 0.74, 0.76), RAYS, still), root, segments=192)
    disc("Rim", [(0.60 * r, 0.15), (0.60 * r, top - 0.08), (0.585 * r, top - 0.02), (0.555 * r, top), (0.50 * r, top)], black, root, shape=lambda a, i: 1.0 - 0.030 * (0.5 + 0.5 * math.cos(60 * a)) if i < 3 else 1.0, segments=960)
    disc("Cap", [(0.505 * r, top - 0.02), (0.50 * r, top + 0.012), (0.0, top + 0.012)], spun("Cap", (0.80, 0.80, 0.81), RAYS, still), root, segments=192)
    for n in range(11):
        a = math.radians(14.0 + geo.KNOB_SWEEP * n / 10)
        digit = write(str(n), engraved_font(), 0.27 * r, 0, 0, black, 0.9, z=0)
        digit.parent = root
        digit.location = (-0.80 * r * math.sin(a), 0.80 * r * math.cos(a), 0.152)
        digit.rotation_euler.z = a
    return turned(root, "engraved", turn)


def make_ember_knob(m, x, y, r, turn=0.5):
    """A wide sloping black skirt with a white arrow on it, and a slim body with a red metal cap. r: of the skirt."""
    root, still, top = scene.empty("Knob", (x, y, TOP)), scene.empty("Still", (x, y, TOP)), 1.10
    black = kit.paint((0.0125, 0.0125, 0.0135), 0.36, 0.0, 0.12, 0.45)
    low, high, neck = 0.12, 0.34, 0.60 * r
    disc("Skirt", [(0.985 * r, 0.02), (r, 0.05), (r, low), (neck, high), (0.0, high)], black, root, segments=192)
    disc("Body", scene.rounded([(neck, high - 0.02), (0.53 * r, top), (0.3 * r, top)], 0.03) + [(0.0, top)], black, root, shape=lambda a, i: 1.0 - 0.035 * (0.5 + 0.5 * math.cos(20 * a)) if i < 5 else 1.0, segments=640)
    disc("Cap", [(0.455 * r, top - 0.02), (0.45 * r, top + 0.012), (0.0, top + 0.012)], paler(spun("Cap", (0.95, 0.035, 0.030), RAYS, still), 0.75), root, segments=192)
    slope = (high - low) / (r - neck)
    corners = [(-0.085 * r, 0.955 * r), (0.085 * r, 0.955 * r), (0.022 * r, 0.665 * r), (-0.022 * r, 0.665 * r)]
    arrow(m["white"], corners, lambda py: low + (r - py) * slope + 0.006, root)
    return turned(root, "ember", turn)


def arrow(mat, corners, height, root):
    """A flat shape that lies on a slope. height: of a point that far from the middle."""
    bm = bmesh.new()
    bm.faces.new([bm.verts.new((px, py, height(py))) for px, py in reversed(corners)])
    mesh = bpy.data.meshes.new("Arrow")
    bm.to_mesh(mesh)
    bm.free()
    return scene.add_object("Arrow", mesh, mat, root)


def engraved_font():
    return Lettering()["plain"]


def recoloured(make, style, **colours):
    def knob(m, x, y, r, turn=0.5):
        return turned(make(m, x, y, r, 0.5, **colours), style, turn)

    return knob


FROST = {"cap_color": (0.95, 0.95, 0.94), "body": (0.80, 0.80, 0.79), "line": (0.004, 0.004, 0.004)}

KNOBS = {"brass_flange": recoloured(make_flange_knob, "brass_flange", cap_color=GOLD), "brass_ribbed": recoloured(make_ribbed_knob, "brass_ribbed", cap_color=GOLD),
         "frost": recoloured(make_flange_knob, "frost", **FROST), "domed": make_domed_knob, "machined": aluminium("machined", (0.70, 0.70, 0.71)),
         "gilded": aluminium("gilded", (0.84, 0.42, 0.16)), "lobed": make_lobed_knob, "jet": make_jet_knob, "oxblood": make_oxblood_knob, "lilac": make_lilac_knob, "snow": make_snow_knob,
         "ivory": make_ivory_knob, "hoop": make_hoop_knob, "crown": make_crown_knob, "collar": make_collar_knob, "pin": make_pin_knob, "nib": make_nib_knob, "notched": make_notched_knob, "engraved": make_engraved_knob, "ember": make_ember_knob,
         "smooth": make_smooth_knob, "drum": make_drum_knob, "barrel": make_barrel_knob, "bar": make_bar_knob, "trimmer": make_trimmer,
         "cherry": make_cherry_knob, "pebble": make_pebble_knob, "canary": make_canary_knob, "onyx": make_onyx_knob, "ruby": make_ruby_knob, "lemon": make_coin_knob, "chalk": recoloured(make_coin_knob, "chalk", color=(0.80, 0.80, 0.78)),
         "lagoon": recoloured(make_pebble_knob, "lagoon", color=(0.010, 0.300, 0.620)), "azure": recoloured(make_fluted_knob, "azure", line=(0.008, 0.29, 0.66)),
         "pewter": recoloured(make_fluted_knob, "pewter", line=(0.36, 0.36, 0.37)),
         "amber": recoloured(make_fluted_knob, "amber", line=(0.78, 0.56, 0.02)),
         "scarlet": recoloured(make_fluted_knob, "scarlet", line=(0.62, 0.012, 0.010))}
