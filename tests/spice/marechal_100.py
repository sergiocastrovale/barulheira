"""Creates the SPICE reference that the Marechal 45/100 circuit model is tested against. See reference.py."""

from british import cases, models, netlist
from reference import create

# Marshall JTM45/100, Marshall's own drawing of the 1959T of 1966, without the tremolo. docs/amps/marechal_100.md tells where
# the values come from that the drawing does not have.
SUPPLY = """Vps ps0 0 574.3
Dps ps0 ps1 DP
Rps ps1 ht 110
Cht ht 0 32u
Lch ht ch 3
Rch ch b2 110
Cb2 b2 0 16u
R26 b2 b3 8.2k
Cb3 b3 0 32u
R15 b3 b4 10k
Cb4 b4 0 16u
Rone b4 b5 10"""
PARTS = dict(cathode="250u", coupling1="20n", bright="C5 t1 w1 100p", mixer="270k", tone="270p", feedback="27k", bias="-65", stopper="750", shared_screen="0.01", screen="500", supply=SUPPLY)
TRANSFORMER = (3685.5, 19.0, 9.94e-3, 42.4, 0.290, 16, 2e-9, 16)
MODELS = models("KT66", 2)


def build(models, source, **settings):
    return netlist("Marechal 45/100", PARTS, TRANSFORMER, "KT66X2", source, **settings) + "\n" + models


CASES = cases(dict(note=(293.7, 0.2, 5), jacks="high2", loudness1=0.0, loudness2=1.0, bass=1.0, middle=1.0, treble=1.0, presence=1.0))

if __name__ == "__main__":
    create("marechal_100", CASES, build, MODELS, MODELS, method="gear")
