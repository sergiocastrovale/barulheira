"""Creates the SPICE reference that the Solnado 100 circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, pluck
from tubeamp import ECC83, output, pentode, split

# Soldano SLO-100, traced from a real one in 1996 and corrected by its readers. The whole amp at once, with real windings. The
# plugin cuts it in front of V1a, V2a, V2b, V3, V5 and the power tubes, and behind V3. docs/amps/solnado_100.md tells where the values
# come from that are not on the drawing.
NETLIST = """RIN in g1 1k
R2 g1 g1b 68k
X1B p1b g1b k1b ECC83
R4 b4 p1b 220k
R3 k1b 0 1.8k
C1 k1b 0 1u
C2 p1b s 0.02u
R6 s q1 {clean_series}
R10 q1 q2 470k
C5 q1 q3 470p
RS2 q3 q2 {bright}
R7 q2 0 {clean_foot}
RP2a q2 g1a {normal_top}
RP2b g1a 0 {normal_bottom}
X1A p1a g1a k1a ECC83
R15 b4 p1a 100k
R16 k1a 0 2.2k
C7 p1a n 0.02u
R17 n m 2.2meg
C8 n m 120p
R5 s l1 470k
C3 s l1 2n
RP1a l1 l2 {lead_top}
RP1b l2 0 {lead_bottom}
C100 l1 l2 1n
R8 l2 g2a 470k
X2A p2a g2a k2a ECC83
R11 b3 p2a 100k
R9 k2a 0 1.8k
C4 k2a 0 1u
C6 p2a o1 0.02u
R12 o1 g2b 470k
R13 g2b 0 1meg
RVR1 g2b 0 {vr1}
X2B p2b g2b k2b ECC83
R19 b3 p2b 100k
C9 b3 p2b 1n
R14 k2b 0 39k
C10 p2b o2 0.02u
R20 o2 0 2.2meg
RVR2 o2 m {vr2}
R18 m 0 330k
R21 m g3b 220k
X3B p3b g3b k3b ECC83
R22 b2 p3b 220k
R23 k3b 0 1.8k
C11 k3b 0 1u
X3A b2 p3b k3a ECC83
R25 k3a fx 100k
R24 fx 0 2.2k
C12 fx g4b 1u
R26 g4b 0 1meg
X4B p4b g4b k4b ECC83
R28 b2 p4b 220k
R27 k4b 0 2.2k
X4A b2 p4b k4a ECC83
R29 k4a 0 100k
C14 k4a t1 470p
RP3a t1 tw {treble_top}
RP3b tw t2 {treble_bottom}
R30 k4a t3 47k
C15 t3 t2 0.02u
C16 t3 t5 0.02u
RP4 t2 t4 {bass}
RP5a t4 t5 {middle_top}
RP5b t5 0 {middle_bottom}
RP6a tw w1 {lead_master_top}
RP6b w1 0 {lead_master_bottom}
RP7a tw w2 {normal_master_top}
RP7b w2 0 {normal_master_bottom}
RVR3 w1 j {vr2}
RVR4 w2 j {vr1}
C17 j g5 0.02u
R31 g5 tl 1meg
X5B p5 g5 k5 ECC83
X5A p5b g5b k5 ECC83
R36 b2 p5 82k
R37 b2 p5b 100k
C20 p5 p5b 47p
R33 k5 tl 470
R32 tl ft 10k
R34 tl g5b 1meg
C18 g5b ft 0.1u
R44 ft 0 4.7k
R35 fb ft 39k
C19 ft pw 0.1u
RP8 pw 0 {presence}
C21 p5 u 0.047u
C22 p5b lo 0.047u
R38 u bias 220k
R39 lo bias 220k
Vbias bias 0 {bias}
R40 u gu 1.1k
R41 lo gl 1.1k
R42 hs su 237.5
R43 hs sl 237.5
X6 au gu su 0 6L6GCX2
X8 al gl sl 0 6L6GCX2
Vps ps 0 {supply}
Dps ps pd DP
.model DP D(IS=1e-6 N=0.1)
RPS pd ht 100
CHT ht 0 200u
LCH ht hx 5
RCH hx hs 40
CHS hs 0 100u
R60 hs b2 10k
CB2 b2 0 40u
R61 b2 b4 15k
CB4 b4 0 10u
R62 b2 b3 15k
CB3 b3 0 10u
"""
MODELS = "\n".join((ECC83, pentode("6L6GC", 2)))
TRANSFORMER = (2200, 11.45, 10.3e-3, 41.3, 0.320, 16, 2e-9, 4)
SPEAKER = (16, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0)
SUPPLY, BIAS = 514.85, -52.0
LIT, DARK = "250", "50meg"


def build(models, source, lead, crunch=True, bright=False, normal=0.5, overdrive=0.5, bass=0.5, middle=0.5, treble=0.5, normal_master=0.5, lead_master=0.5, presence=0.5):
    pots = {}
    for name, total, share in (("normal", 500e3, audio_taper(normal)), ("lead", 500e3, audio_taper(overdrive)), ("treble", 250e3, treble), ("middle", 25e3, middle),
                               ("normal_master", 1e6, audio_taper(normal_master)), ("lead_master", 1e6, audio_taper(lead_master))):
        pots[name + "_top"], pots[name + "_bottom"] = split(total, share)

    return "\n".join(("Solnado 100", source,
                      NETLIST.format(**pots, clean_series="1" if crunch else "470k", clean_foot="1e9" if crunch else "39k", bright="1" if bright else "1e9",
                                     vr1=DARK if lead else LIT, vr2=LIT if lead else DARK, bass=ohms(1e6 * audio_taper(bass)), presence=ohms(25e3 * (1 - presence)),
                                     supply=SUPPLY, bias=BIAS),
                      output(*TRANSFORMER, SPEAKER), models))


CASES = {
    "clean": (0.10, dict(source=pluck(196.0, 0.05, 6), lead=False, crunch=False, bright=True, normal=0.7, normal_master=0.6)),
    "crunch": (0.12, dict(source=pluck(110.0, 0.4, 5), lead=False, normal=0.9, bass=0.4, middle=0.7, treble=0.6, normal_master=0.8, presence=0.8)),
    "lead": (0.10, dict(source=pluck(196.0, 0.05, 6), lead=True, overdrive=0.4, lead_master=0.5)),
    "full": (0.12, dict(source=pluck(110.0, 0.2, 5), lead=True, overdrive=1.0, bass=0.6, middle=0.8, treble=0.7, lead_master=1.0, presence=0.8)),
}

if __name__ == "__main__":
    create("solnado_100", CASES, build, MODELS, MODELS)
