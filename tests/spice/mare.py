"""SPICE reference for Mare: a Boss CH-1 as Boss drew it in the service notes of April 1989.

The sound is compared with the clock standing still, so the delay chip is a transmission line. A real chip holds every sample
until the next one, which adds half a sample of delay. The case "alone" has a plug in the second output, so the first one only
has the effect. The case "sweep" is about the oscillator: its output is the voltage between R20 and R19, which sets the clock.
R46 is where the board has it, between the pot and the capacitors. coro_clock.py is about the clock itself.
"""

from reference import audio_taper, create, ohms, opamp, pluck

SOUND = """mare
{source}
VCC vcc 0 9
VB vb 0 4.5
* input buffer
R1 in a 1k
C1 a b 47n
R2 b vb 1meg
X1 b e1 e1 vcc 0 M5218
* treble boost, with two Zener diodes
C32 e1 f 0.47u
R3 f m 47k
C31 f g 6.8n
R4 g m 10k
R5 m dry 47k
C30 m dry 100p
BZ m dry I=1e-3*V(m,dry)/2.72*abs(V(m,dry)/2.72)^8
X2 vb m dry vcc 0 M5218
* filter, and the same without signal for the resting voltage
C29 dry h 33n
R10 h vb 100k
X3 h e2 vcc LOWPASS
Rr vb hr 100k
X4 hr rest vcc LOWPASS
* delay chip on 8 V, behind R13 and R14
Bc c 0 V=(V(e2)-V(rest))*100/104.7
Bu u 0 V=V(c)*(1+0.036*V(c))
Bx x 0 V=0.923*V(u)/(1+(V(u)/1.146)^8)^0.125
RS x x1 50
T1 x1 0 y 0 Z0=50 TD={delay} REL=1e6 ABS=1e6
RL y 0 50
EY z 0 y 0 2
* filter, equalizer and level
C21 z i 33n
R38 i vb 330k
X5 i e3 vcc LOWPASS
R59 e3 j {equalizer}
C35 j 0 1.2n
C39 j k 33n
R55 k vb 1meg
X6 k w w vcc 0 M5218
RVE w w1 {level}
* mixer, takes the treble back
C40 w1 w2 10u
R49 w2 vb 1meg
R50 w2 s 39.3k
Bd d1 0 V={plain}
C28 d1 d2 10u
R52 d2 vb 1meg
R53 d2 s 47.3k
R56 s mix 47k
C37 s mix 100p
C38 s n 6.8n
R57 n mix 10k
X7 vb s mix vcc 0 M5218
C36 mix out 1u
R54 out 0 100k
.subckt LOWPASS in e vcc
R1 in a 10k
C1 a 0 470p
R2 a b 10k
C2 b e 1.8n
R3 b c 10k
C3 c 0 220p
Q1 vcc c e Q
R4 e 0 10k
.ends
{models}
"""

SWEEP = """mare sweep
Vin in 0 PULSE(4.5 4.4 0 1u 1u 5m 1000)
VCC vcc 0 9
VC chip 0 8
VH half 0 4.5
R45 t p 33k
R43 q p 47k
X1 p in q vcc 0 M5223
R46 q m {rate}
C26 m t 5u
X2 half m t vcc 0 M5223
R4a t d {depth_top}
R4b d half {depth_bottom}
R18 d b 220k
C9 b 0 10n
Q5 chip b e Q
R20 e out 4.7k
R19 out 0 4.7k
{models}
"""


def ends(slew):
    """An M5223 that stays 1.3 V below the supply and 0.65 V above ground, however little pushes it there. That is where the
    triangle turns."""
    return opamp("M5223", 1e6, slew, 1.2964, below=0.6464).replace("D(IS=8e-16)", "D(IS=8e-16 N=0.005)")


SIMPLE = opamp("M5218", 7e6, 1e9, 1.71) + "\n" + ends(1e9) + "\n.model Q NPN(IS=2e-14 BF=300 BR=1 VAF=100)"
FULL = opamp("M5218", 7e6, 2.2e6, 1.71) + "\n" + ends(0.6e6) + "\n.model Q NPN(IS=2e-14 BF=300 BR=1 VAF=100 RB=50 RC=1 CJE=8p CJC=3.5p TF=0.6n)"


def build(models, source=None, delay=0.0, level=0.5, equalizer=0.5, alone=False, rate=None, depth=None):
    if source is None:
        return SWEEP.format(models=models, rate=ohms(15e3 + 250e3 * audio_taper(1 - rate)),
                            depth_top=ohms(100e3 * (1 - depth)), depth_bottom=ohms(100e3 * depth))
    return SOUND.format(source=source, models=models, delay=repr(delay * (1 + 0.5 / 512)), plain="4.5" if alone else "V(dry)",
                        equalizer=ohms(1e3 + 250e3 * audio_taper(1 - equalizer)), level=ohms(1 + 250e3 * audio_taper(1 - level)))


CASES = {
    "middle": (0.20, dict(source=pluck(196.0, 0.20, 5), delay=0.00455)),
    "bright": (0.15, dict(source=pluck(110.0, 0.30, 5), delay=0.0032, level=1.0, equalizer=1.0)),
    "alone": (0.15, dict(source=pluck(659.3, 0.20, 5), delay=0.0057, level=0.7, equalizer=0.0, alone=True)),
    "quiet": (0.15, dict(source=pluck(329.6, 0.002, 5), delay=0.0040, level=0.0)),
    "loud": (0.15, dict(source=pluck(146.8, 1.00, 5), delay=0.0050, level=0.8, equalizer=0.7)),
    "sweep": (0.80, dict(rate=0.9, depth=1.0)),
}

if __name__ == "__main__":
    create("mare", CASES, build, SIMPLE, FULL)
