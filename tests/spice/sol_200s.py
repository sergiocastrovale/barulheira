"""Creates the SPICE reference that the Sol 200S circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, pluck
from tubeamp import ECC83, T6AN8, output, pentode, rectifier, split

# Sunn 200S, the maker's drawing of 1 November 1967 with its voltages. The whole amp at once. The plugin cuts it in front of the
# 6AN8 and at the grids of the power tubes. docs/amps/sol_200s.md tells where the values come from that are not on the drawing.
NETLIST = """R1 in g1 68k
R2 g1 0 1meg
X1A p1 g1 k1 ECC83
R3 k1 0 1.5k
C1 k1 0 250u
R4 hc p1 100k
C2 p1 g2 0.002u
C3 p1 v0 0.0075u
RS1 v0 v1 {low}
RV1a v1 g2 {volume_top}
RV1b g2 0 {volume_bottom}
X1B p2 g2 k2 ECC83
R5 k2 0 1.5k
R6 hc p2 100k
C4 p2 t1 470p
RV2a t1 g3 {treble_top}
RV2b g3 t2 {treble_bottom}
R7 p2 b1 56k
C5 b1 b2 0.022u
RV3a t2 b2 {bass_top}
RV3b b2 b3 {bass_bottom}
R8 b3 0 22k
R9 t2 b4 47k
C6 b4 0 0.0075u
C7 b1 h1 0.022u
RS2 h1 0 {high}
R10 g3 0 1meg
X2A p3 g3 s3 k3 6AN8PX1
R11 k3 e 680
R12 e 0 47
R13 hc p3 270k
C8 hc p3 12p
R14 hc s3 1.5meg
C9 s3 k3 0.1u
X2B p4 p3 k4 T6AN8
R15 hb p4 47k
R16 k4 0 47k
C10 p4 u 0.25u
C11 k4 l 0.25u
R17 u nb 100k
R18 l nb 100k
VB nb 0 {bias}
R19 u gu 1k
R20 l gl 1k
Etu tu1 ht au ht {tap}
Vtu tu1 su 0
Ftu au ht Vtu {tap}
Etl tl1 ht al ht {tap}
Vtl tl1 sl 0
Ftl al ht Vtl {tap}
C12 gu su 6.7p
C13 gl sl 6.7p
X3 au gu su 0 KT88X1
X4 al gl sl 0 KT88X1
R21 fb e 1k
C14 fb e 750p
R22 out 0 680
C15 sl e 390p
{rectifier}
C16 hr 0 30u
Rchoke hr c0 {choke}
Lchoke c0 ht 1.5
C17 ht 0 20u
R23 ht hb 15k
C18 hb 0 20u
R24 hb hc 33k
C19 hc 0 20u"""
MODELS = "\n".join((ECC83, T6AN8, pentode("6AN8P", 1), pentode("KT88", 1)))

TRANSFORMER = (4300, 112, 11.6e-3, 90.0, 0.35, 16, 0.5e-9, 16)
SPEAKER = (8, 6.17, 0.406e-3, 0.943e-3, 6.9, 110.0, 16.2, 5.04)
RECTIFIER = (419, 80, 46)
CHOKE, BIAS, TAP = 130.0, -59.0, 0.4


def build(models, source, volume, treble=0.5, bass=0.5, low=False, high=False):
    pots = {}
    for name, total, share in (("volume", 500e3, audio_taper(volume)), ("treble", 250e3, treble), ("bass", 1e6, bass)):
        pots[name + "_top"], pots[name + "_bottom"] = split(total, share)

    return "\n".join(("Sol 200S", source, NETLIST.format(**pots, low=ohms(1) if low else "10meg", high=ohms(1) if high else "22k", bias=BIAS, tap=TAP, choke=CHOKE,
                                                         rectifier=rectifier("hr", *RECTIFIER)), output(*TRANSFORMER, SPEAKER, flip=True), models))


CASES = {
    "bass": (0.12, dict(source=pluck(82.4, 0.1, 5), volume=0.45, low=True)),
    "bright": (0.12, dict(source=pluck(196.0, 0.1, 5), volume=0.5, treble=0.8, bass=0.3, high=True)),
    "loud": (0.12, dict(source=pluck(110.0, 0.15, 5), volume=0.75, bass=0.7, low=True)),
    "full": (0.12, dict(source=pluck(146.8, 0.2, 5), volume=1.0, treble=1.0, bass=1.0, low=True, high=True)),
}

if __name__ == "__main__":
    create("sol_200s", CASES, build, MODELS, MODELS, tolerances="abstol=1e-12 vntol=1e-7", settle="optran 0 0 0 100u 6 0")
