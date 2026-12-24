"""Creates the SPICE reference that the Fenda Vibrante circuit model is tested against. See reference.py."""

from blackface import LARGE, SPEAKER_C12N, preamp
from reference import create, pluck
from tubeamp import ECC81, ECC83, output, pentode

# Fender Vibroverb, factory drawing "AA763". The whole amp at once, with real windings, while the plugin cuts it in front
# of every tube but the first. Without reverb and tremolo. docs/amps/fenda_vibrante.md tells where the other values come from.
MODELS = "\n".join((ECC83, ECC81, pentode("6L6GC", 1)))


def build(models, source, volume, treble, bass, bright=False):
    return "\n".join(("Fenda Vibrante", source, "Rjack in 0 1meg", preamp(volume, treble, bass, bright, 6.8e3, "0.1u", "0.033u", "1.64k", "12.5u", "4.7meg"),
                      LARGE.format(tail="27k", foot=47, plate="100k", bias=-55, stopper=1, screen=470, tubes="6L6GCX1", supply=SUPPLY, supply_ohms=250,
                                   supply_farads="40u", steady=STEADY, others=OTHERS),
                      output(4000, 19.5, 35.93e-3, 185, 0.502, 8, 1e-9, 8, SPEAKER_C12N), models))


SUPPLY, STEADY, OTHERS = 473.85, 4.43e-3, 4.27e-3      # steady: driver of the springs and tremolo; others: tube behind the springs and other channel

CASES = {
    "clean": (0.10, dict(source=pluck(196.0, 0.05, 6), volume=0.3, treble=0.6, bass=0.4)),
    "loud": (0.12, dict(source=pluck(110.0, 0.2, 5), volume=0.5, treble=0.5, bass=0.3)),
    "full": (0.12, dict(source=pluck(82.4, 0.5, 5), volume=1.0, treble=1.0, bass=1.0, bright=True)),
}

if __name__ == "__main__":
    create("fenda_vibrante", CASES, build, MODELS, MODELS)
