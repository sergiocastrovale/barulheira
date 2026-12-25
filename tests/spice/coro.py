"""SPICE reference for Coro: a Boss CE-2 as Boss drew it.

The sound is compared with the clock standing still, so the delay chip is a transmission line. A real chip holds every sample
until the next one, which adds half a sample of delay. The case "sweep" is about the oscillator: its output is the voltage
between R36 and R37, which sets the clock. coro_clock.py is about the clock itself.
"""

from reference import create, ohms, opamp, pluck

SOUND = """coro
{source}
VCC vcc 0 9
VB vb 0 5.7
* input buffer and treble boost
C1 in a 47n
R1 a b1 1k
R2 b1 vb 470k
Q1 vcc b1 e1 Q
R3 e1 0 10k
C2 e1 f 470n
R4 f m 47k
C3 f g 6.8n
R5 g m 10k
R6 m dry 47k
C4 m dry 100p
X1 vb m dry vcc 0 UPC4558
* filter, and the same without signal for the resting voltage
C5 dry h 33n
R8 h vb 100k
X2 h e2 vcc LOWPASS
Rr vb hr 100k
X3 hr rest vcc LOWPASS
* delay chip
Bu u 0 V=(V(e2)-V(rest))*(1+0.03*(V(e2)-V(rest)))
Bx x 0 V=0.955*V(u)/(1+(V(u)/1.378)^8)^0.125
RS x x1 50
T1 x1 0 y 0 Z0=50 TD={delay} REL=1e6 ABS=1e6
RL y 0 50
EY z 0 y 0 2
* filter and mixer, takes the treble back
C10 z i 33n
R15 i vb 330k
X4 i e3 vcc LOWPASS
C14 e3 w 33n
R20 w vb 1meg
R22 w s 47.3k
R21 dry s 47k
R24 s mix 47k
C16 s mix 100p
C15 s j 6.8n
R23 j mix 10k
X5 vb s mix vcc 0 UPC4558
R25 mix k 470
C17 k out 1u
R26 out 0 100k
.subckt LOWPASS in e vcc
R1 in a 10k
C1 a 0 3.3n
R2 a b 10k
C2 b e 8.2n
R3 b c 10k
C3 c 0 470p
Q1 vcc c e Q
R4 e 0 10k
.ends
{models}
"""

SWEEP = """coro sweep
Vin in 0 PULSE(4.5 4.4 0 1u 1u 5m 1000)
VCC vcc 0 9
VC chip 0 8.9
VH half 0 4.5
R29 t p 33k
R30 q p 47k
X1 p in q vcc 0 TL022
R1a q r {rate_top}
R1b r half {rate_bottom}
R32 r m 1meg
C19 m t 100n
X2 half m t vcc 0 TL022
R2a t d {depth_top}
R2b d half {depth_bottom}
R35 d b 220k
C21 b 0 10n
Q4 chip b e Q
R36 e out 4.7k
R37 out 0 4.7k
{models}
"""

def trigger(slew):
    """A TL022 that stays at 1.2 V from the supply, however little pushes it there. That is where the triangle turns."""
    return opamp("TL022", 0.5e6, slew, 1.1964).replace("D(IS=8e-16)", "D(IS=8e-16 N=0.005)")


SIMPLE = opamp("UPC4558", 3e6, 1e9, 1.71) + "\n" + trigger(1e9) + "\n.model Q NPN(IS=2e-14 BF=300 BR=1 VAF=100)"
FULL = opamp("UPC4558", 3e6, 1e6, 1.71) + "\n" + trigger(0.5e6) + "\n.model Q NPN(IS=2e-14 BF=300 BR=1 VAF=100 RB=50 RC=1 CJE=8p CJC=3.5p TF=0.6n)"


def build(models, source=None, delay=0.0, rate=None, depth=None):
    if source is None:
        return SWEEP.format(models=models, rate_top=ohms(100e3 * (1 - rate)), rate_bottom=ohms(100e3 * rate + 10e3),
                            depth_top=ohms(100e3 * (1 - depth)), depth_bottom=ohms(100e3 * depth))
    return SOUND.format(source=source, models=models, delay=repr(delay * (1 + 0.5 / 512)))


CASES = {
    "middle": (0.20, dict(source=pluck(196.0, 0.20, 5), delay=0.00465)),
    "short": (0.15, dict(source=pluck(110.0, 0.30, 5), delay=0.0035)),
    "long": (0.15, dict(source=pluck(659.3, 0.20, 5), delay=0.0057)),
    "quiet": (0.15, dict(source=pluck(329.6, 0.002, 5), delay=0.0040)),
    "loud": (0.15, dict(source=pluck(146.8, 1.00, 5), delay=0.0050)),
    "sweep": (0.80, dict(rate=0.9, depth=1.0)),
}

if __name__ == "__main__":
    create("coro", CASES, build, SIMPLE, FULL)
