"""Creates the SPICE reference that the Fenda Principe circuit model is tested against. See reference.py."""

from blackface import SPEAKER_C10R, preamp
from reference import create, pluck
from tubeamp import ECC83, output, pentode

# Fender Princeton Reverb, factory drawing "AA1164". The whole amp at once, with real windings, while the plugin cuts it
# in front of every tube but the first and the phase inverter. Without reverb and tremolo. docs/amps/fenda_principe.md tells
# where the other values come from.
NETLIST = """X3 p3 m k3 ECC83
RK3 k3 f 1.5k
CK3 k3 f 25u
RF f 0 47
RFB fb f 2.7k
RP3 hd p3 100k
C6 p3 g4 0.02u
X4 p4 g4 k4 ECC83
RG4 g4 t 1meg
RK4 k4 t 1k
RT t 0 56k
RP4 hd p4 56k
C9 p4 gu 0.1u
C10 k4 gl 0.1u
Vbias bias 0 -34
RLu gu bias 220k
RLl gl bias 220k
X6 au gu hb 0 6V6GTX1
X7 al gl hb 0 6V6GTX1
Vps ps 0 {supply}
Dps ps pd DP
RPS pd ht 450
CHT ht 0 20u
R1K ht hb 1k
CHB hb 0 20u
Idrv hb 0 {steady}
R18a hb hc 18k
CHC hc 0 20u
R18b hc hd 18k
CHD hd 0 20u
Ioth hd 0 {others}
.model DP D(IS=1e-6 N=0.1)
"""
MODELS = "\n".join((ECC83, pentode("6V6GT", 1)))


def build(models, source, volume, treble, bass):
    return "\n".join(("Fenda Principe", source, "Rjack in 0 1meg", preamp(volume, treble, bass, False, 6.8e3, "0.1u", "0.047u", "1.5k", "25u", "3.3meg"),
                      NETLIST.format(supply=SUPPLY, steady=STEADY, others=OTHERS),
                      output(8500, 24.0, 17.4e-3, 300, 0.450, 8, 0.5e-9, 8, SPEAKER_C10R, flip=True), models))


SUPPLY, STEADY, OTHERS = 453.1, 3.82e-3, 0.84e-3      # steady: driver of the springs and tremolo; others: tube behind the springs

CASES = {
    "clean": (0.10, dict(source=pluck(196.0, 0.05, 6), volume=0.3, treble=0.6, bass=0.4)),
    "loud": (0.12, dict(source=pluck(110.0, 0.2, 5), volume=0.5, treble=0.5, bass=0.3)),
    "full": (0.12, dict(source=pluck(82.4, 0.5, 5), volume=1.0, treble=1.0, bass=1.0)),
}

if __name__ == "__main__":
    create("fenda_principe", CASES, build, MODELS, MODELS)
