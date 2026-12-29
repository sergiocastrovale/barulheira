"""Creates the SPICE references that the Banco V circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, pluck, s_taper
from tubeamp import ECC83, SOFT, output, pentode, split

# Mesa/Boogie Mark V, Mesa's drawings of March 2009, with its effects loop bypassed. The whole amp at once, wired as the relays leave
# it for the mode that is on. The tubes that are off draw their current. The springs are missing, so Reverb is at zero.
# docs/amps/banco_v.md tells where the values come from that are not on the drawings.
FIRST = """RIN in 0 1meg
X1A pa in ka ECC83
R4 e pa {plate}
R2 ka 0 {cathode}
C1 ka 0 0.47u
C2 ka ka2 15u
RJ1 ka2 0 {big}
"""
# Channel 1, 2 and 3 up to the grid g1b of V1b
STACK_1 = """R6 pa n1 82k
C3 n1 0 0.15u
C4 pa n2 250p
R7 pa n3 100k
C5 n3 n4 0.1u
C6 n3 n5 0.047u
RTA n2 n6 {treble_top}
RTB n6 n4 {treble_bottom}
RB n4 n5 {bass}
RM n5 0 {middle}
RGA n6 n7 {gain_top}
RGB n7 0 {gain_bottom}
C7 n6 n7 120p
R216 n7 g1b {series}
R110 n7 0 {load}
X2A pq1 0 kq1 ECC83
RQ1 e pq1 100k
RQ2 kq1 0 1.5k
"""
STACK_2 = """C7A pa n1 5n
R9 n1 0 1meg
R8 n1 n2 220k
C8A n1 n8 500p
RM4 n8 n2 {edge}
RGA n2 n3 {gain_top}
RGB n3 0 {gain_bottom}
R10 n3 0 220k
X2A p2a n3 k2a ECC83
R11 e p2a 100k
R19 k2a 0 1.5k
C13 k2a k2b 0.22u
R20 k2b 0 {k2b}
C12 k2a k2c 15u
RM6 k2c 0 {mark}
R11A p2a m1 {before}
C9A p2a m1 500p
C9 m1 m2 250p
C8 m1 m9 500p
R13 m9 m2 {thick}
R212 m1 m3 {scoop}
R12 m3 m4 100k
C10 m4 m5 {bass_cap}
RX1 m5 m6 {over}
RX2 m5 m7 {under}
C11A m4 m8 0.047u
RTA m2 mt {treble_top}
RTB mt m6 {treble_bottom}
RB m7 m8 {bass}
RM m8 0 {middle}
R14 mt o1 120k
R15 o1 o2 {r15}
C97 o2 0 120p
R17 o2 o3 330k
R18 o3 0 470k
C96 o3 0 47p
RO2 o2 g1b {out2}
RO3 o3 g1b {out3}
"""
STACK_3 = """C15 pa n2 1000p
R27B pa n3 100k
C16 n3 n4 0.1u
C17 n3 n5 0.047u
RTA n2 n6 {treble_top}
RTB n6 n4 {treble_bottom}
RB n4 n5 {bass}
RM n5 0 {middle}
R22 n6 g1b 386k
C18 n2 g1b 180p
R24 g1b 0 570k
X2A pq1 0 kq1 ECC83
RQ1 e pq1 100k
RQ2 kq1 0 1.5k
"""
SECOND = """X1B p1b g1b k1b ECC83
R27 e p1b 100k
R26 k1b 0 1.5k
C19A k1b 0 0.47u
C19 k1b k1c 15u
RM4B k1c 0 {not_edge}
C20 p1b b1 0.047u
R35 b1 0 100k
"""
# Channels 1 and 2: straight to V3a, with the way to the reverb as a load
RHYTHM = """R28 b1 gd 475k
C21 b1 gd 250p
R59 gd 0 143.5k
X4A pdr gd kd ECC83
R41 kd 0 1.5k
C29 kd 0 1u
C34 pdr kd 750p
R30 b1 b2 475k
C22 b1 b2 500p
R34 b2 0 3.3meg
C118 b2 0 180p
R31 b1 b3 {past}
C23 b1 b3 20p
R33 b3 0 {pad}
RP2 b2 g3a {tweed}
RP3 b3 g3a {not_tweed}
R42 g3a 0 725k
X5A pq5 0 kq5 ECC83
RQ3 c pq5 82k
RQ4 kq5 0 1.5k
X4B pq6 0 kq6 ECC83
RQ5 c pq6 270k
RQ6 kq6 0 3.3k
X6A pq7 0 kq7 ECC83
RQ7 c pq7 120k
RQ8 kq7 0 1k
"""
# Channel 3: two more tubes
LEAD = """R51 b1 b4 680k
RGA b4 g5a {gain_top}
RGB g5a 0 {gain_bottom}
R52 g5a 0 475k
X5A p5a g5a k5a ECC83
C35 g5a k5a 120p
R53 k5a 0 1.5k
C36 k5a 0 2.2u
R54 c p5a 82k
C37 p5a b5 0.02u
R55 b5 g4b 270k
R56 g4b 0 68k
C38 g4b 0 1n
C39 g4b k4b 120p
X4B p4b g4b k4b ECC83
R40 c p4b 270k
R57 k4b 0 3.3k
C40 k4b k4c 0.22u
RJ2 k4c 0 {bright}
C28 p4b b6 0.047u
R39 b6 g3a 220k
C27 b6 g3a 250p
R36 b1 g3a 3.3meg
C24 b1 g3a 20p
R37 g3a 0 87.179k
C25 g3a 0 547p
X4A pdr 0 kd ECC83
R41 kd 0 1.5k
C29 kd 0 1u
C34 pdr kd 750p
"""
THIRD = """X3A p3a g3a k3a ECC83
R43 c p3a 100k
R44 k3a 0 1.5k
C31 k3a k3b 100u
RJ3 k3b 0 {hundred}
C32 k3a k3c 2.2u
RJ4 k3c 0 {two}
C33 p3a u1 0.047u
"""
OUT_1 = """R68 u1 u2 47k
R67 u2 g3b {bold}
R129 g3b 0 47k
RMS g3b 0 {master}
X3B p3b g3b k3b2 ECC83
R138 e p3b 120k
R137 k3b2 0 1k
C89 k3b2 0 15u
C108 p3b u4 0.047u
R140 u4 bus 22k
R189 bus 0 {low}
C112 bus 0 250p
"""
OUT_2 = """R65 u1 u2 220k
C105 u2 u3 1n
R186 u3 0 {dull}
RMA u2 bus {master_top}
RMB bus 0 {master_bottom}
X3B pq3 0 kq3 ECC83
RQ9 e pq3 120k
RQA kq3 0 1k
"""
OUT_3 = """R45 u1 u2 47k
R46 u2 0 47k
RSR u2 0 1.206meg
R47 u2 u3 150k
R49 u3 0 4.7k
RRV u3 0 100k
R210 u3 g6a {stopper}
R48 g6a 0 47k
C44 g6a k6a 120p
X6A p6a g6a k6a ECC83
R63 c p6a 120k
R62 k6a 0 1k
C42 k6a 0 {bypass}
C43 p6a bus 0.047u
RMS bus 0 {master}
X3B pq3 0 kq3 ECC83
RQ9 e pq3 120k
RQA kq3 0 1k
"""
# Zeners and the equalizer. Q1 follows, Q2 to Q4 are an amplifier, and none of them gets beyond its supply of 24 volts.
EQUALIZER = f"BZ bus 0 I=0.02*({SOFT.format(c=20, v='V(bus)-31.4')}-{SOFT.format(c=20, v='-V(bus)-31.4')})" + """
C45 bus q0 0.1u
R69 q0 0 319.73k
DQ1 q0 q9 DQ
Vq q9 0 7.7
.model DQ D(IS=1e-14)
BQ1 q1 0 V=CLIPA(V(q0))
R73 q1 blu 3.3k
EQ2 q3 0 blu brn 1e5
R75 q3 brn 3.3k
RBR blu brn {bridge}
"""
BANDS = ((1.0, 3.3e-6, 41e3, 1e3, 470.0, 0), (0.22, 0.22e-6, 1.2e3, 56e3, 1e3, 2), (0.068, 0.15e-6, 38.727e3, 1e3, 1e3, 3), (0.033, 0.033e-6, 32.431e3, 6.8e3, 1e3, 4),
         (0.39, 0.47e-6, 1e9, 1e9, 470.0, 1))
REST = """RCO com 0 {depth}
BQ4 q4 0 V=CLIPB(V(q3))
C49 q4 q5 {coupling}
R77 q5 0 {after}
R209 q5 q6 22k
C56 q6 g7 0.1u
R99 g7 tl 100k
X7A p7 g7 k7 ECC83
X7B p7b g7b k7 ECC83
R107 c p7 82k
R108 c p7b 91k
R100 k7 tl 470
R102 tl ft 22k
R101 tl g7b 150k
C58 g7b ft 0.1u
R103 ft r1 3.3k
C57 ft r1 0.047u
R104 r1 0 1.5k
C60 fb r2 {feed}
R145 r2 r4 {presence}
C63 r4 r5 1n
RM9 r4 r5 {not_extreme}
R106 r5 r3 3.3k
C111 r5 r3 500p
R103B r3 ft 56k
C59 r3 ft 5n
C61 p7 u 0.1u
C62 p7b lo 0.1u
{plates}
R165 u bias 220k
R164 lo bias 220k
Vbias bias 0 -51
R171 u ou 150k
R170 ou 0 2.2meg
R167 lo ol 150k
R168 ol 0 2.2meg
R172 {screen_u} su 1k
R173 {screen_l} sl 1k
X7 au ou su 0 6L6GCX1
X8 al ol sl 0 6L6GCX1
{inner}
Vps ps 0 {supply}
Dps ps pd DP
.model DP D(IS=1e-6 N=0.1)
RPS pd ht 100
CHT ht 0 110u
R150 ht 0 440k
RCH ht hc 60
LCH hc hs 5
CHS hs 0 30u
IV6 hs 0 1.38m
R58 hs hd 10k
RDP w1 pdr 157
L4M hd w1 31
L4L w1 w2 4.018
RDS w2 hd 5519
X5B prr 0 krr ECC83
R50 c prr 100k
R61 krr 0 2.2k
R149 hs c {to_c}
CHC c 0 33u
R131 c e {to_e}
CHE e 0 33u
"""
INNER = """R169 u gu 2.2k
R166 lo gl 2.2k
R174 hs tu 470
R175 hs tl2 470
X9 au gu tu 0 6L6GCX1
X10 al gl tl2 0 6L6GCX1"""


def over(x):
    """x where it is positive, else 0, with a corner 0.1 volts wide."""
    return f"(max({x},0)+ln(1+exp(-20*abs({x})))/20)"


def clip(signal, low, high):
    return f"{signal}-{over(f'{signal}-{high}')}+{over(f'{low}-{signal}')}"


MODELS = "\n".join((ECC83, pentode("6L6GC", 1)))
TRANSFORMER = (2000, 10.41, 9.37e-3, 37.5, 0.320, 16, 2e-9, 4)
SPEAKER = (16, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0)
SUPPLY = 466.9
CLEAN, FAT, TWEED, EDGE, CRUNCH, MARK_I, IIC, MARK_IV, EXTREME = range(9)


def build(models, source, mode, gain=0.5, treble=0.5, middle=0.5, bass=0.5, presence=0.5, master=0.5, voice=False, half=False, triode=False, equalizer=None,
          sliders=(0.5,) * 5, depth=0.5, load=None):
    """equalizer: None, "sliders" or "preset"."""
    channel = mode // 3
    on = lambda state: "1" if state else "1e9"
    fet = lambda state: "100" if state else "1e9"            # a J175
    big = mode in (FAT, TWEED, MARK_I)
    t, g = split(200e3 if channel == 2 else 250e3, audio_taper(treble)), split(1e6, audio_taper(gain))
    m = split(1e6, audio_taper(master)) if channel == 1 else (None, None)
    v = dict(plate="147k" if mode == EDGE else "150k" if channel == 2 else "100k", cathode="3k" if mode == CRUNCH else "1.5k", big=fet(big),
             treble_top=t[0], treble_bottom=t[1], gain_top=g[0], gain_bottom=g[1], bass=ohms(250e3 * audio_taper(bass)), middle=ohms(10e3 * audio_taper(middle)),
             series="1" if mode == TWEED else "100k", load="1e9" if mode == TWEED else "475k",
             edge=on(mode == EDGE), k2b="1" if mode == EDGE else "1.5k", mark=on(mode == MARK_I), before="475k" if mode == EDGE else "1", thick="1" if mode != MARK_I or voice else "10meg",
             scoop="150k" if mode == MARK_I else "1", bass_cap="0.047u" if mode == EDGE else "0.1u", over="15k" if mode == MARK_I else "1", under="15k" if mode == EDGE else "1",
             r15="1" if mode == MARK_I else "33k", out2=on(mode != CRUNCH), out3=on(mode == CRUNCH),
             not_edge=on(mode != EDGE), past="3.3meg" if mode == CLEAN else "2.2meg", pad="1e9" if mode == CLEAN else "680k", tweed=on(mode == TWEED), not_tweed=on(mode != TWEED),
             bright=fet(voice), hundred=fet(big), two=fet(mode in (CLEAN, EDGE, CRUNCH, MARK_IV, EXTREME)),
             bold="75k" if voice else "150k", low="4.5054945k" if mode == TWEED else "8.2k", master=ohms(100e3 * audio_taper(master)), master_top=m[0], master_bottom=m[1],
             dull="330k" if mode == EDGE else "103.125k" if mode == MARK_I else "1e9", stopper="1" if mode == MARK_IV else "3.3k", bypass="4.4u" if mode == IIC else "15u",
             depth="1meg" if equalizer is None else "200" if equalizer == "sliders" else ohms(300 + 10e3 * (1 - depth)), bridge="37.173k" if equalizer == "preset" else "1e9",
             coupling="0.22u" if mode == IIC else "10u", after="100k" if mode == IIC else "10k", feed="0.1015u" if mode == MARK_IV else "0.1u",
             presence=ohms(250e3 * audio_taper(presence) + (2.7e3 if channel == 1 else 0)), not_extreme=on(mode != EXTREME),
             plates="C115 p7 p7b 75p\nC100 p7b 0 120p" if channel == 2 else "C110 p7 p7b 250p\nC115 p7 0 46p",
             inner="" if half else INNER, screen_u="au" if triode and channel == 2 else "hs", screen_l="al" if triode and channel == 2 else "hs",
             to_c="2.555k" if channel == 2 else "5.6k", to_e="10.3k" if channel == 1 else "1k", supply=SUPPLY)
    bands = []
    for i, (henries, farads, up, down, series, slider) in enumerate(BANDS):
        if equalizer != "preset":
            down, up = (float(x) for x in split(50e3, s_taper(sliders[slider], 0.2)))        # at the top, it is next to brn, which is louder there
        bands += [f"RU{i} blu y{i} {up}", f"RD{i} y{i} brn {down}", f"RS{i} y{i} z{i} {1 if equalizer == 'preset' else series}", f"LE{i} z{i} x{i} {henries}", f"CE{i} x{i} com {farads}"]
    text = "\n".join((FIRST, (STACK_1, STACK_2, STACK_3)[channel], SECOND, LEAD if channel == 2 else RHYTHM, THIRD, (OUT_1, OUT_2, OUT_3)[channel], EQUALIZER, "\n".join(bands), REST)).format(**v)
    text = text.replace("CLIPA(V(q0))", clip("V(q0)", -15.6, 8.2)).replace("CLIPB(V(q3))", clip("V(q3)", -15.0 if mode == IIC else -11.5, 8.2))
    return "\n".join(("Banco V", source, text, output(*TRANSFORMER, load or SPEAKER), models))


SMILE = (0.8, 0.6, 0.25, 0.6, 0.75)
CASES = {
    "clean": (0.10, dict(source=pluck(196.0, 0.1, 6), mode=FAT, treble=0.6, bass=0.4, master=0.6)),
    "tweed": (0.10, dict(source=pluck(110.0, 0.3, 5), mode=TWEED, gain=0.9, treble=0.7, bass=0.3, master=0.7, voice=True, half=True)),
    "crunch": (0.10, dict(source=pluck(110.0, 0.15, 5), mode=CRUNCH, gain=0.7, treble=0.6, bass=0.4, master=0.5)),
    "mark1": (0.10, dict(source=pluck(196.0, 0.05, 6), mode=MARK_I, gain=0.7, bass=0.2, master=0.5, voice=True)),
    "iic": (0.10, dict(source=pluck(196.0, 0.05, 6), mode=IIC, gain=0.7, treble=0.7, bass=0.3, middle=0.4, master=0.5, voice=True, triode=True, equalizer="sliders", sliders=SMILE)),
    "iv": (0.10, dict(source=pluck(110.0, 0.1, 5), mode=MARK_IV, gain=0.6, treble=0.7, bass=0.3, middle=0.4, master=0.5, equalizer="preset", depth=0.7)),
    "full": (0.12, dict(source=pluck(110.0, 0.2, 5), mode=EXTREME, gain=1.0, treble=0.8, bass=0.5, middle=0.6, master=1.0, presence=0.9, voice=True)),
}

if __name__ == "__main__":
    create("banco_v", CASES, build, MODELS, MODELS, method="gear", tolerances="abstol=1e-9 vntol=1e-5")
