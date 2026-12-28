"""Creates the SPICE reference that the Quebra circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, opamp, pluck

# Marshall Bluesbreaker, the first one, in the black box. Drawing: General Guitar Gadgets, version of 2019, whose part numbers these are.
# Aion FX's "Cerulean" 2.0.1 has the same circuit. R2 and R3 are 27k and 33k in the first version, 4.7k and 3.3k in the second.
# Rleak only gives the point between C6 and C7 a voltage at rest. Supply: 9 V less a 1N4001. C4: 47 pF, in Aion's drawing for both versions, 10 pF for the first one in the other. Neither can be heard.
NETLIST = """Quebra
{source}
VCC vcc 0 8.4
VREF ref 0 4.2
C1 in plus 10n
R4 plus ref 1meg
X1 plus minus a vcc 0 TL072
C3 x 0 10n
R2 x minus {r2}
C2 x y 10n
R3 y minus {r3}
C4 minus a 47p
RGA minus a {gain}
RGB a b {rest}
C6 b c 220n
R8 c d 4.7k
C7 d e 220n
Rleak d ref 1g
R7 e m 4.7k
X2 ref m o vcc 0 TL072
R10 m o 220k
R11 m f 6.8k
D1 f g DN
D2 g o DN
D3 o h DN
D4 h f DN
R9 o t 1k
RTA t w {tone_top}
RTB w u {tone_bottom}
C8 u ref 10n
R12 w v 6.8k
C9 v ref 10n
RVA v z {volume_top}
RVB z ref {volume_bottom}
C10 z out 100n
R13 out 0 1.5meg
Rnext out 0 1meg
{models}
"""

TL072 = opamp("TL072", 3e6, 13e6, 2.2)
SIMPLE = TL072 + """
.model DN D(IS=2.52n N=1.752 CJO=4p M=0)"""
FULL = TL072 + """
.model DN D(IS=2.52n N=1.752 RS=0.568 CJO=4p M=0.4 TT=20n)"""


def build(models, source, gain, tone, volume, version):
    """tone: at 0 the wiper is at the capacitor."""
    return NETLIST.format(source=source, models=models, r2="27k" if version == 1 else "4.7k", r3="33k" if version == 1 else "3.3k",
                          gain=ohms(100e3 * gain), rest=ohms(100e3 * (1 - gain)),
                          tone_top=ohms(25e3 * (1 - tone)), tone_bottom=ohms(25e3 * tone),
                          volume_top=ohms(100e3 * (1 - audio_taper(volume))), volume_bottom=ohms(100e3 * audio_taper(volume)))


CASES = {
    "guitar": (0.12, dict(source=pluck(196.0, 0.25, 6), gain=0.6, tone=0.5, volume=0.7, version=1)),
    "full": (0.12, dict(source=pluck(82.4, 0.5, 5), gain=1.0, tone=1.0, volume=1.0, version=1)),
    "clean": (0.10, dict(source=pluck(329.6, 0.15, 5), gain=0.0, tone=0.3, volume=1.0, version=1)),
    "quiet": (0.10, dict(source=pluck(110.0, 0.004, 5), gain=0.8, tone=0.8, volume=0.6, version=2)),
    "second": (0.12, dict(source=pluck(146.8, 0.30, 5), gain=0.9, tone=0.6, volume=0.8, version=2)),
}

if __name__ == "__main__":
    create("quebra", CASES, build, SIMPLE, FULL)
