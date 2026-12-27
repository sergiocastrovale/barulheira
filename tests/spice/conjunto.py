"""SPICE reference for Conjunto: the Boss CE-1, after the service notes of 10 December 1976, board ET-10D.

The sound is compared with the clock standing still, so the delay chip is a transmission line. A real chip holds every sample
until the next one, which adds half a sample of delay. The cases "chorus" and "vibrato" are about the two oscillators: their
output is the voltage across C22, which sets the clock. conjunto_clock.py is about the clock itself.
"""

from reference import audio_taper, create, ohms, opamp, pluck

SOUND = """conjunto
{source}
VA pa 0 13
VB na 0 -13
VC pb 0 14
VD nb 0 -14
R99 in g1 {pickup_ohms}
L99 g1 plug {pickup_henries}
C99 in plug 470p
R98 in plug 125k
{input}
Rva t w {level_top}
Rvb w 0 {level_bottom}
R8 w p 10k
C06 p 0 100p
X1 p m o pa na TA7504
R11 m o 470k
R12 m l 10k
C07 l 0 0.47u
* filter, and the same without signal for the resting voltage
X2 o e2 nb pb BEFORE
X3 0 e3 nb pb BEFORE
* delay chip
Bu u 0 V=V(e2)-V(e3)
Bx x 0 V={loss}*V(u)/(1+(V(u)/{limit})^4)^0.25
RS x x1 50
T1 x1 0 y 0 Z0=50 TD={delay} REL=1e6 ABS=1e6
RL y 0 50
EY z 0 y 0 2
* filter behind it
Vz f z -6
Q7 0 f e7 QN
R40 e7 nb 10k
R41 e7 a 22k
C26 a 0 4.7n
R42 a b 6.8k
C28 b e10 1n
R43 b c 15k
C29 c e10 1n
R44 c d 15k
C27 d 0 470p
Q10 0 d e10 QN
R46 e10 nb 10k
C30 e10 h 0.47u
R48 h i 2.2k
R50 i 0 100k
R90 i j 2.2k
Rq13 j second {effect}
R54 second 0 4.7k
* straight on
R47 o k 12k
C31 k q 0.47u
R49 q 0 1.5k
R52 q first 3.3k
R51 first 0 4.7k
R53 q r 3.3k
Rq11 r second {normal}
Rjack first second {jack}
Rnext {plugged} 0 1meg
Eout out 0 {plugged} 0 1
.subckt BEFORE in i n p
R13 in a 22k
C08 in a 6.8n
R15 a 0 10k
R14 a b 10k
C12 b e 4.7n
R16 b c 10k
C11 c 0 1n
Q2 p c e QN
R18 e n 10k
C14 e i 100n
R21 i 0 100k
.ends
{models}
"""

HIGH = """R01 plug 0 4.7k
C02 plug i1 1u
R02 i1 b1 1.5k
C01 b1 0 1n
R03 b1 0 56k
R06 b1 c1 330k
Q1 c1 b1 e1 QN
R05 e1 0 680
R07 pa c1 10k
C03 c1 t 1u
R04 t 0 100k"""

SWEEP = """conjunto sweep
Vin in 0 0
VA pa 0 13
VB na 0 -13
VC pb 0 14
{oscillator}
R79 k t 4.7k
R78 pb t 8.2k
Rva t w {depth_top}
Rvb w u {depth_bottom}
R63 u 0 4.7k
Rs {tap} s 1
R35 s out 1k
C22 out 0 1u
D5 0 out DS
* what the clock generator pushes back
Bc 0 out I={charge}*max(0,{whole}-V(out))/(22.59u*ln((max(V(out),-0.8)+13.52)/12)+1.09u)
{models}
"""

