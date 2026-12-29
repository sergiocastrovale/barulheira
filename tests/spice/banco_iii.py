"""Creates the SPICE references that the Banco III circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, pluck, s_taper
from tubeamp import ECC83, output, pentode, split

# Mesa/Boogie Mark III, last version ("green stripe"), with nothing in its effects loop. The whole amp at once, with the tubes of the lead
# mode also where they are not heard. The springs are missing, so Reverb is at zero,
# and their transformer is only the resistance of its winding: ngspice gives up where its two inductors meet. docs/amps/banco_iii.md tells where the values come from.
PREAMP = """RIN in 0 1meg
X1A pa in ka ECC83
R104 d pa 150k
R206 ka 0 1.5k
C213 ka 0 0.47u
C205 ka ka2 15u
R226 ka2 0 {bass_shift}
C29 pa m1 750p
C22 pa m2 250p
R128 m1 m2 {treble_shift}
RTA m2 m3 {treble_top}
RTB m3 m4 {treble_bottom}
R218 pa m5 100k
C514 m5 m4 0.1u
C507 m5 m6 0.047u
RB m4 m6 {bass}
RM m6 0 {middle}
RVA m3 g1b {volume_top}
RVB g1b 0 {volume_bottom}
RBS m3 n2 {bright}
CBR n2 g1b 120p
X1B p1b g1b k1b ECC83
R216 d p1b 100k
R207 k1b 0 1.5k
C204 k1b 0 15u
C506 p1b b1 0.047u
R217 b1 0 100k
C27 b1 g2a 20p
R106 b1 g2a 3.3meg
R105 g2a lift 475k
C47 g2a lift 82p
R133 b1 mid 3.3meg
C28 mid lift 250p
RRL lift 0 {relay}
RL2 b1 b2 {is_lead}
R26 b2 b3 680k
RDA b3 g3a {drive_top}
RDB g3a 0 {drive_bottom}
R153 g3a 0 330k
C32 g3a 0 120p
X3A p3a g3a k3a ECC83
R203 k3a 0 1.5k
C202 k3a 0 2.2u
R281 c p3a 82.5k
C502 p3a b5 0.022u
R271 b5 g3b 274k
R101 g3b 0 68k
CUN g3b 0 1n
X3B p3b g3b k3b ECC83
R272 c p3b 274k
R201 k3b 0 1.5k
C215 k3b k3c 0.22u
R224 k3c 0 {lead_bright}
C501 p3b b6 0.047u
R243 b6 b7 475k
C21 b6 b7 180p
R212 b7 0 475k
C50 b7 0 680p
RL5 b7 g2a {is_lead}
X2A p2a g2a k2a ECC83
R215 c p2a 100k
R204 k2a 0 1.5k
C214 k2a k2b 0.47u
RL4 k2b 0 {is_two}
C505 p2a u1 0.047u
R113 u1 u2 47.5k
RRI u2 0 1.721meg
RLM u2 0 {lead_master}
R124 u2 u3 332k
R230 u3 0 4.7k
R130 u3 0 {r2_pad}
RRV u3 0 100k
RSE u3 g2b 3.3k
R112 g2b 0 47.5k
X2B p2b g2b k2d ECC83
R213 c p2b 120k
R125 k2d 0 1k
C212 k2d 0 0.47u
C203 k2d k2e 15u
R223 k2e 0 {deep}
C517 p2b u4 0.047u
RSO u4 bus 22k
ROL bus 0 {master}
"""
EQUALIZER = """C504 bus q0 0.1u
RQ0 q0 0 322.03k
DQ1 q9 q0 DQ
Vq q9 0 -14.4
.model DQ D(IS=1e-14)
BQ1 q1 0 V=CLIPA(V(q0))
R236 q1 blu 3.32k
EQ2 q3 0 blu brn 1e5
R235 q3 brn 3.32k
"""
BANDS = ((1.0, 3.3e-6, 470.0), (0.39, 0.47e-6, 470.0), (0.22, 0.22e-6, 470.0), (0.068, 0.15e-6, 1e3), (0.033, 0.033e-6, 1e3))
REST = """RCO com 0 {equalizer}
BQ4 q4 0 V=CLIPB(V(q3))
C503 q4 g5 0.1u
R214 g5 tl 100k
X5B p5 g5 k5 ECC83
X5A p5b g5b k5 ECC83
R282 c p5 82.5k
C23 c p5 120p
R129 c p5b 90.9k
C24 c p5b 120p
R253 k5 tl 470
R225 tl ft 22k
R103 tl g5b 150k
C513 g5b ft 0.1u
R239 ft r1 3.3k
C518 ft r1 0.047u
R205 r1 0 1.5k
RPR fb r3 {presence}
R122 r3 ft 56k
C516 r3 ft 4.7n
C511 p5 u 0.1u
C512 p5b lo 0.1u
R244 u bias 221k
R245 lo bias 221k
Vbias bias 0 -67
RUO u ou 221k
RUG ou 0 1meg
RLO lo ol 221k
RLG ol 0 1meg
RSU hs su 2.7k
RSL hs sl 2.7k
X8 au ou su 0 6L6GCX1
X9 al ol sl 0 6L6GCX1
R470U hs tu 470
R470L hs tl2 470
{inner}
Vps ps 0 {supply}
Dps ps pd DP
.model DP D(IS=1e-6 N=0.1)
RPS pd ht 100
CHT ht 0 220u
RCH ht hc 230
LCH hc hs 5
CHS hs 0 30u
R116 c hd 33.2k
RDP hd pdr 157
X4A pdr 0 kd ECC83
R202 kd 0 1.5k
C211 kd 0 0.47u
C33 pdr kd 3n
X4B prr 0 krr ECC83
R211 c prr 100k
R232 krr 0 3.32k
RSC hs c 5.6k
CHC c 0 30u
RCD c d 1k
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


