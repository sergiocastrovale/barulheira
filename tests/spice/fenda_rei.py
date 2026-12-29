"""Creates the SPICE reference that the Fenda Rei circuit model is tested against. See reference.py."""

from reference import create, ohms, pluck
from tubeamp import DIODES, ECC83, output, pentode, rectifier, split

# Fender Vibro-King, factory drawing 041253 revision F, solved at once with real windings and its rectifier, while the plugin cuts
# it in front of every tube but the first. The springs are left out, so the tube behind them only passes its silence on, but all
# their tubes draw their current. The tremolo stands still, and Intensity is at 0. docs/amps/fenda_rei.md tells where the values
# come from that the drawing does not have.
NETLIST = """Fenda Rei
{source}
* supply
{rectifier}
C29 ht 0 110u
Rl1 ht z1 100
L1 z1 z 4
C31 z 0 47u
R66 z zz 1.2k
C33 zz 0 47u
R67 zz x 10k
C35 x 0 47u
* cathode follower
R11 in g0 5k
R13 g0 0 1meg
C19 g0 g1a 0.047u
R45 a1a g1a 2.2meg
R46 g1a 0 2.2meg
R59 x a1a 10k
C2 a1a 0 0.1u
X1a a1a g1a k1a ECC83
R47 k1a 0 100k
C18 k1a dry 0.1u
R40 dry 0 220k
* what drives the springs
X1b p1b g0 k1b ECC83
R14 k1b 0 1.5k
C37 k1b 0 2.2u
R16 x p1b 100k
C1 p1b dw 2.2n
R1a dw dww {dwell_top}
R1b dww 0 {dwell_bottom}
R44 dww g3 100k
X3 a3 g3 s3 k3 6V6GTX1
R69 k3 0 330
C3 k3 0 100u
Ehalf y 0 ht 0 0.5
R401 y s3a 470
C401 s3a 0 4.7u
R70 s3a s3 470
R3p z b3 254.6
L3 b3 a3 6.54
Ltank b3 t3 {tank_henries}
Rtank t3 a3 {tank_ohms}
* what comes back from them
X2a p2a g2a k2a ECC83
R37 g2a 0 6.8k
R41 k2a 0 1.5k
C41 k2a 0 22u
R43 x p2a 100k
C15 p2a w1 0.1u
R4b w1 w2 {gang}
R42 w2 0 470k
R73 w2 w3 220k
R3a w3 w4 {tone_top}
R3b w4 w5 {tone_bottom}
C17 w5 0 0.01u
C16 w4 w6 250p
R2a w6 g4a {mix_top}
R2b g4a dry {mix_bottom}
R18 g4a 0 1meg
* Fat and Volume
X4a p4a g4a k4a ECC83
R20 k4a 0 1.5k
C4 k4a kf 22u
R17 kf 0 {fat}
R19 x p4a 100k
C5 p4a v1 0.22u
R21 v1 0 470k
C6 v1 v2 6.8n
R15 v2 0 470k
R4a v2 g4b {volume_top}
R4c g4b 0 {volume_bottom}
* tone controls
X4b p4b g4b k4b ECC83
R23 k4b 0 1.5k
C10 k4b 0 0.47u
R22 x p4b 100k
C7 p4b tt 150p
R24 p4b ts 100k
C8 ts tb 0.047u
C9 ts bm 0.022u
R5a tt tw {treble_top}
R5b tw tb {treble_bottom}
R6 tb bm {bass}
R7 bm 0 {middle}
R68 tw m 100k
R9 m 0 5meg
* phase inverter
C11 m g5 0.01u
X5b p5b g5 k5 ECC83
X5a p5a g5a k5 ECC83
R27 k5 t5 820
R26 t5 0 39k
R25 g5 t5 1meg
R28 g5a t5 1meg
C12 g5a 0 0.1u
R29 x p5b 91k
R30 x p5a 100k
C13 p5b gu 0.047u
C14 p5a gl 0.047u
Vbias bias 0 -46
R31 gu bias 220k
R32 gl bias 220k
* power tubes
R34 gu eu 1.5k
R33 gl el 1.5k
R35 z su 470
R36 z sl 470
X8 au eu su 0 6L6GCX1
X7 al el sl 0 6L6GCX1
{diodes}
{output}
{models}
"""

P10R3 = (2.0, 2.453, 0.1033e-3, 0.1653e-3, 1.8, 97.1, 22.8, 14.6)       # three Jensen P10R side by side, at a winding for 2 ohms
MODELS = "\n".join((ECC83, pentode("6V6GT", 1), pentode("6L6GC", 1)))
TURNS2 = 5482 / 8


def build(models, source, dwell, mix, tone, volume, treble, bass, middle, fat=False):
    pots = {}
    for name, total, share in (("dwell", 500e3, dwell), ("mix", 250e3, mix), ("tone", 50e3, tone), ("volume", 500e3, volume), ("treble", 250e3, treble)):
        pots[f"{name}_top"], pots[f"{name}_bottom"] = split(total, share)
    return NETLIST.format(
        source=source, models=models, rectifier=rectifier("ht", 348.7, 15.2, 2), diodes=DIODES, gang=ohms(500e3 * volume), fat=1 if fat else "22k",
        bass=ohms(250e3 * bass), middle=ohms(25e3 * middle), tank_henries=0.17425 + 8 / 6283.185 * TURNS2, tank_ohms=1.22 * TURNS2,
        output=output(4150, 11.3, 5.16e-3, 94.62, 0.140, 2, 1e-9, 2, P10R3), **pots)


CASES = {
    "clean": (0.10, dict(source=pluck(196.0, 0.05, 6), dwell=0.0, mix=0.0, tone=0.5, volume=0.3, treble=0.6, bass=0.3, middle=0.5)),
    "record": (0.12, dict(source=pluck(146.8, 0.15, 5), dwell=0.4, mix=0.2, tone=0.3, volume=0.6, treble=0.6, bass=0.3, middle=0.5, fat=True)),
    "mixed": (0.08, dict(source=pluck(440.0, 0.02, 5), dwell=0.0, mix=0.7, tone=1.0, volume=0.5, treble=1.0, bass=0.0, middle=0.0)),
    "full": (0.12, dict(source=pluck(82.4, 0.5, 5), dwell=0.0, mix=0.0, tone=0.0, volume=1.0, treble=1.0, bass=1.0, middle=1.0, fat=True)),
}

if __name__ == "__main__":
    create("fenda_rei", CASES, build, MODELS, MODELS)
