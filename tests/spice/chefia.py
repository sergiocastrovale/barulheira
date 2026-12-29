"""Creates the SPICE reference that the Chefia circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, opamp, pluck

# Marshall Guv'nor. Drawing: Michael Burgundy, 1999, whose part numbers these are. Madbean's "Monocle" has the same circuit.
# The two capacitors in front of the second amplifier are one in the plugin, because only the footswitch is between them.
NETLIST = """Chefia
{source}
VCC vcc 0 9
VREF ref 0 4.5
C5 in plus 10n
R3 plus ref 1meg
R1 minus leg 2.2k
C1 leg 0 100n
C2 minus a 120p
RGA minus a {gain}
RGB a b {rest}
X1 plus minus a vcc 0 TL072
C3 b c1 220n
R2 c1 c2 10k
C4 c2 m 100n
Rleak c2 0 1g
R6 m o 680k
C8 m o 220p
X2 ref m o vcc 0 TL072
C9 o p 220n
R7 p clip 1k
D1 clip 0 LED
D2 0 clip LED
C13 clip t 4.7n
C12 t q1 10n
R11 q1 q2 100
RMA q2 q3 {middle_top}
RMB q3 0 {middle_bottom}
R9 clip k 1.5k
C11 k q3 220n
R10 k u 680
C6 u 0 68n
C10 k w 100n
R8 w 0 680
RBA u w {bass}
RBB w 0 {bass_rest}
RTA t v {treble_top}
RTB v u {treble_bottom}
RVA v l {level_top}
RVB l 0 {level_bottom}
R12 l out 22k
C14 out 0 470p
Rnext out 0 1meg
{models}
"""

TL072 = opamp("TL072", 3e6, 13e6, 2.2)
SIMPLE = TL072 + """
.model LED D(IS=3.4e-19 N=1.9)"""
FULL = TL072 + """
.model LED D(IS=3.4e-19 N=1.9 RS=2 CJO=15p M=0.4 TT=50n)"""


def build(models, source, gain, bass, middle, treble, level):
    volume = audio_taper(level)
    return NETLIST.format(source=source, models=models, gain=ohms(100e3 * gain), rest=ohms(100e3 * (1 - gain)),
                          bass=ohms(10e3 * bass), bass_rest=ohms(10e3 * (1 - bass)),
                          middle_top=ohms(10e3 * (1 - middle)), middle_bottom=ohms(10e3 * middle),
                          treble_top=ohms(10e3 * (1 - treble)), treble_bottom=ohms(10e3 * treble),
                          level_top=ohms(100e3 * (1 - volume)), level_bottom=ohms(100e3 * volume))


CASES = {
    "guitar": (0.12, dict(source=pluck(196.0, 0.25, 6), gain=0.5, bass=0.5, middle=0.5, treble=0.5, level=0.6)),
    "blues": (0.12, dict(source=pluck(146.8, 0.20, 5), gain=0.7, bass=0.7, middle=1.0, treble=0.85, level=0.6)),
    "full": (0.12, dict(source=pluck(82.4, 0.5, 5), gain=1.0, bass=1.0, middle=1.0, treble=1.0, level=1.0)),
    "clean": (0.10, dict(source=pluck(329.6, 0.05, 5), gain=0.0, bass=0.3, middle=0.2, treble=0.8, level=1.0)),
    "quiet": (0.10, dict(source=pluck(110.0, 0.002, 5), gain=0.6, bass=0.0, middle=0.0, treble=0.0, level=0.8)),
}

if __name__ == "__main__":
    create("chefia", CASES, build, SIMPLE, FULL)
