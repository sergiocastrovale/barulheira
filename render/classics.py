"""Jacks, switches and lamps of the old tube amps, for the style "parts". parts.py finds them in SWITCHES."""

import math

import bpy
import numpy as np

import scene
import geometry as geo
import heads
from heads import around, block, disc, hexagon, loft, tube
from scene import TOP, material, rgba


def make_hex_jack(m, x, y, r=0.49, turn=30.0, washer=None):
    """A nickel nut with six sides on a washer."""
    root, z = scene.empty("Jack", (x, y, TOP)), 0.115 if washer else 0.09
    disc("Washer", scene.rounded([(r, 0.0), (r, 0.11), (0.0, 0.11)], 0.04), washer or m["dull"], root)
    sides = scene.rounded([(0.80 * r, 0.10), (0.80 * r, 0.24), (0.62 * r, 0.27)], 0.03)
    nut = disc("Nut", sides + [(0.46 * r, 0.27), (0.41 * r, 0.24), (0.41 * r, 0.06)], m["chrome"], root,
               shape=lambda a, i: hexagon(a, i) if i < len(sides) - 1 else 1.0, segments=192)
    nut.rotation_euler.z = math.radians(turn)
    disc("Hole", [(0.44 * r, z), (0.0, z)], m["hole"], root)
    return root


def make_ringed_toggle(m, s, on):
    """A lever with a round tip, held by a wide ring with two notches."""
    root, size = scene.empty("Toggle", (s["x"], s["y"], TOP)), s.get("size", 1.0)
    disc("Washer", scene.rounded([(0.56, 0.0), (0.56, 0.07), (0.0, 0.07)], 0.03), m["nickel"], root)
    disc("Ring", scene.rounded([(0.50, 0.06), (0.50, 0.17), (0.33, 0.17)], 0.03) + [(0.31, 0.15), (0.31, 0.07)], m["chrome"], root)
    disc("Well", [(0.33, 0.085), (0.0, 0.085)], m["hole"], root)
    for side in (-1, 1):
        notch = block("Notch", m["dull"], around(0.41 * side, 0, 0.20, 0.045), 0.10, 0.176, 0.005, 0.002, root)
        notch.rotation_euler.z = math.radians(s.get("turn", 60))
    disc("Bushing", scene.rounded([(0.25, 0.07), (0.25, 0.22), (0.17, 0.24)], 0.03) + [(0.14, 0.18), (0.0, 0.18)], m["nickel"], root)
    lever = disc("Lever", scene.rounded([(0.085, 0.0), (0.105, 0.42), (0.165, 0.66), (0.16, 0.84), (0.0, 0.90)], 0.09), m["bright"], root)
    lever.location.z = 0.14
    lever.rotation_euler.x = math.radians(-20 if bool(on) != bool(s.get("flip")) else 20)
    root.scale = (size,) * 3
    return root


def make_square_lamp(m, s, on):
    """A flat square lens, with rays cut into it."""
    root, half = scene.empty("Lamp", (s["x"], s["y"], TOP)), s["size"] / 2
    block("Lens", m["red lit" if on else "red"], around(0, 0, 2 * half, 2 * half), 0.0, 0.10, 0.03, 0.03, root)
    for i in range(12):
        a = math.radians(15 + 30 * i)
        tube("Ray", m["red"], [(0.16 * half * math.cos(a), 0.16 * half * math.sin(a), 0.098), (0.72 * half * math.cos(a), 0.72 * half * math.sin(a), 0.098)], 0.016, parent=root)
    return root


