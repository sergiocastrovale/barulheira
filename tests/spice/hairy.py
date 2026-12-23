"""Creates the SPICE reference that the Hairy circuit model is tested against. See reference.py."""

from reference import create, ohms, pluck

# Traced by Kit Rae: Version 7C, "Tall Font Green Russian", bigmuffpage.com
NETLIST = """Hairy fuzz core
{source}
VCC vcc 0 9
* input booster
R2 in n1 39k
C1 n1 b4 100n
R14 b4 0 100k
R9 b4 c4 470k
R13 vcc c4 12k
R22 e4 0 390
Q4 c4 b4 e4 QN
* sustain
C4 c4 s3 100n
RSU s3 w {sustain_top}
RSL w s1 {sustain_bottom}
R23 s1 0 1k
C5 w n2 100n
R19 n2 b3 10k
* first clipping stage
R20 b3 0 100k
R17 b3 c3 470k
R18 vcc c3 12k
R21 e3 0 390
Q3 c3 b3 e3 QN
C6 b3 d3 47n
D3 c3 d3 DN
D4 d3 c3 DN
* second clipping stage
C13 c3 n3 100n
R12 n3 b2 10k
R16 b2 0 100k
R15 b2 c2 470k
R11 vcc c2 12k
R10 e2 0 390
Q2 c2 b2 e2 QN
C7 b2 d2 47n
D1 d2 c2 DN
D2 c2 d2 DN
* tone
C9 c2 t3 3.9n
R5 t3 0 22k
R8 c2 t1 20k
C8 t1 0 10n
RTU t3 t2 {tone_top}
RTL t2 t1 {tone_bottom}
C3 t2 b1 100n
* output stage
R7 vcc b1 470k
R3 b1 0 100k
R6 vcc c1 10k
R4 e1 0 2.7k
Q1 c1 b1 e1 QN
C2 c1 out 100n
R26 out 0 100k
* feedback capacitors, lifted by Wicker
{filters}
{models}
"""

FILTERS = "C10 b4 c4 500p\nC12 b3 c3 500p\nC11 b2 c2 500p"

SIMPLE = """.model QN NPN(IS=5.911f BF=1122 NE=1.394 ISE=5.911f VAF=62.37 BR=1.271 CJC=2.5p MJC=0)
.model DN D(IS=2.52n N=1.752 CJO=4p M=0)"""
FULL = """.model QN NPN(IS=5.911f BF=1122 NE=1.394 ISE=5.911f VAF=62.37 IKF=14.92m BR=1.271 NC=2 RC=1.61 RB=10
+ CJC=4.017p MJC=0.3174 VJC=0.75 CJE=4.973p MJE=0.4146 VJE=0.75 TF=821.7p TR=4.673n)
.model DN D(IS=2.52n N=1.752 RS=0.568 CJO=4p M=0.4 TT=20n)"""

def build(models, source, sustain, tone, wicker):
    pot = lambda share: ohms(share * 100e3)
    return NETLIST.format(source=source, models=models, filters="" if wicker else FILTERS,
                          sustain_top=pot(1 - sustain), sustain_bottom=pot(sustain),
                          tone_top=pot(1 - tone), tone_bottom=pot(tone))


CASES = {
    "guitar": (0.12, dict(source=pluck(196.0, 0.25, 6), sustain=0.7, tone=0.5, wicker=False)),
    "bass": (0.15, dict(source=pluck(41.2, 0.4, 4), sustain=1.0, tone=0.3, wicker=False)),
    "wicker": (0.10, dict(source=pluck(329.6, 0.15, 5), sustain=0.5, tone=0.8, wicker=True)),
    "quiet": (0.12, dict(source=pluck(110.0, 0.004, 5), sustain=0.0, tone=0.5, wicker=False)),
    "hot": (0.12, dict(source=pluck(82.4, 2.0, 5), sustain=1.0, tone=1.0, wicker=True)),
}

create("hairy", CASES, build, SIMPLE, FULL)
