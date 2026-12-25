"""SPICE reference for Órbita: a Roland RE-201 from its service notes of 1978, boards OP-13, OP-14B and FL-7.

The transistors are those of the drawing. The tape is a formula, the same as in core/dsp/Tape.h: it saturates, loses its highs,
arrives later at each head, and the heads feel how fast its magnetism changes. Here it runs at a constant speed. The case
"reverb" has a plain resistance of 20 ohms in place of the springs, from the current of the first coil to the voltage of the second.
"""

from reference import create, ohms, pluck

NETLIST = """orbita
{source}
VCC vcc 0 17
* inputs: instrument, microphone 1, microphone 2
R13 in w3 8.2k
C91 in w3 1n
Rv3a w3 t3 {instrument_top}
Rv3b w3 0 {instrument_bottom}
R3 t3 r3 47k
Rs3a r3 n6 {echo_switch}
Rs3b t3 n9 {normal_switch}
Rv1a in m1 {mic1_top}
Rv1b m1 0 {mic1_bottom}
R1 m1 n6 4.7k
Rv2a in m2 {mic2_top}
Rv2b m2 0 {mic2_bottom}
R2 m2 n6 4.7k
* first amplifier
C22 n6 a1 1u
R21 a1 b1 1k
R34 vcc s15 820
C29 s15 0 100u
R25 s15 s12 15k
C23 s12 0 100u
R22 s12 d1 82k
R23 d1 0 56k
R24 d1 b1 47k
Q1 c1 b1 e1 QN
R27 s15 c1 15k
C24 c1 b1 100p
R26 e1 0 39k
C25 e1 f1 100u
R28 f1 0 270
R33 o2 f1 120k
Q12 c12 c1 e12 QP
R30 x12 e12 180
R29 s15 x12 1.5k
C27 s15 x12 100u
R31 c12 0 10k
C28 c12 0 470p
C26 c12 c1 47p
Q2 s15 c12 o2 QN
R32 o2 0 5.6k
C30 o2 n11 10u
R50 n11 a50 330k
R51 a50 0 22k
* recording amplifier
R35 n11 n12 27k
Rv5a n12 w5 {intensity_top}
Rv5b w5 0 {intensity_bottom}
C61 w5 0 2.2n
R73 p18 w5 22k
C31 n12 a31 1u
R36 a31 b3 1k
R38 c3 b3 1meg
C32 c3 b3 100p
R37 b3 0 470k
R39 vcc c3 10k
Q3 c3 b3 e3 QN
R40 e3 0 1k
C33 c3 t11 10u
Rv11a t11 w11 10k
Rv11b w11 q11 10k
R41 q11 0 22k
R42 w11 a34 27k
C34 a34 b4 1u
R43 vcc b4 150k
R44 b4 0 22k
R45 vcc c4 4.7k
Q4 c4 b4 e4 QN
R47 e4 0 1k
C35 e4 0 68n
C36 c4 a36 1u
R48 a36 a48 6.8k
L21 a48 hh 14m
C37 a48 hh 470p
Vrec hh 0 0
* tape and heads
Bz z 0 V=2954.09*I(Vrec)
Bm m 0 V=tanh(1.12838*V(z)+0.10277*V(z)*V(z)*V(z))
Rm1 m l1 1k
Cm1 l1 0 {short_loss}
El1 l2 0 l1 0 1
Rm2 l2 l3 1k
Cm2 l3 0 {long_loss}
{heads}
Gh 0 hd hs 0 1
Lh hd 0 3.12u
Rh hd 0 100
* playback amplifier
C51 hd a5 1u
R60 a5 b5 1k
R72 vcc r15 820
C60 r15 0 100u
R63 r15 r12 15k
C52 r12 0 100u
R61 r12 d5 82k
R62 d5 0 56k
R64 d5 b5 47k
C54 d5 e5 47u
Q5 c5 b5 e5 QN
R66 r15 c5 15k
C53 c5 b5 100p
R65 e5 0 39k
C55 e5 f5 22u
R67 f5 0 270
C59 o6 f5 6.8n
Q13 c13 c5 e13 QP
R69 x13 e13 180
R68 r15 x13 1.5k
C56 r15 x13 100u
R70 c13 0 10k
C57 c13 0 470p
Q6 r15 c13 o6 QN
R71 o6 0 5.6k
C58 o6 p18 100n
* echo volume and tone
Rv6a p18 w6 {echo_top}
Rv6b w6 0 {echo_bottom}
R74 w6 a62 1k
C62 a62 b7 470n
C63 b7 0 4.7n
R75 vcc b7 47k
R76 b7 0 100k
Q7 vcc b7 e7 QN
R77 e7 0 39k
C64 e7 t64 1u
R79 t64 0 1meg
R78 t64 p24 10k
Rv7a p24 p25 {bass_top}
Rv7b p25 p26 {bass_bottom}
C65 p24 p25 39n
C66 p25 p26 39n
R80 p25 x8 10k
Rv8a t64 p28 {treble_top}
Rv8b p28 y8 {treble_bottom}
C67 p28 a67 3.9n
R81 a67 x8 4.7k
R82 p26 y8 10k
C69 c8 y8 4.7u
C68 x8 b8 4.7u
R84 vcc b8 68k
R83 b8 0 27k
Q8 c8 b8 e8 QN
R85 vcc c8 3.9k
R87 e8 0 2.2k
C70 e8 0 47u
R86 c8 n21 22k
* reverb: driver, springs, amplifier
C40 a50 b40 2.2n
R52 b40 half 100k
VH half 0 5
Bd g1 0 V={spring_on}*4.4*tanh((V(b40)-5)*122/4.4)
R59 g1 g2 10
Rcoil g2 g3 0.8
Lcoil g3 g4 1.45m
Vcoil g4 0 0
Bt g5 0 V=20*I(Vcoil)
Rout g5 g6 200
Lout g6 g7 0.4
C48 g7 b10 470n
R56 c10 b10 390k
R55 b10 0 120k
Q10 c10 b10 e10 QN
R58 vcc c10 10k
R57 e10 0 1k
C49 e10 0 47u
C50 c10 t10 4.7u
Rv10a t10 w10 25k
Rv10b w10 0 25k
C92 w10 0 4.7n
R11 w10 w9 {reverb_switch}
Rv9a n9 w9 {reverb_top}
Rv9b w9 0 {reverb_bottom}
C1 n9 b11 1u
R5 c11 b11 220k
C2 c11 b11 47p
R6 b11 0 47k
R8 vcc c11 27k
Q11 c11 b11 e11 QN
R7 e11 0 560
C4 e11 0 10u
C3 c11 a3 470n
R9 a3 n21 27k
* output
C6 n11 a6 330n
R10 a6 n21 15k
Q9 vcc n21 e9 QN
R88 e9 0 4.7k
C72 e9 n23 10u
R300 n23 q2 1k
R302 q2 o4 1k
C302 q2 0 4.4n
C300 n23 q1 2.2n
C301 q1 o4 2.2n
R301 q1 0 470
R92 o4 om 3.3k
R91 om ol 1.5k
R90 ol 0 560
RL out 0 1meg
Vo out {tap} 0
{models}
"""

