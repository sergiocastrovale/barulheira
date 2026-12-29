"""Creates the SPICE reference that the Amante circuit model is tested against. See reference.py.

The clock stands still here, so the delay chip is a transmission line. A real chip holds every sample
until the next one, which adds half a sample of delay. amante_sweep.py is about the oscillator.
"""

from reference import create, ohms, opamp, pluck

# Electro-Harmonix Electric Mistress V2 of 1976, drawn by Ralf Metzger. His drawing has no part numbers.
NETLIST = """Amante
{source}
VCC vcc 0 13
VB vb 0 6
* input buffer, lifts the treble
C1 in a 0.1u
R1 a p 5.6k
R2 p vb 100k
X1 p b0 b0 vcc 0 AMP
R3 b0 b 470
R4 b m 4.7k
C2 b m 47n
R5 m first 6.8k
R6 r vb 100k
C3 r w 4.7n
X2 r m first vcc 0 AMP
* delay chip
BX x 0 V=(V(first)-6)/(1+((V(first)-6)/1.9)^4)^0.25
RS x x1 50
T1 x1 0 o 0 Z0=50 TD={delay} REL=1e6 ABS=1e6
RL o 0 50
EO s 0 o 0 2
RC s c 1k
R7 c 0 10k
C4 c 0 3.3n
C5 c wet 47n
* what goes back
R8 wet t 7.5k
VR2 wet t2 0
RT t2 t 12k
RA t w {color_top}
RB w 0 {color_bottom}
R9 t f 470
C6 f 0 47n
* mixer, takes the treble back
C7 first d 47n
R10 d out 13k
R11 wet out 10k
R12 out e 470
C8 e 0 47n
RLOAD out 0 1meg
{models}
"""

SIMPLE = opamp("AMP", 3e6, 1e9, 1.71)
FULL = opamp("AMP", 3e6, 1.7e6, 1.71)


def build(models, source, delay, color):
    return NETLIST.format(source=source, models=models, delay=repr(delay * (1 + 0.5 / 512)), color_top=ohms((1 - color) * 10e3), color_bottom=ohms(color * 10e3))


CASES = {
    "guitar": (0.12, dict(source=pluck(196.0, 0.15, 6), delay=0.0025, color=0.6)),
    "full": (0.12, dict(source=pluck(110.0, 0.10, 5), delay=0.0012, color=1.0)),
    "hot": (0.10, dict(source=pluck(329.6, 0.60, 5), delay=0.0055, color=0.5)),
    "quiet": (0.10, dict(source=pluck(659.3, 0.004, 5), delay=0.0007, color=0.8)),
    "bass": (0.15, dict(source=pluck(41.2, 0.50, 4), delay=0.0105, color=0.0)),
}

create("amante", CASES, build, SIMPLE, FULL)
