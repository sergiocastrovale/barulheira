"""Creates the SPICE reference that the Marechal Jubileu circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, pluck
from tubeamp import ECC83, output, pentode, split

# Marshall 2555, factory drawing 2555 STD, issue 3 of 6 June 1988, and the one of its power supply. The whole amp at once, with
# real windings. The plugin cuts it in front of V2a, V2b, V3 and the power tubes.
# docs/amps/marechal_jubileu.md tells where the values come from that are not on the drawings.
NETLIST = """C2 in j1 0.047u
R2 j1 0 1meg
R25 j1 g1 68k
X1A p1 g1 k1 ECC83
R26 e1 p1 100k
C33 p1 k1 47p
R1 k1 0 2.7k
C1 k1 0 0.68u
C3 p1 a1 0.022u
RV1a a1 w1 {gain_top}
RV1b w1 0 {gain_bottom}
C5 a1 w1 0.001u
R27 w1 g2 100k
R6 g2 r 220k
X1B p2 g2 k2 ECC83
R28 e1 p2 100k
C19 e1 p2 470p
R3 k2 0 1.5k
C4 k2 0 10u
C20 p2 a2 0.022u
R7 a2 r 220k
R29 a2 d 47k
RL1 d 0 {ground_lead}
RL2 r 0 {ground_rhythm}
DL3 d m DLED
D1 m m1 D4007
D2 m1 0 D4007
D3 0 m D4007
DL2 m d DLED
C21 d 0 1n
RV2a d w2 {lead_top}
RV2b w2 0 {lead_bottom}
R11 w2 g3 47k
R8 r r8 10k
R10 r8 g3 100k
R9 g3 e 47k
C6 e 0 2.2n
D4 e 0 D4007
D5 0 e D4007
RS1 r e {clip}
R12 g3 a3 1meg
X2A p3 g3 k3 ECC83
R35 e2 p3 100k
R32 k3 0 1.5k
C24 p3 a3 0.1u
R34 a3 s 100k
R33 s 0 10k
C25 s g4 0.1u
R36 g4 0 1meg
X2B p4 g4 k4 ECC83
R38 e2 p4 220k
R37 k4 0 470
C27 p4 b1 0.1u
RV6a b1 t {bass_top}
RV6b t b2 {bass_bottom}
R16 b2 0 100k
C26 p4 t 4.7n
C8 t h 220p
R13 t slope 100k
C9 slope x 0.1u
R14 x b 10k
C10 slope m5 0.01u
C11 h m6 470p
RV5a m6 m5 {middle_top}
RV5b m5 0 {middle_bottom}
C7 b 0 2.2n
RV4a h w4 {treble_top}
RV4b w4 b {treble_bottom}
R15 b bf 100k
RV6c bf 0 {bass_bottom}
RV3a w4 w3 {master_top}
RV3b w3 0 {master_bottom}
C28 w3 g5 0.022u
R39 g5 tl 1meg
X3A p5 g5 k5 ECC83
X3B p6 g6 k5 ECC83
R45 hi p5 82k
R46 hi p6 100k
R40 k5 tl 470
R17 tl ft 10k
R41 tl g6 1meg
C29 g6 ft 0.1u
R20 ft rx 4.7k
C14 ft pw 0.1u
RV7 pw rx {presence}
R19 rx 0 10
R44 fb ft 100k
C30 p5 u 0.022u
C31 p6 l 0.022u
C15 u l 47p
R21 u bias 220k
R22 l bias 220k
Vbias bias 0 -40.4
R58 u gu 2.8k
R60 l gl 2.8k
R53 {screen_u} su 500
R55 {screen_l} sl 500
X4 au gu su 0 EL34X2
X6 al gl sl 0 EL34X2
.model D4007 D(IS=76.9p N=1.45)
.model DLED D(IS=3.4e-19 N=1.9)
Vps ps 0 {supply}
Dps ps pd DP
.model DP D(IS=1e-6 N=0.1)
RPS pd ht 110
CHT ht 0 100u
LCH ht hx 5
RCH hx hs 115
CHS hs 0 50u
RHI hs hi 10k
CHI hi 0 50u
RE2 hi e2 10k
CE2 e2 0 50u
RE1 e2 e1 10k
CE1 e1 0 50u
"""
MODELS = "\n".join((ECC83, pentode("EL34", 2)))
TRANSFORMER = (1700, 8.85, 7.97e-3, 31.9, 0.320, 16, 2e-9, 4)
SPEAKER = (16, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0)
SUPPLY = 488.0


def build(models, source, lead, clip=False, low=False, gain=0.5, lead_master=0.5, master=0.5, treble=0.5, middle=0.5, bass=0.5, presence=0.5):
    parts = {"supply": SUPPLY, "presence": ohms(22e3 * (1 - presence)), "clip": "1" if clip else "1e9",
             "ground_lead": "1e9" if lead else "1", "ground_rhythm": "1" if lead else "1e9",
             "screen_u": "au" if low else "hs", "screen_l": "al" if low else "hs"}
    for name, total, share in (("gain", 1e6, audio_taper(gain)), ("lead", 220e3, lead_master), ("master", 1e6, audio_taper(master)),
                               ("treble", 220e3, treble), ("middle", 100e3, audio_taper(middle)), ("bass", 1e6, audio_taper(bass))):
        parts[name + "_top"], parts[name + "_bottom"] = split(total, share)

    return "\n".join(("Marechal Jubileu", source, NETLIST.format(**parts), output(*TRANSFORMER, SPEAKER), models))


CASES = {
    "lead": (0.10, dict(source=pluck(196.0, 0.05, 6), lead=True, gain=0.6, lead_master=0.5, treble=0.6, middle=0.5, bass=0.5, master=0.5, presence=0.4)),
    "rhythm": (0.10, dict(source=pluck(110.0, 0.1, 5), lead=False, gain=0.5, treble=0.6, middle=0.7, bass=0.4, master=0.7, presence=0.6)),
    "clip": (0.10, dict(source=pluck(196.0, 0.15, 6), lead=False, clip=True, gain=0.7, treble=0.7, middle=0.5, bass=0.3, master=0.6, presence=0.5)),
    "low": (0.10, dict(source=pluck(110.0, 0.2, 5), lead=True, low=True, gain=0.7, lead_master=0.7, treble=0.7, middle=0.8, bass=0.4, master=0.9, presence=0.7)),
    "loud": (0.12, dict(source=pluck(82.4, 0.6, 5), lead=True, gain=1.0, lead_master=1.0, treble=1.0, middle=1.0, bass=1.0, master=1.0, presence=1.0)),
}

if __name__ == "__main__":
    create("marechal_jubileu", CASES, build, MODELS, MODELS, tolerances="abstol=1e-12 vntol=1e-7")
