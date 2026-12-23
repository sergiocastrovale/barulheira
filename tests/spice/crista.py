"""Creates the SPICE reference that the Crista circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, opamp, pluck

# EarthQuaker Devices Plumes as traced by PedalPCB ("Greengage", 2019) and PCB Guitar Mania ("Pluma", 2020).
# They agree on everything but R6: 4.7k and 1k. One owner compared with a real unit and found 4.7k.
# The audio taper of the gain pot rests on one builder's trace: both schematics print B1M. Supply: 9 V less a Schottky diode, and a TC1044 for the negative side.
NETLIST = """Crista
{source}
VP vp 0 8.75
VN vn 0 -8.4
* input buffer
R1 in 0 1meg
R2 in a1 1k
C1 a1 a2 33n
R3 a2 0 10meg
X1 a2 a3 a3 vp vn TL072
C2 a3 b1 1u
R4 b1 0 10k
* clipping amplifier
X2 b1 b2 b3 vp vn TL072
C3 b2 b3 56p
C4 b2 b4 100n
R6 b4 0 4.7k
R5 b2 b5 47k
RG b5 b3 {gain}
{clipping}
* tone
R7 b3 c1 1k
C5 c1 0 47n
R8 c1 0 10k
RTA c1 c2 {tone_low}
RTB c2 c3 {tone_high}
C6 c2 c4 470n
R9 c4 0 330
R10 c3 c5 1k
C7 c3 c5 56p
X3 c1 c3 c5 vp vn TL072
* level
R11 c5 d1 1k
C8 d1 d2 1u
RLA d2 d3 {level_top}
RLB d3 0 {level_bottom}
C9 d3 out 1u
R12 out 0 1meg
{models}
"""

CLIPPING = {
    "led": "D1 b3 b2 LED\nD2 b2 b3 LED",
    "none": "",
    "silicon": "D3 b3 m DN\nD5 m b2 DN\nD4 b2 b3 DN",
}

TL072 = opamp("TL072", 3e6, 13e6, 2.2)
SIMPLE = TL072 + """
.model LED D(IS=3.4e-19 N=1.9 CJO=15p M=0)
.model DN D(IS=2.52n N=1.752 CJO=4p M=0)"""
FULL = TL072 + """
.model LED D(IS=3.4e-19 N=1.9 RS=4 CJO=15p)
.model DN D(IS=2.52n N=1.752 RS=0.568 CJO=4p M=0.4 TT=20n)"""


def w_taper(turn):
    """Slow near both ends. The same curve as dsp::sTaper()."""
    return audio_taper(2 * turn) / 2 if turn < 0.5 else 1 - audio_taper(2 - 2 * turn) / 2


def build(models, source, gain, tone, level, clipping):
    return NETLIST.format(source=source, models=models, clipping=CLIPPING[clipping], gain=ohms(1e6 * audio_taper(gain)),
                          tone_low=ohms(20e3 * w_taper(tone)), tone_high=ohms(20e3 * (1 - w_taper(tone))),
                          level_top=ohms(100e3 * (1 - level)), level_bottom=ohms(100e3 * level))


CASES = {
    "led": (0.12, dict(source=pluck(196.0, 0.25, 6), gain=0.7, tone=0.5, level=0.5, clipping="led")),
    "opamp": (0.12, dict(source=pluck(82.4, 0.5, 5), gain=1.0, tone=0.8, level=1.0, clipping="none")),
    "silicon": (0.10, dict(source=pluck(329.6, 0.15, 5), gain=0.5, tone=0.2, level=0.7, clipping="silicon")),
    "quiet": (0.10, dict(source=pluck(110.0, 0.004, 5), gain=0.0, tone=1.0, level=0.5, clipping="silicon")),
    "bass": (0.15, dict(source=pluck(41.2, 1.0, 4), gain=0.9, tone=0.0, level=0.6, clipping="led")),
}

create("crista", CASES, build, SIMPLE, FULL)
