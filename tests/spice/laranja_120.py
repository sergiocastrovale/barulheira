"""Creates the SPICE reference that the Laranja 120 circuit model is tested against. See reference.py."""

from reference import audio_taper, create, pluck
from tubeamp import ECC83, output, pentode, rectifier, split

# Orange OR120 Graphic Mk II, the maker's drawing of 10 January 1974. The whole amp at once. The plugin cuts it in front of V1B, V2A and the
# power tubes. docs/amps/laranja_120.md tells where the values come from that are not on the drawing.
NETLIST = """{jacks}
R1 g1 0 220k
* V1A, tone controls, gain
X1A p1 g1 k1 ECC83
Rp1 ha p1 220k
Rk1 k1 0 2.2k
Ck1 k1 0 47u
C1 p1 t 68n
R2 t b1 100k
RB1 b1 bw {bass_top}
RB2 bw b2 {bass_bottom}
C2 b1 bw 2.2n
C3 bw b2 22n
R3 b2 0 22k
R4 bw w 100k
C4 t t1 1.5n
RT1 t1 w {treble_top}
RT2 w t2 {treble_bottom}
C5 t2 0 10n
RG1 w g2 {gain_top}
RG2 g2 0 {gain_bottom}
C6 w g2 330p
* V1B and the F.A.C., whose arm is on one of six taps
X1B p2 g2 k2 ECC83
Rp2 ha p2 220k
Rk2 k2 0 2.2k
Ck2 k2 0 47u
C7 p2 arm 68n
Rarm arm tap{fac} 100
C8 tap0 tap1 4.7n
C9 tap1 tap2 4.7n
C10 tap2 tap3 2.2n
C11 tap3 tap4 1n
C12 tap4 tap5 330p
Rtap1 tap1 0 1g
Rtap2 tap2 0 1g
Rtap3 tap3 0 1g
Rtap4 tap4 0 1g
Rtap5 tap5 0 1g
R5 tap0 g3 100k
R6 g3 0 1meg
* V2: a triode with feedback at its cathode, then one that splits
X2A p3 g3 k3 ECC83
Rp3 hb p3 390k
C13 hb p3 1n
Rk3 k3 0 1.5k
Rf fb k3 15k
RD1 k3 dw {drive_top}
RD2 dw 0 {drive_bottom}
C14 dw dc 0.47u
RC14 dc 0 1
X2B p4 p3 k4 ECC83
Rp4 hb p4 100k
Rk4 k4 0 100k
* V3 to V6, each symbol stands for two tubes
C15 p4 u 68n
C16 k4 lo 68n
R7 u bias 220k
R8 lo bias 220k
Vbias bias 0 -37
Rgu u gu 1.1k
Rgl lo gl 1.1k
Rsu hs su 500
Rsl hs sl 500
X3 au gu su 0 EL34X2
X5 al gl sl 0 EL34X2
* supply
Cht ht 0 50u
LCH ht hx 5
RCH hx hs 360
Chs hs 0 16u
Rhs hs 0 200k
R9 hs hb 33k
Chb hb 0 16u
R10 hb ha 33k
Cha ha 0 16u
"""
MODELS = "\n".join((ECC83, pentode("EL34", 2)))
MAINS = ("ht", 370, 28, 5.0)
TRANSFORMER = (1800, 30, 8.44e-3, 27, 0.24, 16, 2e-9, 16)
SPEAKER = (16, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0)

JACKS = {"high": "R20 in g1 34k", "low": "R20 in g1 68k\nR21 g1 0 68k"}
KNOBS = dict(bass=0.5, treble=0.5, drive=0.5, gain=0.5, fac=0)


def build(models, source, jack, **knobs):
    k, pots = {**KNOBS, **knobs}, {}
    for name in ("bass", "treble", "gain"):
        pots[name + "_top"], pots[name + "_bottom"] = split(1e6, audio_taper(k[name]))
    pots["drive_top"], pots["drive_bottom"] = split(1e3, k["drive"])
    return "\n".join(("Laranja 120", source, NETLIST.format(jacks=JACKS[jack], fac=k["fac"], **pots), rectifier(*MAINS),
                      output(*TRANSFORMER, SPEAKER, flip=True, windings=False), models))


CASES = {
    "clean": (0.10, dict(source=pluck(196.0, 0.05, 6), jack="low", gain=0.4)),
    "thin": (0.10, dict(source=pluck(110.0, 0.1, 6), jack="low", gain=0.6, bass=0.3, treble=0.8, drive=1.0, fac=4)),
    "crunch": (0.12, dict(source=pluck(110.0, 0.2, 5), jack="high", gain=0.6, bass=0.6, treble=0.6, drive=0.3, fac=2)),
    "full": (0.12, dict(source=pluck(82.4, 0.5, 5), jack="high", gain=1.0, bass=1.0, treble=1.0, drive=1.0)),
}

if __name__ == "__main__":
    create("laranja_120", CASES, build, MODELS, MODELS)