def make_patched_plug(m, s, on):
    """The guitar in one jack, and a short cable that joins two others. "from" and "to" are where its plugs are. "loop": it hangs
    down that far between them."""
    import parts

    if not on:
        return []
    roots = [parts.make_hanging_plug(m, s["x"], s["y"], s)]
    ends = [s["from"], s["to"]]
    for (x, y), (ox, oy) in zip(ends, reversed(ends)):
        root = scene.empty("Plug", (x, y, TOP))
        disc("Plug", scene.rounded([(0.33, 0.08), (0.33, 0.50), (0.24, 0.54), (0.0, 0.54)], 0.06), m["nickel"], root)
        roots.append(root)
    (x1, y1), (x2, y2) = ends
    root = scene.empty("Cable", (0, 0, TOP))
    if "loop" in s:
        low = min(y1, y2) - s["loop"]
        for x, y in ends:
            tube("Sleeve", m["nickel"], [(x, y - 0.20, 0.32), (x, y - 0.56, 0.32)], 0.165, parent=root)
        tube("Cable", m["dull"], [(x1, y1 - 0.50, 0.32), (x1, y1 - 0.85, 0.34), (x1 + 0.05, low, 0.40), (x2 - 0.05, low, 0.40), (x2, y2 - 0.85, 0.34), (x2, y2 - 0.50, 0.32)], 0.105, True, root)
        return roots + [root]
    dx, dy = s.get("bow", (0.5, 0.0))
    tube("Sleeve", m["nickel"], [(x1 + 0.20, y1, 0.32), (x1 + 0.56, y1, 0.32)], 0.165, parent=root)
    tube("Sleeve", m["nickel"], [(x2 - 0.20, y2, 0.32), (x2 - 0.56, y2, 0.32)], 0.165, parent=root)
    tube("Cable", m["dull"], [(x1 + 0.50, y1, 0.32), (x1 + 0.90, y1, 0.34), (x1 + 0.90 + dx, y1 + dy, 0.40), (x2 - 0.90 - dx, y2 + dy, 0.40), (x2 - 0.90, y2, 0.34), (x2 - 0.50, y2, 0.32)], 0.105, True, root)
    return roots + [root]


def worn(m):
    """Old nickel that has gone dull."""
    if "worn" not in m:
        m["worn"] = material("Worn nickel", Base_Color=rgba((0.30, 0.235, 0.180)), Metallic=1.0, Roughness=0.30)[0]
    return m["worn"]


def make_bat_toggle(m, s, on):
    """A lever with a thick round end, in a collar on a six-sided nut and a wide washer. "turn": where it points, 0 is up."""
    root = scene.empty("Toggle", (s["x"], s["y"], TOP))
    disc("Washer", scene.rounded([(0.60, 0.0), (0.60, 0.045), (0.0, 0.045)], 0.02), worn(m), root)
    nut = disc("Nut", scene.rounded([(0.50, 0.04), (0.50, 0.14), (0.0, 0.16)], 0.02), worn(m), root, shape=hexagon, segments=192)
    nut.rotation_euler.z = math.radians(s.get("nut", 12))
    disc("Collar", scene.rounded([(0.35, 0.12), (0.35, 0.30), (0.24, 0.33)], 0.03) + [(0.20, 0.28), (0.20, 0.16)], m["bright"], root)
    disc("Well", [(0.22, 0.17), (0.0, 0.17)], m["hole"], root)
    lever = disc("Lever", scene.rounded([(0.080, 0.0), (0.090, 0.36), (0.155, 0.72), (0.165, 0.92), (0.0, 1.00)], 0.09), m["bright"], root)
    lever.location.z = 0.16
    lever.rotation_euler.x = math.radians(-34 if bool(on) != bool(s.get("flip")) else 34)
    root.rotation_euler.z = math.radians(s.get("turn", 0))
    root.scale = (s.get("size", 1.0),) * 3
    return root


