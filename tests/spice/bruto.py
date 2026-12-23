"""Creates the SPICE reference that the Bruto circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, opamp, pluck

# Friedman BE-OD. Four documents that probably go back to one trace (GuitarPCB "Best Ever OD", PCB Guitar
# Mania "Freeman", PedalPCB "Thermionic Distortion", "Fried Egg" of 2022). They only differ in the trimmer,
# 30k in the first and 100k in the others. Part numbers are GuitarPCB's here, and PedalPCB's in BrutoCircuit.h.
# The original uses BAV99 diodes, two 1N4148 in one case. Supply: 9 V less a Schottky diode and 10 ohms. VB is the buffered half of it.
NETLIST = """Bruto
{source}
VP vp 0 8.67
VB vb 0 4.335
* input
R1 in 0 1meg
C1 in a1 22n
R2 a1 vb 470k
R3 a1 a2 10k
C2 a2 0 47p
X1 a2 a3 a4 vp 0 TL072
R4 a3 vb 22k
R5 a3 a4 39k
* tight
C3 a4 b1 10n
R6 b1 b0 4.7k
RT b0 vb {tight}
R7 b1 b2 10k
C4 b2 0 1n
* gain
X2 b2 b3 b4 vp 0 TL072
R8 b3 b5 22k
C5 b5 0 100n
C6 b3 b4 47p
R9 b3 b6 22k
RG b6 b4 {gain}
D1 b6 b4 LED
D2 b4 b6 LED
* second clipping
C7 b4 c1 47n
R10 c1 c2 22k
X3 vb c2 c3 vp 0 TL072
R12 c2 c3 220k
R11 c2 c4 22k
D3 c4 c5 DN
D4 c5 c3 DN
D5 c3 c6 DN
D6 c6 c4 DN
C8 c4 c3 120p
* inside trimmer
R13 c3 d1 10k
X4 vb d1 d2 vp 0 TL072
R14 d1 d3 10k
RTR d3 d2 {trim}
C9 d3 d2 100p
* presence, third clipping, treble
RP d2 e1 {presence}
R15 e1 e2 2.2k
C10 e2 0 10n
D7 e2 vb LED
D8 vb e2 LED
RTA e2 e3 {treble_top}
RTB e3 e4 {treble_bottom}
C11 e4 0 4.7n
* bass
X5 e3 f1 f2 vp 0 TL072
C12 f1 f2 22n
R16 f1 f3 33k
R17 f3 f2 33k
C13 f3 f4 220n
RB f4 0 {bass}
* output
C14 f2 g1 220n
R18 g1 g2 10k
RVA g2 out {volume_top}
RVB out 0 {volume_bottom}
{models}
"""

TL072 = opamp("TL072", 3e6, 13e6, 2.2)
SIMPLE = TL072 + """
.model LED D(IS=3.4e-19 N=1.9 CJO=15p M=0)
.model DN D(IS=2.52n N=1.752 CJO=1.5p M=0)"""
FULL = TL072 + """
.model LED D(IS=3.4e-19 N=1.9 RS=4 CJO=15p)
.model DN D(IS=2.52n N=1.752 RS=0.568 CJO=1.5p M=0.4 TT=6n)"""


def build(models, source, gain, tight, bass, treble, presence, volume, trim):
    return NETLIST.format(source=source, models=models, gain=ohms(1e6 * gain), tight=ohms(100e3 * audio_taper(1 - tight)),
                          trim=ohms(100e3 * trim), presence=ohms(10e3 * audio_taper(1 - presence)), bass=ohms(100e3 * audio_taper(1 - bass)),
                          treble_top=ohms(100e3 * (1 - treble)), treble_bottom=ohms(100e3 * treble),
                          volume_top=ohms(50e3 * (1 - audio_taper(volume))), volume_bottom=ohms(50e3 * audio_taper(volume)))


CASES = {
    "guitar": (0.12, dict(source=pluck(196.0, 0.25, 6), gain=0.6, tight=0.5, bass=0.5, treble=0.5, presence=0.5, volume=0.5, trim=0.5)),
    "full": (0.12, dict(source=pluck(82.4, 0.6, 5), gain=1.0, tight=0.0, bass=1.0, treble=1.0, presence=1.0, volume=1.0, trim=1.0)),
    "tight": (0.10, dict(source=pluck(329.6, 0.15, 5), gain=0.8, tight=1.0, bass=0.2, treble=0.7, presence=0.8, volume=0.7, trim=0.3)),
    "quiet": (0.10, dict(source=pluck(110.0, 0.004, 5), gain=0.0, tight=0.3, bass=0.0, treble=0.0, presence=0.0, volume=0.5, trim=0.2)),
    "bass": (0.15, dict(source=pluck(41.2, 0.4, 4), gain=0.3, tight=0.0, bass=0.7, treble=0.3, presence=0.3, volume=0.6, trim=0.5)),
}

create("bruto", CASES, build, SIMPLE, FULL)
