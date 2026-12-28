"""Creates the SPICE reference that the Lenha Supergrupo circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, pluck
from tubeamp import ECC83, output, pentode, rectifier, split

# Laney Supergroup 100 Mk1 of 1969, with the part names of the drawing and the corrected values. The whole amp at once. The plugin
# cuts it in front of V2, V3 and the power tubes. docs/amps/lenha_supergrupo.md tells where the values come from that are not drawn.
NETLIST = """{jacks}
* U1, treble and bass
R7 h5 p1 100k
R8 k1 0 1.5k
C7 k1 0 25u
X1 p1 g1 k1 ECC83
C10 p1 t1 22n
RP1a t1 w1 {treble_channel_top}
RP1b w1 0 {treble_channel_bottom}
R15 w1 g3 470k
C12 w1 g3 250p
R12 h5 p2 100k
R13 k2 0 1.5k
C8 k2 0 25u
X2 p2 g2 k2 ECC83
C11 p2 t2 22n
RP2a t2 w2 {bass_channel_top}
RP2b w2 0 {bass_channel_bottom}
R16 w2 g3 470k
* U2 and the tone controls
R18 k3 0 820
R17 h4 p3 100k
X3 p3 g3 k3 ECC83
X4 h4 p3 k4 ECC83
R19 k4 0 100k
C13 k4 tt 250p
R20 k4 ts 56k
C14 ts tb 22n
C15 ts mw 22n
R23a tt tw {treble_top}
R23b tw tb {treble_bottom}
R24 tb mt {bass}
R25a mt mw {middle_top}
R25b mw 0 {middle_bottom}
C16 tw g5 22n
* U3
R26 g5 tail 1meg
R27 g6 tail 1meg
X5 p5 g5 k5 ECC83
X6 p6 g6 k5 ECC83
R29 h3 p5 82k
R30 h3 p6 100k
R28 k5 tail 470
R22 tail foot 10k
C17 g6 foot 100n
R21 fb foot 100k
R37a foot pr {presence_top}
R37b pr 0 {presence_bottom}
C18 pr 0 100n
C20 p5 gu 100n
C21 p6 gl 100n
C19 p5 p6 47p
Vbias bias 0 -53
R32 gu bias 220k
R31 gl bias 220k
* U4 to U7, each symbol stands for two tubes
Rgu gu gup 5k
Rgl gl glo 5k
Rsu h2 su 235
Rsl h2 sl 235
X7 au gup su 0 EL34X2
X8 al glo sl 0 EL34X2
* supply
Cht ht 0 33u
Lch ht ch 20
Rch ch h2 300
C24 h2 0 16.5u
R39 h2 h3 2.5k
C22 h3 0 16.5u
R38 h3 h4 22k
C4 h4 0 15u
R14 h4 h5 10k
C9 h5 0 15u
"""
MODELS = "\n".join((ECC83, pentode("EL34", 2)))
MAINS = ("ht", 435, 29, 2.5)
TRANSFORMER = (3000, 66.3, 8.52e-3, 48, 0.256, 16, 1e-9, 16)
SPEAKER = (16, 12.9, 0.4e-3, 0.9e-3, 25, 120.0, 85.0, 6.0)

# Both jacks of a pair are loud: the first through one resistor, the second through two side by side. The cable goes from the
# second jack of Treble to the first of Bass.
EMPTY = "Re{0} g{0} e{0} 28k\nRz{0} e{0} 0 1meg"
JACKS = {
    "treble1": "R4 in g1 56k\nR5 g1 j1 56k\nR6 j1 0 1meg\n" + EMPTY.format(2),
    "treble2": "R4 in g1 28k\n" + EMPTY.format(2),
    "bass1": "R9 in g2 56k\nR10 g2 j2 56k\nR11 j2 0 1meg\n" + EMPTY.format(1),
    "bass2": "R9 in g2 28k\n" + EMPTY.format(1),
    "both": "R4 in g1 56k\nR5 g1 j 56k\nR6 j 0 1meg\nR9 j g2 56k\nR10 g2 j2 56k\nR11 j2 0 1meg",
}


def build(models, source, jack, gain_one, gain_two, bass, middle, treble, presence):
    pots = {}
    for name, total, share in (("treble_channel", 1e6, audio_taper(gain_two)), ("bass_channel", 1e6, audio_taper(gain_one)),
                               ("treble", 250e3, treble), ("middle", 22e3, middle), ("presence", 3.3e3, presence)):
        pots[name + "_top"], pots[name + "_bottom"] = split(total, share)
    return "\n".join(("Lenha Supergrupo", source, NETLIST.format(jacks=JACKS[jack], bass=ohms(1e6 * audio_taper(bass)), **pots), rectifier(*MAINS),
                      output(*TRANSFORMER, SPEAKER, windings=False), models))


CASES = {
    "clean": (0.10, dict(source=pluck(196.0, 0.03, 6), jack="bass1", gain_one=0.3, gain_two=0.0, bass=0.5, middle=0.5, treble=0.5, presence=0.5)),
    "crunch": (0.12, dict(source=pluck(110.0, 0.2, 5), jack="treble2", gain_one=0.0, gain_two=0.5, bass=0.3, middle=0.7, treble=0.6, presence=0.4)),
    "both": (0.12, dict(source=pluck(146.8, 0.2, 5), jack="both", gain_one=0.4, gain_two=0.6, bass=0.4, middle=0.6, treble=0.6, presence=0.3)),
    "record": (0.12, dict(source=pluck(82.4, 0.3, 5), jack="bass1", gain_one=1.0, gain_two=0.0, bass=0.0, middle=1.0, treble=1.0, presence=1.0)),
    "full": (0.12, dict(source=pluck(82.4, 0.6, 5), jack="both", gain_one=1.0, gain_two=1.0, bass=1.0, middle=1.0, treble=1.0, presence=1.0)),
}

if __name__ == "__main__":
    create("lenha_supergrupo", CASES, build, MODELS, MODELS)