def make_fuse_holder(m, s, on):
    """A black cap with ribs all round, and the word that tells what is in it."""
    root, r = scene.empty("Fuse", (s["x"], s["y"], TOP)), s.get("r", 0.55)
    disc("Washer", scene.rounded([(1.02 * r, 0.0), (1.02 * r, 0.08), (0.0, 0.08)], 0.03), m["dull"], root)
    side = scene.rounded([(r, 0.06), (0.94 * r, 0.46), (0.76 * r, 0.62)], 0.05)
    disc("Cap", side + [(0.0, 0.62)], m["paddle"], root, shape=lambda a, i: 1.0 - (0.055 if i < len(side) - 5 else 0.0) * max(0.0, math.cos(14 * a)) ** 2, segments=448)
    print_ = material("Engraved", Base_Color=rgba((0.10, 0.095, 0.09)), Roughness=0.5)[0]
    word = heads.write("FUSE", heads.Lettering()["plain"], 0.25 * r / 0.55, 0, -0.12, print_, 1.0, z=0.622)
    word.parent = root
    disc("Dot", [(0.055, 0.622), (0.0, 0.626)], print_, root, 0.0, 0.13)
    tube("Arrow", print_, [(-0.16, 0.27, 0.62), (0.16, 0.27, 0.62)], 0.010, parent=root)
    root.rotation_euler.z = math.radians(s.get("turn", 0))
    return root


def make_chicken_knob(m, x, y, r, turn=0.5, body="black", line="white", tall=1.0, blunt=0.0):
    """The real chicken head: a wedge with a wide end that stands high, and falls to a thin tip with a white line. It goes
    across a glossy dome. r: from the middle to its tip. body, line: materials. tall: how much higher it is than the usual one.
    blunt: half the width of its tip, at least."""
    root, body, line = scene.empty("Knob", (x, y, TOP)), m.get(body, body), m.get(line, line)
    root.scale.z = tall
    disc("Foot", [(0.53 * r, 0.0), (0.53 * r, 0.05)] + [(0.53 * r * math.cos(math.radians(a)), 0.05 + 0.40 * math.sin(math.radians(a))) for a in range(6, 91, 6)], body, root)
    #          along, half its width, lower and upper side
    stations = [(-0.87, 0.150, 0.34, 0.60), (-0.865, 0.200, 0.26, 0.70), (-0.83, 0.216, 0.22, 0.76), (-0.60, 0.200, 0.16, 0.80), (-0.25, 0.172, 0.12, 0.79), (0.10, 0.138, 0.10, 0.72),
                (0.42, 0.092, 0.10, 0.58), (0.72, 0.048, 0.10, 0.42), (0.97, 0.018, 0.10, 0.27), (1.0, 0.006, 0.13, 0.22)]

    def section(half, low, high):
        half = max(half, blunt)
        soft = min(0.05, 0.45 * half * r)
        half *= r
        right = [(half, low), (0.94 * half, high - soft), (0.94 * half - 0.3 * soft, high - 0.3 * soft), (0.94 * half - soft, high)]
        return right + [(-a, b) for a, b in reversed(right)]

    def along(name, mat, places):
        ob = loft(name, mat, [(section(half, low, high), -at * r) for at, half, low, high in places], parent=root, smooth=40)
        ob.rotation_euler.x = math.radians(90)
        return ob

    along("Beak", body, list(reversed(stations)))
    top = lambda at: next(h1 + (at - a1) / (a2 - a1) * (h2 - h1) for (a1, _, _, h1), (a2, _, _, h2) in zip(stations, stations[1:]) if a1 <= at <= a2)
    along("Line", line, [(at, 0.016, top(at) - 0.05, top(at) + 0.012) for at in (0.98, 0.97, 0.72, 0.42, 0.40) if at > 5.0 * blunt or at > 0.9])
    root.rotation_euler.z = math.radians(geo.KNOB_SWEEP * (0.5 - turn))
    return root


