"""Creates the SPICE reference that the Abismo circuit model is tested against. See reference.py."""

from reference import create, ohms, pluck

# Boss OC-2, part numbers as in the service notes of 1982. Voltages count from the bias of 4.9 V. The latch is a capacitor
# that the comparators charge and discharge. The flip-flops are two capacitors each, copied one after the other.
# All of them switch within 0.3 us, along a smooth curve: hard steps bring ngspice to a halt.
NETLIST = """Abismo
{source}
VCC vcc 0 4.1
VEE vee 0 -4.9
* buffer and amplifier
R1 in a1 10k
C1 a1 g 22n
R3 g 0 1meg
J1 vcc g s K30
R2 s vee 10k
C2 s p1 1u
R4 p1 0 1meg
X1 p1 m1 j TL022
R7 j m1 10k
R6 m1 m2 2.7k
C3 m2 0 10u
* what the comparators listen to
R8 j l1 22k
C21 l1 0 10n
R9 l1 l2 330k
C5 l2 l4 2.2n
R5 l2 l3 330k
C4 l3 0 220p
EL l4 0 l3 0 1
R10 l4 x 33k
C20 x 0 330p
R32 x y 33k
C18 y l5 10n
R31 l5 0 68k
* peak detectors, comparators, latch
Bt 0 top I=(V(y)-V(top))*(90.90909u+909.0909u*(0.5+0.5*tanh((V(y)-V(top))/10u)))
C22 top 0 1u
Rt top 0 1g
Bb 0 bot I=(V(y)-V(bot))*(90.90909u+909.0909u*(0.5+0.5*tanh((V(bot)-V(y))/10u)))
C23 bot 0 1u
Rb bot 0 1g
Bw 0 w I=1m*(0.5+0.5*tanh((V(bot)-1m-V(x))/20u))*(1-V(w))-1m*(0.5+0.5*tanh((V(x)-V(top)-1m)/20u))*V(w)
Cw w 0 100p
Rw w 0 1e13
* first flip-flop: q1 is the output that switches the FET
Bm1 0 a I=1m*(0.5+0.5*tanh((0.4-V(w))/10m))*(1-V(q1)-V(a))
Ca a 0 100p
Ra a 0 1e13
Bq1 0 q1 I=1m*(0.5+0.5*tanh((V(w)-0.6)/10m))*(V(a)-V(q1))
Cq1 q1 0 100p
Rq1 q1 0 1e13
* second flip-flop, which switches when the first one falls
Bm2 0 b I=1m*(0.5+0.5*tanh((V(q1)-0.6)/10m))*(1-V(q2)-V(b))
Cb b 0 100p
Rb2 b 0 1e13
Bq2 0 q2 I=1m*(0.5+0.5*tanh((0.4-V(q1))/10m))*(V(b)-V(q2))
Cq2 q2 0 100p
Rq2 q2 0 1e13
* first octave
C24 j u1 1u
D10 0 u1 DGE
R44 u1 n1 47k
R45 u1 k1 47k
R49 k1 0 100k
S1 k1 0 q1 0 SW
R43 n1 h1 27k
EB h1 0 k1 n1 1e6
Bh1 h1c 0 V=min(max(V(h1),-3.9),3.1)
R42 h1c f1 22k
C28 f1 0 22n
R41 f1 f2 330k
C26 f2 o1x 4.7n
R40 f2 f3 330k
C27 f3 0 470p
EC o1x 0 f3 0 1
Bo1 o1 0 V=min(max(V(o1x),-3.9),3.1)
* second octave
C29 o1 u2 1u
D11 0 u2 DGE
R54 u2 n2 47k
R53 u2 k2 47k
R52 k2 0 100k
S2 k2 0 q2 0 SW
R55 n2 h2 27k
EA h2 0 k2 n2 1e6
Bh2 h2c 0 V=min(max(V(h2),-3.9),3.1)
R56 h2c f4 22k
C32 f4 0 47n
R57 f4 f5 330k
C31 f5 o2x 10n
R58 f5 f6 330k
C30 f6 0 1n
ED o2x 0 f6 0 1
Bo2 o2 0 V=min(max(V(o2x),-3.9),3.1)
* mixer
RD1 j w1 {direct_top}
RD2 w1 0 {direct_bottom}
R59 w1 mix 100k
RO1 o1 w2 {oct1_top}
RO2 w2 0 {oct1_bottom}
R60 w2 mix 100k
RT1 o2 w3 {oct2_top}
RT2 w3 0 {oct2_bottom}
R61 w3 mix 100k
C6 mix c 1u
R12 c 0 1meg
R13 c 0 1meg
C8 c d 47n
R20 d 0 1meg
Eq e 0 d 0 0.994
C11 e out 1u
R14 out 0 100k
.ic v(top)=0 v(bot)=0 v(w)=0 v(q1)=1 v(a)=0 v(q2)=0 v(b)=1
.model SW SW(RON=500 ROFF=1e12 VT=0.5 VH=0)
{models}
"""

TL022 = """.subckt TL022 p m o
Bg 0 x I=50u*tanh(V(p,m)*{gm:.8e}/50u)
Cx x 0 100p
Rx x 0 {leak:.6e}
Dh x h DCL
Vh h 0 2.45
Dl l x DCL
Vl l 0 -3.25
Eo o 0 x 0 1
.model DCL D(IS=8e-16)
.ends
""".format(gm=6.283185307 * 0.5e6 * 100e-12, leak=1e5 / (6.283185307 * 0.5e6 * 100e-12))

SIMPLE = TL022 + """
.model K30 NJF(BETA=1.2m VTO=-1.3 LAMBDA=0 IS=1e-15)
.model DGE D(IS=0.3u N=1.5)"""
FULL = TL022 + """
.model K30 NJF(BETA=1.2m VTO=-1.3 LAMBDA=5m IS=1e-15 CGD=2.6p CGS=8p PB=0.75)
.model DGE D(IS=0.3u N=1.5 RS=10 CJO=1p TT=50n)"""


def build(models, source, oct2, direct, oct1):
    pots = {}
    for name, turn in (("oct2", oct2), ("direct", direct), ("oct1", oct1)):
        pots |= {f"{name}_top": ohms(100e3 * (1 - turn)), f"{name}_bottom": ohms(100e3 * turn)}
    return NETLIST.format(source=source, models=models, **pots)


CASES = {
    "guitar": (0.20, dict(source=pluck(196.0, 0.25, 6), oct2=0.0, direct=0.5, oct1=0.8)),
    "octaves": (0.25, dict(source=pluck(220.0, 0.15, 5), oct2=1.0, direct=0.0, oct1=0.5)),
    "bass": (0.25, dict(source=pluck(55.0, 0.30, 4), oct2=0.5, direct=0.7, oct1=1.0)),
    "loud": (0.20, dict(source=pluck(110.0, 0.80, 5), oct2=0.7, direct=1.0, oct1=1.0)),
    "quiet": (0.20, dict(source=pluck(329.6, 0.01, 5), oct2=1.0, direct=0.2, oct1=1.0)),
}

create("abismo", CASES, build, SIMPLE, FULL, method="gear")
