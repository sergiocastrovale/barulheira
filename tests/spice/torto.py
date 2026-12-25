"""SPICE reference for Torto: a Sola Sound Tone Bender Professional MkII of 1966/67.

Runs from minus 9 volts, as the real pedal. The transistors are OC75: gain and speed after the data sheet, saturation current
and leakage so that the voltages at rest are those measured on a real unit. For the guitar in front of it see careta.py.

ngspice replaces the exponential of a junction by a simpler curve when it is blocked by more than three thermal voltages.
Usually nobody can tell. Here the second transistor rests with 0.1 volts across such a junction, and its gain would be
3 % wrong, so exact() adds what is missing.
"""

from reference import audio_taper, create, ohms, pluck

NETLIST = """torto
{source}
Vcc vcc 0 -9
R9 in g1 {pickup_ohms}
L9 g1 g2 {pickup_henries}
C9 in g2 470p
R8 in g2 125k
Rt g2 g3 {guitar_top}
Rb g3 0 {guitar_bottom}
C1 g3 0 10n
C2 g3 b1 5u
R1 b1 0 10k
Q1 c1 b1 0 Q1
R2 vcc c1 10k
C3 c1 b2 100n
Q2 c2 b2 0 Q2
R3 vcc c2 47k
Q3 c3 c2 e3 Q3
R4 vcc o 470
R5 o c3 8.2k
R6 e3 b2 100k
Ra1 e3 w {attack_top}
Ra2 w 0 {attack_bottom}
C4 w 0 5u
C5 o v 10n
Rv1 v out {level_top}
Rv2 out 0 {level_bottom}
Rnext out 0 1meg
{exact}
{models}
"""

MODELS = """
.model Q1 PNP(IS=10u BF=70 BR=2.29 {rest})
.model Q2 PNP(IS=10u BF=70 BR=4.24 {rest})
.model Q3 PNP(IS=10u BF=100 BR=4.16 {rest})"""
REST = "VAF=50 TF=0.22u TR=1u CJE=100p MJE=0 CJC=156p VJC=0.35 MJC=0.5"
SIMPLE = MODELS.format(rest=REST)
FULL = MODELS.format(rest=REST + " RB=250 RE=0.5 RC=2")


THERMAL = 0.0258649


def exact(number, collector, base, emitter, reverse_gain, forward_gain, saturation=10e-6, early=50):
    """The difference between the exponential and what ngspice uses, for a PNP: three currents beside the transistor."""
    def missing(junction):
        return f"({junction} < {-3 * THERMAL} ? exp({junction}/{THERMAL}) - pow(-3*{THERMAL}/({junction}*2.718281828), 3) : 0)"
    forward, reverse = missing(f"v({emitter},{base})"), missing(f"v({collector},{base})")
    return f"""Bt{number} {emitter} {collector} I={saturation}*({forward} - {reverse})*(1 - v({collector},{base})/{early})
Bf{number} {emitter} {base} I={saturation / forward_gain}*{forward}
Br{number} {collector} {base} I={saturation / reverse_gain}*{reverse}"""


EXACT = "\n".join((exact(1, "c1", "b1", "0", 2.29, 70), exact(2, "c2", "b2", "0", 4.24, 70), exact(3, "c3", "c2", "e3", 4.16, 100)))


def build(models, source, level, attack, guitar):
    """guitar: position of the guitar's volume knob, or None for a pedal in front."""
    share = 1.0 if guitar in (None, 1.0) else audio_taper(guitar)
    return NETLIST.format(source=source, models=models, exact=EXACT,
                          pickup_ohms=1000 if guitar is None else 5800, pickup_henries=1e-6 if guitar is None else 2.2,
                          guitar_top=ohms(250e3 * (1 - share)), guitar_bottom="10meg" if share == 1.0 else ohms(250e3 * share),
                          attack_top=ohms(1e3 * (1 - attack)), attack_bottom=ohms(1e3 * attack),
                          level_top=ohms(100e3 * (1 - audio_taper(level))), level_bottom=ohms(100e3 * audio_taper(level)))


CASES = {
    "full": (0.12, dict(source=pluck(196.0, 0.25, 6), level=1.0, attack=1.0, guitar=1.0)),
    "half": (0.12, dict(source=pluck(110.0, 0.20, 5), level=0.6, attack=0.5, guitar=1.0)),
    "clean": (0.12, dict(source=pluck(196.0, 0.25, 6), level=1.0, attack=0.0, guitar=0.6)),
    "quiet": (0.12, dict(source=pluck(82.4, 0.002, 5), level=0.8, attack=0.9, guitar=1.0)),
    "pedal": (0.12, dict(source=pluck(329.6, 0.10, 5), level=0.7, attack=0.8, guitar=None)),
}

if __name__ == "__main__":
    create("torto", CASES, build, SIMPLE, FULL)
