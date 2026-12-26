"""Jacks, switches and lamps of the old tube amps, for the style "parts". parts.py finds them in SWITCHES."""

import math

import scene
from heads import around, block, disc, hexagon, tube
from scene import TOP


def make_hex_jack(m, x, y, r=0.49, turn=30.0):
    """A nickel nut with six sides on a black washer."""
    root = scene.empty("Jack", (x, y, TOP))
    disc("Washer", scene.rounded([(r, 0.0), (r, 0.11), (0.0, 0.11)], 0.04), m["dull"], root)
    sides = scene.rounded([(0.80 * r, 0.10), (0.80 * r, 0.24), (0.62 * r, 0.27)], 0.03)
    nut = disc("Nut", sides + [(0.46 * r, 0.27), (0.41 * r, 0.24), (0.41 * r, 0.06)], m["chrome"], root,
               shape=lambda a, i: hexagon(a, i) if i < len(sides) - 1 else 1.0, segments=192)
    nut.rotation_euler.z = math.radians(turn)
    disc("Hole", [(0.44 * r, 0.09), (0.0, 0.09)], m["hole"], root)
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
    """The guitar in one jack, and a short cable that joins two others. "from" and "to" are where its plugs are."""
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
    dx, dy = s.get("bow", (0.5, 0.0))
    tube("Sleeve", m["nickel"], [(x1 + 0.20, y1, 0.32), (x1 + 0.56, y1, 0.32)], 0.165, parent=root)
    tube("Sleeve", m["nickel"], [(x2 - 0.20, y2, 0.32), (x2 - 0.56, y2, 0.32)], 0.165, parent=root)
    tube("Cable", m["dull"], [(x1 + 0.50, y1, 0.32), (x1 + 0.90, y1, 0.34), (x1 + 0.90 + dx, y1 + dy, 0.40), (x2 - 0.90 - dx, y2 + dy, 0.40), (x2 - 0.90, y2, 0.34), (x2 - 0.50, y2, 0.32)], 0.105, True, root)
    return roots + [root]


SWITCHES = {"ringed": make_ringed_toggle, "square": make_square_lamp, "patch": make_patched_plug}
