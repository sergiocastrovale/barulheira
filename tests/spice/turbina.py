"""Creates the SPICE reference that the Turbina circuit model is tested against. See reference.py.

The clock stands still here, so the delay chip is a transmission line. A real chip holds every sample
until the next one, which adds half a sample of delay. turbina_sweep.py is about the moving clock.
"""

from reference import audio_taper, create, ohms, opamp, pluck

# MXR's own drawing 152-4001 of the M152 Micro Flanger, 1981. R1 (10k in series with 1M) is left out.
NETLIST = """Turbina
{source}
VCC vcc 0 9
VB vb 0 4.4
* input amplifier, lifts the treble
C1 in p 50n
R2 p vb 1meg
X1 p m a vcc 0 TL062
R6 m a 15k
C3 m a 150p
R7 m leg 1.5k
C4 leg 0 10n
* diodes and filter, and the same without signal for the resting voltage
D1 a d1 DN
D2 d1 d2 DN
D3 d2 d3 DN
R11 d3 0 20k
X2 d3 q LOWPASS
DR1 vb r1 DN
DR2 r1 r2 DN
DR3 r2 r3 DN
RR1 r3 0 20k
X3 r3 rest LOWPASS
* delay chip
BX x 0 V=(V(q)-V(rest))/(1+((V(q)-V(rest))/1.9)^4)^0.25
RS x x1 50
T1 x1 0 y 0 Z0=50 TD={delay}
RL y 0 50
EY z 0 y 0 2
X4 z wet LOWPASS
* mixer, takes the treble back
R10 a s 150k
C11 wet w 50n
R22 w s 150k
C12 s k 1n
R23 k b 15k
C13 s b 20p
R24 s b 150k
X5 vb s b vcc 0 TL062
C14 b out 330n
R25 out 0 47k
* regeneration
C16 out g 5n
R8 g m {regeneration}
.subckt LOWPASS in out
R1 in a 15k
C1 a 0 820p
R2 a b 47k
C2 b out 820p
R3 b c 47k
C3 c 0 82p
E1 out 0 c 0 1
.ends
{models}
"""

SIMPLE = opamp("TL062", 1e6, 1e9, 1.5) + "\n.model DN D(IS=2.52n N=1.752 CJO=0 M=0)"
FULL = opamp("TL062", 1e6, 3.5e6, 1.5) + "\n.model DN D(IS=2.52n N=1.752 RS=0.568 CJO=4p M=0.4 TT=20n)"


def build(models, source, delay, regeneration):
    return NETLIST.format(source=source, models=models, delay=repr(delay * (1 + 0.5 / 256)),
                          regeneration=ohms(4.7e3 + 500e3 * audio_taper(1 - regeneration)))


CASES = {
    "guitar": (0.12, dict(source=pluck(196.0, 0.15, 6), delay=0.0015, regeneration=0.6)),
    "full": (0.12, dict(source=pluck(110.0, 0.10, 5), delay=0.0007, regeneration=1.0)),
    "hot": (0.10, dict(source=pluck(329.6, 0.60, 5), delay=0.0035, regeneration=0.5)),
    "quiet": (0.10, dict(source=pluck(659.3, 0.004, 5), delay=0.0004, regeneration=0.8)),
    "bass": (0.15, dict(source=pluck(41.2, 0.50, 4), delay=0.0025, regeneration=0.0)),
}

create("turbina", CASES, build, SIMPLE, FULL)
