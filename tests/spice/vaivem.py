"""SPICE reference for Vaivém: a Maestro Echoplex EP-3, serial numbers 12961 to 28591, from the drawing in its service manual.

The tape is a formula, the same as in core/dsp/Tape.h: it saturates, loses its highs, arrives later at the head, and the head feels
how fast its magnetism changes. It runs at a constant speed. The coil that keeps the bias out of the amplifier is only a coil here,
because what is tuned with it lies far above the sound.
"""

from reference import audio_taper, create, ohms, pluck

NETLIST = """vaivem
{source}
VCC vcc 0 22
VQ vq 0 21.3
* first transistor
C1 in a 47n
R1 a g 100k
C2 g 0 100p
R2 g 0 1meg
J5 d g s NJ
R3 s 0 3.3k
R4 vq d 22k
C3 d p23 0.1u
* recording amplifier
RP1 p23 w1 {record_top}
RP2 w1 0 {record_bottom}
R5 w1 m 47k
C4 p23 m 2n
C5 wsus x5 1.5n
R6 x5 m 470k
C6 m b3 0.1u
R7 b3 0 47k
R8 c3 b3 470k
Q3 c3 b3 e3 QN
R9 vq c3 22k
R10 e3 0 1k
C7 e3 0 100u
C8 c3 x8 0.1u
R11 x8 b4 22k
C9 x8 b4 2n
R12 vcc b4 4.7meg
C10 b4 x10 0.33u
R13 x10 0 10k
Q4 c4 b4 e4 QN
R14 vcc c4 10k
R15 e4 0 2.2k
C11 e4 x11 3n
L1 x11 0 18m
R16 x11 0 3.3k
C12 c4 x12 1u
L2 x12 hh 65m
R17 hh hr 70
Vrec hr 0 0
* tape and head
Bz z 0 V={bend}*I(Vrec)
Bm m1 0 V=tanh(1.12838*V(z)+0.10277*V(z)*V(z)*V(z))
Rm1 m1 l1 1k
Cm1 l1 0 {short_loss}
El1 l2 0 l1 0 1
Rm2 l2 l3 1k
Cm2 l3 0 {long_loss}
Eh x1 0 l3 0 1
Rh x1 y1 50
T1 y1 0 u1 0 Z0=50 TD={delay} REL=1e6 ABS=1e6
Rt u1 0 50
Gh 0 hd u1 0 2
Lh hd 0 {head_volts}
Rhd hd 0 100
Ehd hp 0 hd 0 1
RHP hp ha 395
LHP ha hb 0.32
* playback amplifier
C20 hb b1 1u
R20 b1 e2 470k
R21 vcc r1 10k
C21 r1 0 35u
R22 r1 c1 22k
Q1 c1 b1 e1 QN
R23 e1 f1 1k
C22 e1 f1 100u
R24 f1 0 100
Q2 c2 c1 e2 QN
R25 vcc c2 10k
R26 e2 0 3.3k
C23 e2 0 100u
C24 c2 x24 3n
R27 x24 f1 18k
C25 c2 n19 20n
R28 n19 0 220k
RP3 n19 wsus {sustain_top}
RP4 wsus 0 {sustain_bottom}
C26 wsus 0 100p
* output
R29 n19 n10 220k
R30 n10 0 100k
C27 n10 0 470p
RP5 n10 0 {volume_echoes}
RP6 nb 0 {volume_direct}
R31 p23 nb 100k
R32 n10 out 100k
R33 nb out 100k
RL out 0 1meg
.model NJ NJF(BETA=1.69e-3 VTO=-1.54)
{models}
"""

SIMPLE = ".model QN NPN(IS=1e-14 BF=200 BR=1 VAF=100)"
FULL = ".model QN NPN(IS=1e-14 BF=200 BR=1 VAF=100 RB=50 RC=1 CJE=8p CJC=3p TF=1n)"

FULL_TAPE, HEAD_VOLTS = 0.6e-3, 4.2e-6                  # as in VaivemCircuit.h
SPEED = 0.2032                                          # metres per second


def split(turn):
    return ohms((1 - turn) * 500e3), ohms(turn * 500e3)


def build(models, source, sustain=0.0, record=0.9, volume=0.5, delay=0.0):
    pots = {}
    for name, turn in (("sustain", sustain), ("record", record)):
        pots[name + "_top"], pots[name + "_bottom"] = split(turn)
    pots["volume_direct"], pots["volume_echoes"] = split(audio_taper(volume))
    return NETLIST.format(source=source, models=models, bend=repr(0.886227 / FULL_TAPE), head_volts=repr(HEAD_VOLTS), delay=repr(0.060 + 0.540 * delay),
                          short_loss=repr(8.0e-6 / SPEED / 1e3), long_loss=repr(13.335e-6 / SPEED / 1e3), **pots)


CASES = {
    "one": (0.20, dict(source=pluck(196.0, 0.10, 6), volume=1.0)),
    "repeats": (0.32, dict(source=pluck(293.7, 0.12, 12), sustain=0.4, volume=0.6)),
    "direct": (0.10, dict(source=pluck(110.0, 0.60, 6), volume=0.0)),
    "loud": (0.20, dict(source=pluck(110.0, 0.60, 6), sustain=0.2, record=1.0, volume=0.7)),
    "quiet": (0.20, dict(source=pluck(329.6, 0.002, 6), volume=0.9)),
}

if __name__ == "__main__":
    create("vaivem", CASES, build, SIMPLE, FULL, method="gear cshunt=1e-13", tolerances="abstol=1e-10 vntol=1e-7")
