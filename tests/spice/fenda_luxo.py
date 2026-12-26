"""Creates the SPICE reference that the Fenda Luxo circuit model is tested against. See reference.py."""

from blackface import SPEAKER_C12N
from reference import audio_taper, create, ohms, pluck
from tubeamp import ECC81, ECC83, output, pentode, rectifier, split

# Fender Deluxe Reverb-Amp, factory drawing "AB763". Here the whole amp is solved at once, with real windings and with both
# channels on the cathode resistors that they share, while the plugin cuts it in front of every tube but the first. Reverb and
# Intensity are at 0, and the tremolo stands still. docs/amps/fenda_luxo.md tells where the values come from that the drawing
# does not have.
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
RM{c} bm{c} 0 6.8k
RVa{c} tw{c} g2{c} {volume_top}
RVb{c} g2{c} 0 {volume_bottom}
RP2{c} hd p2{c} 100k
X2{c} p2{c} g2{c} ka ECC83"""

NETLIST = """Fenda Luxo
{source}
Rjack in 0 1meg
{jacks}
* supply
{rectifier}
C10 ht 0 32u
L10 ht hx 4
R10 hx hb 100
C11 hb 0 16u
R11 hb hc 10k
C12 hc 0 16u
R12 hc hd 10k
C13 hd 0 16u
{vibrato}
{normal}
Cbright twv g2v 47p
* the second tubes of both channels
RKA ka 0 820
CKA ka 0 25u
C20 p2n an 0.047u
R20 an q 220k
C21 p2v av 0.02u
* what drives the springs, at rest
C22 av gd 500p
R22 gd 0 1meg
Xd1 hb 0 kd ECC81
Xd2 hb 0 kd ECC81
RKD kd 0 2.2k
CKD kd 0 25u
* the tube behind them, and the one where both come together
R23 av m 3.3meg
C23 av m 10p
R24 m 0 220k
R25 m 0 470k
RP3 hd p3 100k
X3 p3 m ke ECC83
RP4 hd p4 100k
X4 p4 g4 ke ECC83
RG4 g4 0 220k
C24 p4 w4 3n
R26 w4 0 100k
RKE ke 0 820
CKE ke 0 25u
* tremolo
RP5 hb p5 220k
X5 p5 0 k5 ECC83
RK5 k5 0 2.7k
Rlamp hb 0 2.4meg
C25 p3 n 0.1u
R27 n 0 50k
R28 n q 220k
* phase inverter
C30 q gi 1n
X6 pi gi ki ECC81
X7 pj gj ki ECC81
R30 gi t 1meg
R31 gj t 1meg
R32 ki t 470
R33 t f 22k
R34 f 0 47
R35 fb f 820
C31 gj f 0.1u
RP6 hc pi 82k
RP7 hc pj 100k
C32 pi gu 0.1u
C33 pj gl 0.1u
Vbias bias 0 -35
R36 gu bias 220k
R37 gl bias 220k
* power tubes
R40 gu eu 1.5k
R41 gl el 1.5k
R42 hb su 470
R43 hb sl 470
X8 au eu su 0 6V6GTX1
X9 al el sl 0 6V6GTX1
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
MODELS = "\n".join((ECC83, ECC81, pentode("6V6GT", 1)))


def channel(letter, volume, treble, bass):
    treble_top, treble_bottom = split(250e3, audio_taper(treble))
    volume_top, volume_bottom = split(1e6, audio_taper(volume))
    return CHANNEL.format(c=letter, treble_top=treble_top, treble_bottom=treble_bottom, volume_top=volume_top, volume_bottom=volume_bottom,
                          bass=ohms(250e3 * audio_taper(bass)))


def build(models, source, jacks, vibrato, normal=(0.3, 0.5, 0.5)):
    return NETLIST.format(source=source, models=models, jacks=JACKS[jacks], rectifier=rectifier("ht", 351, 84, 46), vibrato=channel("v", *vibrato),
                          normal=channel("n", *normal), output=output(6600, 21.4, 13.54e-3, 428, 0.410, 8, 0.5e-9, 8, SPEAKER_C12N))


CASES = {      # knobs: Volume, Treble, Bass
    "clean": (0.10, dict(source=pluck(196.0, 0.05, 6), jacks="vibrato1", vibrato=(0.3, 0.6, 0.4))),
    "crunch": (0.12, dict(source=pluck(110.0, 0.2, 5), jacks="vibrato1", vibrato=(0.6, 0.6, 0.3))),
    "full": (0.12, dict(source=pluck(82.4, 0.5, 5), jacks="vibrato1", vibrato=(1.0, 1.0, 1.0), normal=(1.0, 1.0, 1.0))),
    "normal": (0.12, dict(source=pluck(146.8, 0.2, 5), jacks="normal1", vibrato=(0.0, 0.5, 0.5), normal=(0.55, 0.7, 0.4))),
    "quiet": (0.08, dict(source=pluck(440.0, 0.01, 5), jacks="vibrato2", vibrato=(0.5, 0.0, 0.0))),
}

if __name__ == "__main__":
    create("fenda_luxo", CASES, build, MODELS, MODELS)
