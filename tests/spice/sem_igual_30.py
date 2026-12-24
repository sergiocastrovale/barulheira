"""Creates the SPICE reference that the Sem Igual 30 circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, pluck
from topboost import EL84_TRANSFORMER, SPEAKER_BLUE, power
from tubeamp import ECC83, output, pentode, split

# Matchless DC-30, traced drawing. The whole amp at once, with real windings, while the plugin cuts it in front of the
# second tube, the phase inverter and the power tubes. docs/amps/sem_igual_30.md tells where the other values come from.
NETLIST = """R1 {one} g1 34k
X1 p1 g1 k1 ECC83
X1B p1 g1 k1 ECC83
RK1 k1 0 1.5k
CK1 k1 0 25u
RP1 h1 p1 220k
C1 p1 vt 560p
RVa vt g2 {volume_top}
RVb g2 0 {volume_bottom}
CB vt g2 180p
RME m 0 100k
R1E {two} ge 34k
XE pe ge se ke EF86X1
RKE ke 0 2.2k
CKE ke 0 25u
RPE h2 pe 330k
RSE h2 se 2.2meg
CSE se 0 0.1u
CT pe te {tone}
RWa te we {volume2_top}
RWb we 0 {volume2_bottom}
CBW te we 180p
RWL we 0 470k
CI2 we g5 0.01u
RMASTER gu gl {master}
Vps ps 0 {supply}
RPS pd ht 200
CHT ht 0 33u
LCH ht hx 10
RCH hx hs 450
CHS hs 0 33u
RHI hs hi 22k
CHI hi 0 22u
RHB hs hb2 4.7k
CHB hb2 0 33u
RH1 hs h1 22k
CH1 h1 0 22u
RH2 hs h2 22k
CH2 h2 0 22u
"""
MODELS = "\n".join((ECC83, pentode("EL84", 2), pentode("EL84", 1), pentode("EF86", 1)))
TONES = "360p", "560p", "1.2n", "2.2n", "4.7n", "10n"


def build(models, source, volume, bass, treble, volume2, tone, cut, master, second=False, half=False):
    volume_top, volume_bottom = split(500e3, audio_taper(volume))
    volume2_top, volume2_bottom = split(1e6, audio_taper(volume2))
    tubes = dict(cathode=130, stopper=1500, screen=100, tubes="EL84X1") if half else dict(cathode=62)
    return "\n".join(("Sem Igual 30", source, "Rjack in 0 1meg",
                      NETLIST.format(one="0" if second else "in", two="in" if second else "0", volume_top=volume_top, volume_bottom=volume_bottom, volume2_top=volume2_top,
                                     volume2_bottom=volume2_bottom, tone=TONES[tone], master=ohms(1e6 * audio_taper(master)), supply=SUPPLY),
                      power(treble, bass, cut, "56p", "0.01u", "0.047u", "0.0022u", **tubes), output(*EL84_TRANSFORMER, SPEAKER_BLUE, flip=True), models))


SUPPLY = 389.38

CASES = {
    "clean": (0.10, dict(source=pluck(196.0, 0.01, 6), volume=0.35, bass=0.5, treble=0.5, volume2=0.0, tone=0, cut=0.3, master=1.0)),
    "loud": (0.12, dict(source=pluck(110.0, 0.15, 5), volume=0.6, bass=0.3, treble=0.6, volume2=0.0, tone=0, cut=0.0, master=0.6)),
    "pentode": (0.10, dict(source=pluck(196.0, 0.01, 6), volume=0.0, bass=0.5, treble=0.5, volume2=0.4, tone=3, cut=0.3, master=1.0, second=True)),
    "drive": (0.12, dict(source=pluck(110.0, 0.2, 5), volume=0.0, bass=0.5, treble=0.5, volume2=0.8, tone=5, cut=0.0, master=1.0, second=True, half=True)),
}

if __name__ == "__main__":
    create("sem_igual_30", CASES, build, MODELS, MODELS)
