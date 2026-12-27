#!/usr/bin/env python3
"""Reference signals for the Abraço: the MXR Dyna Comp with a clean path beside it. See docs/pedals/abraco.md for the sources.

The amplifier is a current that follows the tanh of its input, times what flows into its control pin.
"""

from reference import audio_taper, create, ohms, pluck

NETLIST = """abraco
{source}
Vcc vcc 0 9
Vh half 0 2.54
R99 in g1 {pickup_ohms}
L99 g1 plug {pickup_henries}
C99 in plug 470p
R98 in plug 125k
C1 plug a 10n
Cpad a b 1.1n
Rshort a b {pad_short}
R1 b b1 {pad_ohms}
R2 b1 half 1meg
Q1 vcc b1 e1 Q
R3 e1 0 10k
C2 e1 m 1u
R4 m 0 1meg
Rta m w 1k
Rtb w p 1k
R5 w vcc 470k
R6 p 0 1meg
R7 p l 15k
C4 p l 10n
C3 l 0 1u
* amplifier
Dpin pin 0 DP
Vpin s5 pin 0
Bota 0 x I=I(Vpin)*tanh(V(m,p)/(2*{vt}))
R8 x half 150k
C5 x 0 780p
Ccut x k 220p
Rcut k 0 {cut}
Vhi hi 0 7
Vlo lo 0 1.1
Dhi x hi DS
Dlo lo x DS
Q2 c2 x e2 Q
R9 vcc c2 10k
R10 e2 0 10k
C6 c2 u 10n
R11 u 0 1meg
D1 0 u DS
Q3 env u 0 Q
C7 e2 v 10n
R12 v 0 1meg
D2 0 v DS
Q4 env v 0 Q
R13 vcc env 150k
C8 env 0 {farads}
Q5 vcc env e5 Q
R17 e5 s5 {sustain}
C9 e2 o 50n
R14 o 0 60k
* clean, for which the resting voltage has to go
Cclean m n 10u
Rclean n 0 1g
Eout out 0 VALUE={{{clean}*V(n)+{squeezed}*V(o)}}
Rnext out 0 1meg
.model Q NPN(IS=6.734f BF=300 BR=4 VAF=74 {more})
.model DP D(IS=6.734f)
.model DS D(IS=2.52n N=1.752 {silicon})
"""

SIMPLE = dict(more="", silicon="")
FULL = dict(more="RB=10 RC=1 IKF=66m TF=0.3n TR=240n CJE=4.5p CJC=3.6p", silicon="RS=0.568 TT=4n CJO=2p")


def build(models, source, volume, blend, sustain, guitar=True, speed=0, cut=True, pad=False):
    loud = 5.62 * audio_taper(volume)
    return NETLIST.format(source=source, pickup_ohms=5800 if guitar else 1000, pickup_henries=2.2 if guitar else 1e-6, vt=VT,
                          pad_short="1g" if pad else "1", pad_ohms="470k" if pad else "10k", cut="1" if cut else "1g", farads=("10u", "4.7u", "2.2u", "1u")[speed],
                          sustain=("497k", "147k", "37k")[sustain], clean=loud * (1 - blend), squeezed=loud * blend * 0.5, **models)


VT = 0.0258649

CASES = {
    "low": (0.25, dict(source=pluck(196.0, 0.25, 6), volume=0.5, blend=1.0, sustain=0)),
    "middle": (0.25, dict(source=pluck(146.8, 0.25, 6), volume=0.5, blend=1.0, sustain=1)),
    "high": (0.25, dict(source=pluck(110.0, 0.20, 6), volume=0.6, blend=1.0, sustain=2)),
    "quiet": (0.15, dict(source=pluck(82.4, 0.002, 5), volume=0.5, blend=1.0, sustain=2)),
    "mixed": (0.25, dict(source=pluck(196.0, 0.25, 6), volume=0.7, blend=0.5, sustain=1, speed=3, cut=False)),
    "pad": (0.25, dict(source=pluck(110.0, 0.60, 5), volume=0.5, blend=1.0, sustain=2, guitar=False, pad=True, speed=1)),
}

if __name__ == "__main__":
    create("abraco", CASES, build, SIMPLE, FULL)
