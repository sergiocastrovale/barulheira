"""Creates the SPICE reference that the Micróbio circuit model is tested against. See reference.py."""

import math

from reference import PLUCK, create, ohms, opamp

# Electro-Harmonix Micro Synthesizer. Part numbers are those of New Sensor's drawing EC6000 of 2002. Where that has an
# error, the drawing by F. Hartery after D. Cockerell's revision of 12/12/78 decides: R13 and C8 at the rectifier, R97 at
# the base of Q4, and the 22k at Q1, which is missing in the later one. See docs/pedals/microbio.md.
# Left out: the power supply, the bypass, and the squelch trimmer, which only cancels the offset of an op amp.
NETLIST = """Microbio
VCC vp 0 9
VEE vn 0 -10
{source}
* a Stratocaster pickup with its cable and pots, which the 68k load a lot
RG1 in g01 5.8k
LG g01 g02 2.2
CG in g02 470p
RG2 in g02 125k
* preamp
R2 g02 0 68k
R1 g02 a1 4.7k
X2A a1 a2 sig vp vn OPA
RTRIMA sig a2 {trim_top}
RTRIMB a2 0 {trim_bottom}
* 700 Hz low-pass
R4 sig b1 2.2k
C1 b1 0 .1u
R5 b1 b2 33k
C2 b2 ast 22n
R6 b2 b3 33k
C3 b3 0 2.2n
X2B b3 ast ast vp vn OPA
* full-wave rectifier
C4 ast c1 .47u
R7 c1 c2 10k
R9 c2 c3 10k
D1 c2 c4 D4148
D2 c4 c3 D4148
X3B 0 c2 c4 vp vn OPA
R8 c1 c5 15k
R12 c3 c5 7.5k
R13 c5 rect 27k
C8 c5 rect 1.8n
X3A 0 c5 rect vp vn OPA
* octave
C11 rect d1 .47u
R21 d1 0 820
C12 d1 d2 82n
R22 d2 0 4.7k
RP4A d2 d3 {octave_top}
RP4B d3 0 {octave_bottom}
R23 d3 sum 8.2k
* square wave
R37 ast e1 2.7k
C18 e1 e2 1u
X6A 0 e2 e3 vp vn OPA
R38 e2 e3 27k
C13 e3 e4 1u
R39 e4 e5 2.7k
R40 e5 0 10k
C19 e5 0 47n
X8 e5 0 iabc8 sq open8 vp vp vn CA3094
R41 sq 0 10k
RP5A sq e6 {square_top}
RP5B e6 0 {square_bottom}
R42 e6 sum 13k
* smoothing filter
R11 rect f1 560
C10 f1 0 4.7u
R14 f1 f2 3.3k
C6 f2 0 {c6}
R15 f2 f3 22k
C7 f3 f5 {c7}
R16 f3 f4 22k
C56 f4 0 {c56}
X4B f4 f5 f5 vp vn OPA
* peak follower for the square wave
X5B f1 g1 g2 vp vn OPA
D3 g1 g2 D4148
R29 g1 env 220
C20 env 0 4.7u
D8 quiet g3 D4148
R30 g3 env 120k
D9 stop g4 D4148
R31 g4 env 6.8k
X6B env g5 g6 vp vn OPA
Q1 iabc8 g6 g5 Q5087
R22K g5 0 22k
* logarithm, trigger and the three detectors
R17 f5 h1 1k
R18 h1 vn 22k
X4A 0 h1 h2 vp vn OPA
D7 h2 h3 D4148
D6 h3 h4 D4148
D5 h4 h5 D4148
D4 h5 h1 D4148
C9 h2 h6 1u
R36 h6 0 2.2k
RP1A h6 h7 {trigger_top}
RP1B h7 0 {trigger_bottom}
R20 vp h8 330k
R19 h8 0 470
X7B h7 h8 attack vp vn OPA
R35 vn h9 390k
R34 h9 0 330
X7A h9 h7 stop vp vn OPA
R32 vn h10 820k
R33 h10 0 1k
X5A f5 h10 quiet vp vn OPA
* attack delay
D10 quiet i1 D4148
D11 stop i1 D4148
R96 i1 i2 8.2k
R97 i2 vn 820
Q4 i3 i2 vn Q5088
R98 vp i3 22k
D15 i4 i3 D4148
C29 i4 vn 10u
R94 vp i5 47
Q3 i5 i3 i6 Q5088
RP6 i6 i4 {delay}
Q5 vp i4 i7 Q5088
R95 i7 iabc14 47k
* sub octave: adaptive trigger, divider, track and hold
R70 ast j1 3.3k
C14 j1 0 3.3n
R71 j1 j2 3.3k
C15 j2 j3 .1u
R72 j3 0 6.8k
X15B j2 j4 j5 vp vn OPA
D17 j5 j6 D4148
D16 j4 j5 D4148
R73 j6 j4 10k
R74 j6 j7 220
C16 j7 0 4.7u
X16A j2 j8 j9 vp vn OPA
D18 j10 j9 D4148
D19 j9 j8 D4148
R76 j10 j8 10k
R75 j10 j11 220
C17 j11 0 4.7u
X15A j1 j7 k1 vp vn OPA
X16B j11 j1 k2 vp vn OPA
XFF k1 k2 k3 vn DIVIDER
R79 k3 k4 {r79}
C26 k4 0 .1u
R80 k4 iabc18 47k
R81 sig l1 27k
R82 l1 0 470
X18 l1 l2 iabc18 l3 open18 vp vp vn CA3094
C27 l3 0 3.3n
{follower}
R86 l4 vn 12k
R85 l4 l2 27k
R84 l2 0 470
C28 l4 l5 1u
RP2A l5 l6 {sub_top}
RP2B l6 0 {sub_bottom}
R89 l6 l7 10k
C33 l7 0 82n
R99 l7 sum 10k
* guitar
RP3A sig m1 {guitar_top}
RP3B m1 0 {guitar_bottom}
R93 m1 sum 13k
R44 sum 0 470
* filter
X10 sum n1 iabc10 n2 n3 vp vp vn CA3094
C21 n2 0 3.3n
R48 n3 vn 8.2k
R45 n1 0 1k
R47 n3 n1 330k
RP7A n3 n4 {damping_top}
RP7B n4 0 {damping_bottom}
R92 n4 n1 47k
R49 n3 n5 47k
R50 n5 0 1k
X11 n5 0 iabc11 n6 n7 vp vp vn CA3094
C22 n6 0 3.3n
R52 n7 vn 8.2k
R54 n7 n1 47k
R53 n7 n8 47k
R55 n8 0 1k
X12 0 n8 iabc12 n9 n10 vp vp vn CA3094
C23 n9 0 3.3n
R58 n10 vn 8.2k
R57 n10 n8 47k
R46 line iabc10 3.3k
R51 line iabc11 3.3k
R56 line iabc12 3.3k
* sweep
RP8A vn o1 {start_top}
RP8B o1 0 {start_bottom}
R66 o1 o2 3.3k
R67 o2 0 820
R64 o2 o3 4.7k
RP9A vn o4 {stop_top}
RP9B o4 0 {stop_bottom}
R68 o4 o5 3.3k
R69 o5 0 820
X9A o5 o6 o6 vp vn OPA
Q2 o3 o7 o6 Q5087
R65 o7 o8 12k
D13 o8 attack D4148
R60 o9 0 1k
R61 vp o9 680k
X13 o9 o3 iabc13 o10 line o9 vp vn SWEEP
C24 o10 vn 10u
D14 vn o10 DZ68
R63 vp iabc13 22meg
R62 iabc13 o11 {r62}
D12 o11 attack DZ68
R59 iabc13 o12 2.2k
RP10 o12 line {rate}
* output amplifier
C25 n10 p1 1u
R100 p1 p2 47k
R101 p2 0 1k
X14 p2 0 iabc14 out open14 vp vp vn CA3094
R28 out 0 1k
{models}
"""

