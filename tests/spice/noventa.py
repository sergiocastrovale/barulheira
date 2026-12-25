"""SPICE reference for Noventa: an MXR Phase 90, with the script logo or the block logo.

All voltages count from the 5 V that the pedal makes for itself, so the battery is at 4 V and ground at -5 V. The oscillator
is part of the simulation. It starts from its point of balance, which it leaves because of a push of 5 ms at the start.
"""

from reference import audio_taper, create, ohms, opamp, pluck

NETLIST = """noventa
{source}
Vcc vcc 0 4
Vee vee 0 -5
* input
R1 in a 10k
C1 a p 10n
R2 p 0 470k
X1 p dry dry vcc vee UA741
* four stages
R7 dry m1 10k
R11 m1 s1 10k
C2 dry p1 47n
R3 p1 0 22k
X2 p1 m1 s1 vcc vee UA741
R8 s1 m2 10k
R12 m2 s2 10k
C3 s1 p2 47n
R4 p2 0 22k
X3 p2 m2 s2 vcc vee UA741
R9 s2 m3 10k
R13 m3 s3 10k
C4 s2 p3 47n
R5 p3 0 22k
X4 p3 m3 s3 vcc vee UA741
R10 s3 m4 10k
R14 m4 wet 10k
C5 s3 p4 47n
R6 p4 0 22k
X5 p4 m4 wet vcc vee UA741
R15 wet m2 {feedback}
{channels}
* mixer
R27 dry b 150k
R24 wet b 150k
R26 b c 150k
Q5 c b 0 Q
R28 c vee 56k
C9 c w 47n
R29 w 0 150k
R30 w out 10k
Rnext out 0 1meg
* oscillator
Vpush push 0 PULSE(0 1 0 1u 1u 5m 1000)
R23 push op 150k
R25 op lfo 470k
R19 t om 150k
C8 om lfo 10n
R20 lfo t {speed}
C7 t vee 15u
X6 op om lfo vcc vee UA741
R18 t g 3.9meg
R17 g trim 1meg
C10 g 0 47n
Rt1 0 trim {trim_top}
Rt2 trim vee {trim_bottom}
{models}
"""

# 2N5952 as measured by Eichas et al.: 0.91 mA per square volt, closes around -2.7 V, and does so gradually.
CHANNEL = "Bq{n} p{n} 0 I={beta}*((F(V(g)-({vth})))^2-(F(V(g)-V(p{n})-({vth})))^2)"
CURVE = ".func F(x) {{0.155*ln(1+exp(x/0.155))}}"

SIMPLE = opamp("UA741", 1e6, 1e9, 1.46) + "\n.model Q PNP(IS=1.41e-15 BF=100 BR=5 VAF=18.7)"
FULL = opamp("UA741", 1e6, 0.5e6, 1.46) + "\n.model Q PNP(IS=1.41e-15 BF=100 BR=5 VAF=18.7 RB=10 RC=2.5 IKF=0.08 CJC=9.7p CJE=8p TF=240p)" + "".join(
    f"\nCd{n} g p{n} 2p\nCs{n} g 0 2p" for n in range(1, 5))


def build(models, source, speed, feedback):
    trimmer, wiper = 250e3, 0.337
    channels = "\n".join(CHANNEL.format(n=n, beta="0.91e-3", vth="-2.7") for n in range(1, 5))
    return NETLIST.format(source=source, models=models, channels=CURVE.format() + "\n" + channels, feedback="22k" if feedback else "1e12",
                          speed=ohms(4.7e3 + 500e3 * audio_taper(1 - speed)),
                          trim_top=ohms(trimmer * (1 - wiper)), trim_bottom=ohms(trimmer * wiper))


CASES = {
    "slow": (0.4, dict(source=pluck(196.0, 0.25, 4), speed=0.2, feedback=False)),
    "middle": (0.4, dict(source=pluck(110.0, 0.20, 3), speed=0.6, feedback=False)),
    "fast": (0.4, dict(source=pluck(329.6, 0.25, 4), speed=1.0, feedback=False)),
    "quiet": (0.3, dict(source=pluck(196.0, 0.002, 4), speed=0.8, feedback=False)),
    "loud": (0.3, dict(source=pluck(146.8, 1.00, 4), speed=0.8, feedback=False)),
    "block": (0.4, dict(source=pluck(196.0, 0.25, 4), speed=0.7, feedback=True)),
    "block_loud": (0.3, dict(source=pluck(110.0, 1.00, 4), speed=0.9, feedback=True)),
}

if __name__ == "__main__":
    create("noventa", CASES, build, SIMPLE, FULL)
