"""SPICE reference for Pedrinha: an Electro-Harmonix Small Stone, issue J.

The oscillator is part of the simulation. A switch holds its capacitor for the first microsecond at the voltage that gives 40 uA
for each stage, and it rises from there. The sound gets the supply that the full circuit has on average behind its 470 ohms. That of
the oscillator moves, because it decides how far the sweep goes: Iaudio stands for what the rest of the pedal takes.
"""

from reference import audio_taper, create, ohms, pluck

STAGE = """R{k}a {i} m{k} {r}
R{k}b m{k} vbias 1k
R{k}c m{k} s{k} 27k
Cs{k} {i} c{k} 6.8n
B{k} c{k} 0 I=i(Vl{k})*tanh((V(m{k})-V(vbias))/0.0517)
Vl{k} line l{k} 0
Dl{k} l{k} 0 DS
Qa{k} vcc c{k} d{k} QA
Qb{k} vcc d{k} s{k} QA
"""

NETLIST = """pedrinha
{source}
Vcc vcc 0 7.45
Vbias vbias 0 2.98
* input
R4 in a 100k
C2 a b 6.8n
R5 b vbias 470k
Q1 q1c b q1e QN
R6 vcc q1c 10k
Q2 x q1c vcc QP
R7 q1e 0 4.7k
R42 q1e x 4.7k
C3 x s0 10u
{stages}
* output
R8 x mix 30k
R13 s4 mix 27k
C7 mix out 0.1u
R14 out 0 470k
Rnext out 0 1meg
* color
R11 s4 g 3.3k
R12 g 0 4.7k
R10 g h 27k
C6 h pole 0.1u
R9 pole a 270k
Rcolor1 pole {color1} 1
* oscillator
Vbat bat 0 9
Rs bat vosc 470
Iaudio vosc 0 {audio}
Bfour vosc 0 I=2*(i(Vl1)+i(Vl2)+i(Vl3)+i(Vl4)+i(Vi))
R15 vosc e 4.7k
R16 e r16 22k
R17 e p 15k
Rcolor2 p {color2} 1m
Q4 q3b n3 e QP
Q3 p q3b e QP
R18 p n3 1k
R20 n3 r20 1.8k
C10 r20 0 0.1u
R19 q3b 0 27k
R22 vosc div 27k
R23 div 0 7.5k
R21 div ia {rate}
Vi ia ib 0
Di ib 0 DS
B5 0 cap I=i(Vi)*tanh((V(n3)-V(q3b))/0.0517)
C12 cap 0 33u
Q5 n3 cap q5e QN
Q6 n3 q5e q6e QN
R24 q6e line 100
Cx1 n3 0 1n
Cx2 q3b 0 1n
Cx3 e 0 1n
Vctl ctl 0 PWL(0 1 1u 1 1.1u 0)
Vhold hold 0 {start}
S1 hold cap ctl 0 SW
.model SW SW(VT=0.5 VH=0 RON=1 ROFF=1e12)
.nodeset v(n3)=6.5 v(q3b)=5.5
.model DS D(IS=5e-15)
{models}
"""

SIMPLE = ".model QN NPN(IS=5.9e-15 BF=400 BR=2 VAF=62)\n.model QP PNP(IS=6.7e-15 BF=250 BR=5 VAF=45)\n.model QA NPN(IS=5e-15 BF=200)"
FULL = (".model QN NPN(IS=5.9e-15 BF=700 BR=2 VAF=62 IKF=14m ISE=5.9e-15 NE=1.6 RB=10 CJC=4p CJE=4p TF=0.4n)\n"
        ".model QP PNP(IS=6.7e-15 BF=250 BR=5 VAF=45 IKF=20m RB=10 CJC=5p CJE=6p TF=0.4n)\n.model QA NPN(IS=5e-15 BF=200 CJC=3p CJE=3p TF=0.5n)")

AUDIO = 2.0e-3


def build(models, source, rate, color, start=1.68874):
    stages = "".join(STAGE.format(k=k, i=f"s{k - 1}", r="30k" if k == 1 else "27k") for k in range(1, 5)) + "R31 s1 0 10k\nR33 s2 0 10k\nR39 s3 0 10k"
    return NETLIST.format(source=source, models=models, stages=stages, color1="a" if color else 0, color2="r20" if color else "r16",
                          rate=ohms(1e6 * audio_taper(1 - rate)), start=start, audio=AUDIO)


CASES = {
    "slow": (0.4, dict(source=pluck(196.0, 0.25, 4), rate=0.3, color=False)),
    "middle": (0.4, dict(source=pluck(110.0, 0.20, 3), rate=0.6, color=False)),
    "fast": (0.4, dict(source=pluck(329.6, 0.25, 4), rate=0.9, color=False)),
    "loud": (0.3, dict(source=pluck(146.8, 1.00, 4), rate=0.8, color=False)),
    "color": (0.4, dict(source=pluck(196.0, 0.25, 4), rate=0.7, color=True)),
    "quiet": (0.3, dict(source=pluck(110.0, 0.002, 4), rate=0.8, color=True)),
}

if __name__ == "__main__":
    create("pedrinha", CASES, build, SIMPLE, FULL)
