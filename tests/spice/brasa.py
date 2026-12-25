"""Creates the SPICE reference that the Brasa circuit model is tested against. See reference.py."""

import math

from reference import create, ohms, pluck

# Boss DS-1 as built from 1978 to 1994, from the factory drawing of board 7520551007, checked against the ones by P. Schmidt
# and M. Iqbal. The flip-flop is left out. The two FET switches that are on stay as the resistance of their channel.
NETLIST = """Brasa
{source}
VCC vcc 0 9
VB vb 0 4.5
* input buffer
R1 in a1 1k
C1 a1 b1 47n
R2 b1 vb 470k
Q1 vcc b1 e1 C2240
R3 e1 0 10k
C2 e1 s6 0.47u
R4 s6 vb 100k
XQ6 s6 d6 FET
R5 d6 vb 1meg
* booster
C3 d6 b2 47n
R6 b2 0 100k
R7 c2 b2 470k
C4 c2 b2 250p
Q2 c2 b2 e2 C2240
R8 vcc c2 10k
R9 e2 0 22
C5 c2 plus 0.47u
R10 plus vb 100k
* amplifier
X1 pin1 plus minus 0 pin5 u vcc TA7136
R12 vcc pin5 27k
C6 u pin1 150p
C24 pin1 0 150p
R11 minus w 100k
C7 u w 250p
RDA u w {dist_top}
RDB w l {dist_bottom}
R13 l l2 4.7k
C8 l2 0 1u
* clipping and tone
R14 u n 2.2k
C9 n d 0.47u
D4 vb d DN
D5 d vb DN
C10 d vb 10n
R16 d t8 6.8k
C12 t8 vb 100n
C11 d t 22n
R15 t t7 2.2k
R17 t7 vb 6.8k
RTA t8 tw {tone_low}
RTB tw t7 {tone_high}
RLA tw lw {level_top}
RLB lw vb {level_bottom}
* output buffer
R18 lw s7 10k
XQ7 s7 d7 FET
R19 d7 vb 1meg
C13 d7 b3 47n
R20 b3 vb 1meg
Q3 vcc b3 e3 C732
R21 e3 0 10k
R22 e3 o1 1k
C14 o1 out 1u
R23 out 0 100k
{models}
"""

# TA7136P with its compensation outside, at pin 1. Fitted to the transistor version below. The input pair shares 95 uA, so the
# output moves with at most 95 uA / 150 pF. The output ends 0.1 V above ground and 1.87 V below the supply, with some 400 ohms
# behind it. Pin 1 rests at 7.93 V. At the upper end it goes on falling until the first transistor of the pair saturates. From
# then on the pair takes its 95 uA from the booster. At the lower end it stops at 8.9 V.
CHIP = """.subckt TA7136 p1 p m vn p5 o vp
Bp p1 0 I=95u*tanh(V(p,m)/51.7m)
Ip p 0 0.31u
Im m 0 0.31u
Bb p m I=0.31u*tanh(V(p,m)/51.7m)
Dbc p p1 DCL
Dt p1 t DCL
Vt t 0 8.25
Ry ref 0 1k
Iy 0 ref 7.93m
G2 0 x ref p1 {gm:.6e}
Cx x 0 100p
Dh x h DCL
Vh h 0 6.31
Dl l x DCL
Vl l 0 0.85
Eo y 0 x 0 1
Ro y o 400
R5 p5 0 1meg
.model DCL D(IS=8e-16)
.ends""".format(gm=2 * math.pi * 20e6 * 100e-12)

# The same chip from the equivalent circuit in Toshiba's data sheet. It gives no resistor values. With these the chip takes
# 3.06 mA (3.1 in the data sheet), has a gain of 94 dB (92), reaches 2.63 V at +-4.5 V (2.65) and needs 0.3 uA at its inputs (below 0.5).
REAL_CHIP = """.subckt TA7136 1 2 3 4 5 6 7
Q1 5 5 a N
Q2 a a 4 N
Q3 e a r1 N
R1 r1 4 285
Q4 1 2 e N
Q5 m 3 e N
Q6 1 m r2 PL
Q7 m m r3 PL
R2 7 r2 1k
R3 7 r3 1k
Q8 7 1 b N
Q9 b 5 r4 N
R4 r4 4 3.3k
Q10 c b x PL
R6 7 x 430
Q11 c a r5 N
R5 r5 4 100
Q12 x c y N 4
Q13 y z r7 N 4
R9 5 z 1k
R7 r7 4 280
R8 y 6 50
.model N NPN(IS=1e-15 BF=150 VAF=120 RB=200 CJE=1p CJC=0.8p CJS=2p TF=0.4n)
.model PL PNP(IS=5e-16 BF=50 VAF=60 IKF=0.5m RB=200 CJE=0.5p CJC=2p TF=30n)
.ends"""

FET = """
.subckt FET s d
R s d 300
.ends"""
REAL_FET = """
.subckt FET s d
J d s s K30
.model K30 NJF(BETA=0.83m VTO=-2.2 LAMBDA=5m CGD=3p CGS=5p)
.ends"""

SIMPLE = CHIP + FET + """
.model C2240 NPN(IS=2e-14 BF=300 VAF=100)
.model C732 NPN(IS=2e-14 BF=300 VAF=100)
.model DN D(IS=2.52n N=1.752)"""
FULL = REAL_CHIP + REAL_FET + """
.model C2240 NPN(IS=2e-14 BF=300 VAF=100 IKF=0.1 RB=40 CJC=3p CJE=8p TF=1n)
.model C732 NPN(IS=2e-14 BF=300 VAF=100 IKF=0.1 RB=50 CJC=3.5p CJE=8p TF=1n)
.model DN D(IS=2.52n N=1.752 RS=0.568 CJO=4p M=0.4 TT=20n)"""


def build(models, source, tone, level, dist):
    return NETLIST.format(source=source, models=models, dist_top=ohms(100e3 * dist), dist_bottom=ohms(100e3 * (1 - dist)),
                          tone_low=ohms(20e3 * tone), tone_high=ohms(20e3 * (1 - tone)),
                          level_top=ohms(100e3 * (1 - level)), level_bottom=ohms(100e3 * level))


CASES = {
    "guitar": (0.12, dict(source=pluck(196.0, 0.25, 6), tone=0.5, level=0.5, dist=0.6)),
    "full": (0.12, dict(source=pluck(82.4, 0.5, 5), tone=1.0, level=1.0, dist=1.0)),
    "low": (0.10, dict(source=pluck(329.6, 0.10, 5), tone=0.6, level=0.7, dist=0.0)),
    "quiet": (0.10, dict(source=pluck(110.0, 0.0005, 5), tone=0.3, level=0.5, dist=0.8)),
    "bass": (0.15, dict(source=pluck(41.2, 0.4, 4), tone=0.0, level=0.6, dist=0.4)),
}

if __name__ == "__main__":
    create("brasa", CASES, build, SIMPLE, FULL)
