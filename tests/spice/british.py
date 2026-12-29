"""The British amps with four inputs whose first two tubes share one cathode resistor, for their SPICE references. The whole amp is
solved at once, with real windings, while the plugin cuts it into four sections. Part names are those of the Marechal 1959."""

from marechal_1959 import JACKS
from reference import audio_taper, ohms
from tubeamp import ECC83, output, pentode, split

NETLIST = """{jacks}
{supply}
* V1, bright channel
R8 b5 p1 100k
R1 k1 0 820
C1 k1 0 {cathode}
X1 p1 g1 k1 {v1}
C4 p1 t1 {coupling1}
RL1a t1 w1 {upper1}
RL1b w1 0 {lower1}
{bright}
R9 w1 g3 {mixer}
C6 w1 g3 {around_mixer}
* V1, normal channel
R7 b5 p2 100k
X2 p2 g2 k1 {v1}
C3 p2 t2 {coupling1}
RL2a t2 w2 {upper2}
RL2b w2 0 {lower2}
R10 w2 g3 {mixer}
* V2
R11 k3 0 820
Rp3 b4 p3 100k
X3 p3 g3 k3 ECC83
X4 b4 p3 k4 ECC83
R12 k4 0 100k
C8 k4 tt {tone}
R13 k4 ts 56k
C9 ts tb {behind_tone}
C10 ts mw {behind_tone}
RTa tt tw {treble_top}
RTb tw tb {treble_bottom}
RB tb mt {bass}
RMa mt mw {middle_top}
RMb mw 0 {middle_bottom}
C11 tw g5 {behind_tone}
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
R21 fb foot {feedback}
RPa foot pw {presence_top}
RPb pw 0 {presence_bottom}
C12 pw 0 0.1u
C14 p5 gu 0.1u
C16 p6 gl 0.1u
C15 gu gl 47p
Vbias bias 0 {bias}
R23 gu bias 220k
R24 gl bias 220k
* power tubes
Rgu gu gup {stopper}
Rgl gl glo {stopper}
Rss b2 ss {shared_screen}
Rsu ss su {screen}
Rsl ss sl {screen}
X7 au gup su 0 {tubes}
X8 al glo sl 0 {tubes}
.model DP D(IS=1e-6 N=0.1)
"""
SPEAKER = (16, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0)


USUAL = dict(v1="ECC83", around_mixer="500p", behind_tone="22n")        # what an amp gets that does not say otherwise


def models(tube, count, *more):
    return "\n".join((ECC83, *more, pentode(tube, count)))


def netlist(title, parts, transformer, tubes, source, jacks, loudness1, loudness2, bass, middle, treble, presence):
    upper1, lower1 = split(1e6, audio_taper(loudness1))
    upper2, lower2 = split(1e6, audio_taper(loudness2))
    treble_top, treble_bottom = split(250e3, treble)
    middle_top, middle_bottom = split(25e3, middle)
    presence_top, presence_bottom = split(5e3, presence)
    return "\n".join((title, source,
                      NETLIST.format(jacks=JACKS[jacks], upper1=upper1, lower1=lower1, upper2=upper2, lower2=lower2, treble_top=treble_top, treble_bottom=treble_bottom,
                                     bass=ohms(1e6 * audio_taper(bass)), middle_top=middle_top, middle_bottom=middle_bottom, presence_top=presence_top,
                                     presence_bottom=presence_bottom, tubes=tubes, **(USUAL | parts)),
                      output(*transformer, SPEAKER)))


def cases(record):
    """The settings of the four usual cases, and those of a record."""
    from reference import pluck
    return {
        "clean": (0.10, dict(source=pluck(196.0, 0.03, 6), jacks="high2", loudness1=0.0, loudness2=0.3, bass=0.5, middle=0.5, treble=0.5, presence=0.5)),
        "crunch": (0.12, dict(source=pluck(110.0, 0.2, 5), jacks="high1", loudness1=0.5, loudness2=0.0, bass=0.3, middle=0.7, treble=0.6, presence=0.4)),
        "both": (0.12, dict(source=pluck(146.8, 0.2, 5), jacks="both", loudness1=0.6, loudness2=0.4, bass=0.4, middle=0.6, treble=0.6, presence=0.3)),
        "record": (0.12, dict(source=pluck(*record.pop("note")), **record)),
        "full": (0.12, dict(source=pluck(82.4, 0.6, 5), jacks="both", loudness1=1.0, loudness2=1.0, bass=1.0, middle=1.0, treble=1.0, presence=1.0)),
    }
