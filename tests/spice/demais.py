"""Creates the SPICE reference that the Demais circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, pluck

# MXR Distortion+ as traced by Aion FX ("Aphelion", 2024). The optional 10 pF over R3 is left out, as in the real one, and so is C1 at the input:
# 1 nF does nothing behind a source without resistance.
NETLIST = """Demais
{source}
VB vb 0 4.5
C4 in a 10n
R1 a plus 10k
R2 plus vb 1meg
X1 plus minus u vb LM741
R3 minus u 1meg
C6 minus b 47n
R4 b leg 4.7k
RD leg 0 {distortion}
C7 u c 1u
R5 c d 10k
C8 d 0 1n
D2 d 0 DG
D3 0 d DG
ROA d out {output_top}
ROB out 0 {output_bottom}
{models}
"""

# 1 MHz and 0.5 V/us, see docs/pedals/demais.md.
LM741 = """.subckt LM741 p m o vb
Bg 0 x I=50u*tanh(V(p,m)*{gm:.8e}/50u)
Cx x 0 100p
Rx x vb {leak:.6e}
Dh x h DCL
Vh h 0 7.37
Dl l x DCL
Vl l 0 1.63
Eo y 0 x 0 1
Ro y o 75
.model DCL D(IS=8e-16)
.ends
""".format(gm=6.283185307 * 1e6 * 100e-12, leak=200e3 / (6.283185307 * 1e6 * 100e-12))

SIMPLE = LM741 + """
.model DG D(IS=0.3u N=1.5)"""
FULL = LM741 + """
.model DG D(IS=0.3u N=1.5 RS=6 CJO=1p M=0.4)"""


def build(models, source, output, distortion):
    return NETLIST.format(source=source, models=models, distortion=ohms(500e3 * audio_taper(1 - distortion)),
                          output_top=ohms(50e3 * (1 - audio_taper(output))), output_bottom=ohms(50e3 * audio_taper(output)))


CASES = {
    "guitar": (0.12, dict(source=pluck(196.0, 0.25, 6), output=0.8, distortion=0.5)),
    "full": (0.12, dict(source=pluck(82.4, 0.5, 5), output=1.0, distortion=1.0)),
    "boost": (0.10, dict(source=pluck(329.6, 0.15, 5), output=1.0, distortion=0.0)),
    "quiet": (0.10, dict(source=pluck(110.0, 0.003, 5), output=0.6, distortion=0.8)),
    "bass": (0.15, dict(source=pluck(41.2, 0.4, 4), output=0.7, distortion=0.4)),
}

if __name__ == "__main__":
    create("demais", CASES, build, SIMPLE, FULL)
