"""Creates the SPICE references that the Banco IV circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, pluck, s_taper
from tubeamp import ECC81, ECC83, output, pentode, split

# Mesa/Boogie Mark IV, Mesa's drawings of August and October 1992, with nothing in its effects loops. The whole amp at once, with the tubes
# of the lead mode also where they are not heard. The springs are missing, so Reverb is at zero.
# docs/amps/banco_iv.md tells where the values come from that are not on the drawings.
PREAMP = """RIN in 0 1meg
X1A pa in ka ECC83
R201 d pa 150k
R251 ka 0 1.5k
C321 ka 0 0.47u
C331 ka ka2 2.2u
R222 ka2 0 {shift_a}
C31 pa i1 750p
C11 pa i2 250p
R361 i1 i2 {lead_fat}
RTLA i2 i3 {lead_treble_top}
RTLB i3 i4 {lead_treble_bottom}
R211 pa i5 100k
C242 i5 i4 0.1u
C232 i5 i6 0.047u
RBL i4 i6 {lead_bass}
RML i6 0 {lead_middle}
RGLA i3 i7 {lead_gain_top}
RGLB i7 0 {lead_gain_bottom}
RL4 i7 g1b {is_lead}
C32 pa m1 750p
C12 pa m2 250p
R362 m1 m2 {fat}
RT1A m2 m3 {treble1_top}
RT1B m3 m4 {treble1_bottom}
R212 pa m5 100k
C241 m5 m4 0.1u
C231 m5 m6 0.047u
RBR m4 m6 {bass}
RMR m6 0 {middle}
RL2 m2 m7 {is_two}
RT2A m7 m8 {treble2_top}
RT2B m8 m9 {treble2_bottom}
R68K m9 m4 68k
RG1A m3 n1 {gain1_top}
RG1B n1 0 {gain1_bottom}
RBS m3 n2 {bright}
CBR n2 n1 120p
R264 n1 0 470k
RL5 n1 g1b {is_one}
RG2A m8 n3 {gain2_top}
RG2B n3 0 {gain2_bottom}
RL9 n3 g1b {is_two}
X1B p1b g1b k1b ECC83
R213 d p1b 100k
R252 k1b 0 1.5k
C343 k1b 0 15u
C233 p1b b1 0.047u
R214 b1 0 100k
C2 b1 g2a 20p
R102 b1 g2a {past}
C1 g2a 0 47p
R362B g2a 0 {pad}
RL8 b1 b2 {is_lead}
R361B b2 b3 680k
RDA b3 g3a {drive_top}
RDB g3a 0 {drive_bottom}
R261 g3a 0 470k
X3A p3a g3a k3a ECC83
C3 g3a k3a 120p
R255 k3a 0 1.5k
C333 k3a 0 2.2u
R282 c p3a 82k
C222 p3a b5 0.02u
R275 b5 g3b 270k
R105 g3b 0 68k
C4 g3b 0 1n
X3B p3b g3b k3b ECC83
R276 c p3b 270k
C23 c p3b 500p
R234 k3b 0 3.3k
C311 k3b k3c 0.22u
R225 k3c 0 {lead_bright}
C236 p3b b6 0.047u
R323 b6 b7 220k
C14 b6 b7 250p
R216 b7 0 100k
C21 b7 0 500p
RL10 b7 g2a {is_lead}
RL11 b7 0 {is_rhythm}
X2A p2a g2a k2a ECC83
R215 c p2a 100k
R253 k2a 0 1.5k
C344 k2a k2b 15u
R223 k2b 0 {shift_b}
C332 k2a k2c 2.2u
RMG k2c 0 {mid_gain}
C234 p2a u1 0.047u
R372 u1 u2 47k
RRI u2 0 690k
RM2 u2 0 {master}
R203 u2 u3 150k
RM1 u3 0 {master1}
R241 u3 0 {pad2}
R233 u3 g2b 3.3k
R371 g2b 0 47k
RRV g2b 0 100k
X2B p2b g2b k2d ECC83
R103 c p2b 120k
R311 k2d 0 1k
C345 k2d 0 15u
C235 p2b u4 0.047u
R224 u4 bus 22k
ROL bus 0 {level}
"""
EQUALIZER = """C51 bus q0 0.01u
R263 q0 0 319.73k
DQ1 q9 q0 DQ
Vq q9 0 -10.5
.model DQ D(IS=1e-14)
BQ1 q1 0 V=CLIPA(V(q0))
R235 q1 blu 3.3k
EQ2 q3 0 blu brn 1e5
R238 q3 brn 3.3k
"""
BANDS = ((1.0, 3.3e-6, 470.0), (0.39, 0.47e-6, 470.0), (0.22, 0.22e-6, 470.0), (0.068, 0.15e-6, 1e3), (0.033, 0.033e-6, 1e3))
REST = """RCO com 0 {equalizer}
BQ4 q4 0 V=CLIPB(V(q3))
C411 q4 q5 0.1u
R100 q5 j1 10k
L1R j1 j2 0.22
R242 j2 0 909.0909
C221 j2 0 0.02u
R313 j1 j3 1k
C212 j3 0 5n
R227 q5 q6 22k
C52 q6 g5 0.1u
R217 g5 tl 100k
X5B p5 g5 k5 ECC83
X5A p5b g5b k5 ECC83
R281 c p5 82k
R101 c p5b 91k
R343 k5 tl 470
R226 tl ft 22k
R202 tl g5b 150k
C245 g5b ft 0.1u
R231 ft r1 3.3k
C251 ft r1 0.047u
R254 r1 0 1.5k
CFB fb r2 0.1u
RPR r2 r4 {presence}
CSH r4 r5 {shift_cap}
RSH r4 r5 {pull_shift}
R232 r5 r3 3.3k
C22 r5 r3 500p
R104 r3 ft 56k
C211 r3 ft 5n
C13 p5 p5b 250p
C243 p5 u 0.1u
C244 p5b lo 0.1u
R321 u bias 220k
R322 lo bias 220k
Vbias bias 0 -51
RUO u ou 220k
RUG ou 0 2.2meg
RLO lo ol 220k
RLG ol 0 2.2meg
RSU {screen_u} su 2.7k
RSL {screen_l} sl 2.7k
X8 au ou su 0 6L6GCX1
X9 al ol sl 0 6L6GCX1
R470U hs tu 470
R470L hs tl2 470
{inner}
Vps ps 0 {supply}
Dps ps pd DP
.model DP D(IS=1e-6 N=0.1)
RPS pd ht 100
CHT ht 0 110u
RCH ht hc 230
LCH hc hs 5
CHS hs 0 30u
R403 hs hd 22k
RDP w1 pdr 157
L4M hd w1 31
L4L w1 w2 4.018
RDS w2 hd 5519
X4A pdr 0 kd ECC81
R331 kd 0 820
C322 kd 0 0.47u
C5 pdr kd 2n
X4B prr 0 krr ECC81
R111 c prr 150k
R106 krr 0 330
RSC hs c 4.7k
CHC c 0 30u
RCD c d 3.3k
CHD d 0 30u
"""
INNER = """RUI u gu 2.2k
RLI lo gl 2.2k
X6 au gu tu 0 6L6GCX1
X7 al gl tl2 0 6L6GCX1"""


def over(x):
    """x where it is positive, else 0, with a corner 0.1 volts wide."""
    return f"(max({x},0)+ln(1+exp(-20*abs({x})))/20)"


def clip(signal, low, high):
    return f"{signal}-{over(f'{signal}-{high}')}+{over(f'{low}-{signal}')}"


MODELS = "\n".join((ECC83, ECC81, pentode("6L6GC", 1)))
TRANSFORMER = (2000, 10.41, 9.37e-3, 37.5, 0.320, 16, 2e-9, 8)
SPEAKER = (16, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0)
SUPPLY = 466.0
ONE, TWO, LEAD = range(3)


def build(models, source, mode, gain=0.5, treble=0.5, middle=0.5, bass=0.5, presence=0.5, master=0.5, drive=0.5, level=0.5, fat=False, bright=False, mid_gain=False,
          shift=False, half=False, triode=False, equalizer=False, sliders=(0.5,) * 5, load=None):
    """The knobs are those of the mode that is on. fat: also Bright of the first mode. The others stand at one half."""
    led = lambda state: "250" if state else "50meg"         # an optocoupler
    relay = lambda state: "1" if state else "1e9"
    knob = lambda of, value: value if mode in of else 0.5
    pot = lambda total, turn: split(total, audio_taper(turn))
    names = {}
    for name, (total, of, value) in dict(lead_treble=(250e3, (LEAD,), treble), lead_gain=(1e6, (LEAD,), gain), treble1=(250e3, (ONE,), treble), treble2=(250e3, (TWO,), treble),
                                         gain1=(1e6, (ONE,), gain), gain2=(1e6, (TWO,), gain)).items():
        names[name + "_top"], names[name + "_bottom"] = pot(total, knob(of, value))
    names["drive_top"], names["drive_bottom"] = pot(1e6, drive)
    rhythm = (ONE, TWO)
    v = dict(names, shift_a="247.19" if mode == TWO else "22k", lead_fat="250" if fat and mode == LEAD else "10meg", fat="250" if fat and mode == TWO else "10meg",
             lead_bass=ohms(250e3 * audio_taper(knob((LEAD,), bass))), lead_middle=ohms(10e3 * audio_taper(knob((LEAD,), middle))),
             bass=ohms(250e3 * audio_taper(knob(rhythm, bass))), middle=ohms(10e3 * audio_taper(knob(rhythm, middle)) + (50e6 if mode == LEAD else 250 if mode == TWO else 1)),
             is_one=led(mode == ONE), is_two=led(mode == TWO), is_lead=led(mode == LEAD), is_rhythm=led(mode != LEAD), bright=relay(bright and mode == ONE),
             past="1" if mode == TWO else "3.3meg", pad="1e9" if mode == TWO else "680k", lead_bright="1" if bright and mode == LEAD else "22k",
             shift_b="1" if mode == TWO else "22k", mid_gain=relay(mid_gain and mode != ONE),
             master="1e9" if mode == ONE else ohms(100e3 * audio_taper(master) + 250), master1=ohms(100e3 * audio_taper(master) + 250) if mode == ONE else "1e9",
             pad2="1e9" if mode == ONE else "4.7k", level=ohms(250e3 * audio_taper(level)), equalizer="248.67" if equalizer else "47k",
             presence=ohms(250e3 * audio_taper(presence) + 250), shift_cap="680p" if mode == TWO else "1n", pull_shift=relay(shift or mode == ONE),
             screen_u="au" if triode else "tu", screen_l="al" if triode else "tl2", inner="" if half else INNER, supply=SUPPLY)
    bands = []
    for i, (henries, farads, series) in enumerate(BANDS):
        down, up = split(50e3, s_taper(sliders[i], 0.2))        # at the top, a slider is next to brn, which is louder there
        bands += [f"RU{i} blu y{i} {up}", f"RD{i} y{i} brn {down}", f"RS{i} y{i} z{i} {series}", f"LE{i} z{i} x{i} {henries}", f"CE{i} x{i} com {farads}"]
    text = "\n".join((PREAMP, EQUALIZER, "\n".join(bands), REST)).format(**v)
    text = text.replace("CLIPA(V(q0))", clip("V(q0)", -10.3, 18.0)).replace("CLIPB(V(q3))", clip("V(q3)", -10.9, 17.0))
    return "\n".join(("Banco IV", source, text, output(*TRANSFORMER, load or SPEAKER), models))


SMILE = (0.8, 0.6, 0.25, 0.6, 0.75)
CASES = {
    "clean": (0.10, dict(source=pluck(196.0, 0.1, 6), mode=ONE, treble=0.6, bass=0.4, master=0.6, level=0.6)),
    "edge": (0.10, dict(source=pluck(110.0, 0.3, 5), mode=ONE, gain=0.9, treble=0.7, bass=0.3, master=0.7, level=0.7, bright=True, half=True)),
    "crunch": (0.10, dict(source=pluck(110.0, 0.15, 5), mode=TWO, gain=0.8, treble=0.7, bass=0.3, master=0.5, fat=True)),
    "mids": (0.10, dict(source=pluck(196.0, 0.1, 6), mode=TWO, gain=0.6, treble=0.6, bass=0.3, master=0.5, mid_gain=True, shift=True, triode=True)),
    "lead": (0.10, dict(source=pluck(196.0, 0.05, 6), mode=LEAD, gain=0.7, treble=0.6, bass=0.2, middle=0.4, master=0.5, drive=0.6, fat=True, bright=True, equalizer=True, sliders=SMILE)),
    "full": (0.12, dict(source=pluck(110.0, 0.2, 5), mode=LEAD, gain=1.0, treble=0.8, bass=0.5, middle=0.6, master=1.0, drive=1.0, level=1.0, presence=0.9, bright=True)),
}

if __name__ == "__main__":
    create("banco_iv", CASES, build, MODELS, MODELS, method="gear", tolerances="abstol=1e-9 vntol=1e-5")
