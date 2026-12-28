"""SPICE reference for Empurrao: a Colorsound Power Boost, late version with 18 volts, after Aion's drawing.

For the guitar in front of it see careta.py.
"""

from reference import create, ohms, pluck

NETLIST = """empurrao
{source}
Vcc vcc 0 18
R91 in g1 {pickup_ohms}
L9 g1 g2 {pickup_henries}
C91 in g2 470p
R92 in g2 125k
C1 g2 b1 220n
R2 b1 f2 150k
R1 vcc b2 120k
Q1 b2 b1 e1 BC184
R3 e1 0 4.7k
R7 e1 c2 12k
C2 e1 leg 22u
RV1 leg 0 {volume}
C3 b2 c2 220p
Q2 c2 b2 e2 BC184
R4 vcc c2 1.8k
R5 e2 f2 470
R6 f2 0 1.2k
C5 f2 0 22u
C4 c2 front 10u
R8 front x1 4.7k
RV2a x1 xw {bass_top}
RV2b xw x2 {bass_bottom}
C6 x1 x2 100n
R9 x2 back 4.7k
C7 front y1 10n
RV3a y1 yw {treble_top}
RV3b yw y2 {treble_bottom}
C8 y2 back 10n
R10 xw m 39k
R11 yw m 5.6k
C9 m b3 100n
R12 vcc b3 180k
R13 b3 0 33k
Q3 c3 b3 e3 BC184
R14 vcc c3 3.9k
R15 e3 0 1k
C12 e3 0 10u
C10 c3 back 22u
C13 c3 out 220n
Rnext out 0 1meg
{models}
"""

MODEL = ".model BC184 NPN(IS=5e-14 BF=450 BR=5 VAF=80 {more})"
SIMPLE = MODEL.format(more="")
FULL = MODEL.format(more="RB=100 RE=0.5 RC=3 CJE=12p CJC=4p TF=0.5n TR=50n IKF=0.1 ISE=2e-14 NE=1.6")


def build(models, source, volume, treble, bass, guitar=True):
    """guitar: False for another pedal in front."""
    return NETLIST.format(source=source, models=models, pickup_ohms=5800 if guitar else 1000, pickup_henries=2.2 if guitar else 1e-6,
                          volume=ohms(10e3 * (1 - volume)), bass_top=ohms(100e3 * (1 - bass)), bass_bottom=ohms(100e3 * bass),
                          treble_top=ohms(100e3 * (1 - treble)), treble_bottom=ohms(100e3 * treble))


CASES = {
    "clean": (0.12, dict(source=pluck(196.0, 0.10, 6), volume=0.0, treble=0.5, bass=0.5)),
    "boost": (0.12, dict(source=pluck(110.0, 0.15, 5), volume=0.65, treble=0.2, bass=0.5)),
    "fuzz": (0.12, dict(source=pluck(196.0, 0.25, 6), volume=1.0, treble=0.7, bass=0.7)),
    "full": (0.12, dict(source=pluck(82.4, 0.8, 5), volume=1.0, treble=1.0, bass=1.0)),
    "cut": (0.12, dict(source=pluck(329.6, 0.05, 5), volume=0.8, treble=0.0, bass=0.0)),
    "pedal": (0.12, dict(source=pluck(146.8, 0.10, 5), volume=0.9, treble=0.4, bass=0.3, guitar=False)),
}

if __name__ == "__main__":
    create("empurrao", CASES, build, SIMPLE, FULL, tolerances="abstol=1e-12 vntol=1e-7")
