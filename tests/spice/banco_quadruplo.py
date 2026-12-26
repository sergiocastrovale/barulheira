"""Creates the SPICE reference that the Banco Quádruplo circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, pluck, s_taper
from tubeamp import ECC83, output, pentode, split

# Mesa/Boogie Quad Preamp and one side of a Mesa/Boogie 2:90, after Mesa's drawings: the channel that is on, from the guitar to the
# speaker, all at once and with real windings. The plugin cuts it in front of every grid and around the equalizer.
# docs/amps/banco_quadruplo.md tells where the values come from that are not on the drawings. The transistors of the equalizer are an
# amplifier with a limited range, as in the plugin. The reverb is off.
NETLIST = """RIN in 0 1meg
X1A p1a in k1a ECC83
R1 pre p1a 150k
R2 k1a 0 1.5k
C1 k1a 0 0.47u
C2 k1a t1 15u
R3 t1 0 {bass_shift}
C3 p1a top 250p
C4 p1a t2 {shift_cap}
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
C7 t3 g1b 120p
X1B p1b g1b k1b ECC83
R11 pre p1b 100k
R12 k1b 0 1.5k
C8 k1b 0 15u
C9 p1b lin 0.047u
R15 lin dt {light}
R16A dt g3a {drive_top}
R16B g3a 0 {drive_bottom}
R17 g3a 0 475k
X3A p3a g3a k3a ECC83
R18 pre p3a 82k
R19 k3a 0 1.5k
C12 k3a 0 {drive_bypass}
C13 p3a u1 0.02u
R20 u1 g3b 270k
R21 g3b 0 68k
C14 g3b 0 {drive_to_ground}
X3B p3b g3b k3b ECC83
R22 pre p3b 270k
C15 p3b 0 {boost_to_ground}
R23 k3b 0 {boost_cathode}
C16 k3b u2 {boost_bypass}
R24 u2 0 {lead_bright}
C17 p3b u3 0.047u
R25 u3 lo1 150k
C18 u3 lo1 250p
R26 lo1 0 100k
C19 lo1 0 500p
R27 lo1 g12 {light}
R13 lin ro {shade}
R14 ro 0 {rhythm_load}
R14A ro g12 3.3meg
C10 ro g12 20p
R14B ro rf 3.3meg
C11 rf g12 {rhythm_bright}
R28 g12 0 {third_grid}
C20 g12 0 47p
X12 p12 g12 k12 ECC83
R29 pre p12 100k
R30 k12 0 1.5k
C22 k12 0 {third_bypass}
C21 p12 w1 0.047u
R31 w1 0 {third_load}
R32 w1 w2 {master_series}
R33A w2 w3 {master_top}
R33B w3 0 {master_bottom}
R34 w3 0 {lead_master}
C26 w3 q1 0.1u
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
C32 q4 j5 0.032u
R54 j5 0 1meg
R55 j5 0 805k
R56 j5 g14 {channel}
R57 g14 0 {other}
R58 g14 0 580k
R59 g14 0 150k
X14B p14 g14 k14 ECC83
R60 pre p14 220k
R61 k14 0 1.5k
C33 k14 0 2.2u
C34 k14 dp 15u
R62 dp 0 {deep}
X14A pre p14 k14a ECC83
R63 k14a 0 100k
C35 k14a mx1 0.22u
R64 mx1 mx2 22k
R65 mx2 0 10k
R66 mx2 mx3 22k
R67 mx3 0 27.6k
R68 mx3 g22 22k
R69 g22 0 5.6k
R70 g22 0 1meg
X22 p22 g22 k22 ECC83
R71 pre p22 120k
R72 k22 0 1k
C36 k22 0 2.2u
C37 p22 o1 0.1u
R73 o1 o2 10k
R74 o2 0 {output}
R75 o2 gp 4.7k
R76 gp 0 1.5k
Vpre pre 0 450
XP pp gp kp ECC83
R77 c pp 120k
R78 kp 0 1k
C38 kp 0 15u
C39 pp v1 0.047u
R79 v1 v2 22k
R80 v2 0 250k
C40 v2 g5 0.1u
R81 g5 tl 150k
X5A p5 g5 k5 ECC83
X5B p5b g5b k5 ECC83
R82 c p5 68k
R83 c p5b 100k
R84 k5 tl 470
R84B k5 tl 16k
R85 tl ft 22k
R86 tl g5b 100k
C41 g5b ft 0.1u
R87 ft r1 1.5k
C42 r1 0 0.047u
R88 r1 0 3.3k
C43 fb r2 0.1u
R89 r2 r3 3.3k
C44 r2 r3 3n
R90 r3 r4 {presence}
R91 r4 ft 56k
R92 r4 r5 15k
C45 r5 ft 5n
C46 p5 u 0.1u
C47 p5b lo 0.1u
C48 u lo 260p
R93 u bias 200k
R94 lo bias 200k
Vbias bias 0 -52
R95 u gu 1.5k
R96 lo gl 1.5k
EU gu2 0 gu 0 1
EL gl2 0 gl 0 1
R97 hs su 235
R98 hs sl 235
X6 au gu su 0 6L6GCX1
X7 al gl sl 0 6L6GCX1
X8 au gu2 su 0 6L6GCX1
X9 al gl2 sl 0 6L6GCX1
Vps ps 0 {supply}
Dps ps pd DP
.model DP D(IS=1e-6 N=0.1)
RPS pd ht 100
CHT ht 0 220u
RCH ht hc 230
LCH hc hs 5
CHS hs 0 30u
R99 hs c 2.7k
CHC c 0 30u
"""


def over(x):
    """x where it is positive, else 0, with a corner 0.1 volts wide."""
    return f"(max({x},0)+ln(1+exp(-20*abs({x})))/20)"


for signal in ("V(q1)", "V(q3)"):
    NETLIST = NETLIST.replace(f"CLIP({signal})", f"{signal}-{over(signal + '-32')}+{over('-16-' + signal)}")

MODELS = "\n".join((ECC83, pentode("6L6GC", 1)))
TRANSFORMER = (2000, 10.41, 9.37e-3, 37.5, 0.320, 16, 2e-9, 8)
SPEAKER = (16, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0)
SUPPLY = 470.0
CHANNELS = (dict(shift_cap="750p", drive_bypass="2.2u", drive_to_ground="1p", boost_cathode="3.4k", boost_bypass="0.47u", boost_to_ground="1p", rhythm_load="1e9",
                 rhythm_bright="1p", third_grid="470k", third_bypass="1p", third_load="100k", master_series=22250, channel="2.2meg", other="3.3meg"),
            dict(shift_cap="500p", drive_bypass="3.3u", drive_to_ground="1n", boost_cathode="3.9k", boost_bypass="1u", boost_to_ground="1n", rhythm_load="220k",
                 rhythm_bright="180p", third_grid="1e9", third_bypass="0.47u", third_load="1e9", master_series=220250, channel="3.3meg", other="2.2meg"))


def build(models, source, second=False, lead=False, volume=0.5, treble=0.5, bass=0.5, middle=0.5, master=0.5, drive=0.5, lead_master=0.5, sliders=(0.5,) * 5,
          bright=False, treble_shift=False, bass_shift=False, deep=False, lead_bright=False, equalizer=False, level=0.5, presence=0.5, load=None):
    values = dict(CHANNELS[second])
    for name, total, share in (("treble", 250e3, treble), ("volume", 1e6, audio_taper(volume)), ("drive", 1e6, audio_taper(drive)), ("master", 1e6, audio_taper(master))):
        values[f"{name}_top"], values[f"{name}_bottom"] = split(total, share)
    for i, x in enumerate(sliders):
        values[f"s{i}_up"], values[f"s{i}_down"] = split(50e3, s_taper(x, 0.2))
    light, shade = (250.0, 50e6) if lead else (50e6, 250.0)
    values |= dict(bass=ohms(250e3 * audio_taper(bass)), middle=ohms(10e3 * middle), presence=ohms(250e3 * audio_taper(presence)), output=ohms(100e3 * audio_taper(level)),
                   light=light, shade=shade, lead_master=250e3 * audio_taper(lead_master) + light, bright="1" if bright else "1e9",
                   treble_shift="250" if treble_shift and (lead or second) else "10meg", bass_shift="1" if bass_shift else "22k", deep="1" if deep else "1meg",
                   lead_bright="1" if lead_bright else "22k", equalizer="250" if equalizer else "50meg")
    return "\n".join(("Banco Quadruplo", source, NETLIST.format(**values, supply=SUPPLY), output(*TRANSFORMER, load or SPEAKER), models))


SMILE = (0.8, 0.6, 0.25, 0.6, 0.75)
CASES = {
    "rhythm1": (0.10, dict(source=pluck(196.0, 0.05, 6), volume=0.6, treble=0.6, bass=0.3, master=0.6, bright=True, bass_shift=True, level=0.4)),
    "lead1": (0.10, dict(source=pluck(196.0, 0.05, 6), lead=True, volume=0.67, treble=0.6, bass=0.3, drive=0.6, lead_master=0.4, sliders=SMILE, bright=True, treble_shift=True,
                         deep=True, equalizer=True, level=0.4)),
    "rhythm2": (0.10, dict(source=pluck(110.0, 0.1, 5), second=True, volume=0.9, treble=0.8, bass=0.5, middle=0.4, master=0.6, sliders=SMILE, treble_shift=True, deep=True,
                           equalizer=True, level=0.4, presence=0.7)),
    "lead2": (0.10, dict(source=pluck(110.0, 0.2, 5), second=True, lead=True, volume=1.0, treble=0.8, bass=0.5, middle=0.6, master=1.0, drive=0.8, lead_master=0.8, bright=True,
                         treble_shift=True, bass_shift=True, deep=True, lead_bright=True, equalizer=True, level=0.8, presence=0.9)),
}

if __name__ == "__main__":
    create("banco_quadruplo", CASES, build, MODELS, MODELS, method="gear cshunt=1e-13")      # 0.1 pF at every node, which nobody hears, lets ngspice start
