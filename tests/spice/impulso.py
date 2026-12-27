"""SPICE reference for Impulso: the Seymour Duncan Pickup Booster of 2015, after the trace by Aion FX.

Its first parts load the pickup on purpose, so the impedance of the guitar belongs to the circuit, see careta.py.
"""

from reference import audio_taper, create, ohms, pluck

NETLIST = """impulso
{source}
Vcc vcc 0 9
R99 in g1 {pickup_ohms}
L99 g1 g2 {pickup_henries}
C99 in g2 470p
R98 in g2 125k
Rt g2 plug {guitar_top}
Rb plug 0 {guitar_bottom}
Rpd plug 0 1meg
R1 plug r1 {one}
C1 r1 0 3.3n
R2 plug r2 {two}
C2 r2 0 820p
C3 plug a 47n
R3 a b1 1k
C4 b1 0 120p
R14 vcc vb 182k
R15 vb 0 162k
R4 vb b1 475k
Q1 c1 b1 e QN
Q2 vcc fb e QN
R5 e 0 30.1k
R9 vcc c1 30.1k
Q3 top c1 vcc QP
C8 c1 top 120p
R10 top d 294
D2 d d2 DN
D3 d2 low DN
R11 low 0 3.83k
Q4 vcc top e4 QA
Q5 0 low e5 QB
R13 e4 mid 49.9
R12 e5 mid 49.9
C5 mid fb 47p
Rv1 mid fb {upper}
Rv2 fb leg {lower}
R6 leg c6 549
C6 c6 0 10u
R7 mid c7 100
C7 c7 out 1u
R8 out 0 100k
Rnext out 0 1meg
.model DN D(IS=2.52n N=1.752 {diode})
.model QN NPN(IS=5.9e-15 BF=600 {npn})
.model QP PNP(IS=6.7e-15 BF=350 BR=5 VAF=60 {pnp})
.model QA NPN(IS=6.7e-15 BF=200 {output})
.model QB PNP(IS=6.7e-15 BF=200 {output})
"""

SIMPLE = dict(diode="", npn="", pnp="", output="")
FULL = dict(diode="RS=0.568 TT=8n CJO=4p", npn="BR=1.3 VAF=62 RB=100 IKF=14m TF=0.8n TR=5n CJE=4p CJC=4.9p", pnp="RB=100 IKF=20m TF=0.5n TR=10n CJE=8p CJC=5p",
            output="BR=0.7 VAF=60 RB=10 RC=1 IKF=0.07 TF=0.4n TR=200n CJE=5p CJC=4p")


def build(models, source, gain, resonance, guitar):
    """resonance: what the switch says, 0, 1 or 2. guitar: position of the guitar's volume knob, or None for a pedal in front."""
    share = 1.0 if guitar in (None, 1.0) else audio_taper(guitar)
    rest = audio_taper(1 - gain)
    return NETLIST.format(source=source, **models, one=1 if resonance == 2 else "4.7meg", two=1 if resonance == 1 else "4.7meg",
                          pickup_ohms=1000 if guitar is None else 5800, pickup_henries=1e-6 if guitar is None else 2.2,
                          guitar_top=ohms(250e3 * (1 - share)), guitar_bottom="10meg" if share == 1.0 else ohms(250e3 * share),
                          upper=ohms(10e3 * (1 - rest)), lower=ohms(10e3 * rest))


CASES = {
    "one": (0.12, dict(source=pluck(196.0, 0.25, 6), gain=0.5, resonance=1, guitar=1.0)),
    "two": (0.12, dict(source=pluck(329.6, 0.25, 6), gain=0.3, resonance=2, guitar=1.0)),
    "buffer": (0.12, dict(source=pluck(110.0, 0.60, 5), gain=0.0, resonance=0, guitar=0.6)),
    "quiet": (0.12, dict(source=pluck(82.4, 0.002, 5), gain=1.0, resonance=0, guitar=1.0)),
    "loud": (0.12, dict(source=pluck(146.8, 0.70, 5), gain=1.0, resonance=1, guitar=None)),
}

if __name__ == "__main__":
    create("impulso", CASES, build, SIMPLE, FULL, tolerances="abstol=1e-13 vntol=1e-8")
