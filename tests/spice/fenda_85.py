"""Creates the SPICE reference that the Fenda 85 circuit model is tested against. See reference.py."""

from reference import audio_taper, create, opamp, pluck
from tubeamp import split

# Fender Studio 85: factory drawing 028051 revision B of 1987, part by part, with C21 and C23 as an owner found them in an
# Eighty-Five. Reverb is at zero, the guitar is in input 1. docs/amps/fenda_85.md tells where the values come from that are not on
# the drawing. The light and the photocell are those of the reference for Miau, but with 1 megohm in the dark.
PREAMP = """VCC cc 0 16
VEE ee 0 -16
R2 in j1 68k
R3 in j1 68k
C1 j1 x1 .0047u
C2 x1 p1 .0047u
R4 p1 0 510k
R5 x1 h1 510k
R6 h1 o1 15k
R7 h1 n1 5.1k
R8 n1 0 6.8k
XU1A p1 n1 o1 cc ee CHIP
C3 o1 a1 22u
* the filter before the overdrive
R9 a1 b1 2.7k
C4 b1 0 .033u
R10 b1 d1 220k
C5 d1 0 .0033u
R11 d1 e1 220k
R12 e1 0 100k
C7 b1 e1 .001u
R13 e1 f1 180k
R14 f1 0 300k
R15 f1 g1 10meg
C6 b1 g1 .0033u
RSOFF e1 f1 {plain}
RSON e1 g1 {boosted}
* overdrive
XU3A f1 n2 o2 cc ee CHIP
R16 n2 q2 3.3k
C9 q2 0 .47u
C8 n2 o2 470p
RG1 n2 o2 {gain_bottom}
RG2 o2 r2 {gain_top}
R18 r2 s2 3.3k
C10 s2 n3 .47u
XU3B 0 n3 o3 cc ee CHIP
R19 n3 o3 1meg
DR1 n3 y1 D914
DR2 o3 y1 D914
DR3 y3 n3 D914
DR4 y3 o3 D914
DLED y1 y2 LED
VSENSE y2 y3 0
RL1 n3 w3 {limit_top}
RL2 w3 o3 {limit_bottom}
BCELL1 w3 o3 I=V(w3,o3)*V(light)*1e-4
BLEVEL level 0 V=log10(500*(I(VSENSE)+sqrt(I(VSENSE)*I(VSENSE)+1e-12)))
BAIM aim 0 V=10*10^(-(V(level)<-1 ? 2.462-1.326*(V(level)+1) : 1.302-0.994*V(level)+0.166*V(level)*V(level)))+0.01
CCELL light 0 1
BCELL 0 light I=45.4545*(V(aim)*V(aim)-V(light)*abs(V(light)))
* the filter behind it
C11 o3 t4 .0022u
R21 t4 n4 1meg
XU4B p4 n4 o4 cc ee CHIP
C12 n4 u4 .0033u
R22 n4 u4 1meg
C13 u4 o4 560p
R23 u4 v4 22k
R24 v4 o4 22k
C14 v4 0 .0022u
R25 o4 y4 68k
R26 y4 z4 22k
C15 z4 0 .0022u
C16 y4 p4 .001u
R27 p4 0 820k
C17 o4 k1 .015u
RP1 k1 k2 {presence_top}
RP2 k2 k3 {presence_bottom}
C18 k3 0 .015u
R29 o4 k2 7.5k
R30 k2 0 7.5k
RDV1 k2 k4 {drive_top}
RDV2 k4 0 {drive_bottom}
R64 k4 k5 75k
RSB k5 {dirty_to} 1
* clean channel
R54 a1 m1 470
RV1 m1 m2 {volume_top}
RV2 m2 0 {volume_bottom}
C21 m1 m2 2200p
R56 m2 m3 56k
RSC m3 {clean_to} 1
* both
XU1B 0 n5 o5 cc ee CHIP
R58 n5 h5 39k
DR17 n5 h5 D914
DR18 h5 n5 D914
R59 h5 0 130
R57 h5 o5 3.3k
R60 o5 i1 22k
C23 o5 i2 560p
RT1 i2 i3 {treble_top}
RT2 i3 i4 {treble_bottom}
C22 i1 i4 .47u
C24 i1 i5 .22u
R62 i4 i5 {bass}
R63 i5 0 {middle}
C25 i3 i6 .033u
R65 i6 n6 220k
R74 n6 0 1.8meg
XU2A 0 n6 o6 cc ee CHIP
R66 n6 o6 470k
C26 n6 o6 50p
C27 o6 i7 22u
R67 i7 0 100k
R68 i7 i8 1k
C33 i8 i9 22u
R75 i9 ia 680
R76 ia 0 110k
"""

