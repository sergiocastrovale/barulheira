"""Creates the SPICE reference that the Triturador circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, opamp, pluck

# Marshall Shredmaster. Drawing of December 1994, whose part numbers these are. R1, R2, R7, R8 and R15 are 47k and 4.7k, as on the
# boards, where the drawing has 41k, 4.1k and 40k. Supply: 9 V less a 1N4007.
NETLIST = """Triturador
{source}
VCC vcc 0 8.4
VREF ref 0 4.2
C2 in plus 10n
R4 plus ref 1meg
R6 minus leg 3.3k
C4 leg 0 47n
C3 minus a 100p
RGA minus a {gain}
RGB a b {rest}
X1 plus minus a vcc 0 TL072
C5 b c1 220n
R7 c1 c2 9.4k
C6 c2 m 100n
Rleak c2 0 1g
R9 m o 680k
C7 m o 47p
X2 ref m o vcc 0 TL072
C8 o p 100n
R10 p clip 10k
D2 clip ref DN
D3 ref clip DN
C11 clip t 22n
R11 clip k 6.8k
C10 k q 220n
C9 k s 22n
RB q s {bass}
R14 s ref 1k
RTA t w {treble_top}
RTB w q {treble_bottom}
X3 w m3 o3 vcc 0 TL072
R15 leg3 ref 47k
C12 leg3 m3 220n
R16 m3 o3 220k
C13 m3 o3 2.2n
R17 o3 x 100
C15 x low 100n
R18 x y 33k
R19 y z 33k
C14 x z 1n
C16 y high 47n
RCA low ref {contour}
RCB high ref {contour_rest}
C17 z e 220n
R20 e m4 100k
R21 m4 o4 100k
C18 m4 o4 1n
X4 ref m4 o4 vcc 0 TL072
RVA o4 v {volume_top}
RVB v ref {volume_bottom}
C19 v out 220n
R22 out 0 1meg
Rnext out 0 1meg
{models}
"""

TL072 = opamp("TL072", 3e6, 13e6, 2.2)
SIMPLE = TL072 + """
.model DN D(IS=2.52n N=1.752)"""
FULL = TL072 + """
.model DN D(IS=2.52n N=1.752 RS=0.568 CJO=4p M=0.4 TT=20n)"""


def build(models, source, gain, bass, contour, treble, volume):
    return NETLIST.format(source=source, models=models, gain=ohms(100e3 * gain), rest=ohms(100e3 * (1 - gain)),
                          bass=ohms(100e3 * audio_taper(bass)), treble_top=ohms(22e3 * (1 - treble)), treble_bottom=ohms(22e3 * treble),
                          contour=ohms(100e3 * contour), contour_rest=ohms(100e3 * (1 - contour)),
                          volume_top=ohms(100e3 * (1 - audio_taper(volume))), volume_bottom=ohms(100e3 * audio_taper(volume)))


CASES = {
    "guitar": (0.12, dict(source=pluck(196.0, 0.25, 6), gain=0.5, bass=0.5, contour=0.5, treble=0.5, volume=0.5)),
    "iron": (0.12, dict(source=pluck(146.8, 0.20, 5), gain=0.9, bass=0.8, contour=0.0, treble=0.8, volume=0.6)),
    "full": (0.12, dict(source=pluck(82.4, 0.5, 5), gain=1.0, bass=1.0, contour=1.0, treble=1.0, volume=1.0)),
    "clean": (0.10, dict(source=pluck(329.6, 0.02, 5), gain=0.0, bass=0.3, contour=0.2, treble=0.8, volume=1.0)),
    "quiet": (0.10, dict(source=pluck(110.0, 0.0005, 5), gain=0.6, bass=0.0, contour=1.0, treble=0.0, volume=0.8)),
}

if __name__ == "__main__":
    create("triturador", CASES, build, SIMPLE, FULL)
