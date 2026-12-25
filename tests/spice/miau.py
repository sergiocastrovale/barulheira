"""Creates the SPICE reference that the Miau circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, opamp, pluck

# Musitronics Mu-Tron III, their drawing of 11/13/75 for units above serial number 02050, with its part numbers. The drawing
# leaves R23 open, "value depends on characteristics of 0805". The 0805 is a light and two cells in one case. Its curve is
# that of Hamamatsu's P873-13, which later parts lists name. See docs/pedals/miau.md.
# Left out: the bypass and the power switch.
NETLIST = """Miau
VCC vp 0 9
VEE vn 0 -9
{source}
* a Stratocaster pickup with its cable and pots
RG1 in g01 5.8k
LG g01 g02 2.2
CG in g02 470p
RG2 in g02 125k
* preamp
RGAIN g02 a0 {gain}
R1 a0 a1 3.3k
C1 a1 a2 4.7u
XA1 a3 a2 sig vp vn OPA
R4 a2 sig 120k
C3 a2 sig 10p
C2 a3 0 .1u
R3 a3 0 120k
* filter
R5 sig b1 4.7k
R9 b1 b2 12k
RPEAK b2 bp {peak}
XA2 b1 b3 hp vp vn OPA
R7 b3 hp 22k
R8 b3 lp 22k
R10 hp b4 220k
BCELL1 hp b4 I=V(hp,b4)*V(light)*1e-4
XA3 0 b4 bp vp vn OPA
C5 b4 bp {farads}
R12 bp b5 220k
BCELL2 bp b5 I=V(bp,b5)*V(light)*1e-4
XA4 0 b5 lp vp vn OPA
C7 b5 lp {farads}
C10 {mode} c1 15u
R25 c1 out 560
RLOAD out 0 1meg
* rectifier
C8 sig d1 2.2u
R14 d1 d2 22k
R24 d1 d2 {down}
R15 d3 0 1meg
XA5 d3 d2 d4 vp vn OPA
D1 d2 d4 D914
D2 d4 d5 D914
R16 d2 d5 1meg
R17 d5 env 330
C9 env 0 4.7u
R18 env vn 47k
* drives the light
R19 vp e1 180k
R20 e1 0 120k
RUP env e2 {up_ohms}
RDOWN e1 e2 {down_ohms}
R21 env e3 120k
R22 e3 e5 120k
XA6 e2 e3 e4 vp vn OPA
DLED e4 e6 LED
VSENSE e6 e5 0
R23 e5 0 {r23}
* the cells: conductance in units of 1e-4 S, its aim, and how it gets there
BL level 0 V=log10(500*(I(VSENSE)+sqrt(I(VSENSE)*I(VSENSE)+1e-12)))
BR aim 0 V=10*10^(-(V(level)<-1 ? 2.462-1.326*(V(level)+1) : 1.302-0.994*V(level)+0.166*V(level)*V(level)))+0.001
CCELL light 0 1
BCELL 0 light I=45.4545*(V(aim)*V(aim)-V(light)*abs(V(light)))
{models}
"""

DIODES = """.model D914 D(IS={is_} N={n} {more})
.model LED D(IS=3.4e-19 N=1.9 {led})"""
SIMPLE = opamp("OPA", 3e6, 1e9, 1.71) + "\n" + DIODES.format(is_="2.52n", n="1.752", more="", led="")
FULL = opamp("OPA", 3e6, 1.7e6, 1.71) + "\n" + DIODES.format(is_="2.52n", n="1.752", more="RS=0.568 CJO=4p M=0.4 TT=20n", led="RS=2 CJO=50p")


def build(models, source, gain, peak, mode, low, up, r23=3.9e3):
    return NETLIST.format(source=source, models=models, gain=ohms(1e6 * audio_taper(1 - gain)), peak=ohms(150e3 * audio_taper(peak)), mode=mode,
                          farads="4000p" if low else "1800p", down="1e12" if up else "12k", up_ohms="1" if up else "1e12", down_ohms="1e12" if up else "1", r23=r23)


CASES = {
    "funk": (0.35, dict(source=pluck(196.0, 0.20, 5), gain=0.4, peak=0.9, mode="bp", low=True, up=True)),
    "lead": (0.25, dict(source=pluck(440.0, 0.17, 5), gain=0.5, peak=0.55, mode="hp", low=False, up=False)),
    "bass": (0.30, dict(source=pluck(55.0, 0.25, 4), gain=0.45, peak=0.8, mode="lp", low=True, up=True)),
    "dirt": (0.15, dict(source=pluck(146.8, 0.30, 5), gain=1.0, peak=1.0, mode="hp", low=False, up=False)),
    "soft": (0.25, dict(source=pluck(329.6, 0.02, 5), gain=0.7, peak=1.0, mode="bp", low=False, up=True)),
    "short": (0.60, dict(source=pluck(246.9, 0.25, 14), gain=0.45, peak=1.0, mode="lp", low=False, up=True)),
}

if __name__ == "__main__":
    create("miau", CASES, build, SIMPLE, FULL)
