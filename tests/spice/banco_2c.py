"""Creates the SPICE reference that the Banco 2C+ circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, pluck, s_taper
from tubeamp import ECC83, output, pentode, split

# Mesa/Boogie Mark IIC+, 100 watts, after Mesa's drawings. The whole amp at once, and with real windings. The plugin cuts it in
# front of every grid, and behind V1b, V2b and the equalizer. docs/amps/banco_2c.md tells where the values come from that are not on
# the drawings. The transistors of the equalizer are an amplifier with a limited range, as in the plugin.
NETLIST = """RIN in 0 1meg
X1A p1a in k1a ECC83
R1 d p1a 150k
R2 k1a 0 1.5k
C1 k1a 0 0.47u
C2 k1a t1 15u
R3 t1 0 {bass_shift}
C3 p1a top 250p
C4 p1a t2 750p
R4 t2 top {treble_shift}
R5 p1a slope 100k
C5 slope bot 0.1u
C6 slope m1 0.047u
R6A top wip {treble_top}
R6B wip bot {treble_bottom}
R7 bot m1 {bass}
R8 m1 0 {middle}
R9A wip g1b {volume_top}
R9B g1b 0 {volume_bottom}
R10 wip t3 {bright}
C7 t3 g1b 180p
X1B p1b g1b k1b ECC83
R11 d p1b 100k
R12 k1b 0 1.5k
C8 k1b 0 15u
C9 p1b lin 0.047u
R13 lin 0 100k
R14 lin g2a 3.3meg
C10 lin g2a 10p
R15 lin dt {input}
R16A dt g3b {drive_top}
R16B g3b 0 {drive_bottom}
R17 g3b 0 470k
C11 g3b k3b 120p
X3B p3b g3b k3b ECC83
R18 c p3b 82k
R19 k3b 0 1.5k
C12 k3b 0 15u
C13 p3b u1 0.02u
R20 u1 g4a 270k
R21 g4a 0 68k
C14 g4a 0 1n
X4A p4a g4a k4a ECC83
R22 c p4a 270k
C15 c p4a 1n
R23 k4a 0 3.3k
C16 k4a u2 0.22u
R24 u2 0 {lead_bright}
C17 p4a u3 0.047u
R25 u3 lo1 220k
C18 u3 lo1 250p
R26 lo1 0 100k
C19 lo1 0 500p
R27 lo1 g2a {light}
R28 g2a 0 680k
C20 g2a 0 47p
X2A p2a g2a k2a ECC83
R29 c p2a 100k
R30 k2a 0 1.5k
C21 p2a w1 0.047u
R31 w1 w2 47k
R32 w2 0 {lead_master}
R33 w2 g2b 150k
R34 g2b 0 4.7k
R35 g2b 0 47k
C22 g2b k2b 120p
X2B p2b g2b k2b ECC83
R36 c p2b 120k
R37 k2b 0 1k
C23 k2b 0 0.47u
C24 k2b w3 15u
R38 w3 0 {deep}
C25 p2b w4 0.047u
R39 w4 0 {master}
C26 w4 q1 0.047u
R40 q1 0 320k
BQ1 q2 0 V=CLIP(V(q1))
R41 q2 brn 3.3k
R42 q3 blu 3.3k
EQ2 q3 0 brn blu 1e6
R43A blu e1 {s0_up}
R43B e1 brn {s0_down}
R44 e1 e2 470
L1 e2 e3 1.5
C27 e3 com 3.3u
R45A blu f1 {s1_up}
R45B f1 brn {s1_down}
R46 f1 f2 470
L2 f2 f3 0.39
C28 f3 com 0.47u
R47A blu i1 {s2_up}
R47B i1 brn {s2_down}
R48 i1 i2 470
L3 i2 i3 0.22
C29 i3 com 0.22u
R49A blu j1 {s3_up}
R49B j1 brn {s3_down}
R50 j1 j2 1k
L4 j2 j3 0.068
C30 j3 com 0.15u
R51A blu m2 {s4_up}
R51B m2 brn {s4_down}
R52 m2 m3 1k
L5 m3 m4 0.033
C31 m4 com 0.033u
R53 com 0 {equalizer}
BQ4 q4 0 V=CLIP(V(q3))
C32 q4 g5 0.047u
R54 g5 tl 100k
X5A p5 g5 k5 ECC83
X5B p5b g5b k5 ECC83
R55 c p5 82k
R56 c p5b 91k
R57 k5 tl 470
R58 tl ft 22k
R59 tl g5b 150k
C33 g5b ft 0.1u
R60 ft r1 3.3k
C34 ft r1 0.047u
R61 r1 0 1.5k
R62 fb r2 {presence}
R63 r2 r3 3.3k
R64 r3 ft 56k
C35 r3 ft 5n
C36 p5 u 0.1u
C37 p5b lo 0.1u
R65 u bias 220k
R66 lo bias 220k
Vbias bias 0 -52
R67 u gu 1.1k
R68 lo gl 1.1k
R69 hs su 235
R70 hs sl 235
X6 au gu su 0 6L6GCX2
X7 al gl sl 0 6L6GCX2
Vps ps 0 {supply}
Dps ps pd DP
.model DP D(IS=1e-6 N=0.1)
RPS pd ht 100
CHT ht 0 110u
RCH ht hc 230
LCH hc hs 5
CHS hs 0 30u
R71 hs c 5.6k
CHC c 0 30u
R72 c d 1k
CHD d 0 30u
"""
def over(x):
    """x where it is positive, else 0, with a corner 0.1 volts wide."""
    return f"(max({x},0)+ln(1+exp(-20*abs({x})))/20)"


for signal in ("V(q1)", "V(q3)"):
    NETLIST = NETLIST.replace(f"CLIP({signal})", f"{signal}-{over(signal + '-27')}+{over('-14-' + signal)}")

MODELS = "\n".join((ECC83, pentode("6L6GC", 2)))
TRANSFORMER = (2000, 10.41, 9.37e-3, 37.5, 0.320, 16, 2e-9, 8)
SPEAKER = (16, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0)
SUPPLY = 494.26


def build(models, source, volume=0.5, treble=0.5, bass=0.5, middle=0.5, master=0.5, drive=0.5, lead_master=0.5, presence=0.5, sliders=(0.5,) * 5,
          lead=False, bright=False, treble_shift=False, bass_shift=False, deep=False, lead_bright=False, equalizer=False, load=None):
    values = {}
    for name, total, share in (("treble", 250e3, treble), ("volume", 1e6, audio_taper(volume)), ("drive", 1e6, audio_taper(drive))):
        values[f"{name}_top"], values[f"{name}_bottom"] = split(total, share)
    for i, x in enumerate(sliders):
        values[f"s{i}_up"], values[f"s{i}_down"] = split(50e3, s_taper(x, 0.2))
    light = 250.0 if lead else 50e6
    values |= dict(bass=ohms(250e3 * audio_taper(bass)), middle=ohms(10e3 * middle), master=ohms(100e3 * audio_taper(master)), presence=ohms(250e3 * audio_taper(presence)),
                   light=light, input=680e3 + light, lead_master=250e3 * audio_taper(lead_master) + light, bright="1" if bright else "1e9", treble_shift="250" if treble_shift else "10meg",
                   bass_shift="1" if bass_shift else "22k", deep="1" if deep else "15k", lead_bright="1" if lead_bright else "22k", equalizer="250" if equalizer else "50meg")
    return "\n".join(("Banco 2C+", source, NETLIST.format(**values, supply=SUPPLY), output(*TRANSFORMER, load or SPEAKER), models))


SMILE = (0.8, 0.6, 0.25, 0.6, 0.75)
CASES = {
    "clean": (0.10, dict(source=pluck(196.0, 0.05, 6), volume=0.5, treble=0.6, bass=0.4, master=0.6, bright=True)),
    "crunch": (0.12, dict(source=pluck(110.0, 0.4, 5), volume=0.9, treble=0.7, bass=0.3, master=0.8, presence=0.7, sliders=SMILE, treble_shift=True, bass_shift=True, deep=True, equalizer=True)),
    "lead": (0.10, dict(source=pluck(196.0, 0.05, 6), volume=0.7, treble=0.7, bass=0.2, middle=0.4, drive=0.7, sliders=SMILE, lead=True, treble_shift=True, lead_bright=True, equalizer=True)),
    "full": (0.12, dict(source=pluck(110.0, 0.2, 5), volume=1.0, treble=0.8, bass=0.4, middle=0.6, master=1.0, drive=1.0, lead_master=1.0, presence=0.9,
                        lead=True, bright=True, treble_shift=True, bass_shift=True, deep=True, lead_bright=True, equalizer=True)),
}

if __name__ == "__main__":
    create("banco_2c", CASES, build, MODELS, MODELS, method="gear")
