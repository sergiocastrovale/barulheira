"""Creates the SPICE reference that the Fado circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, opamp, pluck

# Boss BD-2, from the factory drawing (assembly 70567645), with its part numbers. The electronic bypass
# switch and the buffers after it are left out: they pass the signal unchanged. "out" is what they get,
# without its resting voltage.
NETLIST = """Fado
{source}
VCC vcc 0 8
VB vb 0 4
* input buffer
R18 in a1 10k
C14 a1 a2 47n
R15 a2 vb 1meg
J3 vcc a2 a3 K184
R19 a3 0 10k
C15 a3 a4 10u
R17 a4 vb 100k
R22 a4 vb 100k
C16 a4 b1 100n
R23 b1 vb 220k
* first discrete amplifier
R28 vcc b2 2.2k
J10 b2 b1 b3 K184
J11 vcc b4 b3 K184
R30 b3 0 4.7k
Q9 b5 b2 vcc A1335
C21 b2 b5 47p
R32 b5 0 2.2k
C23 b4 b5 47p
R29 b4 b6 22k
RGA b6 b5 {gain}
R31 b4 b7 1.5k
C22 b7 0 150n
* fixed tone stack
C26 b5 c1 220p
R37 c1 c2 330k
R36 b5 c3 100k
C34 c3 c2 100n
C35 c3 c4 47n
R50 c2 c4 1meg
R51 c4 0 15k
* diodes
D7 c2 c5 DN
D8 c5 0 DN
D9 0 c6 DN
D10 c6 c2 DN
C27 c2 d1 2.2n
R35 d1 vb 1meg
* second discrete amplifier
R33 vcc d2 2.2k
J14 d2 d1 d3 K184
J13 vcc d4 d3 K184
R38 d3 0 4.7k
Q12 d5 d2 vcc A1335
C20 d2 d5 100p
R25 d5 0 2.2k
C25 d4 d5 100p
R27 d4 d6 33k
RGB d6 d5 {gain}
R34 d4 d7 2.2k
C24 d7 0 1u
* tone and level
R26 d5 e1 5.6k
C17 d5 e1 6.8n
C19 e1 0 5.6n
C100 e1 e2 18n
RTA e2 e3 {tone_top}
RTB e3 e4 {tone_bottom}
C101 e4 0 18n
RLA e3 e5 {level_top}
RLB e5 0 {level_bottom}
* bass lift
C10 e5 f1 47n
R13 f1 vb 470k
D1 f1 f2 DN
D3 f2 f1 DN
X1 f1 f2 f3 vcc 0 M5218
R9 f2 f3 6.8k
C8 f2 f3 2.2n
C9 f2 f4 56n
R21 f4 f5 1.2k
C16B f4 f6 56n
R10 f6 vb 470k
Q7 vcc f6 f5 C2459
R20 f5 0 10k
C7 f3 g1 10u
R11 g1 vb 33.3k
Eout out 0 g1 vb 1
{models}
"""

M5218 = opamp("M5218", 7e6, 2.2e6, 1.7)
SIMPLE = M5218 + """
.model K184 NJF(BETA=13.6m VTO=-0.55 LAMBDA=0 IS=1e-15)
.model A1335 PNP(IS=2e-14 BF=300 VAF=100 BR=4)
.model C2459 NPN(IS=2e-14 BF=300)
.model DN D(IS=2.52n N=1.752)"""
FULL = M5218 + """
.model K184 NJF(BETA=13.6m VTO=-0.55 LAMBDA=4m IS=1e-15 CGD=5p CGS=13p PB=0.75)
.model A1335 PNP(IS=2e-14 BF=300 VAF=100 BR=4 IKF=0.1 RB=50 RC=2 CJC=9p MJC=0.33 CJE=12p MJE=0.33 TF=1n TR=50n)
.model C2459 NPN(IS=2e-14 BF=300 VAF=100 IKF=0.1 RB=50 CJC=5p CJE=8p TF=1n)
.model DN D(IS=2.52n N=1.752 RS=0.568 CJO=2p M=0.4 TT=6n)"""


def build(models, source, gain, tone, level):
    return NETLIST.format(source=source, models=models, gain=ohms(250e3 * audio_taper(gain)),
                          tone_top=ohms(10e3 * (1 - tone)), tone_bottom=ohms(10e3 * tone),
                          level_top=ohms(100e3 * (1 - audio_taper(level))), level_bottom=ohms(100e3 * audio_taper(level)))


CASES = {
    "guitar": (0.12, dict(source=pluck(196.0, 0.25, 6), gain=0.5, tone=0.5, level=0.5)),
    "full": (0.12, dict(source=pluck(82.4, 0.5, 5), gain=1.0, tone=1.0, level=0.7)),
    "clean": (0.10, dict(source=pluck(329.6, 0.15, 5), gain=0.0, tone=0.7, level=0.5)),
    "quiet": (0.10, dict(source=pluck(110.0, 0.004, 5), gain=0.8, tone=0.3, level=0.5)),
    "bass": (0.15, dict(source=pluck(41.2, 0.4, 4), gain=0.6, tone=0.0, level=1.0)),
}

# With the trapezoidal rule ngspice gives up when an amplifier hits the supply.
create("fado", CASES, build, SIMPLE, FULL, method="gear")
