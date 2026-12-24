"""Creates the SPICE reference that the Voz 30 circuit model is tested against. See reference.py."""

from reference import audio_taper, create, pluck
from topboost import EL84_TRANSFORMER, SPEAKER_BLUE, power
from tubeamp import ECC83, output, pentode, split

# Vox AC30/6 with Top Boost, factory drawings "OS/065" and "OS/010". The whole amp at once, with real windings, while the
# plugin cuts it in front of the second tube, the phase inverter and the power tubes. docs/amps/voz_30.md tells where the
# other values come from.
NETLIST = """RN1 {normal} gn 34k
RB1 {boost} g1 34k
X1 p1 g1 k1 ECC83
XN pn gn k1 ECC83
R4 k1 0 1.5k
C1 k1 0 25u
R5 h1 p1 220k
R6 h1 pn 220k
C3 p1 vt 500p
RV2a vt g2 {volume_top}
RV2b g2 0 {volume_bottom}
CB vt g2 100p
C2 pn nt 0.047u
RV1a nt nw {normal_top}
RV1b nw 0 {normal_bottom}
R7 nw m 220k
C7 g5 0 0.047u
Vps ps 0 {supply}
RPS pd ht 250
CHT ht 0 16u
LCH ht hx 15
RCH hx hs 200
CHS hs 0 16u
R11 hs hi 22k
CHI hi 0 8u
R1T hs hb2 10k
CHB hb2 0 32u
R10 hs h1 22k
CH1 h1 0 8u
"""
MODELS = "\n".join((ECC83, pentode("EL84", 2)))


def build(models, source, normal_volume, volume, treble, bass, cut, channel):
    normal_top, normal_bottom = split(500e3, audio_taper(normal_volume))
    volume_top, volume_bottom = split(500e3, audio_taper(volume))
    return "\n".join(("Voz 30", source, "Rjack in 0 1meg",
                      NETLIST.format(normal="0" if channel == "boost" else "in", boost="0" if channel == "normal" else "in", normal_top=normal_top, normal_bottom=normal_bottom,
                                     volume_top=volume_top, volume_bottom=volume_bottom, supply=SUPPLY),
                      power(treble, bass, cut, "50p", "0.047u", "0.15u", "0.0047u", 50), output(*EL84_TRANSFORMER, SPEAKER_BLUE, flip=True), models))


SUPPLY = 378.72

CASES = {
    "clean": (0.10, dict(source=pluck(196.0, 0.01, 6), normal_volume=0.0, volume=0.35, treble=0.5, bass=0.5, cut=0.3, channel="boost")),
    "loud": (0.12, dict(source=pluck(110.0, 0.15, 5), normal_volume=0.0, volume=0.6, treble=0.6, bass=0.3, cut=0.0, channel="boost")),
    "normal": (0.10, dict(source=pluck(196.0, 0.1, 5), normal_volume=0.6, volume=0.0, treble=0.5, bass=0.5, cut=0.5, channel="normal")),
    "full": (0.12, dict(source=pluck(82.4, 0.5, 5), normal_volume=1.0, volume=1.0, treble=1.0, bass=1.0, cut=0.0, channel="both")),
}

if __name__ == "__main__":
    create("voz_30", CASES, build, MODELS, MODELS)
