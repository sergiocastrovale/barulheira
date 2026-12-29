"""Creates the SPICE reference that the Prateado 1484 circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, pluck
from tubeamp import ECC83, T6CG7, output, pentode, split

# Silvertone 1484, Sears chassis 185.11040, the maker's drawing with its voltages. The whole amp at once, with both channels, their
# shared cathode, the driver of the springs and real windings. The springs are switched off, and the tremolo is a resistor that draws
# what its tubes draw. docs/amps/prateado_1484.md tells where the values come from that are not on the drawing.
NETLIST = """R1 {jack1} g1 68k
Ra g1 0 1meg
R5 g1 t1 1meg
X1A p1 g1 k1 ECC83
R6 k1 0 1.5k
C1 k1 0 25u
R8 hc p1 220k
C3 p1 t1 0.02u
R10 t1 b1 100k
R11a b1 w1 {bass1_top}
R11b w1 e1 {bass1_bottom}
C4 b1 w1 1.5n
C5 w1 e1 0.02u
R12 e1 0 68k
R16 w1 v1 100k
C8 t1 d1 680p
R18a d1 v1 {treble1_top}
R18b v1 f1 {treble1_bottom}
C10 f1 0 0.01u
R20a v1 g3 {volume1_top}
R20b g3 0 {volume1_bottom}
R3 {jack2} g2 68k
Rb g2 0 1meg
X1B p2 g2 k1 ECC83
R7 hc p2 220k
C2 p2 t0 0.02u
R9 t0 t2 330k
Rcell t2 0 {cell}
R15 t2 b2 100k
R14a b2 w2 {bass2_top}
R14b w2 e2 {bass2_bottom}
C7 b2 w2 1.5n
C6 w2 e2 0.02u
R13 e2 0 68k
R17 w2 v2 100k
C9 t2 d2 680p
R19a d2 v2 {treble2_top}
R19b v2 f2 {treble2_bottom}
C11 f2 0 0.01u
R21a v2 g4 {volume2_top}
R21b g4 0 {volume2_bottom}
X2A p3 g3 k3 ECC83
R22 k3 0 4.7k
R24 p3 mix 68k
X2B p4 g4 k4 ECC83
R23 k4 0 4.7k
R25 p4 mix 68k
R27 hb mix 220k
R37 v2 0 1meg
X4A p7 0 k7 ECC83
R38 k7 0 2.2k
C17 k7 0 25u
R39 hc p7 100k
X4B p8 g8 k8 ECC83
R26 mix p8 560k
R42 k8 0 10k
R40 g8 0 560k
R41 g8 0 68k
X5A p9 0 k9 T6CG7
X5B p9 0 k9 T6CG7
R44 k9 0 820
R45 hs p9 13.5k
R53 hs 0 830k
R56 hc 0 7.2meg
C12 mix g5 0.01u
R28 g5 0 1meg
X3A p5 g5 k5 T6CG7
R29 k5 0 1.5k
R34 hs p5 100k
C13 p5 g6 0.01u
R31 g6 x6 1meg
X3B p6 g6 k6 T6CG7
R32 k6 x6 2.2k
R30 x6 0 68k
R33 hs p6 68k
C14 x6 gu 0.02u
C15 p6 gl 0.02u
R35 gu nb 330k
R36 gl nb 330k
VB nb 0 {bias}
X7 au gu hs 0 6L6GCX1
X8 al gl hs 0 6L6GCX1
VP ideal 0 {supply}
Rm ideal ht 210
Cstack ht 0 25u
Estack tap 0 ht 0 0.75
Fstack ht 0 Estack -0.75
Lch tap ch1 4
Rch ch1 hs {choke}
C25A hs 0 20u
R58 hs hb 68k
C25B hb 0 10u
R59 hb hc 68k
C25C hc 0 5u"""
MODELS = "\n".join((ECC83, T6CG7, pentode("6L6GC", 1)))

TRANSFORMER = (8100, 25.3, 6.76e-3, 170.0, 0.36, 4, 0.7e-9, 4)
SPEAKER = (8, 6.2, 0.3e-3, 0.6e-3, 18.0, 100.0, 50.0, 5.0)
SUPPLY, CHOKE, BIAS = 497.0, 1000.0, -36.0       # 480 and 340 volts at rest


def build(models, source, channel=1, volume1=0.0, bass1=0.5, treble1=0.5, volume2=0.0, bass2=0.5, treble2=0.5, cell=226e3):
    pots = {}
    for name, share in (("bass1", bass1), ("bass2", bass2), ("volume1", volume1), ("volume2", volume2), ("treble1", audio_taper(treble1)), ("treble2", audio_taper(treble2))):
        pots[name + "_top"], pots[name + "_bottom"] = split(1e6, share)

    return "\n".join(("Prateado 1484", source, NETLIST.format(**pots, jack1="in" if channel == 1 else "free", jack2="in" if channel == 2 else "free", cell=ohms(cell), supply=SUPPLY, choke=CHOKE, bias=BIAS), output(*TRANSFORMER, SPEAKER), models))


CASES = {
    "one": (0.12, dict(source=pluck(196.0, 0.1, 6), channel=1, volume1=0.4)),
    "two": (0.12, dict(source=pluck(146.8, 0.1, 6), channel=2, volume2=0.5, bass2=0.4, treble2=0.7)),
    "crunch": (0.10, dict(source=pluck(110.0, 0.2, 5), channel=1, volume1=0.8, bass1=0.3, treble1=0.8)),
    "full": (0.10, dict(source=pluck(82.4, 0.3, 5), channel=2, volume2=1.0, bass2=1.0, treble2=1.0)),
}

if __name__ == "__main__":
    create("prateado_1484", CASES, build, MODELS, MODELS)
