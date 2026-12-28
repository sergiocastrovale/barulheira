"""SPICE reference for Couteiro: a Dallas Rangemaster Treble Booster with an OC44.

It runs from minus 9 volts, as the real one. What the guitar is counts too, because the box loads it so much: a Stratocaster
pickup with its cable, and its volume knob. See careta.py.
"""

from reference import audio_taper, create, ohms, pluck

NETLIST = """couteiro
{source}
Vcc vcc 0 -9
R9 in g1 {pickup_ohms}
L9 g1 g2 {pickup_henries}
C9 in g2 470p
R8 in g2 125k
Rt g2 g3 {guitar_top}
Rb g3 0 {guitar_bottom}
C1 g3 b 5n
R1 vcc b 470k
R2 b 0 68k
Q1 c b e OC44
R3 e 0 3.9k
C3 e 0 47u
RVa vcc w {boost_top}
RVb w c {boost_bottom}
C2 w out 10n
Rnext out 0 1meg
{models}
"""

OC44 = ".model OC44 PNP(IS=4u BF=100 BR=8 VAF=50 TF=10n TR=50n CJE=40p MJE=0 CJC=42p VJC=0.35 MJC=0.5 {more})"
SIMPLE = OC44.format(more="")
FULL = OC44.format(more="RB=75 RE=1 RC=5")


def build(models, source, boost, guitar):
    """guitar: position of the guitar's volume knob, or None for a pedal in front."""
    share = 1.0 if guitar in (None, 1.0) else audio_taper(guitar)
    return NETLIST.format(source=source, models=models, pickup_ohms=1000 if guitar is None else 5800, pickup_henries=1e-6 if guitar is None else 2.2,
                          guitar_top=ohms(250e3 * (1 - share)), guitar_bottom="10meg" if share == 1.0 else ohms(250e3 * share),
                          boost_top=ohms(10e3 * audio_taper(boost)), boost_bottom=ohms(10e3 * (1 - audio_taper(boost))))


CASES = {
    "guitar": (0.12, dict(source=pluck(196.0, 0.25, 6), boost=1.0, guitar=1.0)),
    "hard": (0.12, dict(source=pluck(82.4, 0.8, 5), boost=1.0, guitar=1.0)),
    "half": (0.12, dict(source=pluck(329.6, 0.2, 5), boost=0.5, guitar=1.0)),
    "clean": (0.12, dict(source=pluck(196.0, 0.25, 6), boost=1.0, guitar=0.6)),
    "quiet": (0.10, dict(source=pluck(440.0, 0.002, 5), boost=0.9, guitar=1.0)),
    "pedal": (0.12, dict(source=pluck(110.0, 0.10, 5), boost=0.8, guitar=None)),
}

create("couteiro", CASES, build, SIMPLE, FULL)
