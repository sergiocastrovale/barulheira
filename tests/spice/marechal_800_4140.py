"""Creates the SPICE reference that the Marechal 800-4140 circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, pluck
from tubeamp import ECC83, output, pentode, split

# Marshall 4140, factory drawing of 30 April 1981. The whole amp at once, with real windings, but without the transformer and the
# springs of the reverb, and with Reverb at 0. The plugin cuts it in front of V1b and V7a, V3a, V3b, V6 and the power tubes.
# docs/amps/marechal_800_4140.md tells where the values come from that are not on the drawing.
NETLIST = """{jacks}
X1A p1 g1 k1 ECC83
R4 e1 p1 100k
R5 k1 0 4.7k
C2 k1 b1 0.47u
R6 b1 0 {boost}
C3 p1 a1 0.022u
RV1a a1 g1b {volume1_top}
RV1b g1b 0 {volume1_bottom}
C4 a1 b2 250p
RB b2 g1b {bright}
X1B p1b g1b k1b ECC83
R7 e1 p1b 100k
R8 k1b 0 1.5k
C5 k1b 0 25u
C6 p1b t1 250p
RV2a t1 t2 {treble1_top}
RV2b t2 t3 {treble1_bottom}
R48 p1b t4 82k
C7 t4 t3 0.047u
C8 t4 t5 0.047u
RV4 t3 t5 {bass1}
RV3 t5 0 {middle1}
R9 t2 g3 680k
C9 t2 g3 100p
R10 g3 0 120k
X3A p3 g3 k3 ECC83
R11 hi p3 100k
R12 k3 0 2.7k
C10 p3 s 0.047u
R13 s r1 1meg
C11 r1 r2 500p
R15 r2 0 1meg
X2A hs r2 k2a ECC83
R16 k2a 0 820
C12 k2a 0 25u
X2B p2b 0 k2b ECC83
R18 e1 p2b 100k
R17 k2b 0 820
R19 s g3b 6.8meg
R20 g3b 0 470k
R21 g3b 0 470k
R32 w2 g3b 1meg
X7B p7 g7 k7 ECC83
R27 e2 p7 100k
R28 k7 0 4.7k
C16 p7 a7 0.022u
RV6a a7 g7a {volume2_top}
RV6b g7a 0 {volume2_bottom}
X7A p7a g7a k7a ECC83
R29 e2 p7a 100k
R30 k7a 0 2.7k
C17 p7a w1 250p
RV7a w1 w2 {treble2_top}
RV7b w2 w3 {treble2_bottom}
R31 p7a w4 82k
C18 w4 w3 0.047u
C19 w4 w5 0.047u
RV9 w3 w5 {bass2}
RV8 w5 0 {middle2}
X3B p3b g3b k3b ECC83
R22 hi p3b 100k
R23 k3b 0 4.7k
C20 p3b g6 0.01u
R33 g6 tl 270k
X6A p6 g6 k6 ECC83
X6B p6b g6b k6 ECC83
R39 hi p6 82k
R40 hi p6b 100k
R35 k6 tl 470
R36 tl ft 10k
R34 tl g6b 1meg
C21 g6b ft 0.1u
R37 ft 0 22k
R38 fb ft 100k
C22 p6 m1 0.022u
C23 p6b m2 0.022u
RV10a m1 m3 {master_top}
RV10b m3 0 {master_bottom}
RV10c m2 m4 {master_top}
RV10d m4 0 {master_bottom}
C24 m3 u 0.022u
C25 m4 l 0.022u
R41 u bias 220k
R42 l bias 220k
Vbias bias 0 -40.4
RGU u gu 750
RGL l gl 750
RSU hs su 750
RSL hs sl 750
X4 au gu su 0 EL34X2
X8 al gl sl 0 EL34X2
Vps ps 0 {supply}
Dps ps pd DP
.model DP D(IS=1e-6 N=0.1)
RPS pd ht 110
CHT ht 0 50u
LCH ht hx 5
RCH hx hs 115
CHS hs 0 50u
RBL hs 0 112k
RHI hs hi 10k
CHI hi 0 100u
RE1 hi e1 10k
CE1 e1 0 50u
RE2 hi e2 10k
CE2 e2 0 50u
"""
JACKS = {1: "RJ1 in g1 34k\nRJ2 g7 0 34k", 2: "RJ1 in g7 34k\nRJ2 g1 0 34k"}
MODELS = "\n".join((ECC83, pentode("EL34", 2)))
TRANSFORMER = (1700, 8.85, 7.97e-3, 31.9, 0.320, 16, 2e-9, 4)
SPEAKER = (8, 6.5, 0.2e-3, 0.45e-3, 11.0, 90.0, 40.0, 5.0)
SUPPLY = 487.8


def build(models, source, channel, boost=False, bright=False, volume=0.5, treble=0.5, middle=0.5, bass=0.5, master=0.5):
    def side(n):
        on = n == channel
        top, bottom = split(1e6, audio_taper(volume if on else 0.0))
        treble_top, treble_bottom = split(250e3, treble if on else 0.5)
        return {f"volume{n}_top": top, f"volume{n}_bottom": bottom, f"treble{n}_top": treble_top, f"treble{n}_bottom": treble_bottom,
                f"middle{n}": ohms(25e3 * (middle if on else 0.5)), f"bass{n}": ohms(1e6 * audio_taper(bass if on else 0.5))}

    top, bottom = split(1e6, audio_taper(master))
    return "\n".join(("Marechal 800-4140", source,
                      NETLIST.format(jacks=JACKS[channel], boost="1" if boost else "100k", bright="1" if bright else "1e9", master_top=top, master_bottom=bottom, supply=SUPPLY, **side(1), **side(2)),
                      output(*TRANSFORMER, SPEAKER), models))


CASES = {
    "one": (0.10, dict(source=pluck(196.0, 0.05, 6), channel=1, volume=0.4, treble=0.6, middle=0.5, bass=0.5, master=0.6)),
    "bright": (0.10, dict(source=pluck(110.0, 0.1, 5), channel=1, bright=True, boost=True, volume=0.4, treble=0.7, middle=0.7, bass=0.3, master=0.7)),
    "boost": (0.12, dict(source=pluck(110.0, 0.2, 5), channel=1, boost=True, volume=1.0, treble=0.7, middle=0.8, bass=0.4, master=1.0)),
    "two": (0.10, dict(source=pluck(196.0, 0.1, 6), channel=2, volume=0.5, treble=0.6, middle=0.65, bass=0.3, master=0.75)),
    "loud": (0.12, dict(source=pluck(82.4, 0.6, 5), channel=2, volume=1.0, treble=1.0, middle=1.0, bass=1.0, master=1.0)),
}

if __name__ == "__main__":
    create("marechal_800_4140", CASES, build, MODELS, MODELS, tolerances="abstol=1e-12 vntol=1e-7")
