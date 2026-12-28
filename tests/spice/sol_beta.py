"""Creates the SPICE reference that the Sol Beta circuit model is tested against. See reference.py."""

from math import pi

from reference import create, ohms, opamp, pluck
from tubeamp import split

# Sunn Beta Lead, service manual of Sunn Musical Equipment Co., drawings of the preamp and D-1092 of the power amplifier. Channel A,
# without the reverb and without the switches of the channels, and the whole power amplifier, transistor by transistor. The plugin
# replaces that one by an amplifier with the same gain and limits. docs/amps/sol_beta.md tells where the values of the transistors
# come from. The supply of the inverters moves with what they draw, here as in the amp.
NETLIST = """V15p v15 0 15
V15n vm 0 -15
VP vp 0 38
VN vn 0 -38
R101 in a1 47k
C101 a1 0 200p
R102 a1 a2 47k
C102 a2 a3 2u
X1 0 a3 a4 v15 vm RC4558
R116 a3 a4 2.2meg
C144 a3 a4 33p
R112 a3 a5 100k
RP1a a5 a6 {drive_low}
C103 a6 a4 2u
RP1b a6 a7 {drive_high}
R114 a7 a8 120k
X2 0 a8 a9 v15 vm RC4558
C104 a8 a9 5p
R115 a8 a9 1meg
C105 a9 b1 2.2n
R117 b1 g1 47k
R118 a9 b2 100k
C106 b2 g1 47n
R122 v15 v8 470
C107 v8 0 680u
X3 g1 d1 v8 C04
R119 g1 d1 330k
R120 d1 g2 22k
X4 g2 d2 v8 C04
R121 g2 d2 68k
R124 d2 g3 22k
X5 g3 d3 v8 C04
R125 g3 d3 68k
R126 g3 b3 10k
C108 b3 d3 82p
C109 d3 b4 2.2u
R123 g1 b5 100k
RP2a b5 b4 {drive_low}
RP2b b4 b6 {drive_high}
C110 b6 b7 2u
R128 b7 g4 100k
X6 g4 d4 v8 C04
R129 g4 d4 470k
C111 d4 b8 10u
R130 b8 b9 100k
RQ104 b9 c1 40
X7 0 c1 c2 v15 vm RC4558
R131 c1 c2 120k
C136 c1 c2 33p
C137 c2 s 2.2u
R194 s e1 10k
C139 e1 0 0.1u
R195 e1 0 12k
R196 e1 e2 22k
RP3a e2 0 {bass_bottom}
RP3b e2 mix {bass_top}
R182 s e3 15k
C138 s e3 0.022u
R183 e3 0 4.7k
X8 e3 h h v15 vm RC4558
R184 h g 330k
C140 g 0 5n
C141 g e4 8.2n
R185 e4 0 1meg
X9 e4 e5 e5 v15 vm RC4558
R186 e5 g 1.5k
C142 g l 2.2u
R235 l 0 1meg
RP4a l e6 {mid_top}
C162 e6 0 2.2u
RP4b e6 e7 {mid_bottom}
R188 e7 e8 12k
X10 l e8 e9 v15 vm RC4558
R189 e8 e9 33k
R190 e9 mix 12k
C143 h f1 0.027u
R191 f1 0 3.3k
R192 f1 f2 15k
RP5a f2 0 {treble_bottom}
RP5b f2 mix {treble_top}
X11 0 mix f3 v15 vm RC4558
R198 mix f3 220k
R199 f3 f4 150
C145 f4 line 2u
RP6 mix line {level}
R201 line f5 27k
C146 f5 n1 2.2u
X12 0 n1 n2 v15 vm RC4558
R202 n1 n2 1meg
C163 n1 n2 47p
C147 n2 n3 2.2u
R203 n3 n4 150
RP7 n1 n4 {master}
C1 n4 p1 2.2u
R22 sv p1 10k
R2 p1 p2 4.7k
C4 p2 0 33p
R4 v15 q1 2.7k
Q2 q1 p2 q2 SMALLN
R24 q2 vm 4.7k
R26 q2 q3 680
Q3 q4 fb q3 SMALLN
R27 q3 vm 4.7k
R5 v15 q4 2.7k
R6 v15 q5 10k
R8 q5 q4 4.7k
Q4 q6 q5 q7 SMALLN
R9 vp q6 1.8k
R10 q7 q1 2.7k
R35 q1 q8 2.7k
Q12 q9 q10 q8 SMALLP
R33 q4 q10 4.7k
R34 q10 0 10k
R36 q9 vn 1.8k
R13 vp r1 150
Q5 t q6 r1 SMALLP
R38 vn r2 150
Q14 b q9 r2 SMALLN
R40 t r3 1.5k
Q13 b r3 t SMALLP
R41 r3 b {bias}
C13 t b 10u
R12 t r4 3.3k
R11 r4 0 5.6k
R37 r4 b 3.3k
C11 b 0 200p
Q7 vp t u1 DRIVEN
C20 u1 0 470p
R16 u1 out 560
C6 u1 u2 10u
R46 u2 out 560
Q6 vp u1 u3 POWERN
R17 u3 out 15
Q9 vp u3 u4 POWERN
R18 u4 out 0.33
Q10 vp u3 u5 POWERN
R21 u5 out 0.33
Q16 vn b u2 DRIVEP
Q17 vn u2 u6 POWERP
R47 u6 out 15
Q18 vn u6 u7 POWERP
R48 u7 out 0.33
Q19 vn u6 u8 POWERP
R50 u8 out 0.33
R7 out fb 56k
R31 fb 0 1.5k
R44 out w1 82k
C12 w1 sv 10u
X13 0 w1 sv v15 vm RC4558
"""
# An inverter of the 74C04: two transistors, and the diodes that protect its input.
INVERTER = """.subckt C04 in out vdd
M1 out in 0 0 NM W=10u L=10u
M2 out in vdd vdd PM W=10u L=10u
D1 in vdd CLAMP
D2 0 in CLAMP
.ends
.model NM NMOS(LEVEL=1 KP=0.952m VTO=1.3 LAMBDA=0.0164)
.model PM PMOS(LEVEL=1 KP=0.952m VTO=-1.3 LAMBDA=0.0164)
.model CLAMP D(IS=8e-16)"""
MODELS = opamp("RC4558", 3e6, 1e9, 1.71) + "\n" + INVERTER + """
.model SMALLN NPN(IS=1e-14 BF=200 VAF=100 CJC=3p CJE=10p TF=0.5n)
.model SMALLP PNP(IS=1e-14 BF=150 VAF=100 CJC=4p CJE=10p TF=1n)
.model DRIVEN NPN(IS=1e-13 BF=100 VAF=150 CJC=10p CJE=50p TF=5n)
.model DRIVEP PNP(IS=1e-13 BF=100 VAF=100 CJC=10p CJE=50p TF=5n)
.model POWERN NPN(IS=1e-11 BF=60 VAF=100 CJC=300p CJE=1n TF=50n)
.model POWERP PNP(IS=1e-11 BF=60 VAF=100 CJC=300p CJE=1n TF=50n)"""


