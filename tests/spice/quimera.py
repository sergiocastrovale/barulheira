"""Creates the SPICE reference that the Quimera circuit model is tested against. See reference.py."""

from reference import create, ohms, opamp, pluck

# Klon Centaur, traced by Martin Chittum from unit S698 (drawing of 15 April 2009). The parts list of the
# Aion FX Refractor (2.0.1, 2026) has the same values. The footswitch is in its ON position.
# The second chip gets what a charge pump makes of 9 V, less two diodes and the pump's own resistance.
NETLIST = """Quimera
{source}
VCC v 0 9
VP v2 0 16.4
VN vn 0 -8.6
VB vb 0 4.5
* input
R1 in a1 10k
C1 a1 a2 100n
R2 a2 vb 1meg
X1A a2 u u v 0 TL072
* bass that always passes
C3 u b1 100n
R7 b1 b2 1.5k
C16 b2 0 1u
R19 b2 s 15k
* drive
R6 b1 b3 10k
C5 b1 b3 68n
RGA b3 vb {gain}
RGB vb b4 {gain_rest}
R10 b4 b5 2k
R11 b5 b6 15k
C7 b5 b6 82n
R12 b6 b7 422k
C8 b6 b7 390p
X1B b3 b6 b7 v 0 TL072
C9 b7 c1 1u
R13 c1 c2 1k
D2 0 c2 DG
D3 c2 0 DG
C10 c2 c3 1u
R16 c3 s 47k
C11 c3 c4 2.2n
R15 c4 w 22k
* clean
R5 u d1 5.1k
C4 u d1 68n
R8 d1 vb 1.5k
C6 d1 d2 390n
R9 d2 vb 1k
RGC d1 w {gain}
RGD w vb {gain_rest}
R17 w s 27k
C12 w d3 27n
R18 d3 s 12k
* sum
R20 s e1 392k
C13 s e1 820p
X2A vb s e1 v2 vn TL072
* treble
R22 e1 f1 100k
R21 e1 f2 1.8k
RTA f2 f3 {treble_top}
RTB f3 f4 {treble_bottom}
C14 f3 f1 3.9n
R23 f4 f5 4.7k
R24 f1 f5 100k
X2B vb f1 f5 v2 vn TL072
* output
C15 f5 g1 4.7u
R25 g1 g2 560
ROA g2 out {output_top}
ROB out 0 {output_bottom}
C2 u h1 4.7u
R3 h1 0 100k
R4 h1 h2 560
R26 h2 out 68k
R28 out 0 100k
{models}
"""

TL072 = opamp("TL072", 3e6, 13e6, 2.2)
SIMPLE = TL072 + """
.model DG D(IS=4.25e-7 N=1.3 RS=7)"""
FULL = TL072 + """
.model DG D(IS=4.25e-7 N=1.3 RS=7 CJO=1p M=0.27 VJ=0.1 BV=60 IBV=1m EG=0.67)"""


def build(models, source, gain, treble, output):
    return NETLIST.format(source=source, models=models, gain=ohms(100e3 * gain), gain_rest=ohms(100e3 * (1 - gain)),
                          treble_top=ohms(10e3 * (1 - treble)), treble_bottom=ohms(10e3 * treble),
                          output_top=ohms(10e3 * (1 - output)), output_bottom=ohms(10e3 * output))


CASES = {
    "boost": (0.10, dict(source=pluck(196.0, 0.25, 6), gain=0.0, treble=0.5, output=0.8)),
    "edge": (0.12, dict(source=pluck(110.0, 0.20, 5), gain=0.4, treble=0.6, output=0.5)),
    "drive": (0.12, dict(source=pluck(82.4, 0.50, 5), gain=1.0, treble=1.0, output=1.0)),
    "quiet": (0.10, dict(source=pluck(329.6, 0.004, 5), gain=0.8, treble=0.0, output=0.6)),
    "bass": (0.15, dict(source=pluck(41.2, 1.0, 4), gain=0.6, treble=0.3, output=0.4)),
}

create("quimera", CASES, build, SIMPLE, FULL)
