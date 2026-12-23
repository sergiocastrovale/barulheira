"""Dimensions shared by the Blender scene and the generated C++ layout. Lengths are centimetres."""

import math

TILT = math.radians(12)          # camera leans towards the player, which shows the front edge
PX_PER_CM = 36                   # unscaled UI pixels per centimetre
OVERSAMPLE = 2                   # artwork is rendered at twice the UI size
CANVAS = (640, 740)              # UI pixels, with room for the shadow

BOX = (12.0, 14.6, 3.4)          # enclosure width, depth, height
CENTRE = (0.0, 0.0, 1.55)        # point that lands in the middle of the canvas

# Artwork frame sizes in rendered pixels, and the height above the top face they are centred on.
KNOB_PX, KNOB_MID = 192, 0.55
SWITCH_PX, SWITCH_MID = 176, 0.40
LED_PX, LED_MID = 160, 0.10
TOGGLE_PX, TOGGLE_MID = 160, 0.45

KNOB_FRAMES, KNOB_COLUMNS = 101, 10
KNOB_SWEEP = 300.0               # degrees, centred on twelve o'clock


def to_canvas(x, y, height):
    """Where a point above the top face appears, in UI pixels from the top left."""
    dy = (y - CENTRE[1]) * math.cos(TILT) + (BOX[2] + height - CENTRE[2]) * math.sin(TILT)
    return (CANVAS[0] / 2 + (x - CENTRE[0]) * PX_PER_CM, CANVAS[1] / 2 - dy * PX_PER_CM)
