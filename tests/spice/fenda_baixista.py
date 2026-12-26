"""Creates the SPICE reference that the Fenda Baixista circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, pluck
from tubeamp import ECC83, T12AY7, output, pentode, rectifier, split

# Fender Bassman, model 5F6-A, factory drawing. It has no part numbers. Here the whole amp is solved at once, with real windings,
# while the plugin cuts it into four sections and leaves the transformer out of the equations. docs/amps/fenda_baixista.md tells
# where the values come from that the drawing does not have.
NETLIST = """Fenda Baixista
{source}
{jacks}
* supply
{rectifier}
C1 ht 0 40u
L1 ht ch 3.5
R1 ch b2 100
C2 b2 0 20u
R2 b2 b3 4.7k
C3 b3 0 20u
R3 b3 b4 10k
C4 b4 0 8u
* V1, both halves on one cathode resistor
R4 k1 0 820
C5 k1 0 250u
R5 b4 p1 100k
X1 p1 g1 k1 T12AY7
C6 p1 t1 20n
RV1a t1 w1 {bright_top}
RV1b w1 0 {bright_bottom}
C7 t1 w1 100p
R6 w1 g3 270k
R7 b4 p2 100k
X2 p2 g2 k1 T12AY7
C8 p2 t2 20n
RV2a t2 w2 {normal_top}
RV2b w2 0 {normal_bottom}
R8 w2 g3 270k
* V2
R9 k3 0 820
R10 b4 p3 100k
X3 p3 g3 k3 ECC83
X4 b4 p3 k4 ECC83
R11 k4 0 100k
C9 k4 tt 250p
R12 k4 ts 56k
C10 ts tb 20n
C11 ts mw 20n
RTa tt tw {treble_top}
RTb tw tb {treble_bottom}
RB tb mt {bass}
RMa mt mw {middle_top}
RMb mw 0 {middle_bottom}
C12 tw g5 20n
* V3
R13 g5 tail 1meg
X5 p5 g5 k5 ECC83
X6 p6 g6 k5 ECC83
R14 b3 p5 82k
R15 b3 p6 100k
R16 k5 tail 470
R17 tail foot 10k
R18 tail g6 1meg
C13 g6 foot 0.1u
R19 fb foot 27k
RPa foot pr {presence_top}
RPb pr 0 {presence_bottom}
C14 pr 0 0.1u
C15 p5 gu 0.1u
C16 p6 gl 0.1u
C17 gu gl 47p
Vbias bias 0 -48
R20 gu bias 220k
R21 gl bias 220k
* power tubes
Rsu b2 su 470
Rsl b2 sl 470
X7 au gu su 0 5881X1
X8 al gl sl 0 5881X1
{output}
{models}
"""

# The guitar in the first jack of a channel, in its second one, and in the first of the bright one with a cable to the normal one.
JACKS = {
    "high1": "RJ1 in g1 34k\nRJ2 0 g2 34k",
    "low1": "RJ1 in g1 68k\nRJ2 g1 0 68k\nRJ3 0 g2 34k",
    "high2": "RJ1 in g2 34k\nRJ2 0 g1 34k",
    "both": "RJ1 in g1 68k\nRJ2 g1 j 68k\nRJ3 j 0 1meg\nRJ4 j g2 34k",
}
P10R = (2.0, 1.84, 0.0775e-3, 0.124e-3, 1.35, 97.1, 17.1, 14.6)
MODELS = "\n".join((ECC83, T12AY7, pentode("5881", 1)))


def build(models, source, jacks, bright, normal, treble, bass, middle, presence):
    bright_top, bright_bottom = split(1e6, audio_taper(bright))
    normal_top, normal_bottom = split(1e6, audio_taper(normal))
    treble_top, treble_bottom = split(250e3, treble)
    middle_top, middle_bottom = split(25e3, middle)
    presence_top, presence_bottom = split(5e3, presence)
    return NETLIST.format(source=source, models=models, jacks=JACKS[jacks], rectifier=rectifier("ht", 341, 100, 46), bright_top=bright_top, bright_bottom=bright_bottom,
                          normal_top=normal_top, normal_bottom=normal_bottom, treble_top=treble_top, treble_bottom=treble_bottom, bass=ohms(1e6 * audio_taper(bass)),
                          middle_top=middle_top, middle_bottom=middle_bottom, presence_top=presence_top, presence_bottom=presence_bottom,
                          output=output(4000, 12.5, 3.34e-3, 89.43, 0.180, 2.0, 1e-9, 2, P10R))


CASES = {
    "clean": (0.10, dict(source=pluck(196.0, 0.05, 6), jacks="high2", bright=0.0, normal=0.3, treble=0.5, bass=0.5, middle=0.5, presence=0.5)),
    "crunch": (0.12, dict(source=pluck(110.0, 0.2, 5), jacks="high1", bright=0.6, normal=0.0, treble=0.6, bass=0.4, middle=0.7, presence=0.4)),
    "both": (0.12, dict(source=pluck(146.8, 0.2, 5), jacks="both", bright=0.5, normal=0.6, treble=0.6, bass=0.3, middle=0.6, presence=0.3)),
    "full": (0.12, dict(source=pluck(82.4, 0.6, 5), jacks="both", bright=1.0, normal=1.0, treble=1.0, bass=1.0, middle=1.0, presence=1.0)),
    "quiet": (0.08, dict(source=pluck(440.0, 0.01, 5), jacks="low1", bright=0.6, normal=0.0, treble=1.0, bass=0.2, middle=0.0, presence=0.0)),
}

if __name__ == "__main__":
    create("fenda_baixista", CASES, build, MODELS, MODELS)
