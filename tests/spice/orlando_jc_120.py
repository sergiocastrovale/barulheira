"""Creates the SPICE reference that the Orlando JC-120 circuit model is tested against. See reference.py."""

from math import pi

from reference import audio_taper, create, ohms, pluck
from tubeamp import split

# Roland JC-120, service notes of 1982. Both channels, the way to the left speaker and its whole power amplifier, transistor by
# transistor, without the chorus and the reverb. The plugin replaces the power amplifier, Q2, Q15 and Q16 by amplifiers that have
# the same gain and limits. docs/amps/orlando_jc_120.md tells where the values of the transistors come from.
NETLIST = """V30 v30 0 30
V15 v15 0 15
VP vp 0 37
VN vn 0 -37
Enormal inn 0 in 0 {normal}
Eeffect ine 0 in 0 {effect}
R2 inn a1 {guitar}
C1 a1 0 100p
C3 a1 a2 0.082u
R6 a2 g1 1k
R5 g1 a3 1meg
R7 v30 a3 220k
R3 a3 0 6.8k
C4 g1 d1 47p
JQ1 d1 g1 z1 FET
Cgd1 g1 d1 3p
Cgs1 g1 z1 10p
R9 v30 d1 12k
R4 z1 0 1k
C5 d1 b1 150p
R36 d1 b3 100k
C20 b3 b2 0.082u
C26 b3 b5 0.056u
RP2a b1 bw {normal_treble_top}
RP2b bw b2 {normal_treble_bottom}
RP4 b2 b4 {normal_bass}
R43 b4 b5 1k
RP3 b5 0 {normal_middle}
RP1a bw e1 {normal_volume_top}
RP1b e1 0 {normal_volume_bottom}
C6 bw e2 330p
R10 e2 e1 {normal_bright}
C8 e1 e3 0.082u
R16 e3 g3 1k
R15 g3 e4 1meg
R14 v30 e4 220k
R13 e4 0 4.7k
JQ3 d3 g3 z3 FET
Cgd3 g3 d3 3p
Cgs3 g3 z3 10p
R8 v30 d3 33k
R17 z3 0 2.2k
C10 z3 z3b 10u
R18 z3b 0 120
Q2 v30 d3 f1 SMALLN
R12 f1 0 12k
C2 f1 f2 1u
R11 f2 j 47k
R4b ine a21 {guitar}
C1b a21 0 100p
C1c a21 a22 0.082u
R5b a22 g21 1k
R1b g21 a23 1meg
R7b v30 v26 1k
C9b v26 0 220u
R6b v26 a23 220k
R2b a23 0 6.8k
C2b g21 d21 47p
JQ1b d21 g21 z21 FET
Cgd21 g21 d21 3p
Cgs21 g21 z21 10p
R9b v26 d21 12k
R8b z21 0 1k
C22 d21 h1 150p
R36b d21 h3 100k
C23 h3 h2 0.082u
C27 h3 h5 0.047u
RP2c h1 hw {treble_top}
RP2d hw h2 {treble_bottom}
RP4b h2 h4 {bass}
R158 h4 h5 1k
RP3b h5 0 {middle}
C17 hw m1 0.082u
R15b m1 g22 1k
R13b g22 m2 470k
R12b v26 m2 220k
R11b m2 0 220k
JQ2b v26 g22 z22 FET
R10b z22 0 12k
C4b z22 m3 0.082u
R16b m3 v1 100k
C6b z22 m4 0.082u
R17b m4 g23 33k
R22 g23 m5 1meg
R21 v26 m5 220k
R20 m5 0 47k
JQ3b d23 g23 z23 FET
Cgd23 g23 d23 3p
Cgs23 g23 z23 10p
R23 v26 d23 15k
R24 z23 0 4.7k
C43 z23 n1 1u
R29b n1 n2 330
RP5 n2 0 {distortion}
C11 d23 g23 100p
D1 g23 n3 CLIP
D2 n3 g23 CLIP
C10b n3 d23 0.082u
C12 d23 n4 0.082u
R28b n4 n5 10k
R27b n5 n6 10k
R33 v30 n6 33k
R32 n6 0 33k
C20b n6 0 10u
RQ4 n5 n7 {clean}
R26 n7 n6 1meg
C15 n7 v1 0.082u
RP1c v1 v2 {volume_top}
RP1d v2 0 {volume_bottom}
C5b v1 v3 220p
R14b v3 v2 {bright}
C16 v2 v4 0.082u
R30 v4 g25 1k
R40 g25 v5 1meg
R105 v15 v12 680
C47 v12 0 100u
R50 v12 v5 220k
R39 v5 0 4.7k
JQ5b d25 g25 z25 FET
Cgd25 g25 d25 3p
Cgs25 g25 z25 10p
R80 v12 d25 12k
R35 z25 0 1k
R81 d25 y1 100k
C36 y1 y2 0.47u
R62 y2 0 100k
C54 d25 w1 0.082u
R96 w1 g26 1k
R99 g26 w2 1meg
R102 v12 w2 100k
R100 w2 0 220k
JQ16 d26 g26 z26 FET
R90 v12 d26 33k
Q15 w3 d26 v12 SMALLP
R93 w3 z26 100k
C50 w3 z26 150p
C53 z26 w4 10u
R94 w4 0 8.2k
R87 w3 0 2.2k
C30 w3 w5 1u
R67 w5 v15 1meg
R58 w5 j 47k
R61c j 0 100k
C9c j j1 0.082u
R21c j1 gq5 1k
R24c gq5 j2 1meg
R19c v30 j2 220k
R20c j2 0 220k
JQ5 v30 gq5 zq5 FET
R23c zq5 0 12k
C12c zq5 mi 1u
R22c mi 0 100k
C15c mi k1 0.082u
R27c k1 0 100k
R28c k1 k2 1k
C17c k2 0 150p
R30c vp ve 2.2k
C18c ve 0 47u
R38c ve kt 100k
Q7 k3 k2 kt SMALLP
Q6 k4 k5 kt SMALLP
R34c k3 vn 4.7k
R33c k4 vn 4.7k
R35c out k5 27k
C16c k5 k6 10u
R32c k6 0 1k
Q9 k9 k3 k8 DRIVEN
R40c k8 vn 100
C22c k9 k3 47p
R29c vp u1 4.7k
C24c u1 out 100u
R46c u1 u2 10k
R47c u2 u3 4.7k
R48c u3 k9 12k
Q11 u4 u3 u2 SMALLP
Q12 u2 u4 k9 SMALLN
C25c u2 k9 0.022u
Q8 vp u2 u5 DRIVEN
C21c vp u2 150p
R42c u5 out 330
R37c u5 u6 10
Q13 vp u6 u7 POWER
R45c u7 out 0.33
Q10 u8 k9 out DRIVEP
C23c k9 u8 150p
R39c u8 vn 330
R41c u8 u9 10
Q14 out u9 u10 POWER
R44c u10 vn 0.33
C27c out u11 0.01u
R50c u11 0 27
"""
MODELS = """.model FET NJF(VTO=-0.547 BETA=13.7m LAMBDA=0.01 IS=1e-14)
.model SMALLN NPN(IS=1e-14 BF=300 VAF=100 CJC=3p CJE=10p TF=0.5n)
.model SMALLP PNP(IS=1e-14 BF=300 VAF=100 CJC=4p CJE=10p TF=1n)
.model DRIVEN NPN(IS=1e-13 BF=120 VAF=150 CJC=10p CJE=50p TF=1n)
.model DRIVEP PNP(IS=1e-13 BF=120 VAF=100 CJC=20p CJE=50p TF=1n)
.model POWER NPN(IS=1e-11 BF=80 VAF=100 CJC=300p CJE=1n TF=10n)
.model CLIP D(IS=2.52e-9 N=1.752 CJO=1p)"""
SPEAKER = (8, 6.7, 0.25e-3, 0.5e-3, 10.0, 75.0, 50.0, 7.0)