POWER = """DR20 ia ib D914
DR19 ib ia D914
R95 ib spk 220k
R79 ib oo 220k
C40 ib ic 100u
R89 ic foot 680
XU7 ia ib oo bv bw BIG
R86 vp bv 680
R77 bv 0 1.5k
R87 vn bw 680
R78 bw 0 1.5k
R94 spk bs 220
C36 bv bs 47u
C37 bs bw 47u
R81 vp bt 4.7k
R80 bt bp 1k
C39 bt e1x 22u
DR21 bp dm D4448
DR22 dm oo D4448
DR23 oo dn D4448
DR24 dn bn D4448
DR27 bp z1 D4448
DZ25 spk z1 DZ39
DR28 spk z2 D4448
DZ26 bn z2 DZ39
R82 bn bb 1k
C38 e2x bb 22u
R83 bb vn 4.7k
Q1A vp bp b1x MJD
Q1B vp b1x e1x TIPN
RB1A bp b1x 8k
RB1B b1x e1x 120
Q2A vn bn b2x MJP
Q2B vn b2x e2x TIPP
RB2A bn b2x 8k
RB2B b2x e2x 120
R84 e1x spk .47
R85 e2x spk .47
R88 foot 0 .47
DR29 spk vp D4004
DR30 vn spk D4004
VP sp 0 {volts}
RVP sp vp {ohms}
C34 vp 0 2200u
VN sn 0 -{volts}
RVN sn vn {ohms}
C35 vn 0 2200u
* the volts of the speaker alone
EOUT out 0 spk foot 1"""

# Resistance, two coils, the loss in the magnet, then the resonance of the cone.
LOAD = """RSP1 spk l1 {r}
LSP1 l1 l2 {l}
LSP2 l2 l3 {l2}
RSP2 l2 l3 {r2}
LSP3 l3 foot {lm}
CSP3 l3 foot {cm}
RSP3 l3 foot {rm}"""

MODELS = """.model D914 D(IS=2.52n N=1.752 RS=0.568 CJO=4p M=0.4)
.model D4448 D(IS=2.52n N=1.752 RS=0.568 CJO=4p M=0.4)
.model DZ39 D(IS=2.52n N=1.752 RS=5 CJO=100p BV=3.9 IBV=5m)
.model D4004 D(IS=1.4e-8 N=1.8 RS=0.05 CJO=30p)
.model LED D(IS=3.4e-19 N=1.9 RS=2 CJO=50p)
.model MJD NPN(IS=1e-13 BF=60 VAF=100 CJC=60p CJE=150p TF=5n)
.model MJP PNP(IS=1e-13 BF=60 VAF=100 CJC=60p CJE=150p TF=5n)
.model TIPN NPN(IS=5e-12 BF=60 VAF=100 CJC=200p CJE=1n TF=80n)
.model TIPP PNP(IS=5e-12 BF=60 VAF=100 CJC=200p CJE=1n TF=80n)
""" + opamp("CHIP", 3e6, 13e6, 2.1) + "\n" + opamp("BIG", 1e6, 2e6, 2.5)

SPEAKER = (8.0, 6.45, 0.2e-3, 0.45e-3, 12.5, 120.0, 42.5, 6.0)      # the 4x12 V30, as if it had 8 ohms
SUPPLY = (40, 2.2)
TOLERANCES = "abstol=1e-11 vntol=1e-6"


def load(speaker):
    from math import pi
    _, r, l, l2, r2, hz, rm, q = speaker
    lm = rm / (2 * pi * hz * q)
    return LOAD.format(r=r, l=l, l2=l2, r2=r2, lm=lm, cm=1 / ((2 * pi * hz) ** 2 * lm), rm=rm)


def build(models, source, volume=0.5, treble=0.5, middle=0.5, bass=0.5, gain=0.5, limiter=0.5, presence=0.5, drive=0.5, overdrive=False, boost=False, resistor=None):
    pots = {}
    for name, total, share in (("volume", 50e3, volume), ("treble", 50e3, audio_taper(treble)), ("presence", 50e3, presence), ("drive", 50e3, drive),
                               ("gain", 100e3, 1 - audio_taper(1 - gain, 0.30)), ("limit", 1e6, 1 - audio_taper(1 - limiter, 0.05))):
        pots[name + "_top"], pots[name + "_bottom"] = split(total, share)
    knobs = dict(bass=max(50e3 * audio_taper(bass), 1), middle=max(2e3 * audio_taper(middle), 1), plain="1e9" if boost else "1", boosted="1" if boost else "1e9",
                 dirty_to="n5" if overdrive else "0", clean_to="0" if overdrive else "n5")
    return "\n".join(("Fenda 85", source, PREAMP.format(**pots, **knobs), POWER.format(volts=SUPPLY[0], ohms=SUPPLY[1]),
                      load(SPEAKER) if resistor is None else f"RL spk foot {resistor}", models))


CASES = {
    "clean": (0.12, dict(source=pluck(196.0, 0.1, 5), volume=0.5, treble=0.6, middle=0.4)),
    "loud": (0.12, dict(source=pluck(110.0, 0.2, 5), volume=1.0, bass=0.4, middle=0.7, treble=0.7)),
    "drive": (0.12, dict(source=pluck(146.8, 0.05, 5), gain=0.5, limiter=0.0, presence=0.6, drive=0.3, overdrive=True)),
    "limiter": (0.20, dict(source=pluck(196.0, 0.1, 5), gain=0.8, limiter=0.7, drive=0.4, boost=True, overdrive=True)),
    "full": (0.12, dict(source=pluck(82.4, 0.2, 5), gain=1.0, limiter=0.3, presence=0.5, drive=1.0, treble=0.7, middle=0.8, bass=0.7, boost=True, overdrive=True)),
}

if __name__ == "__main__":
    create("fenda_85", CASES, build, MODELS, MODELS, method="gear", tolerances=TOLERANCES)
