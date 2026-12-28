"""Creates the SPICE reference that the Marechal 1987 circuit model is tested against. See reference.py."""

from marechal_1959 import JACKS
from reference import audio_taper, create, ohms, pluck
from tubeamp import ECC83, output, pentode, split

# Marshall 1987 Lead Mark II, drawing 70-23-11 of its American distributor Unicord, July 1970. The parts have no numbers there, so
# these are the numbers of the 1959, which has nearly the same circuit. The whole amp is solved at once, with real windings, while the
# plugin cuts it into four sections. docs/amps/marechal_1987.md tells where the values come from that the drawing does not have.
NETLIST = """{jacks}
* supply
Vps ps0 0 {supply}
Dps ps0 ps1 DP
Rps ps1 ht 250
Cht ht 0 100u
Lch ht ch 5
Rch ch b2 115
Cb2 b2 0 50u
R26 b2 b3 20k
Cb3 b3 0 50u
R15 b3 b4 10k
Cb4 b4 0 50u
R14 b4 b5 10k
Cb5 b5 0 50u
* V1, bright channel
R8 b5 p1 100k
R1 k1 0 2.7k
C1 k1 0 680n
X1 p1 g1 k1 ECC83
C4 p1 t1 2.2n
RL1a t1 w1 {upper1}
RL1b w1 0 {lower1}
C5 t1 w1 5n
R9 w1 g3 470k
C6 w1 g3 500p
* V1, normal channel
R7 b5 p2 100k
R2 k2 0 820
C2 k2 0 320u
X2 p2 g2 k2 ECC83
C3 p2 t2 22n
RL2a t2 w2 {upper2}
RL2b w2 0 {lower2}
R10 w2 g3 470k
* V2
R11 k3 0 820
Rp3 b4 p3 100k
X3 p3 g3 k3 ECC83
X4 b4 p3 k4 ECC83
R12 k4 0 100k
C8 k4 tt 500p
R13 k4 ts 33k
C9 ts tb 22n
C10 ts mw 22n
RTa tt tw {treble_top}
RTb tw tb {treble_bottom}
RB tb mt {bass}
RMa mt mw {middle_top}
RMb mw 0 {middle_bottom}
C11 tw g5 22n
* V3
R16 g5 tail 1meg
X5 p5 g5 k5 ECC83
X6 p6 g6 k5 ECC83
R22 b3 p5 82k
R25 b3 p6 100k
R17 k5 tail 470
R20 tail foot 10k
R19 tail g6 1meg
C13 g6 foot 0.1u
R21 fb foot 47k
R28 foot 0 4.7k
C12 foot pr 0.68u
RP pr 0 {presence}
C14 p5 gu 22n
C16 p6 gl 22n
C15 gu gl 47p
Vbias bias 0 -50
R23 gu bias 150k
R24 gl bias 150k
* power tubes
Rgu gu gup 100
Rgl gl glo 100
Rsu b2 su 1k
Rsl b2 sl 1k
X7 au gup su 0 6550X1
X8 al glo sl 0 6550X1
.model DP D(IS=1e-6 N=0.1)
"""
MODELS = "\n".join((ECC83, pentode("6550", 1)))
TRANSFORMER = (3200, 18.3, 13.41e-3, 84.9, 0.770, 16, 1.5e-9, 4)
SPEAKER = (16, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0)
SUPPLY = 462.4


def build(models, source, jacks, volume1, volume2, bass, middle, treble, presence):
    upper1, lower1 = split(1e6, audio_taper(volume1))
    upper2, lower2 = split(1e6, audio_taper(volume2))
    treble_top, treble_bottom = split(250e3, treble)
    middle_top, middle_bottom = split(25e3, middle)
    return "\n".join(("Marechal 1987", source,
                      NETLIST.format(jacks=JACKS[jacks], upper1=upper1, lower1=lower1, upper2=upper2, lower2=lower2, treble_top=treble_top, treble_bottom=treble_bottom,
                                     bass=ohms(1e6 * audio_taper(bass)), middle_top=middle_top, middle_bottom=middle_bottom, presence=ohms(5e3 * (1 - presence)), supply=SUPPLY),
                      output(*TRANSFORMER, SPEAKER), models))


CASES = {
    "clean": (0.10, dict(source=pluck(196.0, 0.03, 6), jacks="high2", volume1=0.0, volume2=0.3, bass=0.5, middle=0.5, treble=0.5, presence=0.5)),
    "crunch": (0.12, dict(source=pluck(110.0, 0.2, 5), jacks="high1", volume1=0.5, volume2=0.0, bass=0.3, middle=0.7, treble=0.6, presence=0.4)),
    "both": (0.12, dict(source=pluck(146.8, 0.2, 5), jacks="both", volume1=0.6, volume2=0.4, bass=0.4, middle=0.6, treble=0.6, presence=0.3)),
    "record": (0.12, dict(source=pluck(329.6, 0.2, 5), jacks="high1", volume1=0.6, volume2=0.0, bass=1.0, middle=1.0, treble=0.1, presence=0.0)),
    "full": (0.12, dict(source=pluck(82.4, 0.6, 5), jacks="both", volume1=1.0, volume2=1.0, bass=1.0, middle=1.0, treble=1.0, presence=1.0)),
}

if __name__ == "__main__":
    create("marechal_1987", CASES, build, MODELS, MODELS)