def speaker(nominal, coil, le, ll, rl, hz, peak, quality):
    w = 2 * pi * hz
    return f"""Rsa out sa {coil}
Lsa sa sb {le}
Rsb sb sc {rl}
Lsb sb sc {ll}
Rsc sc 0 {peak}
Lsc sc 0 {peak / (w * quality)}
Csc sc 0 {quality / (w * peak)}"""


def build(models, source, effect=False, normal_volume=0.5, normal_treble=0.5, normal_middle=0.5, normal_bass=0.5, normal_bright=False,
          volume=0.5, treble=0.5, middle=0.5, bass=0.5, distortion=0.0, bright=False):
    pots = {}
    for name, total, share in (("normal_volume", 1e6, normal_volume), ("normal_treble", 250e3, normal_treble), ("volume", 1e6, volume), ("treble", 250e3, treble)):
        pots[name + "_top"], pots[name + "_bottom"] = split(total, share)

    return "\n".join(("Orlando JC-120", source,
                      NETLIST.format(**pots, normal=0 if effect else 1, effect=1 if effect else 0, guitar="22.218k",
                                 normal_bass=ohms(250e3 * audio_taper(normal_bass)), normal_middle=ohms(10e3 * normal_middle),
                                 bass=ohms(250e3 * audio_taper(bass)), middle=ohms(10e3 * middle),
                                 normal_bright="1" if normal_bright else "1meg", bright="1" if bright else "1meg",
                                 clean="300" if distortion > 0 else "1e9", distortion=ohms(10e3 * audio_taper(1 - distortion))),
                      speaker(*SPEAKER), models))


CASES = {
    "normal": (0.10, dict(source=pluck(196.0, 0.1, 6), normal_volume=0.4, normal_treble=0.6, normal_bright=True)),
    "effect": (0.10, dict(source=pluck(110.0, 0.1, 5), effect=True, volume=0.4, treble=0.7, middle=0.7, bass=0.4, bright=True)),
    "distortion": (0.10, dict(source=pluck(196.0, 0.1, 6), effect=True, volume=0.3, distortion=0.7)),
    "full": (0.12, dict(source=pluck(110.0, 0.5, 5), normal_volume=1.0, normal_treble=0.7, normal_middle=0.8, normal_bass=0.6)),
}

if __name__ == "__main__":
    create("orlando_jc_120", CASES, build, MODELS, MODELS)
