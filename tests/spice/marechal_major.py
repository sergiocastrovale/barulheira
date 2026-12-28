"""Creates the SPICE reference that the Marechal Major circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, pluck
from tubeamp import ECC83, T12AU7, output, pentode, split

# Marshall 1967 Major, drawing 70-02-12 of Unicord, July 1970. The whole amp at once. The plugin cuts it in front of V2a, V3 and the
# power tubes. docs/amps/marechal_major.md tells where the values come from that are not on the drawing.
NETLIST = """{jacks}
X1B p1 g1 k1 ECC83
R1 e1 p1 100k
R2 k1 0 2.7k
C2 k1 0 0.68u
C3 p1 a1 0.0022u
RV1a a1 w1 {volume1_top}
RV1b w1 0 {volume1_bottom}
X1A p2 g2 k2 ECC83
R3 e1 p2 100k
R4 k2 0 820
C4 k2 0 250u
C5 p2 a2 0.022u
RV2a a2 w2 {volume2_top}
RV2b w2 0 {volume2_bottom}
R5 w1 g3 470k
C6 w1 g3 500p
R6 w2 g3 470k
X2A p3 g3 k3 ECC83
R7 e2 p3 100k
R8 k3 j3 470
C7 k3 j3 25u
R9 j3 0 470
R10 j3 fb 47k
RV3a j3 pw {presence_top}
RV3b pw 0 {presence_bottom}
C8 pw 0 0.68u
C9 p3 t1 500p
RV4a t1 t2 {treble_top}
RV4b t2 t3 {treble_bottom}
R11 p3 t4 33k
C10 t4 t3 0.022u
C11 t4 t6 0.022u
RV5 t3 t5 {bass}
RV6a t5 t6 {middle_top}
RV6b t6 0 {middle_bottom}
C12 t2 g4 0.022u
R12 g4 j4 1meg
X2B p4 g4 k4 ECC83
R13 e2 p4 100k
R14 k4 j4 2.7k
R15 j4 0 100k
C13 p4 g5 0.047u
C14 j4 g6 0.047u
R16 g5 0 270k
R17 g6 0 270k
X3A p5 g5 k5 T12AU7
X3B p6 g6 k5 T12AU7
R18 k5 0 1.5k
R19 hi p5 47k
R20 hi p6 47k
C15 p5 u 0.047u
C16 p6 l 0.047u
R21 u bias 68k
R22 l bias 68k
Vbias bias 0 -83.2
R23 u gu 2.8k
R24 l gl 2.8k
Etu tu1 ht au ht 0.4
Vtu tu1 tu 0
Ftu au ht Vtu 0.4
Etl tl1 ht al ht 0.4
Vtl tl1 tl 0
Ftl al ht Vtl 0.4
R25 tu su 125
R26 tl sl 125
C17 gu su 13.4p
C18 gl sl 13.4p
X4 au gu su 0 KT88X2
X6 al gl sl 0 KT88X2
Vps ps 0 {supply}
Dps ps pd DP
.model DP D(IS=1e-6 N=0.1)
RPS pd ht 60
CHT ht 0 187.5u
R27 ht hi 1.8k
CHI hi 0 100u
R28 hi 0 112k
R29 hi e2 25k
CE2 e2 0 50u
R30 e2 0 100k
R31 e2 e1 10k
CE1 e1 0 50u
"""
JACKS = {1: "RJ1 in g1 34k\nRJ2 g2 0 34k", 2: "RJ1 in g2 34k\nRJ2 g1 0 34k"}
MODELS = "\n".join((ECC83, T12AU7, pentode("KT88", 2)))
TRANSFORMER = (2250, 185, 4.33e-3, 38.9, 0.54, 16, 1e-9, 16)
SPEAKER = (16, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0)
SUPPLY = 611.3


def build(models, source, channel, volume=0.5, treble=0.5, middle=0.5, bass=0.5, presence=0.5):
    parts = {"supply": SUPPLY, "bass": ohms(1e6 * audio_taper(bass))}
    for name, total, share in (("volume1", 1e6, audio_taper(volume if channel == 1 else 0.0)), ("volume2", 1e6, audio_taper(volume if channel == 2 else 0.0)),
                               ("treble", 250e3, treble), ("middle", 25e3, middle), ("presence", 5e3, presence)):
        parts[name + "_top"], parts[name + "_bottom"] = split(total, share)

    return "\n".join(("Marechal Major", source, NETLIST.format(jacks=JACKS[channel], **parts), output(*TRANSFORMER, SPEAKER, windings=False), models))


CASES = {
    "bright": (0.10, dict(source=pluck(196.0, 0.1, 6), channel=1, volume=0.5, treble=0.6, middle=0.5, bass=0.5, presence=0.3)),
    "normal": (0.10, dict(source=pluck(110.0, 0.1, 5), channel=2, volume=0.4, treble=0.7, middle=0.6, bass=0.4, presence=0.8)),
    "middle": (0.10, dict(source=pluck(196.0, 0.2, 6), channel=2, volume=0.7, treble=0.5, middle=1.0, bass=0.2, presence=0.5)),
    "high": (0.12, dict(source=pluck(82.4, 0.3, 5), channel=1, volume=1.0, treble=1.0, middle=0.7, bass=0.6, presence=1.0)),
    "loud": (0.12, dict(source=pluck(82.4, 0.6, 5), channel=2, volume=1.0, treble=1.0, middle=1.0, bass=1.0, presence=0.0)),
}

if __name__ == "__main__":
    create("marechal_major", CASES, build, MODELS, MODELS, tolerances="abstol=1e-12 vntol=1e-7")
