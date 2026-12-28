"""Creates the SPICE reference that the amplifier of Lesma 147 is tested against. See reference.py."""

from math import pi

from reference import create, ohms, pluck
from tubeamp import T12AU7, pentode

# Leslie 147, the maker's drawing 3SU4. It has no part numbers. Here the whole amp is solved at once, with real windings, whose centre
# holds the cathodes. docs/amps/lesma_147.md tells where the values come from that the drawing does not have.
NETLIST = """Lesma 147
{source}
* supply. The 0C3 is a battery
V1 raw 0 434.3
R1 raw s1 60
C1 s1 0 30u
R2 s1 s2 25
L1 s2 ht 1
C2 ht 0 30u
V2 ht glow 105
R3 glow sc 470
C3 sc 0 30u
R4 sc b 10k
C4 b 0 10u
* 12AU7
RV1a in g1 {top}
RV1b g1 0 {bottom}
R5 k 0 820
R6 b p1 56k
X1 p1 g1 k T12AU7
R7 b p2 56k
X2 p2 g2 k T12AU7
C5 p1 gu 0.1u
R8 gu g2 220k
R9 g2 0 18k
C6 p2 gl 0.1u
R10 gl 0 220k
* power tubes
C7 gu y1 100p
R11 y1 au 56k
C8 gl y2 100p
R12 y2 al 56k
X3 au gu sc ku 6550X1
X4 al gl sc kl 6550X1
R13 kc 0 150
C9 kc 0 200u
* transformer: both halves of the primary, and both of the secondary with the cathodes at their ends
RPu ht hu 50.4
RPl ht hl 50.4
LPu hu au {lp}
LPl al hl {lp}
LSu ku kc {ls}
LSl kc kl {ls}
K1 LPu LPl 0.9999999
K2 LPu LSu 0.9999999
K3 LPu LSl 0.9999999
K4 LPl LSu 0.9999999
K5 LPl LSl 0.9999999
K6 LSu LSl 0.9999999
Cw au al 1.3n
* speaker, between the cathodes
Rs ku s1x 0.77
Lleak s1x t {leak}
Re t c1x 12.5
Le c1x c2x 0.1m
Rl c2x c3x 10
Ll c2x c3x 0.3m
Rc c3x kl 60
Lc c3x kl {cone_l}
Cc c3x kl {cone_c}
Eout out 0 t kl 1
{models}
"""
MODELS = "\n".join((T12AU7, pentode("6550", 1)))


def build(models, source, volume):
    w = 2 * pi * 55
    return NETLIST.format(source=source, models=models, top=ohms(10e3 * (1 - volume)), bottom=ohms(10e3 * volume), lp=21.7 / 4, ls=21.7 / 4 * 16 / 3800,
                          leak=15.9e-3 * 16 / 3800, cone_l=60 / (w * 5), cone_c=5 / (w * 60))


CASES = {
    "quiet": (0.10, dict(source=pluck(440.0, 0.2, 5), volume=0.5)),
    "clean": (0.12, dict(source=pluck(196.0, 1.0, 6), volume=0.7)),
    "loud": (0.12, dict(source=pluck(110.0, 4.0, 5), volume=1.0)),
    "over": (0.12, dict(source=pluck(82.4, 12.0, 5), volume=1.0)),
    "high": (0.08, dict(source=pluck(1318.5, 1.0, 5), volume=0.8)),
}

if __name__ == "__main__":
    create("lesma_147", CASES, build, MODELS, MODELS)
