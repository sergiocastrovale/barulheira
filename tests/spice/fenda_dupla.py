"""Creates the SPICE reference that the Fenda Dupla circuit model is tested against. See reference.py."""

from blackface import LARGE, SPEAKER_C12N, preamp
from reference import audio_taper, create, pluck
from tubeamp import ECC81, ECC83, output, pentode

# Fender Twin Reverb, factory drawing "AB763". The whole amp at once, with real windings, while the plugin cuts it in
# front of every tube but the first. Without reverb and tremolo. docs/amps/fenda_dupla.md tells where the other values come from.
MODELS = "\n".join((ECC83, ECC81, pentode("6L6GC", 2)))


def build(models, source, volume, treble, middle, bass, bright=False):
    return "\n".join(("Fenda Dupla", source, "Rjack in 0 1meg",
                      preamp(volume, treble, bass, bright, 10e3 * audio_taper(middle), "0.1u", "0.047u", "1.64k", "12.5u", "3.3meg"),
                      LARGE.format(tail="22k", foot=100, plate="82k", bias=-52, stopper=750, screen=235, tubes="6L6GCX2", supply=SUPPLY, supply_ohms=100,
                                   supply_farads="35u", steady=STEADY, others=OTHERS),
                      output(2000, 2.5, 1.31e-3, 22.8, 0.410, 4, 2e-9, 4, SPEAKER_C12N), models))


SUPPLY, STEADY, OTHERS = 472.3, 4.43e-3, 4.27e-3      # steady: driver of the springs and tremolo; others: tube behind the springs and other channel

CASES = {
    "clean": (0.10, dict(source=pluck(196.0, 0.05, 6), volume=0.3, treble=0.6, middle=0.5, bass=0.4)),
    "loud": (0.12, dict(source=pluck(110.0, 0.2, 5), volume=0.5, treble=0.5, middle=0.7, bass=0.3)),
    "bright": (0.08, dict(source=pluck(440.0, 0.02, 5), volume=0.4, treble=1.0, middle=0.0, bass=0.0, bright=True)),
    "full": (0.12, dict(source=pluck(82.4, 0.5, 5), volume=1.0, treble=1.0, middle=1.0, bass=1.0, bright=True)),
}

if __name__ == "__main__":
    create("fenda_dupla", CASES, build, MODELS, MODELS)
