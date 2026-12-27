"""Creates the SPICE reference that the Válvula circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, opamp, pluck

# Tube Driver after drawings traced from real ones. docs/pedals/valvula.md tells the sources.
NETLIST = """Valvula
{source}
VUP up 0 14.5
VDN dn 0 -14
* buffer and driver
R1 in a 10k
C1 a b 33n
R2 b 0 1meg
C2 b 0 47p
X1 b b1 b1 up dn OP4558
C3 b1 c 22u
R3 c d 680
R4 d 0 1meg
C4 d e 22u
R5 e f 680
RVD f g {drive}
C5 f g 120p
X2 0 f g up dn OP4558
* supply of the tube
R20 up hi 10k
C20 hi 0 22u
R21 dn lo 10k
C21 lo 0 22u
* tube
C6 g h 10n
R6 h g1 10k
R7 g1 lo 10k
R8 hi p1 47k
X3 p1 g1 lo ECC83
R9 p1 i 10k
C7 i g2 47n
R10 g2 lo 22k
R11 hi p2 47k
X4 p2 g2 lo ECC83
* tone controls and level
C8 p2 t 330p
RHa t w {high_top}
RHb w j {high_bottom}
R13 w j 220k
R12 p2 m 22k
C9 m j 100n
C10 m n 47n
C12 n 0 47n
RL j n {low}
R14 n 0 2.2k
RVa w out {level_top}
RVb out 0 {level_bottom}
{models}
"""

OP4558 = opamp("OP4558", 3e6, 1e6, 1.7)
# Dempwolf and Zoelzer's triode, as in core/dsp/Tube.h. Pins: plate, grid, cathode.
MODELS = OP4558 + """
.subckt ECC83 p g k
Bg g k I=6.177e-4*(ln(1+exp(9.901*V(g,k)))/9.901)^1.314+8.025e-8
Bp p k I=2.242e-3*(ln(1+exp(3.4*(V(g,k)+V(p,k)/103.2)))/3.4)^1.26-6.177e-4*(ln(1+exp(9.901*V(g,k)))/9.901)^1.314-8.025e-8
Cgp g p 2.3p
Cgk g k 1.6p
.ends"""


def build(models, source, drive, high, low, level):
    treble, share = audio_taper(high), audio_taper(level)
    return NETLIST.format(source=source, models=models, drive=ohms(max(50, 500e3 * audio_taper(drive))),
                          high_top=ohms(500e3 * (1 - treble)), high_bottom=ohms(500e3 * treble), low=ohms(100e3 * audio_taper(low)),
                          level_top=ohms(100e3 * (1 - share)), level_bottom=ohms(100e3 * share))


CASES = {
    "guitar": (0.15, dict(source=pluck(196.0, 0.25, 6), drive=0.5, high=0.5, low=0.5, level=0.7)),
    "full": (0.15, dict(source=pluck(82.4, 0.5, 5), drive=1.0, high=1.0, low=1.0, level=1.0)),
    "clean": (0.12, dict(source=pluck(329.6, 0.10, 5), drive=0.05, high=0.7, low=0.3, level=1.0)),
    "quiet": (0.12, dict(source=pluck(110.0, 0.003, 5), drive=0.8, high=0.3, low=0.8, level=0.7)),
    "bass": (0.20, dict(source=pluck(41.2, 0.4, 4), drive=0.6, high=0.0, low=1.0, level=0.8)),
}

create("valvula", CASES, build, MODELS, MODELS)