SIMPLE = """.model QN NPN(IS=1e-14 BF=300 BR=1 VAF=100)
.model QP PNP(IS=1e-14 BF=300 BR=4 VAF=100)"""
FULL = """.model QN NPN(IS=1e-14 BF=300 BR=1 VAF=100 RB=50 RC=1 CJE=8p CJC=2.5p TF=1n)
.model QP PNP(IS=1e-14 BF=300 BR=4 VAF=100 RB=50 RC=1 CJE=10p CJC=5p TF=1n)"""

HEADS = {1: 0.0219, 2: 0.0418, 3: 0.0606}               # metres behind the recording head
SPEED = 0.318                                           # metres per second


def split(turn, whole):
    return ohms((1 - turn) * whole), ohms(turn * whole)


def build(models, source, instrument=0.5, mic1=0.0, mic2=0.0, heads=(1,), intensity=0.0, echo=1.0, bass=0.5, treble=0.5, reverb=0.0, normal=False, level="H"):
    off = "1e9"
    lines, sum_ = [], []
    for h in heads:
        lines.append(f"Eh{h} x{h} 0 l3 0 1\nRh{h} x{h} y{h} 50\nT{h} y{h} 0 u{h} 0 Z0=50 TD={HEADS[h] / SPEED!r} REL=1e6 ABS=1e6\nRt{h} u{h} 0 50")
        sum_.append(f"2*V(u{h})")
    lines.append("Bs hs 0 V=" + ("+".join(sum_) or "0"))
    pots = {}
    for name, turn, whole in (("instrument", instrument, 10e3), ("mic1", mic1, 1e3), ("mic2", mic2, 1e3), ("intensity", intensity, 20e3), ("echo", echo, 20e3),
                              ("bass", bass, 100e3), ("treble", treble, 100e3), ("reverb", reverb, 50e3)):
        pots[name + "_top"], pots[name + "_bottom"] = split(turn, whole)
    springs = reverb > 0
    return NETLIST.format(source=source, models=models, heads="\n".join(lines), tap={"H": "o4", "M": "om", "L": "ol"}[level],
                          echo_switch=off if normal else "1", normal_switch="1" if normal else off,
                          reverb_switch="100k" if springs else off, spring_on=1 if springs else 0,
                          short_loss=repr(3.2e-6 / SPEED / 1e3), long_loss=repr(70e-6 * 0.1905 / SPEED / 1e3), **pots)


CASES = {
    "one": (0.20, dict(source=pluck(196.0, 0.15, 6))),
    "repeats": (0.32, dict(source=pluck(293.7, 0.12, 12), instrument=0.6, intensity=0.65, echo=0.6, treble=0.7)),
    "heads": (0.30, dict(source=pluck(146.8, 0.12, 8), instrument=0.5, heads=(2, 3), intensity=0.3, echo=0.8, bass=0.8, level="M")),
    "loud": (0.20, dict(source=pluck(110.0, 0.60, 6), instrument=1.0, intensity=0.2, bass=0.3, treble=0.8)),
    "mic": (0.15, dict(source=pluck(164.8, 0.10, 6), instrument=0.2, mic1=0.35, mic2=0.1, echo=0.5, level="M")),
    "quiet": (0.15, dict(source=pluck(329.6, 0.002, 6), instrument=1.0, echo=0.9)),
    "normal": (0.10, dict(source=pluck(196.0, 0.20, 6), instrument=0.8, normal=True, heads=(), echo=0.0)),
    "reverb": (0.15, dict(source=pluck(440.0, 0.10, 8), instrument=0.4, heads=(), echo=0.0, reverb=0.6)),
}

if __name__ == "__main__":
    create("orbita", CASES, build, SIMPLE, FULL, tolerances="abstol=1e-10 vntol=1e-7")
