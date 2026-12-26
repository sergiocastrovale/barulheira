"""Creates the SPICE reference that the Altivo 103 circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, pluck
from tubeamp import ECC81, ECC83, output, pentode, rectifier, split

# Hiwatt DR103 with four inputs, mid 1970s, after the drawings of hiwatt.org and the maker's of 1994. The whole amp at once, with one
# presence pot. The plugin cuts it in front of V2, V3A, V4A and the power tubes, and the presence pot at its wiper.
# docs/amps/altivo_103.md tells where the values come from that are not on the drawings.
NETLIST = """{jacks}
* V1, brilliant and normal
X1A pb gb kb ECC83
Rpb ha pb 220k
Rkb kb 0 2.2k
Ckb kb 0 47n
Cb pb tb 1n
RVb1 tb wb {brill_top}
RVb2 wb 0 {brill_bottom}
Rmb wb g2 470k
X1B pn gn kn ECC83
Rpn ha pn 220k
Rkn kn 0 2.2k
Cn pn tn 22n
RVn1 tn wn {normal_top}
RVn2 wn 0 {normal_bottom}
Rmn wn g2 470k
* V2 and the tone controls
X2 p2 g2 k2 ECC83
Rp2 hb p2 100k
Rk2 k2 0 1k
Ck2 k2 0 47n
C1 p2 t1 1n
C2 t1 t2 220p
R1 t1 t3 220k
RT1 t2 tw {treble_top}
RT2 tw t3 {treble_bottom}
R2 t3 m 22k
RM m l {middle}
CM m l 1n
R3 p2 s 100k
C3 s l 47n
C4 s 0 47n
RB l 0 {bass}
R4 tw v 22k
RV1 v g3 {master_top}
RV2 g3 0 {master_bottom}
* V3, and the follower that holds the grids of V4
X3A p3 g3 k3 ECC83
Rp3 ha p3 100k
Rk3 k3 0 1.5k
R5 ha gr 1meg
R6 gr 0 220k
X3B ha gr r ECC83
Rr r 0 220k
C5 p3 g4a 22n
R7 r g4a 100k
R8 r g4b 1meg
C6 g4b f 100n
* V4
X4A p4a g4a k4 ECC81
X4B p4b g4b k4 ECC81
Rp4a hc p4a 82k
Rp4b hc p4b 91k
R14 k4 f 22k
R15 f 0 2.2k
* feedback and presence
Rf fb f 10k
Rz f z 470
Cz z 0 10n
C7 p3 q1 1n
RQ1 q1 qw {presence_left}
RQ2 qw q2 {presence_right}
C8 q2 f 100n
R9 qw 0 100
* V5 to V8, each symbol stands for two tubes
C9 p4a u 47n
C10 p4b lo 47n
R10 u bias 100k
R11 lo bias 100k
Vbias bias 0 -38
Rgu u gu 11k
Rgl lo gl 11k
Rsc hs sc 470
Rsu sc su 50
Rsl sc sl 50
X5 au gu su 0 EL34X2
X7 al gl sl 0 EL34X2
* supply
Cht ht 0 110u
Rht ht 0 440k
R16 ht hs 100
C15 hs m0 50u
R18 hs m0 220k
R19 m0 0 220k
C14 m0 0 220u
R17 hs hc 1k
C16 hc m0 50u
R12 hc hb 22k
C12 hb 0 32u
R13 hb ha 10k
C13 ha 0 16u
"""
MODELS = "\n".join((ECC83, ECC81, pentode("EL34", 2)))
MAINS = ("ht", 350, 29, 2.5)
TRANSFORMER = (1750, 38.7, 4.97e-3, 28, 0.256, 16, 1e-9, 16)
SPEAKER = (16, 16.4, 0.99e-3, 2.31e-3, 16.4, 125.0, 164.0, 7.8)

# The guitar in the upper jack of a channel, in its lower one, and in the upper one of Normal with a cable from the lower one to Brill.
JACKS = {
    "normal_high": "R20 in gn 68k\nR21 0 gb 68k",
    "normal_low": "R20 in gn 68k\nR21 gn 0 68k\nR22 0 gb 68k",
    "brill_high": "R20 in gb 68k\nR21 0 gn 68k",
    "brill_low": "R20 in gb 68k\nR21 gb 0 68k\nR22 0 gn 68k",
    "both": "R20 in gn 68k\nR21 gn j 68k\nR22 j 0 1meg\nR23 j gb 68k",
}
KNOBS = dict(normal=0.0, brill=0.0, bass=0.5, treble=0.5, middle=0.5, presence=0.5, master=0.5)


def build(models, source, jack, **knobs):
    k, pots = {**KNOBS, **knobs}, {}
    for name, total, share in (("normal", 470e3, audio_taper(k["normal"])), ("brill", 470e3, audio_taper(k["brill"])),
                               ("treble", 220e3, k["treble"]), ("master", 220e3, audio_taper(k["master"]))):
        pots[name + "_top"], pots[name + "_bottom"] = split(total, share)
    pots["presence_left"], pots["presence_right"] = split(100e3, 1 - k["presence"])
    pots["middle"], pots["bass"] = ohms(100e3 * k["middle"]), ohms(470e3 * audio_taper(k["bass"]))
    return "\n".join(("Altivo 103", source, NETLIST.format(jacks=JACKS[jack], **pots), rectifier(*MAINS), output(*TRANSFORMER, SPEAKER, windings=False), models))


CASES = {
    "clean": (0.10, dict(source=pluck(196.0, 0.1, 6), jack="normal_high", normal=0.4, master=0.5)),
    "bright": (0.10, dict(source=pluck(329.6, 0.1, 6), jack="brill_low", brill=0.7, treble=0.7, bass=0.3, presence=0.8, master=0.6)),
    "both": (0.12, dict(source=pluck(110.0, 0.25, 5), jack="both", normal=0.6, brill=0.6, middle=0.7, presence=0.3, master=0.7)),
    "full": (0.12, dict(source=pluck(82.4, 0.6, 5), jack="both", normal=1.0, brill=1.0, bass=1.0, treble=1.0, middle=1.0, presence=1.0, master=1.0)),
}

if __name__ == "__main__":
    create("altivo_103", CASES, build, MODELS, MODELS)
