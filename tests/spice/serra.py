"""Creates the SPICE reference that the Serra circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, opamp, pluck, s_taper

# Boss HM-2 from the factory drawing, checked against the trace by Aion FX ("Graviton"). Part numbers as in the drawing. The
# flip-flop is left out. The two FET switches that are on stay as the resistance of their channel.
NETLIST = """Serra
{source}
VCC vcc 0 9
VB vb 0 4.5
* input buffer
R1 in a1 10k
C1 a1 g1 47n
R8 g1 vb 1meg
J1 vcc g1 s1 K30
R7 s1 0 10k
C4 s1 d4 1u
R11 d4 vb 1meg
XQ4 d4 s4 FET
R15 s4 vb 1meg
C6 s4 b6a 47n
* booster
R10 vcc vf 1k
C5 vf 0 47u
R19 b6a b6 22k
R21 b6 0 100k
R16 c6 b6 470k
C10 c6 b6 100p
R17 vf c6 10k
Q6 c6 b6 e6 C2240
R18 e6 0 22
R49 c6 v1 150
C31 v1 v2 10u
RDA v2 0 {dist_load}
* second booster
C11 c6 b7a 47n
R22 b7a b7 22k
R26 vf b7 100k
R28 vf e7 120
Q7 c7 b7 e7 A970
R29 c7 b7 470k
C14 c7 b7 100p
R27 c7 0 10k
R25 vcc c7 68k
* clipping amplifier
X1b c7 m1 o1 vcc 0 M5218
R20 m1 o1 220k
C9 m1 o1 100p
D3 m1 o1 DN
D5 o1 x45 DN
D4 x45 m1 DN
C22 m1 l1 47n
R42 l1 l2 47k
RDB l2 0 {dist_leg}
* gate and clipper
C12 o1 h1 1u
R23 h1 h2 10k
D6 h2 h3 DG
D7 h3 h2 DG
R30 h3 h4 10k
D8 h4 0 DN
D9 0 h4 DN
C16 h4 0 1n
C15 h4 p1 1u
R24 p1 vb 68k
X1a p1 o2 o2 vcc 0 M5218
* colour mix
R54 o2 pt 3.3k
X3a pt mt o3 vcc 0 M5218
R52 mt o3 3.3k
C33 mt o3 470p
RLA pt wl {low_cut}
RLB wl mt {low_boost}
RHA pt wh {high_cut}
RHB wh mt {high_boost}
C35 wl g3 1.5u
C30 g3 g3p 68n
R51 g3p vb 100k
R47 g3 g3o 330
X3b g3p g3o g3o vcc 0 M5218
C28 wh g2 0.15u
C27 g2 g2p 6.8n
R43 g2p vb 82k
R41 g2 g2o 330
X2a g2p g2o g2o vcc 0 M5218
C29 wh g4 0.1u
C26 g4 g4p 4.7n
R44 g4p vb 100k
R45 g4 g4o 330
X2b g4p g4o g4o vcc 0 M5218
* level and output buffer
C34 o3 k1 10u
R53 k1 k2 10k
RVA k2 k3 {level_top}
RVB k3 0 {level_bottom}
C32 k3 d10 1u
R60 d10 vb 1meg
XQ10 d10 s10 FET
R48 s10 vb 1meg
C7 s10 b3 47n
R12 b3 vb 470k
Q3 vcc b3 e3 C2240
R13 e3 0 10k
R4 e3 o4 1k
C3 o4 out 1u
R3 out 0 100k
{models}
"""

# M5218: 7 MHz and 3 V/us. Its data sheet has a curve of the output range: at +-4.5 V it ends 0.55 V below the positive supply
# and 1.3 V above the negative one. The clamping diodes need 0.69 V themselves.
CHIP = opamp("M5218", 7e6, 3e6, 1.24, 1.99)
FET = """
.subckt FET s d
R s d 300
.ends"""
REAL_FET = """
.subckt FET s d
J d s s K30
.ends"""

SIMPLE = CHIP + FET + """
.model K30 NJF(BETA=0.89m VTO=-1.5)
.model C2240 NPN(IS=2e-14 BF=300 VAF=100)
.model A970 PNP(IS=2e-14 BF=300 VAF=100)
.model DG D(IS=0.3u N=1.5)
.model DN D(IS=2.52n N=1.752)"""
FULL = CHIP + REAL_FET + """
.model K30 NJF(BETA=0.89m VTO=-1.5 LAMBDA=5m CGD=3p CGS=5p)
.model C2240 NPN(IS=2e-14 BF=300 VAF=100 IKF=0.1 RB=40 CJC=3p CJE=8p TF=1n)
.model A970 PNP(IS=2e-14 BF=300 VAF=100 IKF=0.1 RB=40 CJC=4p CJE=8p TF=1n)
.model DG D(IS=0.3u N=1.5 RS=20 CJO=1p)
.model DN D(IS=2.52n N=1.752 RS=0.568 CJO=4p M=0.4 TT=20n)"""


def build(models, source, low, high, level, dist):
    share = audio_taper(dist, 0.08)
    return NETLIST.format(source=source, models=models, dist_load=ohms(250e3 * share), dist_leg=ohms(250e3 * (1 - share)),
                          low_cut=ohms(10e3 * s_taper(low)), low_boost=ohms(10e3 * (1 - s_taper(low))),
                          high_cut=ohms(10e3 * s_taper(high)), high_boost=ohms(10e3 * (1 - s_taper(high))),
                          level_top=ohms(10e3 * (1 - audio_taper(level))), level_bottom=ohms(10e3 * audio_taper(level)))


CASES = {
    "guitar": (0.12, dict(source=pluck(196.0, 0.25, 6), low=0.5, high=0.5, level=0.6, dist=0.5)),
    "full": (0.12, dict(source=pluck(82.4, 0.5, 5), low=1.0, high=1.0, level=1.0, dist=1.0)),
    "low": (0.10, dict(source=pluck(329.6, 0.10, 5), low=0.3, high=0.7, level=0.7, dist=0.0)),
    "quiet": (0.10, dict(source=pluck(110.0, 0.0003, 5), low=0.7, high=0.2, level=0.5, dist=0.8)),
    "bass": (0.15, dict(source=pluck(41.2, 0.4, 4), low=0.8, high=0.0, level=0.6, dist=0.3)),
}

if __name__ == "__main__":
    create("serra", CASES, build, SIMPLE, FULL)
