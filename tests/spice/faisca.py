"""Creates the SPICE reference that the Faisca circuit model is tested against. See reference.py."""

from reference import create, ohms, opamp, pluck, s_taper

# Boss SD-1 as drawn by Boss, with its part numbers. The electronic bypass is left out, except for Q1, which is a resistor of
# 300 ohms while the pedal is on.
NETLIST = """Faisca
{source}
VCC vcc 0 9
VB vb 0 4.5
* input buffer
R1 in a1 10k
C1 a1 a2 47n
R2 a2 vb 470k
Q5 vcc a2 a3 NPN1
R3 a3 0 10k
C2 a3 b1 18n
R4 b1 vb 100k
* clipping amplifier
X1 b1 b2 b3 vcc 0 UPC4558
R6 b2 b4 4.7k
C3 b4 vb 47n
R5 b2 b5 33k
RVD b5 b3 {drive}
D4 b2 b3 DN
D6 b3 b6 DN
D5 b6 b2 DN
* tone
R7 b3 c1 10k
C4 c1 vb 18n
RTA c1 c2 {tone_low}
RTB c2 c3 {tone_high}
C5 c2 c4 27n
R8 c4 0 470
R9 c3 c5 10k
C6 c3 c5 10n
X2 c1 c3 c5 vcc 0 UPC4558
* level and output buffer
C7 c5 d1 1u
R10 d1 d2 4.7k
RLA d2 d3 {level_top}
RLB d3 vb {level_bottom}
R11 d3 d4 22.3k
C8 d4 d5 47n
R12 d5 vb 1meg
Q6 vcc d5 d6 NPN1
R15 d6 0 10k
R16 d6 d7 1k
C10 d7 out 1u
R17 out 0 100k
{models}
"""

UPC4558 = opamp("UPC4558", 3e6, 1e6, 1.7)
SIMPLE = UPC4558 + """
.model NPN1 NPN(IS=2e-14 BF=300)
.model DN D(IS=2.52n N=1.752)"""
FULL = UPC4558 + """
.model NPN1 NPN(IS=2e-14 BF=300 VAF=100 IKF=0.1 RB=50 CJC=3.5p CJE=8p TF=1n)
.model DN D(IS=2.52n N=1.752 RS=0.568 CJO=4p M=0.4 TT=20n)"""


def build(models, source, drive, tone, level):
    return NETLIST.format(source=source, models=models, drive=ohms(1e6 * drive),
                          tone_low=ohms(20e3 * s_taper(tone)), tone_high=ohms(20e3 * (1 - s_taper(tone))),
                          level_top=ohms(10e3 * (1 - level)), level_bottom=ohms(10e3 * level))


CASES = {
    "guitar": (0.12, dict(source=pluck(196.0, 0.25, 6), drive=0.5, tone=0.5, level=0.5)),
    "full": (0.12, dict(source=pluck(82.4, 0.5, 5), drive=1.0, tone=1.0, level=0.8)),
    "boost": (0.10, dict(source=pluck(329.6, 0.15, 5), drive=0.0, tone=0.6, level=1.0)),
    "quiet": (0.10, dict(source=pluck(110.0, 0.003, 5), drive=0.8, tone=0.2, level=0.5)),
    "bass": (0.15, dict(source=pluck(41.2, 0.4, 4), drive=0.6, tone=0.0, level=0.6)),
}

create("faisca", CASES, build, SIMPLE, FULL)
