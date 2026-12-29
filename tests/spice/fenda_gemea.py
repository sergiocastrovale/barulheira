"""Creates the SPICE reference that the Fenda Gemea circuit model is tested against. See reference.py."""

from british import cases, models, netlist
from reference import create
from tubeamp import T12AY7, rectifier

# Fender Twin-Amp 5F8-A, factory drawing. Its channel Bright is channel 1 here. docs/amps/fenda_gemea.md tells where the values
# come from that the drawing does not have.
SUPPLY = rectifier("ht", 333.0, 75.0, 46.0) + """
Cht ht 0 40u
Lch ht ch 3.5
Rch ch b2 100
Cb2 b2 0 20u
R26 b2 b3 4.7k
Cb3 b3 0 20u
R15 b3 b4 10k
Cb4 b4 0 8u
Rone b4 b5 10"""
PARTS = dict(v1="T12AY7", cathode="250u", coupling1="20n", bright="C5 t1 w1 100p", mixer="270k", around_mixer="0.001p", tone="250p", behind_tone="20n", feedback="56k",
             bias="-41", stopper="100", shared_screen="0.01", screen="235", supply=SUPPLY)
TRANSFORMER = (2000, 2.5, 1.31e-3, 22.8, 0.410, 4, 1.5e-9, 4)
MODELS = models("5881", 2, T12AY7)


def build(models, source, **settings):
    return netlist("Fenda Gemea", PARTS, TRANSFORMER, "5881X2", source, **settings) + "\n" + models


CASES = cases(dict(note=(196.0, 0.2, 5), jacks="high1", loudness1=0.8, loudness2=0.0, bass=0.4, middle=0.7, treble=0.6, presence=0.5))

if __name__ == "__main__":
    create("fenda_gemea", CASES, build, MODELS, MODELS)
