"""Creates the SPICE reference that the Ferrugem circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, pluck

# ProCo RAT with an LM308, as drawn by Tonepad ("La Rata") and in Nash Reilly's LTspice file.
# The supply protection and its filter are left out.
NETLIST = """Ferrugem
{source}
VCC vcc 0 9
VB vb 0 4.5
* amplifier
C1 in a1 22n
R1 a1 vb 1meg
R2 a1 plus 1k
C2 plus 0 1n
X1 plus minus u vb LM308
RD u minus {distortion}
C3 u minus 100p
R3 minus a2 47
C4 a2 0 2.2u
R4 minus a3 560
C5 a3 0 4.7u
* clipping and filter
C6 u b1 4.7u
R5 b1 d 1k
D1 d 0 DN
D2 0 d DN
RF d c {filter}
C7 c 0 3.3n
C8 c g 22n
R6 g 0 1meg
* follower and volume
J2 vcc g s N5458
R7 s 0 10k
C9 s v 1u
RVA v out {volume_top}
RVB out 0 {volume_bottom}
{models}
"""

# Bandwidth and speed from the curves of the data sheet for a compensation of 30 pF. Rising it is slower than falling.
LM308 = """.subckt LM308 p m o vb
Bg 0 x I=V(p,m)>0 ? 20u*tanh(V(p,m)*{gm:.8e}/20u) : 28u*tanh(V(p,m)*{gm:.8e}/28u)
Cx x 0 100p
Rx x vb {leak:.6e}
Dh x h DCL
Vh h 0 7.67
Dl l x DCL
Vl l 0 1.33
Eo y 0 x 0 1
Ro y o 400
.model DCL D(IS=8e-16)
.ends
""".format(gm=6.283185307 * 420e3 * 100e-12, leak=316e3 / (6.283185307 * 420e3 * 100e-12))

SIMPLE = LM308 + """
.model N5458 NJF(BETA=0.49m VTO=-3.5 LAMBDA=0 IS=1e-15)
.model DN D(IS=2.52n N=1.752)"""
FULL = LM308 + """
.model N5458 NJF(BETA=0.49m VTO=-3.5 LAMBDA=4m IS=1e-15 CGD=2p CGS=4p PB=0.75)
.model DN D(IS=2.52n N=1.752 RS=0.568 CJO=4p M=0.4 TT=20n)"""


def build(models, source, distortion, filter, volume):
    return NETLIST.format(source=source, models=models, distortion=ohms(100e3 * audio_taper(distortion)),
                          filter=ohms(1.5e3 + 100e3 * audio_taper(filter)),
                          volume_top=ohms(100e3 * (1 - audio_taper(volume))), volume_bottom=ohms(100e3 * audio_taper(volume)))


CASES = {
    "guitar": (0.12, dict(source=pluck(196.0, 0.25, 6), distortion=0.6, filter=0.4, volume=0.5)),
    "full": (0.12, dict(source=pluck(82.4, 0.5, 5), distortion=1.0, filter=0.0, volume=1.0)),
    "clean": (0.10, dict(source=pluck(329.6, 0.10, 5), distortion=0.0, filter=0.0, volume=0.6)),
    "quiet": (0.10, dict(source=pluck(110.0, 0.002, 5), distortion=0.7, filter=0.7, volume=0.5)),
    "bass": (0.15, dict(source=pluck(41.2, 0.4, 4), distortion=0.4, filter=1.0, volume=0.8)),
}

create("ferrugem", CASES, build, SIMPLE, FULL, method="gear")
