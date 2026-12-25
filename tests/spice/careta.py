"""SPICE reference for Careta: a Dallas Arbiter Fuzz Face, with germanium or silicon transistors.

The germanium one runs from minus 9 volts, as in the real pedal. Its transistors are AC128 after the Mullard data sheet,
with gains and leakage of good ones. What the guitar is counts too, because the pedal loads it so much: a Stratocaster
pickup with its cable, and its volume knob. A recorded guitar already has the sound of its cable, so the recording is what
the guitar gives without load, and what follows is the impedance of the guitar.
"""

from reference import audio_taper, create, ohms, pluck

NETLIST = """careta
{source}
Vcc vcc 0 {supply}
R9 in g1 {pickup_ohms}
L9 g1 g2 {pickup_henries}
C9 in g2 470p
R8 in g2 125k
Rt g2 g3 {guitar_top}
Rb g3 0 {guitar_bottom}
C1 g3 b1 2.2u
Q1 c1 b1 0 Q1
R1 vcc c1 33k
Q2 c2 c1 e2 Q2
R2 vcc o {r2}
R3 o c2 8.2k
R4 e2 b1 100k
Rf1 e2 w {fuzz_top}
Rf2 w 0 {fuzz_bottom}
C2 w 0 20u
C3 o v 10n
Rv1 v out {volume_top}
Rv2 out 0 {volume_bottom}
Rnext out 0 1meg
{models}
"""

GERMANIUM = """
.model Q1 PNP(IS=19u BF=50 BR=20 VAF=50 TF=0.1u TR=0.5u CJE=150p MJE=0 CJC=390p VJC=0.35 MJC=0.5 {more})
.model Q2 PNP(IS=19u BF=100 BR=20 VAF=50 TF=0.1u TR=0.5u CJE=150p MJE=0 CJC=390p VJC=0.35 MJC=0.5 {more})"""
SILICON = """
.model Q1 NPN(IS=5e-14 BF=420 BR=5 VAF=80 TF=0.5n TR=10n CJE=9p MJE=0 CJC=7p VJC=0.6 MJC=0.5 {more})
.model Q2 NPN(IS=5e-14 BF=420 BR=5 VAF=80 TF=0.5n TR=10n CJE=9p MJE=0 CJC=7p VJC=0.6 MJC=0.5 {more})"""

SIMPLE = {"germanium": GERMANIUM.format(more=""), "silicon": SILICON.format(more="")}
FULL = {"germanium": GERMANIUM.format(more="RB=25 RE=0.2 RC=0.5"), "silicon": SILICON.format(more="RB=100 RE=0.5 RC=1 IKF=0.1")}


def build(models, source, version, volume, fuzz, guitar):
    """guitar: position of the guitar's volume knob, or None for a pedal in front."""
    share = 1.0 if guitar in (None, 1.0) else audio_taper(guitar)
    return NETLIST.format(source=source, models=models[version], supply=-9 if version == "germanium" else 9, r2=470 if version == "germanium" else 330,
                          pickup_ohms=1000 if guitar is None else 5800, pickup_henries=1e-6 if guitar is None else 2.2,
                          guitar_top=ohms(250e3 * (1 - share)), guitar_bottom="10meg" if share == 1.0 else ohms(250e3 * share),
                          fuzz_top=ohms(1e3 * (1 - fuzz)), fuzz_bottom=ohms(1e3 * fuzz),
                          volume_top=ohms(500e3 * (1 - audio_taper(volume))), volume_bottom=ohms(500e3 * audio_taper(volume)))


CASES = {
    "germanium": (0.12, dict(source=pluck(196.0, 0.25, 6), version="germanium", volume=1.0, fuzz=1.0, guitar=1.0)),
    "half": (0.12, dict(source=pluck(110.0, 0.20, 5), version="germanium", volume=0.6, fuzz=0.5, guitar=1.0)),
    "clean": (0.12, dict(source=pluck(196.0, 0.25, 6), version="germanium", volume=1.0, fuzz=1.0, guitar=0.6)),
    "quiet": (0.12, dict(source=pluck(82.4, 0.002, 5), version="germanium", volume=0.8, fuzz=0.9, guitar=1.0)),
    "silicon": (0.12, dict(source=pluck(196.0, 0.25, 6), version="silicon", volume=1.0, fuzz=1.0, guitar=1.0)),
    "pedal": (0.12, dict(source=pluck(329.6, 0.10, 5), version="silicon", volume=0.7, fuzz=0.3, guitar=None)),
}

if __name__ == "__main__":
    create("careta", CASES, build, SIMPLE, FULL)
