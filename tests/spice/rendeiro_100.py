"""Creates the SPICE reference that the Rendeiro 100 circuit model is tested against. See reference.py."""

from reference import audio_taper, create, opamp, pluck
from tubeamp import split

# Randall RG100ES, factory drawing PCB 21 46B, revision A of September 1985, transistor by transistor. The guitar is in the first jack, and
# the footswitch shorts the master of the channel that is not in use. Reverb is at zero, but its first op amp is there as a load.
# docs/amps/rendeiro_100.md tells where the values come from that are not on the drawing.
PREAMP = """VE ve 0 24
R1 in a 68k
* green channel
C1 a g1 0.01u
R3 g1 0 1meg
C2 g1 0 250p
J1 d1 g1 s1 FET
R4 ve d1 33k
R5 s1 0 2.2k
C4 d1 v1 0.02u
RG1a v1 w1 {gain1_top}
RG1b w1 0 {gain1_bottom}
C5 v1 w1 0.005u
R7 w1 g2 1k
J2 d2 g2 s2 FET
C6 d2 g2 20p
R8 ve d2 33k
R9 s2 0 2.2k
C7 s2 0 10u
J3 ve d2 s3 FET
R10 s3 0 4.7k
C8 s3 m1 1u
RM1a m1 x1 {master1_top}
RM1b x1 0 {master1_bottom}
RS1 m1 0 {short1}
R11 x1 t 10k
* red channel
C15 a g5 0.01u
R20 g5 0 1meg
C16 g5 0 250p
J5 d5 g5 s5 FET
R21 ve d5 33k
R22 s5 0 2.2k
C17 s5 0 0.47u
C18 d5 v2 0.02u
RG2a v2 w2 {gain2_top}
RG2b w2 0 {gain2_bottom}
R23 v2 y2 22k
C19 y2 w2 0.005u
R24 w2 g6 1k
J6 d6 g6 s6 FET
C20 d6 g6 20p
R25 ve d6 33k
R26 s6 0 2.2k
C21 s6 0 10u
J7 ve d6 s7 FET
R27 s7 0 4.7k
C22 s7 m2 1u
* D3 and D4, zeners of 4 V against each other: one of them breaks down and the other one conducts
D3 m2 0 Z4
D4 0 m2 Z4
D5 b2 m2 D914
D6 m2 b2 D914
RB b2 0 {boost}
RM2a m2 x2 {master2_top}
RM2b x2 0 {master2_bottom}
C46 m2 x2 0.002u
RS2 m2 0 {short2}
R28 x2 t 10k
* tone
R12 t u 4.7k
C9 t v 0.002u
RT1 v w {treble_top}
RT2 w u2 {treble_bottom}
C10 u u2 0.22u
RB1 u2 u3 {bass}
RD1 u3 u4 {middle_top}
RD2 u4 0 {middle_bottom}
C11 u u4 0.2u
C23 w r1 0.005u
R31 r1 0 1meg
C12 w g4 0.005u
R13 ve g4 1meg
R14 g4 0 1meg
J4 ve g4 s4 FET
R15 s4 0 10k
C13 s4 e1 10u
R16 e1 e2 1k
RP e2 e3 {presence}
C14 e3 0 0.1u
R17 e2 send 2.2k
R38 send 0 {R38}
"""

# The output transistors get their current from two supplies of 40 volts that give in under load.
POWER = """C30 send i1 0.22u
R39 i1 i2 1k
C3 i2 0 500p
R40 i2 0 47k
Q8 c8 i2 e8 TIS98
Q9 vp fb e8 TIS98
R41 vp c8 680
R42 e8 e9 10k
C31 e9 0 4.7u
R43 e9 vn 4.7k
R47 vp e10 22
Q10 k c8 e10 TIP32
C32 c8 k 500p
R50 vp k 10k
D7 k k1 D914
D8 k1 k2 D914
R64 k1 k2 22
RT k2 k3 {trim}
C44 k3 c12 0.001u
R48 k3 k4 1k
R49 k4 vn 1.5k
C35 out k4 50u
Q11 vp k b13 TIP31
R53 b13 out 100
Q13 vp b13 o1 2N6254
R55 o1 out 0.6
Q15 vp o1 o2 2N6254
R57 o2 out 0.27
Q12 c12 k3 out TIP32
R54 c12 vn 100
Q14 out c12 o3 2N6254
R56 o3 vn 0.6
Q16 out o3 o4 2N6254
R60 o4 vn 0.27
R46 out f1 22k
C34 f1 0 10u
R45 f1 fb 22k
R44 fb f2 330
C33 f2 0 10u
R52 foot f3 1.5k
C36 f3 fb 10u
R63 foot 0 0.18
VP sp 0 {volts}
RVP sp vp {ohms}
C38 vp 0 6000u
VN sn 0 -{volts}
RVN sn vn {ohms}
C39 vn 0 6000u"""

