"""Creates the SPICE reference that the Marechal 800-2203 circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, pluck

# Marshall JCM800 2203, factory drawings "2203 STD Preamp" (issue 4, 1988) and "2203 STD Output Stage & PSU"
# (issue 6, 1988), with their part numbers. Here the whole amp is solved at once, with real windings, while the
# plugin cuts it into four sections and leaves the transformer out of the equations. docs/amps/marechal_800_2203.md tells
# where the values come from that the drawings do not have.
NETLIST = """Marechal 800-2203
{source}
Rjack in 0 1meg
* supply
Vps ps0 0 {supply}
Dps ps0 ps1 DP
Rps ps1 ht 110
C23 ht 0 100u
LT3 ht ch 5
RT3 ch b2 115
C22 b2 0 100u
R29 b2 bx 10k
C21a bx 0 50u
R8 bx by 10k
C21b by 0 50u
* V1
R3 in g1 68k
R4 by p1 100k
R1 k1 0 2.7k
C1 k1 0 0.68u
C2 p1 k1 100p
X1 p1 g1 k1 ECC83
C3 p1 j 22n
R5 j t 470k
C4 j t 470p
RVR1a t w {gain_top}
RVR1b w 0 {gain_bottom}
C5 t w 1n
R7 by p2 100k
R6 k2 0 10k
X2 p2 w k2 ECC83
C7 p2 a7 22n
R10 a7 g3 470k
C8 a7 g3 470p
R11 g3 0 470k
* V2
R9 k3 0 820
R12 bx p3 100k
X3 p3 g3 k3 ECC83
X4 bx p3 k4 ECC83
R13 k4 0 100k
C10 k4 tt 470p
R15 k4 ts 33k
C11 ts tb 22n
C12 ts mw 22n
RVR3a tt tw {treble_top}
RVR3b tw tb {treble_bottom}
RVR5 tb mt {bass}
RVR4a mt mw {middle_top}
RVR4b mw 0 {middle_bottom}
RVR2a tw mv {master_top}
RVR2b mv 0 {master_bottom}
C9 mv g5 22n
* V3
R17 g5 tail 1meg
X5 p5 g5 k5 ECC83
X6 p6 g6 k5 ECC83
R18 bx p5 82k
R21 bx p6 100k
R16 k5 tail 470
R20 tail foot 10k
R19 tail g6 1meg
C15 g6 foot 0.1u
R23 foot 0 4.7k
R22 fb foot 100k
C17 foot pr 0.1u
RVR6 pr 0 {presence}
C14 p5 gu 22n
C16 p6 gl 22n
C18 gu gl 47p
Vbias bias 0 {bias}
R24 gu bias 220k
R25 gl bias 220k
* V4 to V7, each symbol stands for two tubes
R31 gu gup 2.8k
R32 gl glo 2.8k
R35 b2 su 500
R36 b2 sl 500
X7 au gup su EL34PAIR
X8 al glo sl EL34PAIR
* output transformer, 1700 ohms to 16 ohms
RPu ht hu 15.95
RPl ht hl 15.95
LPu hu au 2.2125
LPl al hl 2.2125
LS 0 s0 {secondary}
K1 LPu LPl 0.9999999
K2 LPu LS 0.9999999
K3 LPl LS 0.9999999
Cw au al 2n
Rs s0 s1 0.320
Lleak s1 out 75.01u
Efb fb 0 out 0 0.5
* speaker, 16 ohms
Re out c1 12.9
Le c1 c2 0.4m
Rl c2 c3 25
Ll c2 c3 0.9m
Rc c3 0 85
Lc c3 0 {cone_henries}
Cc c3 0 {cone_farads}
.model DP D(IS=1e-6 N=0.1)
{models}
"""

# Dempwolf and Zoelzer's triode, as in core/dsp/Tube.h. Pins: plate, grid, cathode.
SIMPLE = """.subckt ECC83 p g k
Bg g k I=6.177e-4*(ln(1+exp(9.901*V(g,k)))/9.901)^1.314+8.025e-8
Bp p k I=2.242e-3*(ln(1+exp(3.4*(V(g,k)+V(p,k)/103.2)))/3.4)^1.26-6.177e-4*(ln(1+exp(9.901*V(g,k)))/9.901)^1.314-8.025e-8
Cgp g p 2.3p
Cgk g k 1.6p
.ends
.subckt EL34PAIR a g s
Bd d 0 V=V(g)+V(s)/11.39+V(a)/155.2
Bk k 0 V=2*1.535e-3*(ln(1+exp(0.1324*V(d)))/0.1324)^1.664
Bo o 0 V=max(V(a),0)*max(V(d)*2.123e-3,0)+(max(V(a),0)*0.01251)^2
Bh h 0 V=0.916*V(o)/(1+V(o))
Ba a 0 I=V(k)*V(h)
Bs s 0 I=V(k)*(1-V(h))
Bg g 0 I=2*6e-4*(ln(1+exp(6*V(g)))/6)^1.5
Cg g 0 30.4p
Cga g a 2.2p
.ends"""


def build(models, source, gain, master, bass, middle, treble, presence):
    split = lambda total, share: (ohms(total * (1 - share)), ohms(total * share))
    gain_top, gain_bottom = split(1e6, audio_taper(gain))
    treble_top, treble_bottom = split(220e3, treble)
    middle_top, middle_bottom = split(22e3, middle)
    master_top, master_bottom = split(1e6, audio_taper(master))
    omega, quality = 6.283185307 * 120, 6.0
    return NETLIST.format(source=source, models=models, gain_top=gain_top, gain_bottom=gain_bottom, treble_top=treble_top, treble_bottom=treble_bottom,
                          bass=ohms(1e6 * audio_taper(bass)), middle_top=middle_top, middle_bottom=middle_bottom, master_top=master_top,
                          master_bottom=master_bottom, presence=ohms(22e3 * (1 - presence)), supply=SUPPLY, bias=BIAS, secondary=2.2125 * 16 / 425,
                          cone_henries=85 / (omega * quality), cone_farads=quality / (omega * 85))


SUPPLY, BIAS = 488.5, -40.4

CASES = {
    "clean": (0.10, dict(source=pluck(196.0, 0.03, 6), gain=0.25, master=0.5, bass=0.5, middle=0.5, treble=0.5, presence=0.5)),
    "crunch": (0.12, dict(source=pluck(110.0, 0.2, 5), gain=0.5, master=0.4, bass=0.5, middle=0.6, treble=0.6, presence=0.4)),
    "lead": (0.12, dict(source=pluck(329.6, 0.2, 5), gain=0.9, master=0.7, bass=0.7, middle=0.8, treble=0.7, presence=0.7)),
    "full": (0.12, dict(source=pluck(82.4, 0.6, 5), gain=1.0, master=1.0, bass=1.0, middle=1.0, treble=1.0, presence=1.0)),
    "quiet": (0.08, dict(source=pluck(440.0, 0.002, 5), gain=0.4, master=0.3, bass=0.3, middle=0.0, treble=1.0, presence=0.0)),
}

if __name__ == "__main__":
    create("marechal_800_2203", CASES, build, SIMPLE, SIMPLE)