def make_ridge_knob(m, x, y, r, turn=0.5):
    """A black knob with fine grooves around a turned silver cap. A ridge down its side points where the black line does. r: to the ridge."""
    root, still = scene.empty("Knob", (x, y, TOP)), scene.empty("Still", (x, y, TOP))
    foot, neck, tall = 0.93 * r, 0.84 * r, 0.92
    side = [(foot + (neck - foot) * k / 8, 0.05 + (tall - 0.12) * k / 8) for k in range(9)]
    edge = [((neck - 0.07) + 0.07 * math.cos(math.radians(a)), tall - 0.07 + 0.07 * math.sin(math.radians(a))) for a in range(15, 91, 15)]
    disc("Body", [(foot, 0.0)] + side + edge + [(0.70 * r, tall)], m["fluted"], root,
         shape=lambda a, i: 1.0 - (0.030 if i <= len(side) else 0.0) * max(0.0, math.cos(32 * a)) ** 2, segments=640)
    disc("Groove", [(0.72 * r, tall - 0.005), (0.70 * r, tall - 0.03), (0.0, tall - 0.03)], m["hole"], root)
    disc("Cap", scene.rounded([(0.69 * r, tall - 0.04), (0.69 * r, tall + 0.01), (0.0, tall + 0.01)], 0.012), heads.spun("Cap", (0.88, 0.87, 0.85), heads.RAYS[2:] + heads.RAYS[:2], still, 0.24), root, segments=192)
    block("Line", m["hole"], around(0, 0.40 * r, 0.050 * r, 0.56 * r), tall - 0.02, tall + 0.016, 0.005, 0.002, root)
    half = 0.115 * r
    point = lambda foot_, tip: [(-half, foot_), (half, foot_), (0.35 * half, tip - 0.02 * r), (0.0, tip), (-0.35 * half, tip - 0.02 * r)]
    loft("Ridge", m["fluted"], [(point(0.80 * r, r), 0.0), (point(0.74 * r, 0.93 * r), tall - 0.03), (point(0.73 * r, 0.90 * r), tall + 0.005)], parent=root, smooth=20)
    root.rotation_euler.z = math.radians(geo.KNOB_SWEEP * (0.5 - turn))
    return root


def make_thumb_slide(m, s, on):
    """A black slide in a slot that lies on its side. A high ridge for the thumb rises from it with hollow slopes, at the left, in the
    middle or at the right."""
    from dome import solid

    root = scene.empty("Slide", (s["x"], s["y"], TOP + s.get("z", 0.0)))
    wide, tall = s["size"]
    dark = material("Slide", Base_Color=rgba((0.010, 0.010, 0.012)), Roughness=0.30, Specular_IOR_Level=0.5)[0]
    block("Slot", m["hole"], around(0, 0, wide, tall), 0.0, 0.012, 0.03, 0.004, root)
    travel = 0.24 * wide
    at = travel * (int(on) - 1) if s.get("positions") == 3 else (travel if on else -travel)
    half, high = wide / 2 - 0.035, tall / 2 - 0.03

    def rise(px):
        away = max(0.0, abs(px - at) - 0.095 * wide) / (0.17 * wide)
        return 0.07 + 0.30 * (max(0.0, 1.0 - away) ** 2 if away > 0 else 1.0)

    places = np.linspace(-half, half, 81)
    columns = []
    for py, k in [(-high, 0.0), (-high, 0.90), (-high + 0.012, 0.97), (-high + 0.03, 1.0), (high - 0.03, 1.0), (high - 0.012, 0.97), (high, 0.90), (high, 0.0)]:
        columns.append([(px, py, 0.01 + k * rise(px)) for px in places])
    solid("Slider", columns, dark, False).parent = root
    for end in (-half, half):
        block("End", dark, around(end - math.copysign(0.01, end), 0, 0.02, 2 * high), 0.0, rise(end) - 0.004, 0.003, 0.002, root)
    return root


KNOBS = {"chicken": make_chicken_knob, "ridge": make_ridge_knob}
SWITCHES = {"thumb": make_thumb_slide, "ringed": make_ringed_toggle, "square": make_square_lamp, "patch": make_patched_plug, "bat": make_bat_toggle, "fuse": make_fuse_holder}
