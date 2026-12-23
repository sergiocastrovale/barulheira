"""Creates the SPICE reference that the Saudade circuit model is tested against. See reference.py.

Modulation is off and the clock stands still, so the delay chips are a transmission line. The two halves
of the NE570 are written out from its data sheet: a gain cell controlled by the average of the rectified signal.
"""

from reference import audio_taper, create, ohms, pluck

# Part numbers of the TotalRecall trace of the Deluxe Memory Man. docs/pedals/saudade.md tells why.
NETLIST = """Saudade
{source}
* clean signal and feedback
R6 in p 100k
C4 in p 1.2n
C31 ve f1 470n
R45 f1 f2 1k
C32 f2 0 47n
RFT f2 f3 {feedback_top}
RFB f3 0 {feedback_bottom}
C33 f3 f4 22n
R46 f4 p 100k
EM m 0 p 0 2
* compressor
C6 m c1 220n
RC c1 0 15454.545
BC vc 0 V=({clip_c})
BCA ca 0 V=abs(V(vc))
RCA ca level1 10k
C8 level1 0 1u
* filter before the chips
R12 vc a1 24k
R13 a1 0 51k
R14 a1 a2 16k
C11 a1 a4 2.7n
C12 a2 0 2.7n
X1 a2 a3 a4 IDEAL
R15 a4 a3 33k
R16 a3 0 33k
R17 a4 a5 1k
C13 a5 0 33n
* four chips
BX x 0 V=(V(a5)/1.36)/(1+(V(a5)/1.36/1.3)^4)^0.25
RS x x1 50
T1 x1 0 y 0 Z0=50 TD={delay}
RL y 0 50
BY z 0 V=(2*V(y))/(1+(2*V(y)/1.3)^4)^0.25/{after_gain}
* filters after the chips
R29 z b1 16k
R30 b1 b2 16k
C17 b1 b4 2.7n
C18 b2 0 2.7n
X2 b2 b3 b4 IDEAL
R31 b4 b3 33.2k
R32 b3 0 24.3k
R33 b4 b5 470
C20 b5 0 47n
R34 b5 b6 15k
R35 b6 b7 16k
C21 b6 b9 2.7n
C22 b7 0 2.7n
X3 b7 b8 b9 IDEAL
R36 b9 b8 15k
R37 b8 0 39k
C24 b9 g 1u
RG g 0 6666.667
* expander
BEA ea 0 V=abs(V(g))
REA ea level2 10k
C25 level2 0 1u
BE ve 0 V=({clip_e})
* treble down, and the mix
R42 ve d1 240k
R43 d1 d2 180k
C28 d1 d2 150p
R44 d1 d3 330k
C29 d3 d2 120p
X4 0 d1 d2 IDEAL
BO out 0 V=1.41*({dry}*V(in)-{wet}*V(d2))
.subckt IDEAL p m o
E1 o 0 p m 1e7
.ends
{models}
"""

COMPRESSED = "V(c1)*14000/15454.545/max(V(level1),0.001)"
EXPANDED = "V(g)*max(V(level2)-0.006,0)*27500/14000"


def clip(expression):
    return f"({expression})/(1+(({expression})/4)^4)^0.25"


def build(models, source, delay, blend, feedback):
    seconds = 0.030 + 0.520 * delay
    turn = audio_taper(feedback)
    # Charge left behind and arriving with the next samples adds 0.14 samples, holding half a sample.
    return NETLIST.format(source=source, models=models, delay=repr(seconds * (1 + 0.64 / 4096)), after_gain=repr((1 + 33.2 / 24.3) * (1 + 15 / 39)),
                          feedback_top=ohms(10e3 * (1 - turn)), feedback_bottom=ohms(10e3 * turn), dry=1 - blend, wet=blend,
                          clip_c=clip(COMPRESSED), clip_e=clip(EXPANDED))


CASES = {
    "guitar": (0.20, dict(source=pluck(196.0, 0.25, 12), delay=0.0, blend=0.5, feedback=0.6)),
    "wet": (0.20, dict(source=pluck(329.6, 0.10, 12), delay=0.02, blend=1.0, feedback=0.8)),
    "hot": (0.20, dict(source=pluck(110.0, 1.00, 8), delay=0.0, blend=1.0, feedback=0.3)),
    "quiet": (0.20, dict(source=pluck(440.0, 0.01, 8), delay=0.01, blend=0.7, feedback=0.0)),
}

create("saudade", CASES, build, "", "")