# What the transistors of the equalizer can put out around their resting voltage of -27.6 volts, between ground and a supply of -42 volts.
LOWEST_IN, HIGHEST_IN, LOWEST_OUT, HIGHEST_OUT = -14.0, 27.0, -14.0, 27.0
MODELS = "\n".join((ECC83, pentode("6L6GC", 1)))
TRANSFORMER = (2000, 10.41, 9.37e-3, 37.5, 0.320, 16, 2e-9, 8)
SPEAKER = (16, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0)
SUPPLY = 497.0


def build(models, source, volume=0.5, treble=0.5, bass=0.5, middle=0.5, master=0.5, drive=0.5, lead_master=0.5, presence=0.5, two=False, lead=False, bright=False,
          treble_shift=False, bass_shift=False, deep=False, lead_bright=False, half=False, equalizer=False, sliders=(0.5,) * 5, load=None):
    led = lambda state: "250" if state else "50meg"         # an optocoupler
    relay = lambda state: "1" if state else "1e9"
    rheostat = lambda total, turn, more=0.0: ohms(total * audio_taper(turn) + more)
    is_two = two and not lead                               # what the light resistors of the second mode do. The relay stays where it is
    v = dict(bass_shift="1" if bass_shift else "22.1k", treble_shift="250" if treble_shift or is_two else "10meg", bass=rheostat(250e3, bass), middle=rheostat(10e3, middle),
             bright=relay(bright), relay=relay(not two), is_lead=led(lead), is_two=led(is_two), r2_pad="15.25k" if is_two else "50meg", lead_bright="1" if lead_bright else "22.1k",
             lead_master=rheostat(250e3, lead_master, 250.0) if lead else "50meg", deep="1" if deep else "15k", master=rheostat(250e3, master),
             equalizer="248.9" if equalizer else "56.2k", presence=rheostat(250e3, presence, 1.5e3), inner="" if half else INNER, supply=SUPPLY)
    for name, total, turn in (("treble", 250e3, treble), ("volume", 1e6, volume), ("drive", 1e6, drive)):
        v[name + "_top"], v[name + "_bottom"] = split(total, audio_taper(turn))
    bands = []
    for i, (henries, farads, series) in enumerate(BANDS):
        down, up = split(50e3, s_taper(sliders[i], 0.2))        # at the top, a slider is next to brn, which is louder there
        bands += [f"RU{i} blu y{i} {up}", f"RD{i} y{i} brn {down}", f"RS{i} y{i} z{i} {series}", f"LE{i} z{i} x{i} {henries}", f"CE{i} x{i} com {farads}"]
    text = "\n".join((PREAMP, EQUALIZER, "\n".join(bands), REST)).format(**v)
    text = text.replace("CLIPA(V(q0))", clip("V(q0)", LOWEST_IN, HIGHEST_IN)).replace("CLIPB(V(q3))", clip("V(q3)", LOWEST_OUT, HIGHEST_OUT))
    return "\n".join(("Banco III", source, text, output(*TRANSFORMER, load or SPEAKER), models))


SMILE = (0.8, 0.6, 0.25, 0.6, 0.75)
CASES = {
    "clean": (0.10, dict(source=pluck(196.0, 0.1, 6), treble=0.6, bass=0.4, master=0.6)),
    "edge": (0.10, dict(source=pluck(110.0, 0.3, 5), volume=0.9, treble=0.7, bass=0.3, master=0.7, bright=True, half=True, deep=True)),
    "crunch": (0.10, dict(source=pluck(110.0, 0.15, 5), two=True, volume=0.8, treble=0.7, bass=0.3)),
    "lead": (0.10, dict(source=pluck(196.0, 0.05, 6), lead=True, volume=0.7, treble=0.6, bass=0.2, middle=0.4, drive=0.6, treble_shift=True, lead_bright=True, equalizer=True, sliders=SMILE)),
    "both": (0.10, dict(source=pluck(196.0, 0.05, 6), lead=True, two=True, volume=0.6, treble=0.6, bass=0.3, bass_shift=True)),
    "full": (0.12, dict(source=pluck(110.0, 0.2, 5), lead=True, volume=1.0, treble=0.8, bass=0.5, middle=0.6, master=1.0, drive=1.0, lead_master=1.0, presence=0.9, lead_bright=True)),
}

if __name__ == "__main__":
    create("banco_iii", CASES, build, MODELS, MODELS, method="gear", tolerances="abstol=1e-9 vntol=1e-5")
