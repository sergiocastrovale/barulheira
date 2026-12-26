"""Creates the SPICE reference that the Beira circuit model is tested against. See reference.py.

The clock stands still, so the converters and the memory are a transmission line. A real one also holds each sample
for a while, which costs 0.1 dB at 6 kHz and more above. The pots are drawn as resistors here, while the plugin
calculates what they pass on. RV1 is VR1 of the drawing, because ngspice takes a name with V for a source.
"""

from reference import create, ohms, pluck

# Part numbers of the service manual of the Korg SDD-3000. docs/pedals/beira.md tells why.
NETLIST = """Beira
{source}
* input at -30 dB
R2 in a1 5.6k
R1 a1 0 2meg
C1 a1 a2 0.1u
R3 a2 0 560k
E1 a3 0 a2 0 1
C2 a3 a4 4.7u
R4 a4 0 22k
R6 a4 a5 3.3k
C3 a5 a6 4.7u
RV101 a6 a7 {level}
X1 0 a6 a7 IDEAL
BL lev 0 V={clip_level}
* mixer with raised treble
R14 lev b1 43k
C9 lev b2 1n
R15 b2 b1 22k
BF fb 0 V={feedback}*V(eff)
RV1 fb b3 11.5k
C8 b3 b4 4.7u
R13 b4 b1 20k
R12 b4 b5 2.2k
C6 b5 b1 3.3n
R16 b1 b6 43k
C10 b1 b6 47p
X2 0 b1 b6 IDEAL
BM c0 0 V={clip_mixed}
* filter before the converter
X3 c0 c1 LOW PARAMS: R=13k C1=1.5n C2=1n
X4 c1 c2 LOW PARAMS: R=13k C1=1n C2=680p
X5 c2 c3 LOW PARAMS: R=10k C1=2.7n C2=330p
X6 c3 c4 LOW PARAMS: R=10k C1=6.8n C2=120p
C21 c4 c5 10u
R26 c5 0 10k
R27 c5 0 47k
E2 c6 0 c5 0 1
C28 c6 c7 1u
R25b c7 c8 1k
R26b c8 0 34k
* converters and memory
BS s0 0 V={clip_converter}*2.8*(8.2/6.2)/4.01
RS s0 s1 50
T1 s1 0 s2 0 Z0=50 TD={delay}
RT s2 0 50
E3 d0 0 s2 0 2
* filter behind the converter
X7 d0 d1 LOW PARAMS: R=13k C1=1n C2=680p
X8 d1 d2 LOW PARAMS: R=10k C1=1n C2=680p
X9 d2 d3 LOW PARAMS: R=8.2k C1=5.6n C2=220p
* treble down again, and the low and high filters
C39 d3 e1 10u
R90 e1 0 10k
R91 e1 e2 1.2k
C42 e2 e3 47n
R97 e3 0 510
{low}
C48 e2 e4 47n
R95 e4 0 100k
C49 e4 e5 0.1u
R96 e5 0 100k
C50 e5 e6 0.1u
R94 e6 e7 13k
R92 e7 e8 16k
C43 e7 e8 10p
{high}
X10 0 e7 e8 IDEAL
C44 e8 eff 10u
R62 eff 0 47k
* balance and output
BD f0 0 V={clip_direct}
R111 f0 f1 4.3k
RV13A f1 f2 {balance_top}
RV13B f2 0 {balance_bottom}
R99 f2 f3 5.6k
R114 f3 0 62k
R116 f3 0 62k
R112 f3 g1 62k
E4 f4 0 eff 0 1
R110 f4 f5 1.2k
RV12A f5 f6 {balance_bottom}
RV12B f6 0 {balance_top}
E5 f7 0 f6 0 1
R113 f7 g1 91k
R119 g1 g2 360k
X11 0 g1 g2 IDEAL
BO g3 0 V={clip_output}
R123 g3 g4 220
R133 g4 g5 6.2k
R132 g5 g6 1k
R131 g6 0 470
E6 out 0 {tap} 0 1
.subckt LOW i o PARAMS: R=10k C1=1n C2=1n
R1 i a {{R}}
R2 a b {{R}}
C1 a o {{C1}}
C2 b 0 {{C2}}
E1 o 0 b 0 1
.ends
.subckt IDEAL p m o
E1 o 0 p m 1e7
.ends
{models}
"""

# The CMOS switches have about 100 ohms.
LOW = {"flat": "RL e2 e6 100", "125": "RL e2 e5 100", "250": "RL e2 e4 100", "500": ""}
HIGH = {"flat": "", "8k": "C47 e7 e9 1.5n\nRH e9 e8 100", "4k": "C46 e7 e9 2.7n\nRH e9 e8 100", "2k": "C45 e7 e9 5.6n\nRH e9 e8 100"}


def clip(node, limit):
    return f"V({node})/(1+(V({node})/{limit!r})^8)^0.125"


def build(models, source, level, milliseconds, feedback, balance, low="flat", high="flat", tap="g6"):
    # Each sample is held for 1/64000 s, on average half of it. In the plugin an echo is two steps of 1/192000 s later: one to know what
    # comes behind the moment of a sample, and one because the echo goes back into its own input.
    return NETLIST.format(source=source, models=models, level=ohms(100e3 * level), delay=repr((milliseconds * 64 + 0.5) / 64000 + 2 / 192000), feedback=feedback,
                          low=LOW[low], high=HIGH[high], balance_top=ohms(20e3 * balance), balance_bottom=ohms(20e3 * (1 - balance)), tap=tap,
                          clip_level=clip("a7", 13.5), clip_mixed=clip("b6", 13.5), clip_converter=clip("c8", 13.5 / 2.8), clip_direct=clip("lev", 8.9), clip_output=clip("g2", 13.5))


CASES = {
    "guitar": (0.20, dict(source=pluck(196.0, 0.25, 12), level=0.3, milliseconds=60, feedback=0.6, balance=0.5)),
    "wet": (0.20, dict(source=pluck(329.6, 0.10, 12), level=0.5, milliseconds=30, feedback=-0.7, balance=1.0, low="250", high="4k", tap="g5")),
    "narrow": (0.20, dict(source=pluck(440.0, 0.10, 8), level=0.4, milliseconds=25, feedback=0.9, balance=0.8, low="500", high="2k", tap="g4")),
    "hot": (0.20, dict(source=pluck(110.0, 1.00, 8), level=0.9, milliseconds=40, feedback=0.3, balance=0.6, low="125", high="8k")),
}

create("beira", CASES, build, "", "")
