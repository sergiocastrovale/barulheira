"""Creates the SPICE reference that the Marechal 800-2205 circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, pluck
from tubeamp import ECC83, output, pentode, split

# Marshall JCM800 2205, factory drawings "2205 Preamp" and "2205 STD Output Stage & PSU" of 1987 and 1988. The whole amp at
# once, with real windings, but without the transformer and the springs of the reverb. The plugin cuts it in front of V1b, V2, V3a,
# V4a, V5 and the power tubes. docs/amps/marechal_800_2205.md tells where the values come from that are not on the drawings.
NETLIST = """RIN in g0 1k
C1 g0 g1 0.047u
R1 g1 0 1meg
X1A p1 g1 k1 ECC83
R4 h1 p1 100k
R2 k1 0 2.7k
C2 k1 0 0.47u
C6 p1 b1 0.022u
RV3a b1 bw {bass_top}
RV3b bw bf {bass_bottom}
R26 bf 0 100k
C3 p1 bw 5n
R5 bw tw 100k
R6 tw a 330k
C5 a t1 0.01u
RV2a t1 tw {treble_top}
RV2b tw t2 {treble_bottom}
C23 t2 0 2n
RV1a a g2 {volume_top}
RV1b g2 0 {volume_bottom}
C4 a g2 100p
C40 g2 m1 0.22u
RQ1 m1 0 {mute_normal}
X2A p2 g2 k2 ECC83
R14 h1 p2 150k
R13 k2 0 10k
C13 p2 g2b 0.022u
R15 g2b 0 470k
X2B p2b g2b k2b ECC83
R17 h1 p2b 100k
R16 k2b 0 1.5k
C14 p2b n1 0.022u
R18 n1 n2 150k
R19 n2 0 100k
C15 n2 0 470p
R21 n2 g 470k
C7 p1 y1 2n
R11 y1 y2 100k
RV4a y2 y3 {gain_top}
RV4b y3 0 {gain_bottom}
C39 y3 g1b 0.047u
R12 g1b 0 220k
C11 g1b m2 0.22u
RQ2 m2 0 {mute_boost}
X1B p1b g1b k1b ECC83
R7 h1 p1b 470k
R3 k1b 0 10k
D1 k1b 0 D4007
CD1 k1b 0 20p
C8 p1b d1 0.022u
RV4c d1 d2 {gain_top}
RV4d d2 0 {gain_bottom}
R20 d2 d3 27k
C16 d2 d3 2n
DB1 d3 e1 D4007
D6a e1 e2 D4007
DB2 e2 0 D4007
DB3 0 e3 D4007
D6b e3 e4 D4007
DB4 e4 d3 D4007
RV5a d3 g3 {boost_top}
RV5b g3 0 {boost_bottom}
C12 g3 m3 0.22u
RQ3 m3 0 {mute_boost}
C48 g3 k3 47p
X3A p3 g3 k3 ECC83
R27 h1 p3 100k
C22 h1 p3 2n
R24 k3 0 1.5k
C18 k3 0 22u
R28 p3 q1 10k
C17 q1 q2 470p
RV6a q2 q3 {treble2_top}
RV6b q3 q4 {treble2_bottom}
R23 q1 q5 56k
C19 q5 q4 22n
C21 q5 q6 22n
RV7 q6 0 {middle2}
RV8 q4 0 {bass2}
C20 q4 0 2n
R22 q3 g 100k
RV10 g 0 {master}
R35 g r1 220k
C27 r1 r2 0.01u
R36 r2 0 1meg
X3B hs r2 k3b ECC83
R37 k3b 0 1k
C28 k3b 0 22u
X4B p4b 0 k4b ECC83
R38 h1 p4b 100k
R39 k4b 0 1.5k
R32 g s 470k
C24 g s 100p
R29 s 0 10k
R31 s 0 156k
C26 s g4 0.22u
R34 g4 0 1meg
X4A p4 g4 k4 ECC83
R30 h1 p4 100k
R25 k4 0 1.5k
C25 p4 g5 0.022u
R41 g5 tl 330k
X5A p5 g5 k5 ECC83
X5B p5b g5b k5 ECC83
R49 hi p5 82k
R50 hi p5b 100k
C33 p5 p5b 100p
R43 k5 tl 470
R45 tl ft 22k
R44 tl g5b 120k
C30 g5b ft 0.1u
R48 ft 0 4.7k
R47 fb ft 100k
C31 ft pw 0.1u
RV11 pw 0 {presence}
C32 p5 u 0.022u
C34 p5b l 0.022u
R52 u bias 220k
R53 l bias 220k
Vbias bias 0 -38
R60 u gu 5.6k
R61 l gl 5.6k
R62 hs su 1k
R63 hs sl 1k
X6 au gu su 0 EL34X1
X7 al gl sl 0 EL34X1
Vps ps 0 {supply}
Dps ps pd DP
.model DP D(IS=1e-6 N=0.1)
RPS pd ht 160
CHT ht 0 50u
LCH ht hx 5
RCH hx hs 150
CHS hs 0 50u
R59 hs hi 10k
CHI hi 0 50u
R58 hi h1 10k
CH1 h1 0 50u
.model D4007 D(IS=76.9p N=1.45)
"""
MODELS = "\n".join((ECC83, pentode("EL34", 1)))
TRANSFORMER = (3200, 18.3, 13.41e-3, 84.9, 0.770, 16, 1.5e-9, 4)
SPEAKER = (16, 13.1, 0.4e-3, 0.9e-3, 20.0, 110.0, 85.0, 6.0)
SUPPLY = 465.31


def build(models, source, boost, volume=0.5, bass=0.5, treble=0.5, gain=0.5, boost_volume=0.5, treble2=0.5, middle2=0.5, bass2=0.5, master=0.5, presence=0.5):
    pots = {}
    for name, total, share in (("volume", 1e6, audio_taper(volume)), ("bass", 1e6, audio_taper(bass)), ("treble", 1e6, audio_taper(treble)), ("gain", 1e6, audio_taper(gain)),
                               ("boost", 1e6, audio_taper(boost_volume)), ("treble2", 220e3, treble2)):
        pots[name + "_top"], pots[name + "_bottom"] = split(total, share)

    return "\n".join(("Marechal 800-2205", source,
                      NETLIST.format(**pots, mute_normal="50" if boost else "1e9", mute_boost="1e9" if boost else "50", middle2=ohms(100e3 * audio_taper(middle2)),
                                     bass2=ohms(4.7e3 + 1e6 * audio_taper(bass2)), master=ohms(1e6 * audio_taper(master)), presence=ohms(22e3 * (1 - presence)), supply=SUPPLY),
                      output(*TRANSFORMER, SPEAKER), models))


CASES = {
    "normal": (0.10, dict(source=pluck(196.0, 0.05, 6), boost=False, volume=0.5, bass=0.6, treble=0.5, master=0.7)),
    "crunch": (0.12, dict(source=pluck(110.0, 0.4, 5), boost=False, volume=0.9, bass=0.4, treble=0.7, master=1.0, presence=0.8)),
    "boost": (0.10, dict(source=pluck(196.0, 0.05, 6), boost=True, gain=0.5, boost_volume=0.5, treble2=0.6, middle2=0.5, bass2=0.4, master=0.7)),
    "lead": (0.12, dict(source=pluck(110.0, 0.2, 5), boost=True, gain=1.0, boost_volume=0.7, treble2=0.7, middle2=0.8, bass2=0.6, master=1.0, presence=0.8)),
}

if __name__ == "__main__":
    create("marechal_800_2205", CASES, build, MODELS, MODELS)
