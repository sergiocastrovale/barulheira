"""Creates the SPICE reference that the Carvão Legado circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, pluck
from tubeamp import ECC83, output, pentode, split

# Carvin Legacy VL100, factory drawing 30-32101 revision D of 1999. The whole amp at once, with real windings, but without the
# springs. The plugin cuts it in front of every tube but the first. The transistor in front of the effects loop follows its base,
# so it is an ideal one here. docs/amps/carvao_legado.md tells where the values come from that are not on the drawing.
NETLIST = """RIN in g1 1k
C46 g1 0 10p
R1 g1 0 220k
X1B p1 g1 k1 ECC83
R3 d p1 220k
R2 k1 0 910
C1 k1 0 1u
C2 p1 n 0.047u
* Lead
RL1 n l0 {lead_on}
RL2 l0 0 {lead_off}
R16 l0 0 4.7meg
C11 l0 l1 0.0022u
RP5a l1 g2 {drive_top}
RP5b g2 0 {drive_bottom}
C12 g2 0 560p
X1A p2 g2 k2 ECC83
R10 d p2 220k
C23 d p2 560p
R9 k2 0 1.5k
C13 k2 0 1u
C14 p2 l2 0.0022u
R17 l2 0 1meg
R11 l2 l3 470k
C24 l2 l3 560p
C25 l3 g3 0.0047u
R26 g3 0 68k
X2B p3 g3 k3 ECC83
R19 d p3 150k
C38 d p3 1120p
R12 k3 0 3.3k
R62 p3 l4 470k
C27 p3 l5 560p
R30 l5 l4 220k
C26 l4 g4 0.0022u
R63 g4 0 470k
X2A p4 g4 k4 ECC83
R13 d p4 220k
C18 d p4 560p
R18 k4 0 2.2k
C15 k4 0 47u
C8 p4 t0 0.01u
R14 t0 t1 100k
RP7a t1 t2 {bass_top}
RP7b t2 t3 {bass_bottom}
C54 t1 t2 0.01u
C28 t2 t3 11.12n
RP8 t3 0 {middle}
R15 t2 t4 100k
C19 t0 t5 250p
RP9a t5 t4 {treble_top}
RP9b t4 t6 {treble_bottom}
C21 t6 0 0.0022u
C22 t4 t7 0.033u
R58 t7 t8 47k
RP6a t8 v1 {volume_top}
RP6b v1 0 {volume_bottom}
RP15 v1 t9 {presence}
C58 t9 0 0.0022u
RL3 v1 b4 {lead_on}
* Clean
R4 n y1 100k
RP2a y1 y2 {clean_bass_top}
RP2b y2 y3 {clean_bass_bottom}
C3 y1 y2 0.0047u
C4 y2 y3 0.022u
RP3 y3 0 {clean_middle}
R5 y2 y4 100k
C5 n y5 250p
RP4a y5 y4 {clean_treble_top}
RP4b y4 y6 {clean_treble_bottom}
C6 y6 0 0.0022u
C17 y4 y7 0.01u
R67 y7 y8 470k
RS6 y7 y9 {clean_presence}
R69 y9 0 4.7meg
C7 y9 y8 330p
R66 y8 0 220k
RP1a y8 g5 {clean_volume_top}
RP1b g5 0 {clean_volume_bottom}
C63 g5 0 82p
X3B p5 g5 k5 ECC83
R7 d p5 220k
R6 k5 0 1.5k
C10 p5 y10 0.047u
R8 y10 0 2.2meg
RL4 y10 b4 {lead_off}
* both
C31 b4 r1 82p
R32 r1 0 2.2meg
Cdriver r1 0 85p
R20 b4 b5 180k
R21 b5 0 33k
RP10 b5 0 100k
C66 b5 e1 0.047u
R83 e1 0 400k
Efollow e2 0 e1 0 1
RQ5 e2 e3 10
C68 e3 0 82p
C37 e3 g6 0.01u
R40 g6 0 1meg
X3A p6 g6 k6 ECC83
R31 d p6 100k
R41 k6 0 910
C59 k6 0 10u
C39 p6 i0 0.047u
R81 i0 gi 100k
* power amp
C69 fb f1 10u
R91 f1 gi 360k
C70 f1 gi 10p
C41 gi pu 27p
X5B pu gi ki ECC83
X5A pl gj ki ECC83
R48 c pu 100k
R49 c pl 100k
R46 ki tl 560
R47 gi tl 100k
R45 gj tl 100k
R44 tl ft 22k
R43 ft 0 22k
C40 gj ft 0.047u
C42 pu u 0.047u
C43 pl l 0.047u
R50 u bias 220k
R51 l bias 220k
Vbias bias 0 {bias}
R70 u gu 2350
R74 l gl 2350
R72 hs su 175
R76 hs sl 175
X6 au gu su 0 EL34X2
X8 al gl sl 0 EL34X2
* supply. The tube that drives the springs rests at 3.5 mA, and the one behind them at 0.9 mA
Vps ps 0 {supply}
Dps ps pd DP
.model DP D(IS=1e-6 N=0.1)
RPS pd ht 100
C51 ht 0 66u
R57 ht hs 350
C50 hs 0 22u
R56 hs c 2.2k
C49 c 0 22u
Idriver c 0 3.5m
R55 c d 4.7k
C48 d 0 22u
Irecovery d 0 0.9m
"""
MODELS = "\n".join((ECC83, pentode("EL34", 2)))
TRANSFORMER = (1700, 8.85, 7.97e-3, 31.9, 0.320, 16, 2.0e-9, 8)
SPEAKER = (16, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0)
SUPPLY = 465.03         # so that 455 volts are left at rest
BIAS = -42.73           # 100 mA in all, as the drawing asks for


def build(models, source, lead, drive=0.5, volume=0.5, bass=0.5, middle=0.5, treble=0.5, presence=0.5,
          clean_volume=0.5, clean_bass=0.5, clean_middle=0.5, clean_treble=0.5, clean_presence=False):
    pots = {}
    for name, total, share in (("drive", 500e3, audio_taper(drive)), ("bass", 1e6, bass), ("treble", 1e6, treble), ("volume", 1e6, volume),
                               ("clean_bass", 1e6, clean_bass), ("clean_treble", 1e6, clean_treble), ("clean_volume", 1e6, audio_taper(clean_volume))):
        pots[name + "_top"], pots[name + "_bottom"] = split(total, share)

    return "\n".join(("Carvao Legado", source,
                      NETLIST.format(**pots, lead_on="1" if lead else "1e12", lead_off="1e12" if lead else "1", middle=ohms(25e3 * audio_taper(middle)),
                                     clean_middle=ohms(25e3 * audio_taper(clean_middle)), presence=ohms(500e3 * audio_taper(presence)),
                                     clean_presence="1" if clean_presence else "1e9", supply=SUPPLY, bias=BIAS),
                      output(*TRANSFORMER, SPEAKER, flip=True), models))


CASES = {
    "clean": (0.12, dict(source=pluck(196.0, 0.05, 6), lead=False, clean_volume=0.3, clean_bass=0.5, clean_middle=0.5, clean_treble=0.5)),
    "loud": (0.12, dict(source=pluck(110.0, 0.3, 5), lead=False, clean_volume=0.9, clean_bass=0.3, clean_middle=0.8, clean_treble=0.6, clean_presence=True)),
    "crunch": (0.10, dict(source=pluck(146.8, 0.03, 5), lead=True, drive=0.35, volume=0.1, bass=0.4, middle=0.6, treble=0.6)),
    "lead": (0.10, dict(source=pluck(196.0, 0.1, 5), lead=True, drive=0.7, volume=0.3, bass=0.5, middle=0.5, treble=0.5, presence=0.8)),
    "full": (0.10, dict(source=pluck(82.4, 0.3, 5), lead=True, drive=1.0, volume=1.0, bass=1.0, middle=1.0, treble=1.0, presence=1.0)),
}

if __name__ == "__main__":
    create("carvao_legado", CASES, build, MODELS, MODELS)
