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
FADER_PX, FADER_MID = 144, 0.30     # the cap of a slider

KNOB_FRAMES, KNOB_COLUMNS = 101, 10
KNOB_SWEEP = 300.0               # degrees, centred on twelve o'clock


def canvas(size):
    """Artwork of a pedal of this size, in UI pixels."""
    return (round(WIDTHS[size] * PX_PER_CM) + 2 * MARGIN, CANVAS_HEIGHT)


def to_canvas(size, x, y, height):
    """Where a point above the top face appears, in UI pixels from the top left."""
    dy = (y - CENTRE[1]) * math.cos(TILT) + (HEIGHT + height - CENTRE[2]) * math.sin(TILT)
    return (canvas(size)[0] / 2 + (x - CENTRE[0]) * PX_PER_CM, CANVAS_HEIGHT / 2 - dy * PX_PER_CM)


# ---------------------------------------------------------------- amps and cabinets
# They are built like a pedal that lies on its back: the front looks up, and the controls stand on it. So everything
# that makes knobs, print and light works for both.

AMP_MARGIN = 64                  # UI pixels around the front, with room for the shadow
FRAME = 0.62                     # width of the covered frame around the front. What is inside lies this far below it:
RECESS = 0.32


def tilt_of(spec):
    """Of the camera in front of this amp or cabinet."""
    return math.radians(spec["tilt"]) if "tilt" in spec else TILT


def pictures_of(spec):
    """How many pictures of its front show all states of the switches of a head."""
    return 1 + max(2 if s.get("positions") == 3 else s.get("pass", 1) for s in spec["switches"]) if spec["switches"] else 2


VIEWS = ("enclosure.png", "switched.png", "switched_2.png", "switched_3.png")


# Radius of the knobs of heads, as they are rendered. An amp may show them larger or smaller.
KNOB_RADII = {"gold": 0.90, "silver": 0.70, "skirt": 1.00, "dial": 0.80, "pointer": 0.80, "cream": 0.80, "chicken": 0.92, "round": 0.68, "metal": 0.74, "midget": 0.60, "knurled": 0.60,
              "grip": 0.95, "flange": 1.08, "ribbed": 0.80, "peg": 0.76, "hat": 1.16, "beak": 1.35, "tyre": 1.75, "fluted": 1.15,
              "turned": 0.94, "selector": 1.18, "rimmed": 0.72, "magenta": 1.063, "teal": 1.063, "pearl": 1.063, "small_magenta": 0.816, "small_teal": 0.816, "small_pearl": 0.816, "saucer": 1.15, "stud": 0.58, "fin": 1.02, "ridge": 0.80,
              "ivory": 1.95, "wheel": 0.48, "ferrule": 0.87, "hoop": 0.74, "crown": 1.08, "collar": 1.36, "pin": 0.44,
              "brass_flange": 1.12, "brass_ribbed": 0.87, "frost": 1.00, "domed": 0.75, "machined": 0.86, "gilded": 0.86, "lobed": 1.67, "jet": 0.54, "oxblood": 1.27, "lilac": 0.86,
              "snow": 0.68, "smooth": 1.02, "drum": 1.20, "barrel": 0.62, "bar": 0.96, "trimmer": 0.36, "lemon": 0.62, "chalk": 0.62, "cherry": 0.80, "pebble": 0.73, "lagoon": 0.73, "canary": 0.92, "azure": 0.95, "pewter": 0.95, "amber": 0.95, "scarlet": 0.95, "onyx": 1.0, "ruby": 0.66, "nib": 1.05, "notched": 0.82, "engraved": 0.97, "ember": 0.74}
WHEEL_RADIUS, WHEEL_SWEEP = 1.35, 146.0      # of a thumbwheel: it turns away from the player, not around like the others
KNOB_LIFT = 0.5                  # what the middle of the picture of a knob is above the panel
TALL_KNOBS = {"grip", "flange", "ribbed", "peg", "hat", "beak", "tyre", "fluted", "rimmed",             # of pedals. Their pictures need more room
              "ivory",
              "brass_flange", "brass_ribbed", "frost", "domed", "machined", "gilded", "lobed", "jet", "oxblood", "lilac", "snow", "hoop", "crown", "collar", "pin", "smooth", "drum", "barrel", "bar", "lemon", "chalk", "cherry", "pebble", "lagoon", "canary", "scarlet", "amber", "pewter", "azure", "onyx", "ruby", "nib", "notched", "ember"}


def knob_angle(style, turn):
    """Degrees counterclockwise from the top. The selector of the tape echo clicks into twelve places all the way round, and the
    white knobs of the swarm into eight, from a little left of the top down to the bottom."""
    if style == "frost":
        return 30.0 - 30.0 * round(7 * turn)
    return 150.0 - 30.0 * round(11 * turn) if style == "selector" else KNOB_SWEEP * (0.5 - turn)


