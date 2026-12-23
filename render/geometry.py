"""Dimensions shared by the Blender scene and the generated C++ layout. Lengths are centimetres."""

import math

TILT = math.radians(12)          # camera leans towards the player, which shows the front edge
PX_PER_CM = 36                   # unscaled UI pixels per centimetre
OVERSAMPLE = 2                   # artwork is rendered at twice the UI size
MARGIN = 104                     # UI pixels beside the box, with room for the shadow
CANVAS_HEIGHT = 740

WIDTHS = {"slim": 5.5, "normal": 8.0, "wide": 12.0, "widest": 17.5}     # of the enclosure. The widest is as wide as a wide and a slim one
DEPTH, HEIGHT = 14.6, 3.4        # of every enclosure
CENTRE = (0.0, 0.0, 1.55)        # point that lands in the middle of the canvas

# Artwork frame sizes in rendered pixels, and the height above the top face they are centred on.
KNOB_PX, KNOB_MID = 192, 0.55
SWITCH_PX, SWITCH_MID = 176, 0.40
LED_PX, LED_MID = 160, 0.10
TOGGLE_PX, TOGGLE_MID = 160, 0.45

KNOB_FRAMES, KNOB_COLUMNS = 101, 10
KNOB_SWEEP = 300.0               # degrees, centred on twelve o'clock


def canvas(size):
    """Artwork of a pedal of this size, in UI pixels."""
    return (round(WIDTHS[size] * PX_PER_CM) + 2 * MARGIN, CANVAS_HEIGHT)


def to_canvas(size, x, y, height):
    """Where a point above the top face appears, in UI pixels from the top left."""
    dy = (y - CENTRE[1]) * math.cos(TILT) + (HEIGHT + height - CENTRE[2]) * math.sin(TILT)
    return (canvas(size)[0] / 2 + (x - CENTRE[0]) * PX_PER_CM, CANVAS_HEIGHT / 2 - dy * PX_PER_CM)