# RC4558. The drawings give +7 and -8 V as the ends of its swing.
OPA = opamp("OPA", 3e6, 1.7e6, 2.55)

# A CD4013 between ground and -10 V: a latch that is set and reset, and behind it a divider by two. The states sit on capacitors.
DIVIDER = """.subckt DIVIDER r s out vn
S1 0 q r 0 HIGH
S2 vn q s 0 HIGH
Cq q 0 1n
Bi x 0 V=-10-V(out0)
S3 x m 0 q LOW
Cm m 0 1n
Bm y 0 V=V(m)>-5?0:-10
S4 y k q 0 HIGH
Ck k 0 1n
Bo out0 0 V=V(k)>-5?0:-10
Ro out0 out 200
.ends
.model HIGH SW(VT=-5 VH=0.01 RON=100 ROFF=1e14)
.model LOW SW(VT=5 VH=0.01 RON=100 ROFF=1e14)"""

COMMON = """.model DCL D(IS=8e-16)
.model D4148 D(IS=2.52e-9 N=1.752 RS=0.568{charge})
.model DZ68 D(IS=1e-15 BV=6.8 IBV=1e-3)
.model Q5088 NPN(IS=5.9e-15 BF=400 BR=2{early})
.model Q5087 PNP(IS=6.7e-15 BF=300 BR=5{early})
"""

