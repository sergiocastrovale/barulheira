"""Creates the SPICE reference that the Frito BE-100 circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, pluck
from tubeamp import ECC83, output, pentode, split

# Friedman BE-100, second version, drawing of 2011. The whole amp at once, with real windings. The plugin cuts it in front of V1b,
# V2a, V2b, V3, V4 and the power tubes. docs/amps/frito_be_100.md tells where the values come from that are not on the drawing.
NETLIST = """RIN in g1 1k
R2 g1 g1b 33k
X1A p1 g1b k1 ECC83
R9 v1 t1 220k
R3 t1 p1 100k
C8 t1 p1 500p
R4 k1 0 2.7k
C5 k1 0 0.68u
C3 p1 a1 2.2n
R5 a1 a2 1meg
R6 a2 0 68k
RY1 g1 a3 {be}
RY2 a2 a3 {hbe}
R11 a3 0 10meg
R7 a3 g2 33k
X2A p2 g2 k2 ECC83
R18 v1 t2 220k
R17 t2 p2 100k
C13 t2 p2 500p
R10 k2 0 2.7k
C20 k2 0 0.68u
C14 p2 b1 {fat}
R20 b1 b2 560k
C16 b1 b2 680p
RC1 b2 b3 {c45_on}
R19 b1 b3 {c45_off}
R16 b3 0 {c45_foot}
R23 b3 g2b 33k
X2B p2b g2b k2b ECC83
R21 v1 p2b 100k
R24 k2b 0 2.7k
C17 k2b 0 0.68u
C19 p2b q1 2.2n
RY3 q1 0 {mute}
RP4a q1 q2 {gain_top}
RP4b q2 0 {gain_bottom}
R30 q2 g3 470k
C26 q2 g3 500p
R28 g3 0 470k
X3A p3 g3 k3 ECC83
R27 v3 p3 100k
C27 v3 p3 500p
R29 k3 0 820
C24 k3 0 {voice}
X3B v3 p3 k3b ECC83
R31 k3b 0 100k
C42 k3b 0 {dark}
R33 k3b z1 10k
C25 z1 z2 100n
RSW z2 z3 {sat}
R38 z3 0 1meg
BZ z3 0 I=0.02*(max(V(z3)-8,0)+min(V(z3)+8,0))
C4 k3b d1 500p
RP8a d1 dw {treble_top}
RP8b dw d2 {treble_bottom}
R8 k3b d3 33k
C1 d3 d2 22n
C6 d3 d5 22n
RP3 d2 d4 {bass}
RP7a d4 d5 {middle_top}
RP7b d5 0 {middle_bottom}
R59 dw m1 220k
R32 m1 0 1meg
RP6a m1 m2 {master_top}
RP6b m2 0 {master_bottom}
R25 t1 e3 100k
C10 t1 e1 50p
C7 e3 e2 22n
C2 e3 e4 22n
R42 e4 0 10k
RP2a e1 ew {clean_treble_top}
RP2b ew e2 {clean_treble_bottom}
RP1 e2 e4 {clean_bass}
RP5a ew g1c {clean_volume_top}
RP5b g1c 0 {clean_volume_bottom}
C11 ew g1c {bright}
X1B p1b g1c k1b ECC83
R12 v1 p1b 100k
R14 k1b 0 820
C21 k1b 0 10u
C9 p1b f1 22n
R15 f1 f2 470k
R22 f2 0 470k
RY4 m2 j {lead}
RY5 f2 j {clean}
C31 j g4 22n
R37 g4 tl 1meg
X4A p4 g4 k4 ECC83
X4B p4b g4b k4 ECC83
R36 v4 p4 82k
R35 v4 p4b 100k
C32 p4 p4b 100p
R39 k4 tl 470
R40 tl ft 10k
R41 tl g4b 1meg
C35 g4b ft 0.1u
RP9a ft pw {presence_top}
RP9b pw 0 {presence_bottom}
C33 pw 0 0.1u
R50 ft fm 47k
R51 fm fb 220k
C36 fm fb 4.7n
C18 p4 gu 22n
C34 p4b gl 22n
R44 gu bias 220k
R45 gl bias 220k
Vbias bias 0 {bias}
R66 gu gu2 1.5k
R67 gl gl2 1.5k
R46 hs su 1k
R64 hs su2 1k
R47 hs sl 1k
R65 hs sl2 1k
X5 au gu su 0 EL34X1
X7 au gu2 su2 0 EL34X1
X6 al gl sl 0 EL34X1
X8 al gl2 sl2 0 EL34X1
Vps ps 0 {supply}
Dps ps pd DP
.model DP D(IS=1e-6 N=0.1)
RPS pd ht 100
CHT ht 0 50u
LCH ht hx 5
RCH hx hs 40
CHS hs 0 25u
R53 hs v4 14.7k
C30 v4 0 100u
R43 v4 v3 10k
C29 v3 0 22u
R34 v3 v1 10k
C28 v1 0 22u
RBL hs 0 200k
RLO v4 0 141k
"""
MODELS = "\n".join((ECC83, pentode("EL34", 1)))
TRANSFORMER = (1700, 8.85, 7.97e-3, 31.9, 0.320, 16, 2e-9, 16)
SPEAKER = (16, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0)
SUPPLY, BIAS = 484.03, -42.1


def contact(on):
    return "1" if on else "1e9"


def build(models, source, channel, gain=0.5, bass=0.5, middle=0.5, treble=0.5, master=0.5, presence=0.5, clean_volume=0.5, clean_bass=0.5, clean_treble=0.5,
          bright=None, voice="normal", fat=False, c45=False, saturation=False):
    pots = {}
    for name, total, share in (("gain", 1e6, audio_taper(gain)), ("treble", 250e3, treble), ("middle", 25e3, middle), ("master", 1e6, audio_taper(master)),
                               ("presence", 5e3, presence), ("clean_treble", 1e6, audio_taper(clean_treble)), ("clean_volume", 1e6, audio_taper(clean_volume))):
        pots[name + "_top"], pots[name + "_bottom"] = split(total, share)

    clean = channel == "clean"
    return "\n".join(("Frito BE-100", source,
                      NETLIST.format(**pots, bass=ohms(1e6 * audio_taper(bass)), clean_bass=ohms(250e3 * audio_taper(clean_bass)),
                                     be=contact(channel != "hbe"), hbe=contact(channel == "hbe"), mute=contact(clean), lead=contact(not clean), clean=contact(clean),
                                     fat="24.2n" if fat else "2.2n", c45_on=contact(c45), c45_off="1e9" if c45 else "68k", c45_foot="220k" if c45 else "68k",
                                     voice="470.68u" if voice == "full" else "0.68u", dark="500p" if voice == "dark" else "0.1p", sat=contact(saturation),
                                     bright=bright or "0.1p", supply=SUPPLY, bias=BIAS),
                      output(*TRANSFORMER, SPEAKER), models))


CASES = {
    "clean": (0.10, dict(source=pluck(196.0, 0.1, 6), channel="clean", bright="100p", clean_volume=0.5, clean_bass=0.6, clean_treble=0.6)),
    "crunch": (0.10, dict(source=pluck(110.0, 0.05, 5), channel="be", gain=0.4, bass=0.4, middle=0.7, treble=0.6, master=0.4, voice="full", c45=True)),
    "lead": (0.10, dict(source=pluck(196.0, 0.05, 6), channel="be", gain=0.7, master=0.5, voice="dark", fat=True)),
    "full": (0.12, dict(source=pluck(110.0, 0.1, 5), channel="hbe", gain=1.0, bass=0.6, middle=0.8, treble=0.7, master=1.0, presence=0.8, saturation=True)),
}

if __name__ == "__main__":
    create("frito_be_100", CASES, build, MODELS, MODELS)
