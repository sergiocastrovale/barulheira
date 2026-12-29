"""Creates the SPICE reference that the Supremo 6424 circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, pluck
from tubeamp import ECC83, output, pentode, rectifier, split

# Supro S6424, the maker's drawing with its voltages. The whole amp at once, with both channels and real windings. The tremolo is
# off, but its tubes draw their current. docs/amps/supremo_6424.md tells where the values come from that are not on the drawing.
NETLIST = """{jacks}
R2 a1 0 470k
R3 a1 g1 2.2k
R11 a2 0 470k
R10 a2 g2 2.2k
* first channel
X1A p1 g1 k1 ECC83
R4 k1 0 2.2k
R5 p1 q1 270k
R6 q1 hc 100k
C2 q1 0 0.05u
C11 p1 v1 0.005u
R25a v1 w1 {volume1_top}
R25b w1 0 {volume1_bottom}
C12 v1 w1 500p
R27a w1 t1 {tone1_top}
R27b t1 e1 {tone1_bottom}
C15 e1 0 0.0033u
R29 t1 g3 270k
* second channel, and the follower of the tremolo at the same cathode
X1B p2 g2 k2 ECC83
R9 k2 0 1.5k
C4 k2 0 35u
R7 p2 q2 270k
R8 q2 hc 100k
C3 q2 0 0.05u
C13 p2 m2 0.005u
R24 m2 0 270k
C14 m2 v2 0.005u
R26a v2 w2 {volume2_top}
R26b w2 0 {volume2_bottom}
C16 v2 w2 500p
R28a w2 t2 {tone2_top}
R28b t2 e2 {tone2_bottom}
C25 e2 0 0.0033u
R30 t2 g3 270k
X3B hc g7 k2 ECC83
R21 g7 0 2.2k
X3A p6 0 k6 ECC83
R19 hc p6 270k
R18 k6 0 1k
* both
C17 g3 0 500p
X2A p3 g3 k3 ECC83
R31 k3 0 2.2k
C18 k3 0 0.05u
R33 hc p3 270k
C19 p3 gu 0.01u
R35 gu g4 270k
R36 g4 0 12k
X2B p4 g4 k4 ECC83
R32 k4 0 3.9k
R34 hc p4 270k
C20 p4 gl 0.01u
R37 gl 0 470k
X4 au gu hs kp 6973X1
X5 al gl hs kp 6973X1
R38 kp 0 250
C21 kp 0 35u
{rectifier}
C22C ht 0 20u
R40 ht hs 1k
C22B hs 0 10u
R39 hs hc 15k
C22A hc 0 10u"""
MODELS = "\n".join((ECC83, pentode("6973", 1)))

# A guitar in one jack. Those marked Low short their resistor to ground as long as nothing is plugged in.
JACKS = {
    "high1": "C1 in a1 0.005u\nR1 a1 0 100k\nR12 a2 0 100k",
    "low1": "R1 in a1 100k\nR12 a2 0 100k",
    "high2": "C5 in a2 0.005u\nR12 a2 0 100k\nR1 a1 0 100k",
    "low2": "R12 in a2 100k\nR1 a1 0 100k",
}
TRANSFORMER = (7100, 20.0, 14.5e-3, 250.0, 0.45, 8, 0.5e-9, 8)
SPEAKER = (8.0, 6.32, 0.295e-3, 0.576e-3, 4.3, 81.4, 28.2, 8.88)       # Jensen P12R
RECTIFIER = (340, 100, 200)                       # makes 352 volts at rest


def build(models, source, jack, volume1=0.0, tone1=0.5, volume2=0.0, tone2=0.5):
    pots = {}
    for name, share in (("volume1", audio_taper(volume1)), ("volume2", audio_taper(volume2)), ("tone1", tone1), ("tone2", tone2)):
        pots[name + "_top"], pots[name + "_bottom"] = split(500e3, share)

    return "\n".join(("Supremo 6424", source, NETLIST.format(**pots, jacks=JACKS[jack], rectifier=rectifier("ht", *RECTIFIER)), output(*TRANSFORMER, SPEAKER), models))


CASES = {
    "high": (0.12, dict(source=pluck(196.0, 0.1, 6), jack="high1", volume1=0.6, tone1=0.7)),
    "low": (0.12, dict(source=pluck(146.8, 0.1, 6), jack="low1", volume1=0.7, tone1=0.4)),
    "second": (0.10, dict(source=pluck(110.0, 0.2, 5), jack="low2", volume2=0.8, tone2=0.8, volume1=0.3)),
    "full": (0.10, dict(source=pluck(82.4, 0.3, 5), jack="low1", volume1=1.0, tone1=1.0, volume2=1.0, tone2=1.0)),
}

if __name__ == "__main__":
    create("supremo_6424", CASES, build, MODELS, MODELS)
