"""Creates the SPICE reference that the Marechal Três-em-Um circuit model is tested against. See reference.py."""

from marechal_800_2203 import SIMPLE
from reference import audio_taper, create, ohms, pluck

# A Marshall Super Lead with one more tube in front and a master volume, after Richard Baines' drawing of 2005. Here the whole
# amp is solved at once, with real windings, while the plugin cuts it into four sections and leaves the transformer out of the
# equations. docs/amps/marechal_tres.md tells where the values come from that the drawing does not have.
NETLIST = """Marechal Tres
{source}
* supply
Vps ps0 0 {supply}
Dps ps0 ps1 DP
Rps ps1 ht 110
Cht ht 0 50u
Lch ht ch 5
Rch ch b2 115
Cb2 b2 0 50u
R26 b2 b3 18.2k
Cb3 b3 0 100u
R15 b3 b4 10k
Cb4 b4 0 50u
R14 b4 b5 10k
Cb5 b5 0 50u
* V0, and where the guitar goes
R0 in g0 34k
Rp0 b5 p0 100k
Rk0 k0 0 2.7k
Ck0 k0 0 680n
X0 p0 g0 k0 ECC83
C0 p0 t0 22n
RL0 t0 0 470k
RGa t0 w0 {gain_top}
RGb w0 0 {gain_bottom}
{routes}
* V1, bright channel
R8 b5 p1 100k
R1 k1 0 2.7k
C1 k1 0 680n
X1 p1 g1 k1 ECC83
C4 p1 t1 2.2n
RL1a t1 w1 {upper1}
RL1b w1 0 {lower1}
R9 w1 g3 470k
C6 w1 g3 500p
* V1, normal channel
R7 b5 p2 100k
R2 k2 0 820
C2 k2 0 330u
X2 p2 g2 k2 ECC83
C3 p2 t2 22n
RL2a t2 w2 {upper2}
RL2b w2 0 {lower2}
R10 w2 g3 470k
* V2
R11 k3 0 820
Rp3 b4 p3 100k
X3 p3 g3 k3 ECC83
X4 b4 p3 k4 ECC83
R12 k4 0 100k
C8 k4 tt 500p
R13 k4 ts 33k
C9 ts tb 22n
C10 ts mw 22n
RTa tt tw {treble_top}
RTb tw tb {treble_bottom}
RB tb mt {bass}
RMa mt mw {middle_top}
RMb mw 0 {middle_bottom}
RVa tw vm {master_top}
RVb vm 0 {master_bottom}
C11 vm g5 22n
* V3
R16 g5 tail 1meg
X5 p5 g5 k5 ECC83
X6 p6 g6 k5 ECC83
R22 b3 p5 82k
R25 b3 p6 100k
R17 k5 tail 470
R20 tail foot 10k
R19 tail g6 1meg
C13 g6 foot 0.1u
R21 fb foot 47k
RPa foot pr {presence_top}
RPb pr 0 {presence_bottom}
C12 foot pr 0.1u
C14 p5 gu 22n
C16 p6 gl 22n
C15 gu gl 47p
Vbias bias 0 {bias}
R23 gu bias 220k
R24 gl bias 220k
* V4 to V7, each symbol stands for two tubes
Rgu gu gup 750
Rgl gl glo 750
Rsu b2 su 500
Rsl b2 sl 500
X7 au gup su EL34PAIR
X8 al glo sl EL34PAIR
* output transformer, 1700 ohms to 16 ohms, feedback from the 8 ohms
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
Efb fb 0 out 0 0.70710678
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

# The guitar goes through V0 or not, and to one half of V1 or both.
ROUTES = {
    (False, False): "Rg1 in g1 34k\nRg2 g2 0 34k",
    (False, True): "Rg1 in g1 34k\nRg2 in g2 34k",
    (True, False): "Rg1 w0 g1 34k\nRg2 g2 0 34k",
    (True, True): "Rg1 w0 g1 34k\nRg2 w0 g2 34k",
}


def build(models, source, gain, loudness1, loudness2, bass, middle, treble, presence, master, boost=True, jump=False):
    split = lambda total, share: (ohms(total * (1 - share)), ohms(total * share))
    gain_top, gain_bottom = split(1e6, audio_taper(gain))
    master_top, master_bottom = split(1e6, audio_taper(master))
    upper1, lower1 = split(1e6, audio_taper(loudness1))
    upper2, lower2 = split(1e6, audio_taper(loudness2))
    treble_top, treble_bottom = split(250e3, treble)
    middle_top, middle_bottom = split(25e3, middle)
    presence_top, presence_bottom = split(5e3, 1 - presence)
    omega, quality = 6.283185307 * 120, 6.0
    return NETLIST.format(source=source, models=models, routes=ROUTES[boost, jump], gain_top=gain_top, gain_bottom=gain_bottom, master_top=master_top, master_bottom=master_bottom, upper1=upper1, lower1=lower1, upper2=upper2, lower2=lower2, treble_top=treble_top,
                          treble_bottom=treble_bottom, bass=ohms(1e6 * audio_taper(bass)), middle_top=middle_top, middle_bottom=middle_bottom, presence_top=presence_top,
                          presence_bottom=presence_bottom, supply=SUPPLY, bias=BIAS, secondary=2.2125 * 16 / 425, cone_henries=85 / (omega * quality), cone_farads=quality / (omega * 85))


SUPPLY, BIAS = 499.1, -41.0

CASES = {
    "clean": (0.10, dict(source=pluck(196.0, 0.03, 6), gain=0.0, loudness1=0.4, loudness2=0.0, bass=0.5, middle=0.5, treble=0.5, presence=0.5, master=0.6, boost=False)),
    "plain": (0.12, dict(source=pluck(146.8, 0.2, 5), gain=0.0, loudness1=0.7, loudness2=0.4, bass=0.4, middle=0.6, treble=0.6, presence=0.3, master=1.0, boost=False, jump=True)),
    "crunch": (0.12, dict(source=pluck(110.0, 0.1, 5), gain=0.3, loudness1=0.5, loudness2=0.0, bass=0.3, middle=0.7, treble=0.6, presence=0.4, master=0.5)),
    "lead": (0.12, dict(source=pluck(220.0, 0.2, 5), gain=0.7, loudness1=0.7, loudness2=0.3, bass=0.4, middle=0.8, treble=0.6, presence=0.5, master=0.3, jump=True)),
    "full": (0.12, dict(source=pluck(82.4, 0.6, 5), gain=1.0, loudness1=1.0, loudness2=1.0, bass=1.0, middle=1.0, treble=1.0, presence=1.0, master=1.0, jump=True)),
    "quiet": (0.08, dict(source=pluck(440.0, 0.003, 5), gain=0.5, loudness1=0.4, loudness2=0.0, bass=0.2, middle=0.0, treble=1.0, presence=0.0, master=0.4)),
}

if __name__ == "__main__":
    create("marechal_tres", CASES, build, SIMPLE, SIMPLE)
