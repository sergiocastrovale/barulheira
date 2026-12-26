"""Creates the SPICE reference that the Fenda Tweed circuit model is tested against. See reference.py."""

from reference import audio_taper, create, pluck
from tubeamp import ECC83, T12AY7, output, pentode, rectifier, split

# Fender Deluxe, model 5E3, factory drawing. It has no part numbers. Here the whole amp is solved at once, with real windings,
# while the plugin cuts it into three sections and leaves the transformer out of the equations. docs/amps/fenda_tweed.md tells
# where the values come from that the drawing does not have.
NETLIST = """Fenda Tweed
{source}
{jacks}
* supply
{rectifier}
C1 ht 0 16u
R1 ht b2 5k
C2 b2 0 16u
R2 b2 b3 22k
C3 b3 0 16u
* V1, both halves on one cathode resistor. The volume pots are the wrong way round: the signal comes in at the wiper
R3 k1 0 820
C4 k1 0 25u
R4 b3 p1 100k
X1 p1 g1 k1 T12AY7
C5 p1 w1 0.1u
RV1a w1 g3 {inst_top}
RV1b w1 0 {inst_bottom}
R5 b3 p2 100k
X2 p2 g2 k1 T12AY7
C6 p2 w2 0.1u
RV2a w2 g3 {mic_top}
RV2b w2 0 {mic_bottom}
C7 w1 t1 500p
RTa t1 g3 {tone_top}
RTb g3 t2 {tone_bottom}
C8 t2 0 5n
* V2, one half to amplify and one with resistors above and below
R6 k3 0 1.5k
C9 k3 0 25u
R7 b3 p3 100k
X3 p3 g3 k3 ECC83
C10 p3 g4 20n
R8 g4 tail 1meg
R9 b3 p4 56k
X4 p4 g4 k4 ECC83
R10 k4 tail 1.5k
R11 tail 0 56k
C11 p4 gu 0.1u
C12 k4 gl 0.1u
R12 gu 0 220k
R13 gl 0 220k
* power tubes
R14 gu eu 1.5k
R15 gl el 1.5k
R16 kp 0 250
C13 kp 0 25u
X7 au eu b2 kp 6V6GTX1
X8 al el b2 kp 6V6GTX1
{output}
{models}
"""

# The guitar in the first jack of a channel, in its second one, and in the first of the instrument channel with a cable to the other.
JACKS = {
    "inst1": "RJ1 in g1 34k\nRJ2 0 g2 34k",
    "inst2": "RJ1 in g1 68k\nRJ2 g1 0 68k\nRJ3 0 g2 34k",
    "mic1": "RJ1 in g2 34k\nRJ2 0 g1 34k",
    "both": "RJ1 in g1 68k\nRJ2 g1 j 68k\nRJ3 j 0 1meg\nRJ4 j g2 34k",
}
P12R = (8.0, 6.32, 0.295e-3, 0.576e-3, 4.3, 81.4, 28.2, 8.88)
MODELS = "\n".join((ECC83, T12AY7, pentode("6V6GT", 1)))


def build(models, source, jacks, inst, mic, tone):
    inst_top, inst_bottom = split(1e6, audio_taper(inst))
    mic_top, mic_bottom = split(1e6, audio_taper(mic))
    tone_top, tone_bottom = split(1e6, audio_taper(tone))
    return NETLIST.format(source=source, models=models, jacks=JACKS[jacks], rectifier=rectifier("ht", 380, 137, 200), inst_top=inst_top, inst_bottom=inst_bottom,
                          mic_top=mic_top, mic_bottom=mic_bottom, tone_top=tone_top, tone_bottom=tone_bottom,
                          output=output(8500, 24, 17.4e-3, 300, 0.450, 8, 0.5e-9, 8, P12R))


CASES = {
    "clean": (0.12, dict(source=pluck(196.0, 0.05, 6), jacks="mic1", inst=0.0, mic=0.3, tone=0.5)),
    "crunch": (0.12, dict(source=pluck(110.0, 0.2, 5), jacks="inst1", inst=0.6, mic=0.0, tone=0.6)),
    "both": (0.12, dict(source=pluck(146.8, 0.2, 5), jacks="both", inst=0.5, mic=0.6, tone=0.3)),
    "full": (0.12, dict(source=pluck(82.4, 0.6, 5), jacks="both", inst=1.0, mic=1.0, tone=1.0)),
    "quiet": (0.08, dict(source=pluck(440.0, 0.01, 5), jacks="inst2", inst=0.5, mic=0.0, tone=0.0)),
}

if __name__ == "__main__":
    create("fenda_tweed", CASES, build, MODELS, MODELS)
