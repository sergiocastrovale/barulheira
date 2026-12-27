"""Creates the SPICE reference that the Ciclone circuit model is tested against. See reference.py.

The clock stands still here, so the delay chip is a transmission line. A real chip holds every sample
until the next one, which adds half a sample of delay. ciclone_sweep.py is about the moving clock.
"""

from reference import create, ohms, opamp, pluck

# The drawing "Collosalus 2022" by Madbean Pedals, after the MXR 117. R1 (2.2M at the input) and C2 (51 pF behind 1k) are left out.
NETLIST = """Ciclone
{source}
VCC vcc 0 15
VB vb 0 7.5
* input amplifier, lifts the treble
C1 in a 33n
R2 a p 1k
R3 p vb 470k
E1 b 0 p 0 1
C3 b q 1u
R4 q vb 10k
X2A q m first vcc 0 AMP
R5 m first 10k
R6 m leg 1k
C4 leg 0 33n
* adds what comes back, with diodes
R7 first s 150k
C17 wet t 100n
RG1 t w {regen_top}
RG2 w 0 {regen_bottom}
C18 w r 15n
R28 r s 120k
E2B y 0 vb s 1e4
C7 s y 100p
R15 s y 100k
R16 s z 27k
D1 z y DN
D2 y z DN
R17 y k 1k
C8 k 0 10n
C9 k chip 100n
R18 chip 0 100k
* delay chip
BX x 0 V=1.2*V(chip)/(1+(V(chip)/1.9)^4)^0.25
RS x x1 50
T1 x1 0 o 0 Z0=50 TD={delay}
RL o 0 50
EO chipout 0 o 0 2
* filters
C12 chipout f1 100n
R21 f1 f2 30k
C13 f2 vb 6.8n
R23 f2 f4 30k
R22 f2 f3 5.1k
C14 f3 f4 150p
E4B f4 0 vb f3 1e4
R25 f4 g1 7.5k
C15 g1 wet 6.8n
R26 g1 g2 2.4k
C16 g2 vb 3.3n
E4A wet 0 g2 wet 1e4
* mixer, takes the treble back
R8 first n 150k
R27 wet n 82k
R10 n h 100k
R11 n l 10k
C5 l h 3.3n
X1B vb n h vcc 0 AMP
C6 h j 1u
R12 j 0 10k
R13 j out 1k
RLOAD out 0 1meg
{models}
"""

SIMPLE = opamp("AMP", 3e6, 1e9, 1.5) + "\n.model DN D(IS=2.52n N=1.752 CJO=0 M=0)"
FULL = opamp("AMP", 3e6, 1.7e6, 1.5) + "\n.model DN D(IS=2.52n N=1.752 RS=0.568 CJO=4p M=0.4 TT=20n)"


def build(models, source, delay, regen):
    return NETLIST.format(source=source, models=models, delay=repr(delay * (1 + 0.5 / 512)), regen_top=ohms((1 - regen) * 50e3), regen_bottom=ohms(regen * 50e3))


CASES = {
    "guitar": (0.12, dict(source=pluck(196.0, 0.15, 6), delay=0.0015, regen=0.6)),
    "full": (0.12, dict(source=pluck(110.0, 0.10, 5), delay=0.0007, regen=1.0)),
    "hot": (0.10, dict(source=pluck(329.6, 0.60, 5), delay=0.0035, regen=0.5)),
    "quiet": (0.10, dict(source=pluck(659.3, 0.004, 5), delay=0.0006, regen=0.8)),
    "bass": (0.15, dict(source=pluck(41.2, 0.50, 4), delay=0.010, regen=0.0)),
}

create("ciclone", CASES, build, SIMPLE, FULL)
