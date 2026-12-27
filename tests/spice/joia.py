"""SPICE reference for Joia: a GEM wah, made by JEN in Italy around 1970.

The circuit is that of the V846 in birra.py. What differs comes from the trace of another wah from Italy of 1972. Plugged
straight in, the guitar belongs to the circuit, see careta.py.
"""

from reference import audio_taper, create, ohms, pluck

NETLIST = """joia
{source}
Vcc vcc 0 9
R99 in g1 {pickup_ohms}
L99 g1 g2 {pickup_henries}
C99 in g2 470p
R98 in g2 125k
Rt g2 plug {guitar_top}
Rb plug 0 {guitar_bottom}
R1 plug a 68k
C1 a b1 3.9n
R2 b1 tank 1.5k
R7 tank bias 33k
Rl tank coil 45
L1 coil bias 0.70
R8 bias 0 100k
C3 bias 0 4.7u
Q1 c1 b1 e1 Q
R4 e1 0 470
R3 vcc c1 22k
R6 c1 bias 470k
C5 c1 out 220n
Rp1 out w {top}
Rp2 w 0 {bottom}
C4 w b2 220n
R5 c1 b2 470k
Q2 c2 b2 e2 Q
R9 vcc c2 1k
R10 e2 0 10k
C2 e2 tank 3.9n
Rnext out 0 1meg
.model Q NPN(IS=5e-14 BF=400 BR=5 VAF=80 {more})
"""

SIMPLE = ""
FULL = "RB=100 RE=0.5 RC=1 IKF=0.1 TF=0.5n TR=10n CJE=9p CJC=5p"


def build(models, source, pedal, guitar):
    """pedal: 0 = heel down. guitar: position of the guitar's volume knob, or None for a pedal in front."""
    share = 1.0 if guitar in (None, 1.0) else audio_taper(guitar)
    return NETLIST.format(source=source, more=models,
                          pickup_ohms=1000 if guitar is None else 5800, pickup_henries=1e-6 if guitar is None else 2.2,
                          guitar_top=ohms(250e3 * (1 - share)), guitar_bottom="10meg" if share == 1.0 else ohms(250e3 * share),
                          top=ohms(100e3 * pedal), bottom=ohms(100e3 * (1 - pedal)))


CASES = {
    "heel": (0.12, dict(source=pluck(110.0, 0.20, 5), pedal=0.0, guitar=1.0)),
    "middle": (0.12, dict(source=pluck(196.0, 0.25, 6), pedal=0.5, guitar=1.0)),
    "toe": (0.12, dict(source=pluck(196.0, 0.25, 6), pedal=1.0, guitar=0.6)),
    "quiet": (0.12, dict(source=pluck(82.4, 0.002, 5), pedal=0.3, guitar=1.0)),
    "loud": (0.12, dict(source=pluck(146.8, 0.80, 5), pedal=0.35, guitar=None)),
}

if __name__ == "__main__":
    create("joia", CASES, build, SIMPLE, FULL)