CHORUS = """* a comparator with hysteresis, and an integrator
Bj j 0 V={rail}*tanh(1e4*V(p))
R81 p j 220k
R80 p k 180k
Cp p 0 10p
R82 j a 100k
Rvc a b {intensity_top}
Rvd b c {intensity_bottom}
R65 c 0 1.5k
R57 b m 100k
C43 m k 82n ic=0
Gk 0 kk 0 m 1
Rk kk 0 1meg
Ek k 0 kk 0 1
.ic v(k)=0 v(m)=0 v(p)=-0.1"""

VIBRATO = """R77 k a 2.2k
R89 a b 220k
Rr a b {rate}
C34 b 0 10u ic=0.05
D6 b 0 DS
D7 0 b DS
R64 b c 3.9k
C35 c 0 4.7u ic=0
R76 c m 18k
C43 m k 82n
X4 0 m k pa na CA1458
.ic v(b)=0.05 v(c)=0"""


SIMPLE = dict(npn="", silicon="", amp=1e9)
FULL = dict(npn="RB=100 RE=0.5 RC=1 TF=0.6n TR=20n CJE=8p CJC=4p", silicon="RS=0.568 TT=4n CJO=2p", amp=0.5e6)

RAIL, LOSS, LIMIT = 13.4, 0.51, 3.2
CHARGE, WHOLE = "0.497n", 11.29


def build(models, source=None, delay=0.0, level=0.5, high=False, effect=True, stereo=False, guitar=True,
          intensity=None, depth=1.0, rate=None):
    """guitar: plugged straight in, or behind another pedal. stereo: the output is the second jack, which only has the effect."""
    text = """{amp}
{small}
.model QN NPN(IS=2e-14 BF=300 BR=4 VAF=100 {npn})
.model DS D(IS=2.52n N=1.752 {silicon})""".format(amp=opamp("TA7504", 1e6, models["amp"], 1.63), small=opamp("CA1458", 1e6, models["amp"], 1.63), npn=models["npn"], silicon=models["silicon"])
    if source is None:
        chorus = rate is None
        oscillator = (CHORUS if chorus else VIBRATO).format(rail=RAIL, intensity_top=ohms(10e3 * (1 - (intensity or 0))), intensity_bottom=ohms(10e3 * (intensity or 0)),
                                                            rate=ohms(100e3 * audio_taper(1 - (rate or 0))))
        return SWEEP.format(oscillator=oscillator, models=text, tap="t" if chorus else "w", charge=CHARGE, whole=WHOLE,
                            depth_top=ohms(50e3 * (1 - depth)), depth_bottom=ohms(50e3 * depth))
    return SOUND.format(source=source, models=text, loss=LOSS, limit=LIMIT, delay=repr(delay * (1 + 0.5 / 256)),
                        input=HIGH if high else "Rin plug t 1", level_top=ohms(50e3 * (1 - audio_taper(level))), level_bottom=ohms(50e3 * audio_taper(level)),
                        effect=300 if effect else "1g", normal="1g" if effect else 300, jack="1g" if stereo else 1, plugged="second" if stereo else "first",
                        pickup_ohms=5800 if guitar else 1000, pickup_henries=2.2 if guitar else 1e-6)


CASES = {
    "middle": (0.20, dict(source=pluck(196.0, 0.15, 5), delay=0.0030)),
    "mic": (0.15, dict(source=pluck(329.6, 0.010, 5), delay=0.0020, high=True, level=0.6)),
    "loud": (0.15, dict(source=pluck(146.8, 0.60, 5), delay=0.0040, level=1.0, guitar=False)),
    "stereo": (0.15, dict(source=pluck(659.3, 0.20, 5), delay=0.0025, stereo=True)),
    "normal": (0.15, dict(source=pluck(110.0, 0.30, 5), delay=0.0030, effect=False, level=0.7)),
    "chorus": (1.20, dict(intensity=0.6)),
    "vibrato": (1.00, dict(rate=0.7, depth=0.8)),
}

if __name__ == "__main__":
    create("conjunto", CASES, build, SIMPLE, FULL)