# Resistance, two coils, the loss in the magnet, then the resonance of the cone.
LOAD = """RSP1 out l1 {r}
LSP1 l1 l2 {l}
LSP2 l2 l3 {l2}
RSP2 l2 l3 {r2}
LSP3 l3 foot {lm}
CSP3 l3 foot {cm}
RSP3 l3 foot {rm}"""

FET = "NJF(BETA=1.9m VTO=-1.1 LAMBDA=5m IS=1e-14 CGS=3p CGD=1.5p)"
MODELS = f""".model FET {FET}
.model Z4 D(IS=2.16e-7 N=16)
.model D914 D(IS=2.52e-9 N=1.752 RS=0.5 CJO=4p TT=20n)
.model TIS98 NPN(IS=1e-14 BF=200 VAF=100 CJC=4p CJE=10p TF=0.5n)
.model TIP31 NPN(IS=1e-12 BF=60 VAF=100 CJC=80p CJE=200p TF=50n)
.model TIP32 PNP(IS=1e-12 BF=60 VAF=100 CJC=100p CJE=200p TF=50n)
.model 2N6254 NPN(IS=1e-11 BF=40 VAF=100 CJC=500p CJE=1n TF=200n)"""

SPEAKER = (8.0, 6.45, 0.2e-3, 0.45e-3, 12.5, 120.0, 42.5, 6.0)      # the 4x12 V30, as if it had 8 ohms
SUPPLY, TRIM = (42, 3.5), 38                                        # for the 80 and 120 watts of the manual, and some 30 mA at rest
R38 = "47k"
OFF = "1e9"


def load(speaker):
    from math import pi
    _, r, l, l2, r2, hz, rm, q = speaker
    lm = rm / (2 * pi * hz * q)
    return LOAD.format(r=r, l=l, l2=l2, r2=r2, lm=lm, cm=1 / ((2 * pi * hz) ** 2 * lm), rm=rm)


def build(models, source, gain1=0.5, master1=0.5, gain2=0.5, master2=0.5, treble=0.5, middle=0.5, bass=0.5, presence=0.5, channel=2, boost=False, resistor=None):
    pots = {}
    for name, total, share in (("gain1", 50e3, audio_taper(gain1)), ("gain2", 50e3, audio_taper(gain2)), ("master1", 10e3, master1), ("master2", 10e3, master2),
                               ("treble", 50e3, treble), ("middle", 2e3, middle)):
        pots[name + "_top"], pots[name + "_bottom"] = split(total, share)
    knobs = dict(bass=max(50e3 * audio_taper(bass), 1), presence=max(2e3 * presence, 1), R38=R38, short1="1" if channel == 2 else OFF, short2="1" if channel == 1 else OFF,
                 boost="1" if boost else OFF)
    return "\n".join(("Rendeiro 100", source, PREAMP.format(**pots, **knobs), POWER.format(volts=SUPPLY[0], ohms=SUPPLY[1], trim=TRIM),
                      load(SPEAKER) if resistor is None else f"RL out foot {resistor}", models))


CASES = {
    "green": (0.12, dict(source=pluck(196.0, 0.1, 5), gain1=0.6, master1=0.5, treble=0.6, bass=0.5, channel=1)),
    "red": (0.12, dict(source=pluck(110.0, 0.1, 5), gain2=0.6, master2=0.2, treble=0.6, middle=0.4, bass=0.6, presence=0.6)),
    "boost": (0.12, dict(source=pluck(146.8, 0.1, 5), gain2=0.8, master2=0.3, treble=0.6, middle=0.3, bass=0.6, presence=0.8, boost=True)),
    "full": (0.12, dict(source=pluck(82.4, 0.2, 5), gain1=1.0, master1=1.0, gain2=1.0, master2=1.0, treble=1.0, middle=1.0, bass=1.0, presence=1.0, channel=3)),
}

if __name__ == "__main__":
    create("rendeiro_100", CASES, build, MODELS, MODELS, settle="optran 0 0 0 100u 6 0")
