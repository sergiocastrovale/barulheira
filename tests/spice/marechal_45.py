"""Creates the SPICE reference that the Marechal 45 circuit model is tested against. See reference.py."""

from british import cases, models, netlist
from reference import create
from tubeamp import rectifier

# Marshall JTM45, Marshall's own drawing for the types 1961, 1962 and 1987T, without the tremolo. docs/amps/marechal_45.md tells
# where the values come from that the drawing does not have.
SUPPLY = rectifier("ht", 360.0, 84.0, 46.0) + """
Cht ht 0 32u
Lch ht ch 20
Rch ch b2 690
Cb2 b2 0 32u
R26 b2 b3 8.2k
Cb3 b3 0 16u
R15 b3 b4 10k
Cb4 b4 0 16u
Rone b4 b5 10"""
PARTS = dict(cathode="250u", coupling1="20n", bright="C5 t1 w1 100p", mixer="270k", tone="270p", feedback="27k", bias="-47", stopper="100", shared_screen="1k", screen="470", supply=SUPPLY)
TRANSFORMER = (7371, 38.0, 19.87e-3, 84.9, 0.580, 16, 1e-9, 16)
MODELS = models("KT66", 1)


def build(models, source, **settings):
    return netlist("Marechal 45", PARTS, TRANSFORMER, "KT66X1", source, **settings) + "\n" + models


CASES = cases(dict(note=(196.0, 0.2, 5), jacks="high1", loudness1=0.6, loudness2=0.0, bass=0.3, middle=0.9, treble=0.7, presence=0.5))

if __name__ == "__main__":
    create("marechal_45", CASES, build, MODELS, MODELS)
