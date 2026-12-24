"""What the Vox AC30 with Top Boost and the Matchless DC-30 share, for voz_30.py and sem_igual_30.py."""

from reference import audio_taper, ohms
from tubeamp import split

SPEAKER_BLUE = (16, 11.8, 0.4e-3, 0.9e-3, 20.0, 80.0, 90.0, 7.0)
EL84_TRANSFORMER = (4000, 6.3, 5.14e-3, 140.7, 0.720, 16, 1e-9, 16)

# From the grid of the second tube, g2, to the power tubes. The other channel comes in at m, or at the second grid g5.
POWER = """X2 p2 g2 k2 ECC83
RK2 k2 0 1.5k
CK2 k2 0 25u
RP2 hb2 p2 100k
X3 hb2 p2 k3 ECC83
RK3 k3 0 56k
Ctr k3 tt {treble_farads}
RTS k3 ts 100k
C22a ts tb 22n
C22b ts bw 22n
RTa tt tw {treble_top}
RTb tw tb {treble_bottom}
RBa tb bw {bass_top}
RBb bw 0 {bass_bottom}
RBF bw 0 10k
RM1 tw m 220k
CI1 m g4 {to_inverter}
RG4 g4 t 1meg
RG5 g5 t 1meg
X4 p4 g4 k4 ECC83
X5 p5 g5 k4 ECC83
RK4 k4 t 1.2k
RT t 0 47k
RP4 hi p4 100k
RP5 hi p5 100k
CC4 p4 gu {coupling}
CC5 p5 gl {coupling}
RCUT gu cc {cut}
CCUT cc gl {cut_farads}
RLu gu 0 220k
RLl gl 0 220k
RGu gu gup {stopper}
RGl gl glo {stopper}
RSu hs su {screen}
RSl hs sl {screen}
X6 au gup su kk {tubes}
X7 al glo sl kk {tubes}
RKK kk 0 {cathode}
CKK kk 0 250u IC=11
Dps ps pd DP
.model DP D(IS=1e-6 N=0.1)
"""


def power(treble, bass, cut, treble_farads, to_inverter, coupling, cut_farads, cathode, stopper=750, screen=50, tubes="EL84X2"):
    treble_top, treble_bottom = split(1e6, audio_taper(treble))
    bass_bottom, bass_top = split(1e6, audio_taper(bass))  # turned up, the wiper moves towards ground
    return POWER.format(treble_top=treble_top, treble_bottom=treble_bottom, bass_top=bass_top, bass_bottom=bass_bottom, cut=ohms(250e3 * audio_taper(1 - cut)), treble_farads=treble_farads,
                        to_inverter=to_inverter, coupling=coupling, cut_farads=cut_farads, cathode=cathode, stopper=stopper, screen=screen, tubes=tubes)