def speaker(coil, le, ll, rl, hz, peak, quality):
    w = 2 * pi * hz
    return f"""Rsa out sa {coil}
Lsa sa sb {le}
Rsb sb sc {rl}
Lsb sb sc {ll}
Rsc sc 0 {peak}
Lsc sc 0 {peak / (w * quality)}
Csc sc 0 {quality / (w * peak)}"""


def build(models, source, drive=0.5, bass=0.5, mid=0.5, treble=0.5, level=0.5, master=0.5):
    pots = {}
    for name, total, share in (("bass", 1e5, bass), ("mid", 1e5, mid), ("treble", 1e5, treble)):
        pots[name + "_top"], pots[name + "_bottom"] = split(total, share)
    pots["mid_top"], pots["mid_bottom"] = pots["mid_bottom"], pots["mid_top"]

    return "\n".join(("Sol Beta", source,
                      NETLIST.format(**pots, drive_low=ohms(1e6 * drive), drive_high=ohms(1e6 * (1 - drive)), level=ohms(1e5 * level),
                                     master=ohms(1e5 * master), bias="6.2k"),
                      speaker(3.35, 0.125e-3, 0.25e-3, 5.0, 75.0, 25.0, 7.0), models))


CASES = {
    "clean": (0.10, dict(source=pluck(196.0, 0.1, 6), drive=0.0, bass=0.6, mid=0.3, treble=0.7, level=0.7, master=0.3)),
    "crunch": (0.10, dict(source=pluck(110.0, 0.1, 5), drive=0.4, bass=0.4, mid=0.6, treble=0.5, level=0.4, master=0.2)),
    "lead": (0.12, dict(source=pluck(196.0, 0.1, 5), drive=0.8, bass=0.8, mid=0.1, treble=0.6, level=0.5, master=0.3)),
    "full": (0.12, dict(source=pluck(110.0, 0.5, 5), drive=1.0, bass=1.0, mid=1.0, treble=1.0, level=1.0, master=1.0)),
}

if __name__ == "__main__":
    create("sol_beta", CASES, build, MODELS, MODELS)
