"""Fender's amps from 1963 to 1967, Vibrato channel without reverb and tremolo, for fenda_dupla.py, fenda_vibrante.py and fenda_principe.py."""

from reference import audio_taper, ohms
from tubeamp import split

# V1, tone controls, V2 and the way to the grid of the third tube, m
PREAMP = """R1 in g1 34k
X1 p1 g1 k1 ECC83
RK1 k1 0 1.5k
CK1 k1 0 25u
RP1 hd p1 100k
C1 p1 tt 250p
RTS p1 ts 100k
C2 ts tb {bass_farads}
C3 ts bm {middle_farads}
RTa tt tw {treble_top}
RTb tw tb {treble_bottom}
RB tb bm {bass}
RM bm 0 {middle}
RVa tw g2 {volume_top}
RVb g2 0 {volume_bottom}
Cbright tw g2 {bright}
X2 p2 g2 k2 ECC83
RK2 k2 0 {cathode2}
CK2 k2 0 {cathode2_farads}
RP2 hd p2 100k
C4 p2 a2 0.02u
C5 a2 drv 500p
RD drv 0 1meg
RX a2 m {mix}
CX a2 m 10p
RW m 0 470k
"""

SPEAKER_C12N = (8, 6.95, 0.47e-3, 1.1e-3, 8.2, 107.6, 36.2, 5.4)
SPEAKER_C10R = (8, 7.19, 0.32e-3, 0.47e-3, 6.0, 94.6, 39.7, 9.3)

# From the mix tube to the power tubes. Two tubes hear nothing, but share a cathode resistor with one that does, so they play along:
# the second one of the other channel, and the one behind the springs, with Reverb at 0.
LARGE = """X8 p8 0 k2 ECC83
RP8 hd p8 100k
C8n p8 o 0.047u
RO o q 220k
X9 p9 g9 k3 ECC83
RG9 g9 0 220k
RP9 hd p9 100k
C9r p9 w9 3n
RW9 w9 0 100k
RML m 0 220k
X3 p3 m k3 ECC83
RK3 k3 0 820
CK3 k3 0 25u
RP3 hd p3 100k
C6 p3 n 0.1u
RI n 0 50k
RN n q 220k
C7 q g4 1n
X4 p4 g4 k4 ECC81
X5 p5 g5 k4 ECC81
RG4 g4 t 1meg
RG5 g5 t 1meg
RKK k4 t 470
RT t f {tail}
RF f 0 {foot}
RFB fb f 820
C8 g5 f 0.1u
RP4 hc p4 {plate}
RP5 hc p5 100k
C9 p4 gu 0.1u
C10 p5 gl 0.1u
Vbias bias 0 {bias}
RLu gu bias 220k
RLl gl bias 220k
RGu gu gup {stopper}
RGl gl glo {stopper}
RSu hb su {screen}
RSl hb sl {screen}
X10 au gup su 0 {tubes}
X11 al glo sl 0 {tubes}
Vps ps 0 {supply}
Dps ps pd DP
RPS pd ht {supply_ohms}
CHT ht 0 {supply_farads}
LCH ht hx 4
RCH hx hb 100
CHB hb 0 20u
Idrv hb 0 {steady}
R1K hb hc 1k
CHC hc 0 20u
R4K hc hd 4.7k
CHD hd 0 20u
Ioth hd 0 {others}
.model DP D(IS=1e-6 N=0.1)
"""


def preamp(volume, treble, bass, bright, middle, bass_farads, middle_farads, cathode2, cathode2_farads, mix):
    treble_top, treble_bottom = split(250e3, audio_taper(treble))
    volume_top, volume_bottom = split(1e6, audio_taper(volume))
    return PREAMP.format(treble_top=treble_top, treble_bottom=treble_bottom, volume_top=volume_top, volume_bottom=volume_bottom, bass=ohms(250e3 * audio_taper(bass)),
                         middle=ohms(middle), bright="120p" if bright else "1p", bass_farads=bass_farads, middle_farads=middle_farads, cathode2=cathode2,
                         cathode2_farads=cathode2_farads, mix=mix)
