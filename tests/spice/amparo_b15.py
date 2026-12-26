"""Creates the SPICE reference that the Amparo B-15 circuit model is tested against. See reference.py."""

from reference import audio_taper, create, pluck
from tubeamp import T6SL7, output, pentode, rectifier, split

# Ampeg B-15NC, after the maker's drawing of January 1965. It has no part numbers. Here the whole amp is solved at once,
# while the plugin cuts it into four sections. docs/amps/amparo_b15.md tells where the values come from that the drawing does not
# have.
CHANNEL = """* channel {n}: volume before the tone controls
RA{n} pre pa{n} 470k
XA{n} pa{n} g{n} ka{n} T6SL7
RB{n} ka{n} 0 5.6k
CA{n} pa{n} t{n} 22n
RVa{n} t{n} w{n} {volume_top}
RVb{n} w{n} 0 {volume_bottom}
XB{n} pb{n} w{n} kb{n} T6SL7
RD{n} pre pb{n} 220k
RE{n} kb{n} 0 2.2k
CB{n} pb{n} y{n} 22n
RF{n} y{n} bt{n} 220k
RBa{n} bt{n} bw{n} {bass_top}
RBb{n} bw{n} bb{n} {bass_bottom}
CD{n} bt{n} bw{n} 1n
CE{n} bw{n} bb{n} 10n
RG{n} bb{n} 0 22k
RH{n} bw{n} 0 270k
RI{n} bw{n} o{n} 120k
CF{n} y{n} tt{n} 470p
RTa{n} tt{n} o{n} {treble_top}
RTb{n} o{n} tb{n} {treble_bottom}
CG{n} tb{n} 0 4.7n
RM{n} o{n} g3 270k"""

NETLIST = """Amparo B-15
{source}
{jacks}
* supply
{rectifier}
C1 ht 0 40u
R1 ht b1 1k
C2 b1 0 40u
R2 b1 drv 22k
C3 drv 0 20u
R3 b1 pre 22k
C4 pre 0 20u
{first}
{second}
* phase inverter: the second half gets a little of the difference between both plates
X3 p3 g3 k3 T6SL7
R4 drv p3 47k
R5 k3 kc 220
R6 kc 0 1k
C5 kc 0 25u
Rfb k3 fb 10k
X4 p4 g4 kc T6SL7
R7 drv p4 47k
R8 p3 mid 470k
R9 p4 mid 510k
C6 mid g4 22n
R10 g4 0 470k
C7 p3 gu 22n
C8 p4 gl 22n
R11 gu 0 270k
R12 gl 0 270k
* power tubes, both on one resistor, their screens on another
R13 gu eu 1k
R14 gl el 1k
R15 kp 0 250
C9 kp 0 50u
R16 b1 scr 1.5k
X5 au eu scr kp 6L6GCX1
X6 al el scr kp 6L6GCX1
{output}
{models}
"""

# The guitar in one of the three jacks. An empty bass jack puts 100k to ground, which takes a third off the guitar jack.
JACKS = {
    "guitar": "RJ1 in g1 120k\nRJ2 g1 0 220k\nRJ3 g1 0 5.6meg\nRJ4 g2 0 1",
    "bass": "RJ1 in g1 120k\nRJ3 g1 0 5.6meg\nRJ4 g2 0 1",
    "instrument": "RJ1 g1 0 220k\nRJ3 g1 0 5.6meg\nRJ4 in g2 1\nRJ5 g2 0 2.2meg",
}
C15N = (8.0, 6.17, 0.406e-3, 0.943e-3, 6.9, 110.0, 16.2, 5.04)
MODELS = "\n".join((T6SL7, pentode("6L6GC", 1)))
TRANSFORMER = (6500, 21.1, 13.3e-3, 278, 0.41, 8, 0.5e-9)


def channel(number, volume, bass, treble):
    parts = {}
    for name, total, share in (("volume", 1e6, audio_taper(volume)), ("bass", 1e6, audio_taper(bass, 0.1)), ("treble", 1e6, audio_taper(treble, 0.1))):
        parts[name + "_top"], parts[name + "_bottom"] = split(total, share)
    return CHANNEL.format(n=number, **parts)


def build(models, source, jack, first, second):
    return NETLIST.format(source=source, models=models, jacks=JACKS[jack], rectifier=rectifier("ht", 370, 84, 46), first=channel(1, *first), second=channel(2, *second),
                          output=output(*TRANSFORMER, 16, C15N, windings=False))


CASES = {
    "clean": (0.12, dict(source=pluck(98.0, 0.1, 6), jack="bass", first=(0.3, 0.5, 0.5), second=(0.0, 0.5, 0.5))),
    "guitar": (0.12, dict(source=pluck(196.0, 0.2, 5), jack="guitar", first=(0.6, 0.3, 0.8), second=(0.0, 1.0, 0.0))),
    "instrument": (0.12, dict(source=pluck(110.0, 0.1, 5), jack="instrument", first=(0.5, 0.0, 1.0), second=(0.7, 0.8, 0.3))),
    "full": (0.12, dict(source=pluck(55.0, 0.5, 5), jack="bass", first=(1.0, 1.0, 1.0), second=(1.0, 1.0, 1.0))),
}

if __name__ == "__main__":
    create("amparo_b15", CASES, build, MODELS, MODELS)
