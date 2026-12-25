"""Creates the SPICE reference that the Grito circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, opamp, pluck, s_taper

# Ibanez TS808 as drawn by Steve Cerutti ("Tube Screamer TS-808") and by R.G. Keen ("TS-9, -10, -808 Signal Path").
# They agree on every value. The electronic bypass switch is left out: it passes the signal unchanged.
NETLIST = """Grito
{source}
VCC vcc 0 9
VB vb 0 4.5
* input buffer
C1 in a1 20n
R1 a1 a2 1k
R2 a2 vb 510k
Q1 vcc a2 a3 C1815
R3 a3 0 10k
C2 a3 b1 1u
R4 b1 vb 10k
* clipping amplifier
X1 b1 b2 b3 vcc 0 N4558
C3 b2 b4 47n
R5 b4 vb 4.7k
C4 b2 b3 51p
R6 b2 b5 51k
RG b5 b3 {drive}
D1 b2 b3 DN
D2 b3 b2 DN
* tone
R7 b3 c1 1k
C5 c1 0 220n
R8 c1 vb 10k
RTA c1 c2 {tone_low}
RTB c2 c3 {tone_high}
C6 c2 c4 220n
R9 c4 0 220
R10 c3 c5 1k
X2 c1 c3 c5 vcc 0 N4558
* level and output buffer
C7 c5 d1 1u
R11 d1 d2 1k
RLA d2 d3 {level_top}
RLB d3 vb {level_bottom}
C8 d3 d4 100n
R12 d4 vb 510k
Q2 vcc d4 d5 C1815
R13 d5 0 10k
R14 d5 d6 100
C9 d6 out 10u
R15 out 0 10k
{models}
"""

N4558 = opamp("N4558", 3e6, 1e6, 1.7)
SIMPLE = N4558 + """
.model C1815 NPN(IS=2e-14 BF=300)
.model DN D(IS=2.52n N=1.752)"""
FULL = N4558 + """
.model C1815 NPN(IS=2e-14 BF=300 VAF=100 IKF=0.1 RB=50 CJC=3.5p CJE=8p TF=1n)
.model DN D(IS=2.52n N=1.752 RS=0.568 CJO=4p M=0.4 TT=20n)"""


def build(models, source, drive, tone, level):
    return NETLIST.format(source=source, models=models, drive=ohms(500e3 * audio_taper(drive)),
                          tone_low=ohms(20e3 * s_taper(tone)), tone_high=ohms(20e3 * (1 - s_taper(tone))),
                          level_top=ohms(100e3 * (1 - level)), level_bottom=ohms(100e3 * level))


CASES = {
    "guitar": (0.12, dict(source=pluck(196.0, 0.25, 6), drive=0.5, tone=0.5, level=0.5)),
    "full": (0.12, dict(source=pluck(82.4, 0.5, 5), drive=1.0, tone=1.0, level=0.8)),
    "boost": (0.10, dict(source=pluck(329.6, 0.15, 5), drive=0.0, tone=0.6, level=1.0)),
    "quiet": (0.10, dict(source=pluck(110.0, 0.003, 5), drive=0.8, tone=0.2, level=0.5)),
    "bass": (0.15, dict(source=pluck(41.2, 0.4, 4), drive=0.6, tone=0.0, level=0.6)),
}

create("grito", CASES, build, SIMPLE, FULL)
