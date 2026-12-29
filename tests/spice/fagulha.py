"""Creates the SPICE reference that the Fagulha circuit model is tested against. See reference.py."""

from reference import create, ohms, opamp, pluck

# Boss OD-1 with the small chip as drawn by Boss, with its part numbers. The electronic bypass is left out, except for Q1, which
# is a resistor of 300 ohms while the pedal is on.
NETLIST = """Fagulha
{source}
VCC vcc 0 9
VB vb 0 4.5
* input buffer
R1 in a1 1k
C1 a1 a2 47n
R2 a2 vb 470k
Q6 vcc a2 a3 NPN1
R3 a3 0 10k
C2 a3 b1 4.7n
R4 b1 vb 100k
* clipping amplifier
X1 b1 b2 b3 vcc 0 JRC4558
R6 b2 b4 4.7k
C3 b4 vb 47n
R5 b2 b5 33k
RVD b5 b3 {drive}
D5 b2 b3 DN
D7 b3 b6 DN
D6 b6 b2 DN
* highs out
R7 b3 c1 10k
R8 c1 c2 10k
C4 c1 c2 18n
R9 c3 vb 10k
X2 c3 c1 c2 vcc 0 JRC4558
* level and output buffer
C5 c2 d1 1u
R10 d1 d2 4.7k
RLA d2 d3 {level_top}
RLB d3 vb {level_bottom}
RQ1 d3 d4 300
C7 d4 d5 47n
R12 d5 vb 1meg
Q7 vcc d5 d6 NPN1
R13 d6 0 10k
R14 d6 d7 1k
C8 d7 out 1u
R15 out 0 100k
{models}
"""

JRC4558 = opamp("JRC4558", 3e6, 1e6, 1.7)
SIMPLE = JRC4558 + """
.model NPN1 NPN(IS=2e-14 BF=300)
.model DN D(IS=2.52n N=1.752)"""
FULL = JRC4558 + """
.model NPN1 NPN(IS=2e-14 BF=300 VAF=100 IKF=0.1 RB=50 CJC=3.5p CJE=8p TF=1n)
.model DN D(IS=2.52n N=1.752 RS=0.568 CJO=4p M=0.4 TT=20n)"""


def build(models, source, drive, level):
    return NETLIST.format(source=source, models=models, drive=ohms(1e6 * drive), level_top=ohms(10e3 * (1 - level)), level_bottom=ohms(10e3 * level))


CASES = {
    "guitar": (0.12, dict(source=pluck(196.0, 0.25, 6), drive=0.5, level=0.5)),
    "full": (0.12, dict(source=pluck(82.4, 0.5, 5), drive=1.0, level=0.8)),
    "boost": (0.10, dict(source=pluck(329.6, 0.15, 5), drive=0.0, level=1.0)),
    "quiet": (0.10, dict(source=pluck(110.0, 0.003, 5), drive=0.8, level=0.5)),
    "bass": (0.15, dict(source=pluck(41.2, 0.4, 4), drive=0.6, level=0.6)),
}

create("fagulha", CASES, build, SIMPLE, FULL)
