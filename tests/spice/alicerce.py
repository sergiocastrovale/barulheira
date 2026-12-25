"""Creates the SPICE reference that the Alicerce circuit model is tested against. See reference.py."""

from reference import create, ohms, opamp, pluck

# Tech 21 SansAmp Bass Driver DI, first version with one slide switch, as traced from two units by kanengomibako
# ("Tech 21 SansAmp Bass Driver DI V1 Early Model", 2022). Up to the 1/4" output with the effect switched on.
# Left out: the switching logic, the XLR output, and the clean path of the bypass.
NETLIST = """Alicerce
{source}
VCC vcc 0 {supply}
VB vb 0 {half}
* input buffer
C4 in a1 47n
R10 a1 a2 10k
R2 a2 vb 1meg
X1B a2 a3 a3 vcc 0 FOLLOW
* notch and presence
R16 a3 b1 100k
C19 a3 b2 22n
R3 b2 vb 2.2k
C18 b2 b3 22n
C17 b3 b1 22n
R11 b3 vb 22k
C26 b1 b4 22n
R22 b4 vb 100k
X3B b4 b5 b6 vcc 0 TLC
R26 b5 b6 330k
C32 b5 b6 100p
C31 b5 b7 10n
R24 b7 b8 3.3k
RV5 b8 vb {presence}
* drive
X3A b6 c1 c2 vcc 0 TLC
R25 c1 c2 330k
C28 c1 c2 100p
R23 c1 c3 3.3k
RV1 c3 vb {drive}
* filters
R17 c2 d1 10k
R12 d1 vb 22k
R48 d1 d2 22k
R18 d2 d3 10k
C23 d3 vb 47n
C14 d2 d5 10n
R49 d2 d4 22k
C13 d4 vb 470p
X3C d4 d5 d5 vcc 0 FOLLOW
R35 d5 e1 33k
C33 e1 e3 2.2n
R34 e1 e2 33k
C34 e2 vb 1n
X3D e2 e3 e3 vcc 0 FOLLOW
R36 e3 e4 22k
C27 e3 e5 22n
C30 e4 e5 47n
R9 e5 vb 6.2k
X1A e4 e6 e6 vcc 0 FOLLOW
* blend and level
C1 a3 f1 2.2u
C12 e6 f2 47n
RV6A f1 f3 {clean_side}
RV6B f2 f3 {driven_side}
RV4A f3 f4 {level_top}
RV4B f4 f5 {level_bottom}
R50 f5 vb 1k
X4A f4 f6 f6 vcc 0 FOLLOW
R4 f6 g1 10k
R30 g1 g2 22k
C22 g1 g2 22p
X4B vb g1 g2 vcc 0 TLC
* bass and treble
C25 g2 h1 2.2u
C21 h1 h2 10n
R51 h2 h3 10k
RV2A h3 h4 {treble_in}
RV2B h4 h5 {treble_out}
C20 h5 h9 10n
R14 h4 h8 3.3k
R52 h1 h6 10k
RV3A h6 h7 {bass_in}
C16 h6 h7 22n
RV3B h7 h10 {bass_out}
C15 h7 h10 22n
R54 h10 h9 10k
R53 h7 h8 10k
R28 h8 h9 1meg
C29 h8 h9 22p
X4C vb h8 h9 vcc 0 TLC
* output
R33 h9 i1 1k
C7 i1 i2 2.2u
R55 i2 vb 1meg
RT1 i2 i3 {switch}
R56 i3 vb 1meg
C10 i3 i4 2.2u
R29 i4 vb 10k
R20 i4 i5 22k
R21 i5 vb 3.3k
X4D i4 i6 i6 vcc 0 FOLLOW
C9 i6 i7 47u
R1 i7 0 100k
R13 i7 out 1k
RL out 0 1meg
{models}
"""

# TLC2264 and TLC2262: rail to rail at the output, but the inputs stop working 0.8 V before the positive supply.
SIMPLE = opamp("TLC", 0.71e6, 0.55e6, 0.685) + "\n" + opamp("FOLLOW", 0.71e6, 0.55e6, 0.685 + 0.8, 0.685)


def build(models, source, presence, drive, bass, treble, blend, level, supply=8.1):
    knob = 100e3
    return NETLIST.format(source=source, models=models, supply=supply, half=supply / 2, switch="100",
                          presence=ohms(knob * (1 - presence)), drive=ohms(knob * (1 - drive)),
                          clean_side=ohms(knob * blend), driven_side=ohms(knob * (1 - blend)),
                          level_top=ohms(knob * (1 - level)), level_bottom=ohms(knob * level),
                          treble_in=ohms(knob * (1 - treble)), treble_out=ohms(knob * treble),
                          bass_in=ohms(knob * (1 - bass)), bass_out=ohms(knob * bass))


CASES = {
    "bass": (0.15, dict(source=pluck(41.2, 0.3, 4), presence=0.5, drive=0.5, bass=0.5, treble=0.5, blend=1.0, level=0.5)),
    "full": (0.12, dict(source=pluck(55.0, 0.6, 5), presence=1.0, drive=1.0, bass=0.8, treble=0.8, blend=1.0, level=0.9)),
    "clean": (0.12, dict(source=pluck(73.4, 0.4, 5), presence=0.2, drive=0.1, bass=0.6, treble=0.4, blend=0.5, level=0.7)),
    "quiet": (0.12, dict(source=pluck(98.0, 0.003, 5), presence=0.7, drive=0.8, bass=0.3, treble=0.7, blend=1.0, level=0.6)),
    "guitar": (0.10, dict(source=pluck(196.0, 0.25, 6), presence=0.6, drive=0.7, bass=0.5, treble=0.3, blend=0.9, level=0.6)),
    "phantom": (0.12, dict(source=pluck(55.0, 0.6, 5), presence=0.4, drive=0.9, bass=0.7, treble=0.6, blend=1.0, level=0.8, supply=10.0)),
}

create("alicerce", CASES, build, SIMPLE, SIMPLE)
