"""Creates the SPICE reference that the Marechal 1992 circuit model is tested against. See reference.py."""

from british import cases, models, netlist
from reference import create

# Marshall 1992 Super Bass, drawing 70-13-11 of its American distributor Unicord, July 1970. docs/amps/marechal_1992.md
# tells where the values come from that the drawing does not have.
SUPPLY = """Vps ps0 0 498.99
Dps ps0 ps1 DP
Rps ps1 ht 110
Cht ht 0 50u
Lch ht ch 5
Rch ch b2 115
Cb2 b2 0 50u
R26 b2 b3 20k
Cb3 b3 0 100u
R15 b3 b4 10k
Cb4 b4 0 50u
R14 b4 b5 10k
Cb5 b5 0 50u"""
PARTS = dict(cathode="320u", coupling1="22n", bright="", mixer="470k", tone="250p", feedback="47k", bias="-41", stopper="2.8k", shared_screen="0.01", screen="500", supply=SUPPLY)
TRANSFORMER = (1700, 8.85, 7.97e-3, 31.9, 0.320, 16, 2e-9, 8)
MODELS = models("EL34", 2)


def build(models, source, **settings):
    return netlist("Marechal 1992", PARTS, TRANSFORMER, "EL34X2", source, **settings) + "\n" + models


CASES = cases(dict(note=(73.4, 0.2, 5), jacks="both", loudness1=0.4, loudness2=0.55, bass=0.0, middle=1.0, treble=0.3, presence=0.45))

if __name__ == "__main__":
    create("marechal_1992", CASES, build, MODELS, MODELS)
