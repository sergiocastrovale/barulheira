"""Creates the SPICE reference that the Dado circuit model is tested against. See reference.py."""

from demais import LM741
from reference import audio_taper, create, ohms, pluck

# DOD Overdrive Preamp 250 in grey, 1979, after the table of versions in Aion FX's older "Aphelion" document. The part numbers are those of the table.
# R6 and C8 only smooth the supply, which is a battery here, so half of it comes out of 11k with 10 uF: too slow for the signal to move it.
NETLIST = """Dado
{source}
VB vb 0 9
R7 vb half 22k
R8 half 0 22k
C8 half 0 10u IC=4.5
C2 in a 10n
R1 a plus 10k
R2 plus half 470k
X1 plus minus u vb LM741
R3 minus u 1meg
C3 minus b 47n
R4 b leg 4.7k
RG leg 0 {gain}
C5 u c 4.7u
R5 c d 10k
C6 d 0 1n
D2 d 0 DS
D3 0 d DS
RLA d out {level_top}
RLB out 0 {level_bottom}
{models}
"""

# The op amp of demais.py takes half of the supply as its own. Here it gets all of it.
CHIP = LM741.replace("Rx x vb", "Rx x hb").replace("Dh x h DCL", "Ehb hb 0 vb 0 0.5\nDh x h DCL")

SIMPLE = CHIP + """
.model DS D(IS=2.52n N=1.752)"""
FULL = CHIP + """
.model DS D(IS=2.52n N=1.752 RS=0.568 CJO=4p M=0.4 TT=20n)"""


def build(models, source, level, gain):
    return NETLIST.format(source=source, models=models, gain=ohms(500e3 * audio_taper(1 - gain)),
                          level_top=ohms(100e3 * (1 - audio_taper(level))), level_bottom=ohms(100e3 * audio_taper(level)))


CASES = {
    "guitar": (0.12, dict(source=pluck(196.0, 0.25, 6), level=0.8, gain=0.5)),
    "full": (0.12, dict(source=pluck(82.4, 0.5, 5), level=1.0, gain=1.0)),
    "boost": (0.10, dict(source=pluck(329.6, 0.15, 5), level=1.0, gain=0.0)),
    "quiet": (0.10, dict(source=pluck(110.0, 0.003, 5), level=0.6, gain=0.8)),
    "bass": (0.15, dict(source=pluck(41.2, 0.4, 4), level=0.7, gain=0.4)),
}

if __name__ == "__main__":
    create("dado", CASES, build, SIMPLE, FULL)
