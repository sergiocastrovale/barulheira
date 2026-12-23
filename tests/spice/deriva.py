"""Creates the SPICE reference that the Deriva circuit model is tested against. See reference.py.

DEPTH is at zero, so the clock stands still and the delay chip is a transmission line.
"""

from reference import audio_taper, create, ohms, pluck

# PedalPCB Low Tide, a clone of the Fairfield Shallow Water.
NETLIST = """Deriva
{source}
VCC vcc 0 8.6
* input
C1 in a1 47n
R2 a1 g1 100k
R5 g1 0 2meg
J1 d1 g1 s1 K208
R4 vcc d1 10k
R3 s1 0 2.2k
C19 s1 s2 22u
R52 s2 0 1k
Ee e 0 d1 0 1
Ed dry 0 d1 0 0.3529412
* filter and chip
C2 e b1 100n
R8 b1 b2 100k
C3 b2 0 1n
R9 b2 b4 12k
R10 b2 b3 68k
C4 b3 b4 220p
E4 b4 0 0 b3 1e6
R11 b4 b5 16k
C23 b5 0 1n
Bx x 0 V=V(b5)/(1+(V(b5)/0.7)^4)^0.25
RS x x1 50
T1 x1 0 y 0 Z0=50 TD={delay}
RL y 0 50
By z 0 V=(2*V(y))/(1+(2*V(y)/0.7)^4)^0.25
RZ z c1 5k
C26 c1 0 1n
C25 c1 c2 1u
R57 c2 c3 10k
R24 c3 0 10k
* level of the guitar
C18 e e1 10n
RG1 e1 e2 {gate_top}
RG2 e2 0 {gate_bottom}
R51 e2 e3 470k
C17 e3 e4 100n
C15 e2 e4 1n
RB e4 0 240k
Bu u 0 V=V(e4)/(1+V(e4)^4)^0.25
Eu w 0 0 u 1
C14 u h1 100n
R66 h1 0 10k
D2 h1 h3 BAT
C12 w h2 100n
R47 h2 0 10k
D1 h2 h3 BAT
R44 h3 h4 4.7k
C11 h4 0 1u
R45 h4 0 100k
Bc k1 0 V=min(max(1+214.892*V(h4),0),7.1)
RK k1 k2 1k
CK k2 0 49.7359n
* the two amplifiers
Bi amps 0 V=((V(k2)-1.25)+sqrt((V(k2)-1.25)^2+4e-4))*0.5/4.4k
B1 0 m1 I=V(amps)*((V(c3)-V(m1)/11)/0.331)/(1+((V(c3)-V(m1)/11)/0.331)^4)^0.25
C9 m1 o 1n
Rm m1 0 1e13
B2 0 o2 I=V(amps)*((V(m1)-V(o2))/11/0.389)/(1+((V(m1)-V(o2))/11/0.389)^4)^0.25
C24 o2 0 4.7n
Ro o2 0 1e13
Eo o 0 o2 0 1
* mixer and output
C8 o p1 1u
C7 dry p2 1u
RM1 p1 p3 {mix_top}
RM2 p3 p2 {mix_bottom}
RV1 p3 g2 {volume_top}
RV2 g2 0 {volume_bottom}
R16 g2 0 100k
J4 d2 g2 s4 K201
R14 s4 0 1k
R15 vcc d2 16k
Ef f 0 d2 0 1
C6 f out 100n
R19 out 0 220k
{models}
"""

SIMPLE = """
.model K208 NJF(BETA=1.2m VTO=-1.3 LAMBDA=0 IS=1e-18)
.model K201 NJF(BETA=0.94m VTO=-0.8 LAMBDA=0 IS=1e-18)
.model BAT D(IS=2e-8 N=1.05)"""
FULL = """
.model K208 NJF(BETA=1.2m VTO=-1.3 LAMBDA=5m IS=1e-15 CGD=2.6p CGS=8p PB=0.75)
.model K201 NJF(BETA=0.94m VTO=-0.8 LAMBDA=4m IS=3e-14 CGD=1.6p CGS=2.25p PB=1)
.model BAT D(IS=2e-8 N=1.05 RS=2 CJO=20p VJ=0.4)"""

CLOCK = 1 / (100e3 * 252e-12) + (5 * 1.8 / 5.1 - 1) / 4 / (10e3 * 252e-12)


def build(models, source, lpg, mix, volume):
    gate, level = audio_taper(lpg), audio_taper(volume)
    return NETLIST.format(source=source, models=models, delay=512 / CLOCK,
                          gate_top=ohms(100e3 * (1 - gate)), gate_bottom=ohms(100e3 * gate), mix_top=ohms(100e3 * (1 - mix)),
                          mix_bottom=ohms(100e3 * mix), volume_top=ohms(100e3 * (1 - level)), volume_bottom=ohms(100e3 * level))


CASES = {
    "dry": (0.15, dict(source=pluck(196.0, 0.20, 6), lpg=0.0, mix=0.0, volume=0.5)),
    "wet": (0.20, dict(source=pluck(196.0, 0.15, 5), lpg=1.0, mix=1.0, volume=0.5)),
    "gate": (0.25, dict(source=pluck(110.0, 0.10, 12), lpg=0.45, mix=1.0, volume=0.6)),
    "loud": (0.15, dict(source=pluck(82.4, 0.60, 5), lpg=0.7, mix=0.5, volume=1.0)),
}

create("deriva", CASES, build, SIMPLE, FULL, method="gear")
