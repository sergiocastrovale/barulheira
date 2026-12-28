"""Creates the SPICE reference that the Pelucia circuit model is tested against. See reference.py."""

from reference import create, ohms, opamp, pluck

# Electro-Harmonix Big Muff of 1978 with op amps, as traced by Aion FX ("Corvus"), part numbers from there. Without the tone bypass, as in the "V4",
# and with a linear Volume pot, see docs/pedals/pelucia.md.
NETLIST = """Pelucia
{source}
VCC vcc 0 9
VA va 0 4.5
VB vb 0 4.945055
C1 in a1 150n
R1 a1 a2 56k
X1 va a2 a3 vcc 0 RC4558
R2 a2 a3 330k
R3 a3 b1 10k
R4 b1 b2 47k
C2 b2 0 10n
C3 b1 b4 4.7n
X2 b2 b3 b4 vcc 0 RC4558
R5 b3 b4 560k
R6 b3 b5 62k
C4 b5 0 10u
RSA b4 c1 {sustain_top}
RSB c1 c2 {sustain_bottom}
R7 c2 b5 47
C5 c1 c3 1u
R8 c3 c4 8.2k
X3 vb c4 c5 vcc 0 LM741
R9 c4 c5 470k
C6 c4 c5 330p
D2 c4 c6 DN
D3 c6 c7 DN
D4 c7 c5 DN
D5 c5 c8 DN
D6 c8 c9 DN
D7 c9 c4 DN
C8 c5 d1 100n
R11 d1 0 1.2k
C7 c5 d2 1u
R10 d2 d3 5.6k
C9 d3 0 120n
RTA d1 d4 {tone_high}
RTB d4 d3 {tone_low}
RVA d4 out {volume_top}
RVB out 0 {volume_bottom}
R14 out 0 100k
{models}
"""

PARTS = opamp("RC4558", 3e6, 1.7e6, 1.7) + "\n" + opamp("LM741", 1e6, 0.5e6, 1.63)
SIMPLE = PARTS + """
.model DN D(IS=2.52n N=1.752)"""
FULL = PARTS + """
.model DN D(IS=2.52n N=1.752 RS=0.568 CJO=4p M=0.4 TT=20n)"""


def build(models, source, volume, tone, sustain):
    return NETLIST.format(source=source, models=models, sustain_top=ohms(10e3 * (1 - sustain)), sustain_bottom=ohms(10e3 * sustain),
                          tone_high=ohms(10e3 * (1 - tone)), tone_low=ohms(10e3 * tone), volume_top=ohms(100e3 * (1 - volume)), volume_bottom=ohms(100e3 * volume))


CASES = {
    "guitar": (0.12, dict(source=pluck(196.0, 0.25, 6), volume=0.6, tone=0.5, sustain=0.6)),
    "full": (0.12, dict(source=pluck(82.4, 0.5, 5), volume=1.0, tone=1.0, sustain=1.0)),
    "clean": (0.10, dict(source=pluck(329.6, 0.01, 5), volume=0.8, tone=0.0, sustain=0.1)),
    "quiet": (0.10, dict(source=pluck(110.0, 0.003, 5), volume=0.7, tone=0.7, sustain=0.8)),
    "bass": (0.15, dict(source=pluck(41.2, 0.4, 4), volume=0.7, tone=0.3, sustain=0.5)),
}

create("pelucia", CASES, build, SIMPLE, FULL)