# The CA3094. Pins: plus, minus, program current, high impedance output, emitter, collector, supplies.
# Simple: an ideal pair and mirrors, whose output stops 1.5 V before the positive and 0.6 V before the negative supply.
# The mirrors pass on 4 % more than they get, as in the complete model, whose transistors see different voltages. The input
# currents, of 1/500 of the program current, only matter at the sweep generator, where they flow through kilohms.
SIMPLE_OTA = """.subckt {name} p m i x e c vp vn
D1 i s SMALL
Vs s vn 0
Bo 0 x I=1.04*I(Vs)*tanh(V(p,m)/0.051704)
Bp p 0 I=I(Vs)*{base}*(1+tanh(V(p,m)/0.051704))
Bm m 0 I=I(Vs)*{base}*(1-tanh(V(p,m)/0.051704))
Dh x h DCL
Vh vp h 2.2
Dl l x DCL
Vl l vn 1.3
Q12 vp x b NSMALL
Q13 c b e NBIG
R2 b e 47k
.ends"""
OTA_PARTS = """.model SMALL D(IS=4e-16)
.model NSMALL NPN(IS=4e-16 BF=1e6 BR=1)
.model NBIG NPN(IS=4e-15 BF=1e6 BR=1)"""

FULL_OTA = """.subckt CA3094 p m i x e c vp vn
QD1 i i vn NS
Q3 t i vn NS
Q1 a m t NS
Q2 d p t NS
Q4 a g vp PS
QD3 g g vp PS
Q6 f u g PS
QD2 u a a PD
Q5 f a u PS
Q7 d n vp PS
QD5 n n vp PS
Q8 x w n PS
QD4 w d d PD
Q9 x d w PS
Q10 x f z NS
Q11 f z vn NS
QD6 z z vn NS
R1 vp r 2k
Q12 r x b NS
Q13 c b e NB
R2 b e 47k
.ends
.model NS NPN(IS=4e-16 BF=250 BR=2 VAF=120 CJE=0.6p CJC=0.6p TF=0.3n)
.model NB NPN(IS=4e-15 BF=250 BR=2 VAF=120 CJE=5p CJC=5p TF=0.3n)
.model PS PNP(IS=2e-16 BF=50 BR=4 VAF=60 CJE=0.6p CJC=1p TF=20n)
.model PD PNP(IS=2e-16 BF=50 BR=4)"""

