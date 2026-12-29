"""Creates the SPICE reference that the Repete circuit model is tested against. See reference.py.

The converters and the memory are a transmission line. A real one holds every sample until the next one,
which adds half a sample of delay and costs 0.05 dB at 5 kHz with the clock at its fastest, as here.

    python3 tests/spice/repete.py --models full     also tells how much the simple models change
"""

from reference import create, ohms, opamp, pluck

# Boss DD-2 and DD-3, service notes of September 1986. There are two R40, the one of the expander is R40b here.
NETLIST = """repete
{source}
VCC vcc 0 9
VB vb 0 4.5
* input
R1 in a 10k
C1 a g 27n
R2 g vb 1meg
J1 vcc g s JF
R3 s 0 33k
Q2 vcc s x Q
R4 x 0 10k
C3 x direct 1u
R5 direct 0 100k
C2 x b 1u
R7 b m 47k
C4 b b2 4.7n
R8 b2 m 10k
R12 m p 33k
C5 m p 33p
X1 vb m p vcc 0 M5218
* filter before the converter
XF1 p f1 vcc LOW PARAMS: CA=4.7n CB=2.7n
XF2 f1 f2 vcc LOW PARAMS: CA=6.8n CB=470p
XF3 f2 f3 vcc LOW PARAMS: CA=18n CB=220p
* compressor: I(VS) is what flows into it
C18 f3 h 10u
R28 h sum 47k
C19 h h2 2.7n
R29 h2 sum 22k
C26 back j 1u
R33 j sum 47k
C25 j j2 2.7n
R31 j2 sum 22k
VS sum 0 0
BC comp 0 V=ends(I(VS)*14000/(0.66888*0.66888)/max(V(lc),0.001))
.func ends(x) {{x/(1+(x/2.8)^4)^0.25}}
BLC lc1 0 V=abs(V(comp))
RLC lc1 lc 10k
CLC lc 0 0.68u
* converters and memory
BD d0 0 V=min(max(V(comp),-2.02174),2.43478)
RD d0 d1 50
TD d1 0 d2 0 Z0=50 TD={delay} REL=1e6 ABS=1e6
RE d2 0 50
ED d3 0 d2 0 2
* filter behind them
C39 d3 k 1u
R50 k vb 330k
XF4 k f4 vcc LOW PARAMS: CA=2.7n CB=1.2n
XF5 f4 f5 vcc LOW PARAMS: CA=6.8n CB=150p
* expander
C34 f5 l1 10u
R40b l1 pins 2.7k
RP pins 0 6.6667k
BLE le1 0 V=abs(V(pins))
RLE le1 le 10k
CLE le 0 0.68u
BE 0 e1 I=V(pins)*V(le)/14000
R42 e1 e2 47k
C20 e1 e3 2.7n
R41 e3 e2 22k
EE e2 0 0 e1 1e6
BX echo 0 V=-V(e2)/(1+(V(e2)/3.9)^8)^0.125
* knobs
C29 echo o1 1u
R37 o1 vb 1meg
R38 o1 vb 1meg
C28 o1 top 1u
RA top back {feedback_top}
RB back 0 {feedback_bottom}
RC top loud {level_top}
RD2 loud 0 {level_bottom}
* mixer, takes the treble back
R13 {dry} n 33.3k
C13 loud o2 1u
R14 o2 n 33k
R16 n mix 47k
C12 n mix 33p
C10 n o3 4.7n
R15 o3 mix 10k
X2 vb n mix vcc 0 M5218
C11 mix out 1u
R18 out 0 100k
.subckt LOW in e vcc PARAMS: CA=1n CB=1n
R1 in a 10k
R2 a b 10k
C1 a e {{CA}}
C2 b 0 {{CB}}
Q1 vcc b e Q
R3 e 0 10k
.ends
{models}
"""

SIMPLE = opamp("M5218", 7e6, 1e9, 1.71) + "\n.model Q NPN(IS=2e-14 BF=300 BR=1 VAF=100)\n.model JF NJF(VTO=-1.2 BETA=0.7m IS=1e-16)"
FULL = opamp("M5218", 7e6, 2.2e6, 1.71) + "\n.model Q NPN(IS=2e-14 BF=300 BR=1 VAF=100 RB=50 RC=1 CJE=8p CJC=3.5p TF=0.6n)\n.model JF NJF(VTO=-1.2 BETA=0.7m IS=1e-16 CGS=8p CGD=2.6p)"


def build(models, source, feedback, level, samples=1024, only_echoes=False):
    return NETLIST.format(source=source, models=models, delay=repr((samples + 0.5) / 82500), dry="vb" if only_echoes else "p",
                          feedback_top=ohms(50e3 * (1 - feedback)), feedback_bottom=ohms(50e3 * feedback), level_top=ohms(50e3 * (1 - level)), level_bottom=ohms(50e3 * level))


CASES = {
    "guitar": (0.20, dict(source=pluck(196.0, 0.15, 6), feedback=0.4, level=0.7)),
    "loud": (0.20, dict(source=pluck(110.0, 0.80, 5), feedback=0.6, level=1.0)),
    "quiet": (0.20, dict(source=pluck(329.6, 0.004, 5), feedback=0.3, level=0.5)),
    "echoes": (0.25, dict(source=pluck(146.8, 0.20, 5), feedback=0.8, level=1.0, samples=4096, only_echoes=True)),
}

# At rest the compressor amplifies so much that the usual tolerances are never met.
create("repete", CASES, build, SIMPLE, FULL, tolerances="abstol=1e-10 vntol=1e-6 itl4=100")
