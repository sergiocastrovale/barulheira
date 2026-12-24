"""Creates the SPICE reference that the Ervilha 5150 circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, pluck
from tubeamp import DIODES, ECC83, output, pentode, split

# Peavey 5150 of 1992, Peavey's own drawings. The whole amp at once, with real windings. The plugin cuts it in front of V1b, V2a,
# V2b, V5b, V4 and the power tubes, and behind V5b and V3b. docs/amps/ervilha_5150.md tells where the values come from that are not on
# the drawings.
NETLIST = """R27 in j1 11k
C20 j1 0 39p
C15 j1 j2 0.1u
R25 j2 0 1meg
R22 j2 g1a 68k
X1A p1a g1a k1a ECC83
R2 hv1 p1a 220k
R12 k1a 0 1.82k
C3 k1a 0 1u
C6 p1a s 0.022u
R29 s l1 470k
C17 s l1 2.2n
R41 l1 0 1meg
VR2a l1 l2 {lead_top}
VR2b l2 0 {lead_bottom}
C19 l1 l2 1n
R40 l1 l2 1meg
K4A1 s y1 {k_clean}
K4A2 s y2 {k_crunch}
R19 y1 x 470k
C51 y1 x 270p
R43 y2 x 2.2meg
C13 y2 x 470p
R21 x y 1meg
C10 x z 470p
R75 z y 2.2meg
S1C z y {bright}
K4B y y3 {k_foot}
C63 y3 0 0.1u
VR1a y w {rhythm_top}
VR1b w 0 {rhythm_bottom}
C27 y w 180p
K2A1 w v {k_rhythm}
K2A2 l2 v {k_lead}
R82 v g1b 470k
X1B p1b g1b k1b ECC83
R3 hv1 p1b 100k
R17 k1b 0 1.82k
C4 k1b 0 1u
C26 k1b f 22u
R18 f 0 {r18}
C2 p1b o1 0.022u
R6 o1 g2a 470k
R9 g2a 0 1meg
R20 g2a 0 {r20}
X2A p2a g2a k2a ECC83
R1 hv1 p2a 100k
R15 k2a 0 39k
C1 p2a o2 0.022u
C48 o2 0 1n
R11 o2 0 330k
R7 o2 g2b 220k
X2B p2b g2b k2b ECC83
R4 hv2 p2b 220k
R13 k2b 0 1.82k
C5 k2b 0 1u
R32 p2b o3 1meg
C57 o3 g5b 0.022u
R101 g5b 0 100k
X5B p5b g5b k5b ECC83
R96 hv2 p5b 220k
R102 k5b 0 2.2k
R87 p5b o4 1meg
C56 o4 g5a 0.022u
R91 g5a 0 1meg
R88 g5a o5 1meg
X5A p5a g5a k5a ECC83
R86 hv2 p5a 100k
R93 k5a 0 2.2k
C58 p5a o5 0.022u
R89 o5 t 470k
C59 t t0 0.01u
R94 t0 0 47k
R24 t 0 33k
R28 t t3 47k
C14 t t1 570p
C18 t3 t2 0.022u
C21 t3 t5 0.022u
VR5a t1 tw {high_top}
VR5b tw t2 {high_bottom}
VR3 t2 t4 {low}
VR4a t4 t5 {middle_top}
VR4b t5 0 {middle_bottom}
R95 t4 0 47k
VR6a tw m1 {rhythm_post_top}
VR6b m1 0 {rhythm_post_bottom}
VR7a tw m2 {lead_post_top}
VR7b m2 0 {lead_post_bottom}
K2B1 m1 m {k_rhythm}
K2B2 m2 m {k_lead}
R81 m 0 2.2meg
C52 m g3b 0.022u
X3B hv2 g3b k3b ECC83
R79 g3b k3x 1meg
R80 k3b k3x 1k
R16 k3x 0 100k
C53 k3b e1 0.33u
R103 e1 0 100k
C65 e1 e2 0.33u
R33 e2 0 68.75k
C11 e2 g3a 0.047u
R26 g3a 0 1meg
X3A p3a g3a k3a ECC83
R5 hv2 p3a 68k
R14 k3a 0 3.3k
C61 k3a 0 4.7n
C49 p3a i1 0.022u
C66 i1 i2 0.1u
R104 i2 0 1.1meg
R50 i1 tl 1meg
R48 i1 g4 100k
X4B p4 g4 k4 ECC83
X4A p4b g4b k4 ECC83
R46 hv3 p4 82k
R58 hv3 p4b 100k
R52 k4 tl 470
R51 tl ft 10k
R53 tl g4b 1meg
C31 g4b ft 0.047u
R57 ft 0 4.7k
C30 ft b1 22u
R56 fb b2 39k
C12 b2 b1 6.8n
VR8 b2 b1 {resonance}
C8 b1 b3 0.133u
VR9 b3 0 {presence}
C28 p4 u 0.047u
C29 p4b lo 0.047u
R54 u bias 220k
R55 lo bias 220k
C201 u 0 100p
C202 lo 0 100p
Vbias bias 0 {bias}
R206 u gu 1.1k
R202 lo gl 1.1k
R207 hs su 50
R203 hs sl 50
X5 au gu su 0 6L6GCX2
X6 al gl sl 0 6L6GCX2
Vps ps 0 {supply}
Dps ps pd DP
.model DP D(IS=1e-6 N=0.1)
RPS pd ht 100
CHT ht 0 165u
R210 ht hs 400
CHS hs 0 50u
R59 hs hv3 4k
C36 hv3 0 47u
R60 hv3 hv2 22k
C37 hv2 0 22u
R61 hv2 hv1 10k
C33 hv1 0 22u
"""
NETLIST = "\n".join(("R" + line if line[0] in "VKS" and not line.startswith(("Vps", "Vbias")) else line) for line in NETLIST.splitlines()) + "\n" + DIODES
MODELS = "\n".join((ECC83, pentode("6L6GC", 2)))
TRANSFORMER = (2100, 10.93, 9.85e-3, 39.4, 0.320, 16, 2e-9, 8)
SPEAKER = (16, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0)
SUPPLY, BIAS = 493.22, -53.5
ON, OFF = "1", "1e9"


def build(models, source, lead, crunch=False, bright=False, rhythm=0.5, lead_pre=0.5, low=0.5, middle=0.5, high=0.5, rhythm_post=0.5, lead_post=0.5, resonance=0.5, presence=0.5):
    pots = {}
    for name, total, share in (("rhythm", 1e6, audio_taper(rhythm, 0.05)), ("lead", 1e6, audio_taper(lead_pre, 0.05)), ("high", 250e3, high), ("middle", 50e3, middle),
                               ("rhythm_post", 1e6, audio_taper(rhythm_post)), ("lead_post", 1e6, audio_taper(lead_post))):
        pots[name + "_top"], pots[name + "_bottom"] = split(total, share)

    relays = dict(k_clean=OFF if crunch else ON, k_crunch=ON if crunch else OFF, k_foot="1e9" if crunch else "39k", bright=ON if bright else OFF,
                  k_rhythm=OFF if lead else ON, k_lead=ON if lead else OFF, r18="47k" if lead else ON, r20="1e9" if lead else "220k")
    return "\n".join(("Ervilha 5150", source,
                      NETLIST.format(**pots, **relays, low=ohms(1e6 * audio_taper(low)), resonance=ohms(1e6 * audio_taper(resonance, 0.05)),
                                     presence=ohms(10e3 * (1 - audio_taper(presence))), supply=SUPPLY, bias=BIAS),
                      output(*TRANSFORMER, SPEAKER), models))


CASES = {
    "clean": (0.10, dict(source=pluck(196.0, 0.05, 6), lead=False, bright=True, rhythm=0.6, rhythm_post=0.6)),
    "crunch": (0.12, dict(source=pluck(110.0, 0.4, 5), lead=False, crunch=True, rhythm=0.8, low=0.4, middle=0.7, high=0.6, rhythm_post=0.8, resonance=0.8, presence=0.3)),
    "lead": (0.10, dict(source=pluck(196.0, 0.05, 6), lead=True)),
    "full": (0.12, dict(source=pluck(110.0, 0.2, 5), lead=True, lead_pre=1.0, low=0.6, middle=0.8, high=0.7, lead_post=1.0, resonance=0.7, presence=0.9)),
}

if __name__ == "__main__":
    create("ervilha_5150", CASES, build, MODELS, MODELS)
