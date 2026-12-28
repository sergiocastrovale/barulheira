"""Creates the SPICE reference that the Fenda Palco circuit model is tested against. See reference.py."""

from blackface import SPEAKER_C12N
from reference import audio_taper, create, ohms, pluck
from tubeamp import ECC81, ECC83, output, pentode, split

# Fender Showman-Amp, factory drawing "AA763", with the parts of the Dual Showman. Here the whole amp is solved at once, with real
# windings and with both channels on the cathode resistor that they share, while the plugin cuts it in front of every tube but the
# first. Intensity is at 0, and the tremolo stands still. docs/amps/fenda_palco.md tells where the values come from that the
# drawing does not have.
CHANNEL = """RP1{c} hd p1{c} 100k
X1{c} p1{c} g1{c} k1{c} ECC83
RK1{c} k1{c} 0 1.5k
CK1{c} k1{c} 0 25u
C1{c} p1{c} tt{c} 250p
R1{c} p1{c} ts{c} 100k
C2{c} ts{c} tb{c} 0.1u
C3{c} ts{c} bm{c} 0.047u
RTa{c} tt{c} tw{c} {treble_top}
RTb{c} tw{c} tb{c} {treble_bottom}
RB{c} tb{c} bm{c} {bass}
RM{c} bm{c} 0 {middle}
RVa{c} tw{c} g2{c} {volume_top}
RVb{c} g2{c} 0 {volume_bottom}
Cbr{c} tw{c} g2{c} {bright}
RP2{c} hd p2{c} 100k
X2{c} p2{c} g2{c} ka ECC83"""

NETLIST = """Fenda Palco
{source}
Rjack in 0 1meg
{jacks}
* supply
Vps ps 0 {supply}
Dps ps pd DP
RPS pd ht 100
C10 ht 0 35u
L10 ht hx 4
R10 hx hb 100
C11 hb 0 20u
R11 hb hc 1k
C12 hc 0 20u
R12 hc hd 4.7k
C13 hd 0 20u
.model DP D(IS=1e-6 N=0.1)
{vibrato}
{normal}
* the second tubes of both channels
RKA ka 0 820
CKA ka 0 25u
C20 p2n an 0.047u
R20 an q 220k
C21 p2v av 0.1u
R21 av 0 50k
R22 av q 220k
* tremolo, at rest
RP5 hb p5 220k
X5 p5 0 k5 ECC83
RK5 k5 0 2.7k
Rlamp hb 0 6.2meg
* phase inverter
C30 q gi 500p
X6 pi gi ki ECC81
X7 pj gj ki ECC81
R30 gi t 1meg
R31 gj t 1meg
R32 ki t 470
R33 t f 22k
R34 f 0 100
R35 fb f 820
C31 gj f 0.1u
RP6 hc pi 82k
RP7 hc pj 100k
C32 pi gu 0.1u
C33 pj gl 0.1u
Vbias bias 0 -52
R36 gu bias 220k
R37 gl bias 220k
* power tubes, two and two as one
R40 gu eu 750
R41 gl el 750
R42 hb su 235
R43 hb sl 235
X8 au eu su 0 6L6GCX2
X9 al el sl 0 6L6GCX2
{output}
{models}
"""

# Two resistors of 68k at each channel. The first jack puts them side by side, the second one makes a divider of them.
FIRST, SECOND = "RJ{0} in g1{0} 34k", "RJ{0} in g1{0} 68k\nRK{0} g1{0} 0 68k"
EMPTY = "RJ{0} 0 g1{0} 34k"
JACKS = {
    "vibrato1": FIRST.format("v") + "\n" + EMPTY.format("n"),
    "vibrato2": SECOND.format("v") + "\n" + EMPTY.format("n"),
    "normal1": FIRST.format("n") + "\n" + EMPTY.format("v"),
}
MODELS = "\n".join((ECC83, ECC81, pentode("6L6GC", 2)))
SUPPLY = 460.7          # so that 450 volts are left at rest


def channel(letter, volume, treble, middle, bass, bright=False):
    """middle: None for the resistor in its place."""
    treble_top, treble_bottom = split(250e3, audio_taper(treble))
    volume_top, volume_bottom = split(1e6, audio_taper(volume))
    return CHANNEL.format(c=letter, treble_top=treble_top, treble_bottom=treble_bottom, volume_top=volume_top, volume_bottom=volume_bottom,
                          bass=ohms(250e3 * audio_taper(bass)), middle="6.8k" if middle is None else ohms(10e3 * audio_taper(middle)), bright="120p" if bright else "1p")


def build(models, source, jacks, vibrato, normal=(0.3, 0.5, None, 0.5)):
    return NETLIST.format(source=source, models=models, jacks=JACKS[jacks], supply=SUPPLY, vibrato=channel("v", *vibrato), normal=channel("n", *normal),
                          output=output(2000, 2.5, 1.31e-3, 22.8, 0.410, 4, 2e-9, 4, SPEAKER_C12N))


CASES = {      # knobs: Volume, Treble, Middle, Bass, Bright
    "clean": (0.10, dict(source=pluck(196.0, 0.05, 6), jacks="vibrato1", vibrato=(0.4, 0.6, 0.5, 0.4))),
    "loud": (0.12, dict(source=pluck(110.0, 0.2, 5), jacks="vibrato1", vibrato=(0.6, 0.5, 0.7, 0.3))),
    "bright": (0.08, dict(source=pluck(440.0, 0.02, 5), jacks="vibrato2", vibrato=(0.5, 1.0, 0.0, 0.0, True))),
    "normal": (0.12, dict(source=pluck(146.8, 0.2, 5), jacks="normal1", vibrato=(0.0, 0.5, 0.5, 0.5), normal=(0.55, 0.7, None, 0.4, True))),
    "full": (0.12, dict(source=pluck(82.4, 0.5, 5), jacks="vibrato1", vibrato=(1.0, 1.0, 1.0, 1.0, True), normal=(1.0, 1.0, None, 1.0, True))),
}

if __name__ == "__main__":
    create("fenda_palco", CASES, build, MODELS, MODELS)