SIMPLE = "\n".join([OPA, DIVIDER, COMMON.format(charge="", early=""), SIMPLE_OTA.format(name="CA3094", base=0), SIMPLE_OTA.format(name="SWEEP", base=0.002), OTA_PARTS])
FULL = "\n".join([OPA, DIVIDER, COMMON.format(charge=" CJO=4p TT=11.5n", early=" VAF=60 CJE=4p CJC=2p TF=0.4n"), FULL_OTA, FULL_OTA.split(".ends")[0].replace("CA3094", "SWEEP") + ".ends",
                  ".model J4302 NJF(VTO=-2 BETA=0.7m LAMBDA=0.01 CGS=3p CGD=2p)"])


PLUCK_AT = "Bin in 0 V=" + PLUCK.replace("clk", "time")


def pluck(hz, volts, decay, at=0.02):
    """Silence first, so that the detectors see a note begin."""
    return f"Vwait time 0 PWL(0 0 {at} 0 10 {10 - at})\n" + PLUCK_AT.format(a=volts, d=decay, w=2 * math.pi * hz)


def build(models, source, gain=5.0, trigger=1.0, sub=0.0, guitar=0.0, octave=0.0, square=0.0, delay=0.0, resonance=0.0, start=0.5, stop=0.5, rate=0.3, bass=False):
    pot, trim = 100e3, 100.47e3 / gain
    halves = {}
    for name, value in dict(trigger=trigger, sub=sub, guitar=guitar, octave=octave, square=square, start=start, stop=stop).items():
        halves[f"{name}_top"], halves[f"{name}_bottom"] = ohms(pot * (1 - value)), ohms(pot * value)
    follower = "J6 vp l3 l4 J4302" if models is FULL else "E6 l9 0 l3 0 0.92\nROUT l9 l4 600"
    return NETLIST.format(source=source, models=models, follower=follower, trim_top=ohms(100.47e3 - trim), trim_bottom=ohms(trim), r79=4.1e3 - 200,
                          delay=ohms(pot * delay), damping_top=ohms(pot * resonance), damping_bottom=ohms(pot * (1 - resonance)), rate=ohms(pot * rate),
                          c6="2.2u" if bass else "1u", c7="1u" if bass else ".47u", c56=".1u" if bass else ".056u", r62="12k" if bass else "2.2k", **halves)


CASES = {
    "guitar": (0.20, dict(source=pluck(146.8, 0.12, 5), guitar=1.0, stop=0.6, start=0.6)),
    "octave": (0.20, dict(source=pluck(196.0, 0.12, 5), octave=1.0, stop=0.7, start=0.7)),
    "square": (0.20, dict(source=pluck(110.0, 0.12, 5), square=1.0, stop=0.8, start=0.8)),
    "sub": (0.25, dict(source=pluck(110.0, 0.12, 5), sub=1.0, stop=0.8, start=0.8)),
    "sweep": (0.30, dict(source=pluck(82.4, 0.15, 4), guitar=0.4, sub=0.8, square=0.5, resonance=0.8, start=0.9, stop=0.2, rate=0.3)),
    "bowed": (0.30, dict(source=pluck(220.0, 0.12, 4), guitar=0.8, octave=0.6, square=0.3, delay=0.5, resonance=0.4, start=0.1, stop=0.8, rate=0.5)),
    "bass": (0.30, dict(source=pluck(41.2, 0.15, 4), sub=1.0, square=0.6, resonance=0.3, start=0.8, stop=0.1, rate=0.05, bass=True)),
    "loud": (0.20, dict(source=pluck(98.0, 0.4, 5), guitar=1.0, octave=1.0, square=1.0, sub=1.0, resonance=1.0, start=1.0, stop=0.3, rate=0.2)),
}

if __name__ == "__main__":
    create("microbio", CASES, build, SIMPLE, FULL, method="gear", oversample=4, tolerances="abstol=1e-12 vntol=1e-7", settle="optran 0 0 0 100u 6 0")