def knob_turn(k):
    """The first and the last position of one knob, as shares of the whole turn. turn: the same in degrees clockwise from the top, where
    it does not turn all the way. It may go backwards."""
    return tuple((v + KNOB_SWEEP / 2) / KNOB_SWEEP for v in k["turn"]) if "turn" in k else (0.0, 1.0)


def knob_of(spec, k):
    """Style and radius of one knob. Most fronts have the same everywhere."""
    style = k.get("style", spec["knob_style"])
    if "radius" in k:
        return style, k["radius"]
    return style, spec["knob_radius"] if style == spec["knob_style"] else KNOB_RADII[style]


def knob_frame(style, radius):
    """Size of the picture of a knob, in rendered pixels. A multiple of 8."""
    return 8 * math.ceil(radius * (3.0 if style in TALL_KNOBS else 2.3) * PX_PER_CM * OVERSAMPLE / 8)


def amp_canvas(spec):
    """Artwork of an amp or a cabinet, in UI pixels. Or of a pedal that is built after a photo: those are all equally high."""
    if "shape" in spec:
        return (round(spec["width"] * PX_PER_CM) + 2 * MARGIN, CANVAS_HEIGHT)
    return (round(spec["width"] * PX_PER_CM) + 2 * AMP_MARGIN, round(spec["height"] * PX_PER_CM) + 2 * AMP_MARGIN)


def amp_to_canvas(spec, x, y, height):
    """Where a point above the panel appears, in UI pixels from the top left."""
    width, tall = amp_canvas(spec)
    tilt = tilt_of(spec)
    if "shape" in spec:
        height += RECESS            # the camera looks at the surface under the knobs
    return (width / 2 + x * PX_PER_CM, tall / 2 - (y * math.cos(tilt) + (height - RECESS) * math.sin(tilt)) * PX_PER_CM)


def plane_to_canvas(spec, plane, x, y, height):
    """The same for a point on one of the sloped planes of a pedal."""
    if plane:
        p = spec["planes"][plane]
        a, along = math.radians(p["angle"]), y - p["y"]
        y, height = p["y"] + along * math.cos(a) - height * math.sin(a), p["z"] + along * math.sin(a) + height * math.cos(a)
    return amp_to_canvas(spec, x, y, height)


def pixels_of(spec, area, low, high, plane=None):
    """A box in centimetres in rendered pixels, rounded with these functions. The result are multiples of four."""
    height = 0 if "shape" in spec else RECESS
    (x, top), (right, bottom) = (plane_to_canvas(spec, plane, *corner, height) for corner in ((area[0], area[3]), (area[2], area[1])))
    return tuple(4 * f(v * OVERSAMPLE / 4) for f, v in ((low, x), (low, top), (high, right), (high, bottom)))


def treadle_area(spec):
    """The part of the picture of a pedal that its treadle moves in, in rendered pixels."""
    return pixels_of(spec, spec["treadle"]["area"], math.floor, math.ceil)


# ---------------------------------------------------------------- sizes on the screen
# The window has four sizes. Each has its own set of pictures, so that the plugin copies them pixel for pixel: enclosure_75.png for
# the one at 75 %. See sizes.py, and Artwork.h for the other side.

SETS = (75, 100, 125, 150)       # percent. The same as in ui/Artwork.h
PEDAL_VIEW = 28 / 36             # UI pixels to pixels of the window at 100 %. PedalView::pedalScale
AMP_BOX = (928, 320)             # an amp fits into this. ampWidth and ampHeight in ui/RigView.cpp
CAB_BOX = (336, 304)             # and a cabinet that stands alone into this. The room it has in RigView::pictureBounds() at 100 %


def view_factor(spec, kind):
    """Pixels of the window at 100 % for each rendered pixel."""
    if kind == "pedals":
        return PEDAL_VIEW / OVERSAMPLE
    width, height = (v - 2 * AMP_MARGIN for v in amp_canvas(spec))
    most = AMP_BOX if kind == "amps" else CAB_BOX
    return min(most[0] / width, most[1] / height) / OVERSAMPLE


def on_grid(box, factor):
    """The whole pixels of a set that a box in rendered pixels touches."""
    # A whisker less, so that rounding errors do not add a pixel. Artwork.cpp does the same.
    low, high = (lambda v: math.floor(v * factor + 1e-3)), (lambda v: math.ceil(v * factor - 1e-3))
    return low(box[0]), low(box[1]), high(box[2]), high(box[3])


def in_row(left, factor):
    """Where a picture of a switch starts in the row of a set. It gets a little more room than its share, because the pictures
    are rounded up. Artwork.cpp does the same."""
    return math.floor(left * (factor + 1 / 32) + 1e-3)
