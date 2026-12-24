"""Creates the SPICE reference that the Bom Silva circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, pluck
from tubeamp import ECC83, output, pentode, split

# Bogner Shiva with two EL34. The whole amp at once, with real windings. The plugin cuts it in front of V2, V3, V4a, V4b, V6 and
# the power tubes. No drawing shows the supply, so those values are estimates, see docs/amps/bom_silva.md.
NETLIST = """RIN in g1 1k
R7 g1 g1b 68k
X1 p1 g1b k1 ECC83
R5 v1 p1 220k
R6 k1 0 1.8k
C3 k1 0 1u
C4 p1 a1 47n
R8 a1 0 4.7meg
ROC2 a1 e0 {clean}
CT1 e0 e1 220p
RT1 e0 e3 100k
CT2 e3 e2 100n
CT3 e3 e4 47n
R10 e4 0 6.8k
RPta e1 ew {treble_top}
RPtb ew e2 {treble_bottom}
RPb e2 e4 {bass}
RPva ew g4a {volume_top}
RPvb g4a 0 {volume_bottom}
CB1 ew g4a {bright}
X4A p4a g4a k4a ECC83
R12 v1 p4a 100k
R14 k4a 0 1.5k
C18 k4a 0 10u
C17 p4a f1 47n
R13a f1 j1 1meg
ROC1 a1 b0 {lead}
C8 b0 b1 2.2n
R101 b1 b2 470k
C102 b1 b2 470p
RPga b2 b3 {gain_top}
RPgb b3 0 {gain_bottom}
CB2 b2 b3 {lead_bright}
R16 b3 0 {shift}
R17 b3 g2 100k
X2 p2 g2 k2 ECC83
R15 v1 p2 100k
C15 v1 p2 1n
R11 k2 0 2.2k
C11 k2 0 1u
C10 p2 q1 2.2n
R21 q1 g3 470k
R23 g3 0 470k
X3A p3 g3 k3 ECC83
R22 k3 0 820
C22a k3 0 0.68u
R25 v3 p3 100k
X3B v3 p3 k3b ECC83
R24 k3b 0 100k
CL1 k3b d1 500p
R86 k3b d3 33k
CL2 d3 d2 22n
CL3 d3 d4 22n
RPlta d1 dw {lead_treble_top}
RPltb dw d2 {lead_treble_bottom}
RPlb d2 d4 {lead_bass}
RPlm d4 0 {lead_middle}
RPlva dw m1 {lead_volume_top}
RPlvb m1 0 {lead_volume_bottom}
R13b m1 j1 1meg
C13 j1 g4b 22n
R31 g4b h1 1meg
X4B p4b g4b k4b ECC83
R27 v3 p4b 100k
R32 k4b h1 470
R30 h1 0 22k
CSE k4b h2 1u
R105 h2 h3 4.7k
R107 h3 0 15k
RPma h3 g5 {master_top}
RPmb g5 0 {master_bottom}
X5 p5 g5 k5 ECC83
R106 k5 0 10k
R47 v4 p5 100k
C26 p5 g6 22n
R34 g6 tl 1meg
X6A p6 g6 k6 ECC83
X6B p6b g6b k6 ECC83
R36 v4 p6 82k
R37a v4 p6b 100k
C32 p6 p6b 47p
R45 k6 tl 470
R46 tl ft 10k
R35 tl g6b 1meg
C35 g6b ft 0.1u
R37 ft 0 4.7k
R38 ft fb 100k
C22 ft pw 0.1u
RPp pw 0 {presence}
C25 p6 gu 47n
C24 p6b gl 47n
R40 gu bias 220k
R41 gl bias 220k
Vbias bias 0 {bias}
R42 gu gu1 4.7k
R43 gl gl1 4.7k
R48 hs su 1k
R49 hs sl 1k
X7 au gu1 su 0 EL34X1
X8 al gl1 sl 0 EL34X1
Vps ps 0 {supply}
Dps ps pd DP
.model DP D(IS=1e-6 N=0.1)
RPS pd ht 120
CHT ht 0 50u
LCH ht hx 5
RCH hx hs 100
CHS hs 0 50u
RF1 hs v4 10k
CF1 v4 0 33u
RF2 v4 v3 10k
CF2 v3 0 33u
RF3 v3 v1 10k
CF3 v1 0 33u
"""
MODELS = "\n".join((ECC83, pentode("EL34", 1)))
TRANSFORMER = (3200, 18.3, 13.41e-3, 84.9, 0.770, 16, 1.5e-9, 8)
SPEAKER = (16, 12.9, 0.4e-3, 0.9e-3, 25.0, 115.0, 85.0, 6.0)
SUPPLY, BIAS = 500.0, -43.5


def contact(on):
    return "1" if on else "1e9"


def build(models, source, lead=False, volume=0.5, treble=0.5, bass=0.5, gain=0.5, lead_treble=0.5, lead_middle=0.5, lead_bass=0.5, lead_volume=0.5,
          master=0.5, presence=0.5, bright=False, lead_bright=False, shift=False):
    pots = {}
    for name, total, turn in (("treble", 220e3, treble), ("volume", 1e6, volume), ("gain", 1e6, gain), ("lead_treble", 220e3, lead_treble),
                              ("lead_volume", 1e6, lead_volume), ("master", 1e6, master)):
        pots[name + "_top"], pots[name + "_bottom"] = split(total, audio_taper(turn))

    return "\n".join(("Bom Silva", source,
                      NETLIST.format(**pots, bass=ohms(220e3 * audio_taper(bass)), lead_bass=ohms(1e6 * audio_taper(lead_bass)), lead_middle=ohms(25e3 * lead_middle),
                                     presence=ohms(25e3 * (1 - presence)), clean=contact(not lead), lead=contact(lead), shift="100k" if shift else "1e9",
                                     bright="120p" if bright else "0.1p", lead_bright="120p" if lead_bright else "0.1p", supply=SUPPLY, bias=BIAS),
                      output(*TRANSFORMER, SPEAKER), models))


CASES = {
    "clean": (0.10, dict(source=pluck(196.0, 0.1, 6), volume=0.5, treble=0.6, bass=0.4, bright=True)),
    "shift": (0.10, dict(source=pluck(110.0, 0.05, 5), lead=True, gain=0.5, lead_middle=0.7, lead_volume=0.5, master=0.4, shift=True)),
    "lead": (0.10, dict(source=pluck(196.0, 0.05, 6), lead=True, gain=0.8, lead_treble=0.6, lead_volume=0.6, master=0.5, lead_bright=True)),
    "full": (0.12, dict(source=pluck(110.0, 0.2, 5), lead=True, gain=1.0, lead_treble=0.7, lead_middle=0.8, lead_bass=0.6, lead_volume=1.0, master=1.0, presence=0.8)),
}

if __name__ == "__main__":
    create("bom_silva", CASES, build, MODELS, MODELS)
