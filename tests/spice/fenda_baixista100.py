"""Creates the SPICE reference that the Fenda Baixista 100 circuit model is tested against. See reference.py."""

from blackface import SPEAKER_C12N
from reference import audio_taper, create, ohms, pluck
from tubeamp import ECC81, ECC83, output, pentode, split

# Fender Bassman 100, drawing 010303 revision F of CBS Musical Instruments. Here the whole amp is solved at once, with real windings,
# while the plugin cuts it in front of every tube but the first. The guitar is in the first jack of a channel, and the other
# channel is empty. docs/amps/fenda_baixista100.md tells where the values come from that the drawing does not have.
CHANNEL = """RJ{c} {jack} g1{c} 34k
RP1{c} hd p1{c} 100k
X1{c} p1{c} g1{c} k1{c} ECC83
RK1{c} k1{c} 0 1.5k
CK1{c} k1{c} 0 {cathode}
C1{c} p1{c} tt{c} {treble_farads}
R1{c} p1{c} ts{c} 100k
C2{c} ts{c} tb{c} 0.1u
C3{c} ts{c} bm{c} 0.047u
RTa{c} tt{c} tw{c} {treble_top}
RTb{c} tw{c} tb{c} {treble_bottom}
RB{c} tb{c} bm{c} {bass}
RM{c} bm{c} 0 {middle}
C4{c} tw{c} vt{c} {coupling}
RVa{c} vt{c} g2{c} {volume_top}
RVb{c} g2{c} 0 {volume_bottom}
RP2{c} hd p2{c} 100k
X2{c} p2{c} g2{c} ka ECC83
RX{c} p2{c} q 220k"""

NETLIST = """Fenda Baixista 100
{source}
Rjack in 0 1meg
* supply
Vps ps 0 {supply}
Dps ps pd DP
RPS pd ht 100
C10 ht 0 50u
L10 ht hx 4
R10 hx hb 100
C11 hb 0 20u
R11 hb hc 2.2k
C12 hc 0 20u
R12 hc hd 10k
C13 hd 0 20u
.model DP D(IS=1e-6 N=0.1)
{bass}
C5 tsb dp 0.047u
R5 dp 0 {deep}
{normal}
C6 vtn g2n {bright}
* the second tubes of both channels
RKA ka 0 820
CKA ka 0 5u
C20 q mt 0.022u
RMSa mt mw {master_top}
RMSb mw 0 {master_bottom}
* phase inverter
C30 mw gi 0.01u
X6 pi gi ki ECC81
X7 pj gj ki ECC81
R30 gi t 330k
R31 gj t 330k
R32 ki t 470
R33 t f 33k
R34 f 0 100
R35 fb f 820
C31 gj f 0.1u
RP6 hc pi 47k
RP7 hc pj 47k
C32 pi gu 0.1u
C33 pj gl 0.1u
C34 gu 0 2000p
C35 gl 0 2000p
C36 f fy 0.01u
R38 fy gu 220k
Vbias bias 0 -57
R36 gu bias 73k
R37 gl bias 73k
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

MODELS = "\n".join((ECC83, ECC81, pentode("6L6GC", 2)))
SUPPLY = 453.2          # so that 447 volts are left at rest


def channel(letter, plays, volume, treble, middle, bass):
    """middle: None for the resistor in its place."""
    is_bass = letter == "b"
    treble_top, treble_bottom = split(250e3, audio_taper(treble))
    volume_top, volume_bottom = split(1e6, audio_taper(volume))
    return CHANNEL.format(c=letter, jack="in" if plays else "0", treble_top=treble_top, treble_bottom=treble_bottom, volume_top=volume_top, volume_bottom=volume_bottom,
                          bass=ohms(250e3 * audio_taper(bass)), middle="8.2k" if middle is None else ohms(10e3 * audio_taper(middle)),
                          cathode="5u" if is_bass else "25u", treble_farads="500p" if is_bass else "250p", coupling="4.7n" if is_bass else "47n")


def build(models, source, bass=None, normal=None, deep=False, bright=False, master=1.0):
    """bass, normal: Volume, Treble, Middle, Bass of the channel that is played."""
    master_top, master_bottom = split(1e6, audio_taper(master))
    return NETLIST.format(source=source, models=models, supply=SUPPLY, bass=channel("b", bass is not None, *(bass or (0.3, 0.5, None, 0.5))),
                          normal=channel("n", normal is not None, *(normal or (0.3, 0.5, 0.5, 0.5))), deep="1" if deep else "1meg", bright="120p" if bright else "1p",
                          master_top=master_top, master_bottom=master_bottom, output=output(2000, 2.5, 1.31e-3, 22.8, 0.410, 4, 2e-9, 4, SPEAKER_C12N))


CASES = {      # knobs: Volume, Treble, Middle, Bass
    "bass": (0.15, dict(source=pluck(41.2, 0.2, 5), bass=(0.5, 0.5, None, 0.5), master=0.6)),
    "deep": (0.12, dict(source=pluck(82.4, 0.1, 5), bass=(0.6, 0.7, None, 0.3), deep=True, master=0.8)),
    "normal": (0.12, dict(source=pluck(146.8, 0.1, 5), normal=(0.5, 0.6, 0.5, 0.4), master=0.6)),
    "bright": (0.08, dict(source=pluck(440.0, 0.02, 5), normal=(0.4, 1.0, 0.0, 0.0), bright=True)),
    "full": (0.12, dict(source=pluck(82.4, 0.3, 5), normal=(1.0, 1.0, 1.0, 1.0), bright=True)),
}

if __name__ == "__main__":
    create("fenda_baixista100", CASES, build, MODELS, MODELS)
