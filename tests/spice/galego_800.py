"""Creates the SPICE reference that the Galego 800 circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, opamp, pluck
from tubeamp import split

# Gallien-Krueger 800RB, service manual: preamp 406-0045-C of 13 August 1991 and power amps 406-0044-B of 3 September 1991, both
# transistor by transistor. The plugin replaces those by amplifiers with the same gain and limits. The supply of the power amps gives
# in under load as in our model: docs/amps/galego_800.md tells how, and where the values of the transistors come from.
PREAMP = """VA va 0 14.5
VB vb 0 -14.5
R1 in a1 12k
C2 a1 a2 0.1u
C6 a2 0 100p
R4 a2 0 1meg
X1 a2 a3 b1 va vb LF353
R5 a3 b1 33k
C7 a3 b1 560p
R3 a3 b1 {pad}
C11 a3 a4 10u
C25 a4 a5 0.22u
RS2 a4 a5 {low_cut}
R24 a5 0 3.3k
RP17a b1 b2 {volume_top}
RP17b b2 0 {volume_bottom}
C26 b1 b3 0.01u
R29 b3 b4 {high_boost}
R28 b4 b2 5.6k
C21 b2 b5 3.3u
R12 b5 c1 12k
C14 c1 c2 4700p
R16 c2 c4 33k
C15 c2 c3 4700p
R13 c1 c3 120k
C20 c3 c4 560p
R19 c3 c4 220k
X2 0 c3 c4 va vb LF353
C23 c4 c5 0.22u
R22 c5 0 220k
RS3a b5 d1 {contour_off}
RS3b c5 d1 {contour_on}
R27 d1 0 33k
X3 d1 d2 d3 va vb LF353
C31 d2 d3 100p
R32 d2 d3 22k
R30 d2 0 4.7k
R35 d3 e1 12k
R41 e1 e2 47k
RP53a e2 e3 {high_mid_top}
RP53b e3 e4 {high_mid_bottom}
C37 e1 e4 2200p
C40 e3 e5 2200p
R39 e4 e6 12k
R33 d3 e5 470k
R38 e5 e6 470k
X4 0 e5 e6 va vb LF353
C42 e6 f0 0.1u
R43 f0 f1 12k
R48 f1 f2 47k
RP64a f2 f3 {low_mid_top}
RP64b f3 f4 {low_mid_bottom}
C46 f1 f4 0.01u
C54 f3 f5 0.01u
R47 f4 f6 12k
R44 f0 f5 470k
R50 f5 f6 470k
C49 f5 f6 47p
X5 0 f5 f6 va vb LF353
R51 f6 g1 5.6k
R60 g1 g2 22k
RP68a g2 g3 {bass_top}
RP68b g3 g4 {bass_bottom}
C62 g1 g4 0.1u
R59 g4 g6 5.6k
R57 g3 g5 47k
R45 f6 g7 5.6k
RP36a g7 g8 {treble_top}
RP36b g8 g9 {treble_bottom}
R58 g9 g6 5.6k
C56 g8 g5 2200p
X6 0 g5 g6 va vb LF353
C61 g6 h1 0.22u
R63 h1 h2 4.7k
C70 h2 h3 0.1u
R73 h3 h4 12k
D74 h4 h5 Z12
D72 0 h5 Z12
RP82a h4 h6 {boost_top}
RP82b h6 h7 {boost_bottom}
R81 h7 0 5.6k
R92 h6 0 220k
J89 j1 h6 j2 J113
R90 va j3 1k
C92 j3 0 10u
R91 j3 j1 4.7k
R88 j2 vb 12k
C93 j2 j4 10u
R94 j4 0 100
C95 j1 l 0.22u
R101 l k1 22k
R106 k1 k6 22k
X7 k1 k2 k3 va vb LF353
R97 k2 k3 22k
R108 k2 k9 22k
RP100a k3 k4 {frequency_top}
RP100b k4 k4b {frequency_bottom}
R98 k4b 0 4.7k
R103 k4 k5 33k
C104 k5 k6 4700p
X8 0 k5 k6 va vb LF353
RP101a k6 k7 {frequency_top}
RP101b k7 k7b {frequency_bottom}
R96 k7b 0 4.7k
R111 k7 k8 33k
C113 k8 k9 4700p
X9 0 k8 k9 va vb LF353
C99 k3 m1 3.3u
R107 m1 0 100k
C112 k9 m2 3.3u
R116 m2 0 100k
RS5a l m3 {biamp_off}
RS5b m1 m3 {biamp_on}
RS5c l m4 {biamp_off}
RS5d m2 m4 {biamp_on}
RP115a m3 m5 {high_master_top}
RP115b m5 0 {high_master_bottom}
RP118a m4 m6 {low_master_top}
RP118b m6 0 {low_master_bottom}
C86 m5 hin 0.22u
C85 m6 lin 0.22u
"""

# Both power amps have the same parts, but for the last transistors and the supply.
POWER = """.subckt {name} in out va vb vp vn
R1 in 0 100k
R2 in n1 5.6k
D1 n2 n1 D4002
C1 n1 n3 0.1u
R3 n3 n2 1meg
X1 p1 n1 n2 va vb LF353
R4 p1 0 12k
R5 p1 out 56k
C3 p1 out 47p
R8 p1 p2 1k
C2 p2 0 10u
R7 n2 q1 3.3k
R6 q1 out 56k
Q1 q2 0 q1 A06
R10 vp q2 1k
R11 vp q3 100
Q2 t q2 q3 {driver_p}
C4 q2 t 100p
Q4 b s1 t A56
Q5 s1 s2 b A06
R12 t s2 {bias_top}
R16 s2 b {bias_bottom}
C5 s1 b 0.01u
R29 b w1 2.7k
R18 w1 vn 2.7k
C7 w1 out 220u
D2 t v1 D4002
Q6 v1 v2 out A06
R19 v2 e1 1k
R13 v2 out 470
Q3 v3 v4 out A56
D3 v3 b D4002
R24 v4 e2 1k
R15 v4 out 470
Q7 vp t u1 {driver_n}
R20 u1 u2 22
R21 u2 out 470
D4 u2 u3 D4002
R22 u3 out 470
R23 u3 u4 22
Q9 vn b u4 {driver_p}
Q8 vp u1 e1 MJ15022 {many}
R25 e1 out {emitter}
Q10 vn u4 e2 MJ15023 {many}
R26 e2 out {emitter}
RZ out z 5
CZ z 0 0.1u
.ends"""

SUPPLY = """RP{n} s{n} p{n} {ohms}
VP{n} s{n} 0 {volts}
CP{n} p{n} 0 {farads}
RN{n} t{n} n{n} {ohms}
VN{n} t{n} 0 -{volts}
CN{n} n{n} 0 {farads}"""

SPEAKERS = """X20 lin low va vb p1x n1x LOWAMP
RL low 0 4
X21 hin high va vb p2x n2x HIGHAMP
RH high 0 8
Eout out 0 VALUE={{V(low)-{high}*V(high)}}"""

# LF353 as in National's data sheet. The transistors have typical values of their kind.
MODELS = opamp("LF353", 4e6, 13e6, 1.5) + """
.model J113 NJF(BETA=4.3m VTO=-3.0 LAMBDA=2m IS=1e-14 CGS=8p CGD=8p)
.model Z12 D(IS=1e-14 BV=12 IBV=5m)
.model D4002 D(IS=1.4e-8 N=1.8 RS=0.04 CJO=15p TT=5u)
.model A06 NPN(IS=1e-14 BF=150 VAF=100 CJC=6p CJE=25p TF=0.6n)
.model A56 PNP(IS=1e-14 BF=150 VAF=100 CJC=8p CJE=25p TF=1n)
.model MJE15030 NPN(IS=1e-12 BF=100 VAF=150 CJC=100p CJE=300p TF=5n)
.model MJE15031 PNP(IS=1e-12 BF=100 VAF=100 CJC=150p CJE=300p TF=5n)
.model MJ15022 NPN(IS=2e-11 BF=60 VAF=100 CJC=500p CJE=3n TF=40n)
.model MJ15023 PNP(IS=2e-11 BF=60 VAF=100 CJC=600p CJE=3n TF=40n)"""


def build(models, source, volume=0.5, treble=0.5, high_mid=0.5, low_mid=0.5, bass=0.5, boost=0.5, frequency=0.5, high_master=1.0, low_master=1.0,
          pad=False, low_cut=False, contour=False, high_boost=False, biamp=False):
    pots = {}
    for name, total, share in (("volume", 50e3, audio_taper(volume)), ("boost", 50e3, boost), ("frequency", 50e3, frequency),
                               ("high_master", 50e3, high_master), ("low_master", 50e3, low_master)):
        pots[name + "_top"], pots[name + "_bottom"] = split(total, share)
    # A tone knob at 100 % has its wiper at the side of the input.
    for name, share in (("treble", treble), ("high_mid", high_mid), ("low_mid", low_mid), ("bass", bass)):
        pots[name + "_top"], pots[name + "_bottom"] = ohms(50e3 * (1 - share)), ohms(50e3 * share)

    on, off = "1", "1e9"
    switches = dict(pad="4.7k" if pad else off, low_cut=off if low_cut else on, high_boost=on if high_boost else "470k", contour_off=off if contour else on,
                    contour_on=on if contour else off, biamp_off=off if biamp else on, biamp_on=on if biamp else off)
    return "\n".join(("Galego 800", source, PREAMP.format(**pots, **switches),
                      POWER.format(name="LOWAMP", driver_p="MJ15023", driver_n="MJ15022", many="M=3", emitter=0.11, bias_top=LOW_BIAS[0], bias_bottom=LOW_BIAS[1]),
                      POWER.format(name="HIGHAMP", driver_p="MJE15031", driver_n="MJE15030", many="", emitter=0.33, bias_top=HIGH_BIAS[0], bias_bottom=HIGH_BIAS[1]),
                      SUPPLY.format(n="1x", ohms=LOW_SUPPLY[1], volts=LOW_SUPPLY[0], farads="3000u"), SUPPLY.format(n="2x", ohms=HIGH_SUPPLY[1], volts=HIGH_SUPPLY[0], farads="940u"),
                      SPEAKERS.format(high=1 if biamp else 0), models))


# Volts and ohms of the supplies: with them both amps clip at the voltages that the manual prints.
LOW_SUPPLY, HIGH_SUPPLY = (85, 7.4), (60, 10)
LOW_BIAS, HIGH_BIAS = ("3.8k", "1.4k"), ("3.9k", "1.4k")

CASES = {
    "clean": (0.12, dict(source=pluck(82.4, 0.1, 5), volume=0.4, boost=0.3, bass=0.6, treble=0.6, low_master=0.5, high_master=0.0)),
    "contour": (0.12, dict(source=pluck(98.0, 0.1, 5), volume=0.5, boost=0.4, bass=0.7, low_mid=0.3, high_mid=0.7, treble=0.5, low_master=0.5, contour=True, high_boost=True, low_cut=True, high_master=0.0)),
    "biamp": (0.12, dict(source=pluck(110.0, 0.1, 5), volume=0.5, boost=0.5, frequency=0.6, high_master=0.6, low_master=0.5, biamp=True)),
    "growl": (0.12, dict(source=pluck(82.4, 0.2, 5), volume=0.9, boost=1.0, bass=0.6, low_mid=0.6, high_mid=0.6, low_master=0.3, high_master=0.0)),
    "full": (0.12, dict(source=pluck(61.7, 0.3, 5), volume=1.0, boost=1.0, bass=1.0, low_mid=1.0, high_mid=1.0, treble=1.0, low_master=1.0, pad=True, high_master=0.0)),
}

if __name__ == "__main__":
    create("galego_800", CASES, build, MODELS, MODELS, settle="optran 0 0 0 100u 6 0")
