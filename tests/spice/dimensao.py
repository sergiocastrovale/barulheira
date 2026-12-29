"""Creates the SPICE reference that the Dimensao circuit model is tested against. See reference.py.

The clocks stand still here, so the delay chips are transmission lines. A real chip holds every sample
until the next one, which adds half a sample of delay. dimensao_clock.py is about the clocks.
"""

from reference import create, opamp, pluck

# Boss DC-2 as Boss drew it. Q6 and Q9, two more followers in front of the chips, are left out, and D4, D5 and C16 at the compressor.
NETLIST = """dimensao
{source}
VCC vcc 0 9
VB vb 0 4.5
* input
R6 in a 10k
C4 a p 47n
R5 p vb 1meg
X1 p b b vcc 0 M5218
R7 b m 47k
C5 b b2 4.7n
R8 b2 m 10k
R10 m dry 33k
C8 m dry 100p
R9 m q1 100.3k
C7 q1 dry 1u
X2 vb m dry vcc 0 M5218
* bass
R12 dry d1 68k
C11 d1 0 22n
R11 d1 d2 2.2k
Q2 vcc d2 bass Q
R13 bass 0 10k
* the same without signal, for the resting voltage
Rr1 vb r1 1meg
X3 r1 r2 r2 vcc 0 M5218
Rr2 r2 r3 47k
Rr3 r3 rest 33k
X4 vb r3 rest vcc 0 M5218
* compressor
BC comp 0 V=limit((V(dry)-V(rest))*0.7/max(V(lc),0.001))
.func limit(x) {{x/(1+(x/2.8)^4)^0.25}}
BLC lc1 0 V=abs(V(comp))
RLC lc1 lc 10k
CLC lc 0 0.47u
C17 comp e1 1u
R16 e1 vb 100k
X5 e1 e2 vcc LOWPASS
Rr4 vb r4 100k
X6 r4 r5 vcc LOWPASS
* delay chips
BU u 0 V=(V(e2)-V(r5))*(1+0.0187*(V(e2)-V(r5)))
BX x 0 V=1.12*V(u)/(1+V(u)^8)^0.125
RS1 x x1 50
T1 x1 0 y1 0 Z0=50 TD={delay_a} REL=1e6 ABS=1e6
RL1 y1 0 50
RS2 x x2 50
T2 x2 0 y2 0 Z0=50 TD={delay_b} REL=1e6 ABS=1e6
RL2 y2 0 50
E1 z1 0 y1 0 2
E2 z2 0 y2 0 2
XA z1 wa vcc BEHIND
XB z2 wb vcc BEHIND
* mixer
C6 bass g 1u
R89 g vb 1meg
R71 dry s1 33k
R92 dry s2 33k
R87 g j1 220k
R88 g j2 220k
C59 wa h1 18n
R82 h1 j1 47k
C60 wb h2 18n
R85 h2 j2 47k
BM wm 0 V={together}*V(wb)
C62 wm h3 18n
R86 h3 j1 39k
RQ11 j1 s1 300
RQ12 j2 s2 300
X7 vb s1 o1 vcc 0 M5218
R75 s1 o1 47k
C50 s1 o1 47p
C51 s1 k1 4.7n
R74 k1 o1 10k
X8 vb s2 o2 vcc 0 M5218
R76 s2 o2 47k
C53 s2 o2 47p
C52 s2 k2 4.7n
R77 k2 o2 10k
C55 o2 l1 3.3n
R80 l1 j1 180k
C56 l1 l2 1.2n
R84 l2 j1 33k
C58 o1 l3 3.3n
R81 l3 j2 180k
C57 l3 l4 1.2n
R83 l4 j2 33k
C49 o1 n1 1u
R73 n1 0 100k
R72 n1 outa 1k
RLA outa 0 1meg
C54 o2 n2 1u
R78 n2 0 100k
R79 n2 outb 1k
RLB outb 0 1meg
EOUT out 0 {output} 0 1
.subckt LOWPASS in e vcc
R1 in a 10k
C1 a 0 470p
R2 a b 10k
C2 b e 1.8n
R3 b c 10k
C3 c 0 220p
Q1 vcc c e Q
R4 e 0 10k
.ends
.subckt BEHIND in out vcc
C1 in a 22n
R1 vcc a 680k
R2 a 0 680k
X1 a e vcc LOWPASS
C2 e f 10u
R3 f 0 6.6667k
BL l1 0 V=abs(V(f))
RL l1 l 10k
CL l 0 0.47u
BO out 0 V=limit(V(f)*V(l)/0.7)
.ends
{models}
"""

SIMPLE = opamp("M5218", 7e6, 1e9, 1.71) + "\n.model Q NPN(IS=2e-14 BF=300 BR=1 VAF=100)"
FULL = opamp("M5218", 7e6, 2.2e6, 1.71) + "\n.model Q NPN(IS=2e-14 BF=300 BR=1 VAF=100 RB=50 RC=1 CJE=8p CJC=3.5p TF=0.6n)"


def build(models, source, delay_a, delay_b, stereo=False, output="outa"):
    late = lambda seconds: repr(seconds * (1 + 0.5 / 512))
    return NETLIST.format(source=source, models=models, delay_a=late(delay_a), delay_b=late(delay_b), together=0 if stereo else 1, output=output)


CASES = {
    "mono": (0.15, dict(source=pluck(196.0, 0.15, 6), delay_a=0.0039, delay_b=0.0047)),
    "loud": (0.12, dict(source=pluck(329.6, 0.80, 5), delay_a=0.0022, delay_b=0.0061)),
    "quiet": (0.12, dict(source=pluck(659.3, 0.004, 5), delay_a=0.0060, delay_b=0.0025)),
    "left": (0.15, dict(source=pluck(110.0, 0.20, 5), delay_a=0.0039, delay_b=0.0047, stereo=True)),
    "right": (0.15, dict(source=pluck(82.4, 0.20, 5), delay_a=0.0039, delay_b=0.0047, stereo=True, output="outb")),
}

create("dimensao", CASES, build, SIMPLE, FULL)
