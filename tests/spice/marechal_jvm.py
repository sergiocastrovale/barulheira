"""Creates the SPICE reference that the Marechal JVM410 circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, pluck
from tubeamp import ECC83, output, pentode, split

# Marshall JVM410H, drawings JVM410-60-02 issue 2 and JVM410-61-02 issue 1, November 2006. The whole amp at once, with all channels and
# relays, and the transistor that acts as a coil for Resonance. The plugin cuts it in front of the grids of the tubes and draws that
# coil as one. docs/amps/marechal_jvm.md tells where the values come from that are not on the drawings.
STACK = """RR{n}f {bus} t{n}a {{feed{n}}}
C{n}a t{n}a t{n}b 470p
R{n}ta t{n}b t{n}w {{treble{n}_top}}
R{n}tb t{n}w t{n}c {{treble{n}_bottom}}
R{n}s t{n}a t{n}d {slope}
C{n}b t{n}d t{n}c 22n
R{n}b t{n}c t{n}e {{bass{n}}}
C{n}c t{n}d t{n}m 22n
R{n}ma t{n}e t{n}m {{middle{n}_top}}
R{n}mb t{n}m 0 {{middle{n}_bottom}}
R{n}w t{n}w t{n}f 39k
R{n}va t{n}f t{n}v {{volume{n}_top}}
R{n}vb t{n}v 0 {{volume{n}_bottom}}
R{n}k t{n}v 0 {{mute{n}}}
R{n}x t{n}v mix 330k
"""
NETLIST = """R141 in 0 1meg
R142 in j1 1k
C99 j1 j2 47n
C98 j2 0 100p
R91 j2 0 1meg
R92 j2 g6b 1k
X6B p6b g6b k6b ECC83
R71 h5 p6b 150k
C41 p6b k6b 220p
R70 k6b 0 1.5k
C52 k6b 0 1u
C76 p6b w1 100n
R127 w1 0 2.2meg
RS0 w1 n0 {on0}
C209 n0 n1 220p
R207 n0 n2 56k
RT0A n1 n3 {treble0_top}
RT0B n3 n4 {treble0_bottom}
C207 n2 n4 100n
RB0 n4 n5 {bass0}
C208 n2 n5 47n
RM0 n5 0 {middle0}
RG0A n3 n6 {gain0_top}
RG0B n6 0 {gain0_bottom}
C219 n3 n6 220p
RO0 n6 w3 {on0}
RS1 w1 d0 {on1}
C229 d0 d1 10n
R240 d1 d2 470k
C230 d1 d2 470p
RG1A d2 d3 {gain1_top}
RG1B d3 0 {gain1_bottom}
C231 d2 d3 1n
RO1 d3 w3 {on1}
RS2 w1 e0 {on2}
C204 e0 e1 3.3n
R203 e1 e2 470k
RG2A e2 e3 {gain2_top}
RG2B e3 0 {gain2_bottom}
C205 e1 e3 1n
RO2 e3 w3 {on2}
RS3 w1 f0 {on3}
C224 f0 f1 1n
R234 f1 f2 470k
RG3A f2 f3 {gain3_top}
RG3B f3 0 {gain3_bottom}
C225 f1 f3 1.5n
RO3 f3 w3 {on3}
R117 w3 0 4.7meg
R93 w3 g6a 220k
X6A p6a g6a k6a ECC83
R72 h5 p6a 220k
R116 k6a 0 2.7k
C83 k6a 0 680n
C43 p6a x1 22n
R94 x1 x2 220k
R128 x2 0 10meg
RL3A x2 g7b {extra}
RL3B w3 g7b {no_extra}
R95 g7b 0 470k
X7B p7b g7b k7b ECC83
R96 k7b 0 10k
R73 h4 y1 82k
R74 y1 p7b 22k
C44 h4 p7b 1n
C45 y1 y2 1u
R76 y2 0 1meg
RL2 y2 0 {less}
C77 p7b y3 22n
R129 y3 y4 100k
R130 y4 0 10meg
RL4A y4 g7a {cold}
RL4B w3 g7a {no_cold}
R98 g7a 0 470k
X7A p7a g7a k7a ECC83
R97 k7a 0 820
R75 h4 p7a 220k
X8B h3 p7a k8b ECC83
R118 k8b 0 47k
C78 k8b a 330n
R131 a 0 470k
RLO a low {low}
RHI a hi {high}
R226 low 0 4.7meg
R219 hi 0 4.7meg
R224 low v1 10k
C216 v1 v2 4.7n
R223 v2 v3 220k
RV0A v3 v4 {volume0_top}
RV0B v4 0 {volume0_bottom}
R225 v1 v5 47k
RL5A v5 v6 {straight}
RL5B v4 v6 {through}
RL6 v6 0 {mute0}
R221 v6 mix 330k
""" + "".join(STACK.format(n=n, bus="low" if n == 1 else "hi", slope="47k" if n == 3 else "33k") for n in (1, 2, 3)) + """C84 mix g8a 22n
X8A h3 g8a k8a ECC83
R77 g8a t8 1meg
R78 k8a t8 1.5k
R79 t8 0 100k
C60 k8a l1 330n
R2A l1 l2 15k
R1A l2 0 4.7k
R5 l1 l3 22k
RVR1 l3 0 200k
R99 l3 l4 1meg
R100 l4 l6 4.7meg
C67 l4 g9b 22n
R132 g9b 0 1meg
X9B p9b g9b k9b ECC83
R80 h2 p9b 150k
R133 k9b 0 2.2k
C85 k9b 0 22u
C48 p9b l6 47n
R103 l6 l7 470k
C69 l7 l8 47n
R104 l8 0 82k
R101 l6 l9 100k
R102 l9 0 120k
C86 l9 g9a 22n
X9A h2 g9a k9a ECC83
R135 g9a t9 1meg
R137 k9a t9 1.5k
R134 t9 0 100k
C61 k9a b 330n
R119 b 0 430k
RVR2 b 0 200k
RMA b m1 {master_top}
RMB m1 0 {master_bottom}
R55 m1 0 4.7meg
R56 m1 m2 10k
C17 m2 g5a 22n
R43 g5a tl 1meg
X5A p5a g5a k5 ECC83
X5B p5b g5b k5 ECC83
R23 h1 p5a 82k
R22 h1 p5b 100k
C13 p5a p5b 47p
R59 k5 tl 470
R53 tl ft 10k
R57 ft 0 4.7k
R54 tl g5b 1meg
C29 g5b ft 100n
R58 fb ft 82k
C24 fb ft 120p
C310 ft q1 100n
R321 q1 q2 1.5k
RPRES q2 0 {presence}
R320 ft q3 270
RRES q3 q4 {resonance}
C10 q4 q5 10u
R9 q5 q6 150
C11 q5 q7 10n
R11 q7 0 500k
ETR q8 0 q7 0 1
RTR q8 q6 33
C12 p5a u 47n
C14 p5b lo 47n
C7 u 0 120p
C8 lo 0 120p
R37 u bias 220k
R49 lo bias 220k
Vbias bias 0 {bias}
R33 u gu 2.8k
R39 lo gl 2.8k
R34 hs su 500
R40 hs sl 500
X1 au gu su 0 EL34X2
X3 al gl sl 0 EL34X2
Vps ps 0 {supply}
Dps ps pd DP
.model DP D(IS=1e-6 N=0.1)
RPS pd ht 110
C82 ht 0 110u
R115 ht 0 440k
R106 ht hs 470
C81 hs 0 110u
R113 hs 0 245k
R52 hs h1 22k
C2 h1 0 47u
R13 h1 0 350k
R82 hs h2 15k
C49 h2 0 22u
R69 h2 h3 10k
C47 h3 0 22u
R68 h3 h4 10k
C46 h4 0 10u
R67 h4 h5 10k
C40 h5 0 10u
"""
MODELS = "\n".join((ECC83, pentode("EL34", 2)))
TRANSFORMER = (1700, 8.85, 7.97e-3, 31.9, 0.320, 16, 2e-9, 16)
SPEAKER = (16, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0)
SUPPLY, BIAS = 476.7, -39.5
CLEAN, CRUNCH, OD1, OD2 = range(4)
GREEN, ORANGE, RED = range(3)


def build(models, source, channel, mode, load=None, master=0.5, presence=0.5, resonance=0.5, **knobs):
    values = {}
    for i in range(4):
        k = dict(gain=0.5, volume=0.5, treble=0.5, middle=0.5, bass=0.5) | (knobs if i == channel else {})
        values[f"gain{i}_top"], values[f"gain{i}_bottom"] = split(1e6, audio_taper(k["gain"]))
        values[f"treble{i}_top"], values[f"treble{i}_bottom"] = split(200e3, k["treble"])
        values[f"bass{i}"] = ohms((1e6 if i else 200e3) * audio_taper(k["bass"]))
        values[f"middle{i}"] = ohms(20e3 * k["middle"])
        values[f"middle{i}_top"], values[f"middle{i}_bottom"] = split(20e3, k["middle"])
        values[f"volume{i}_top"], values[f"volume{i}_bottom"] = split(1e6, k["volume"])
        values[f"mute{i}"], values[f"feed{i}"] = "1e9" if i == channel else "1", "1"

    on = lambda state: "1" if state else "1e9"
    high = channel in (OD1, OD2)
    extra = high and mode != GREEN or channel == CLEAN and mode == RED
    cold = high or mode != GREEN
    more = mode != ORANGE if high else channel == CRUNCH and mode == RED
    relays = {f"on{i}": on(i == channel) for i in range(4)}
    relays |= dict(extra=on(extra), no_extra=on(not extra), cold=on(cold), no_cold=on(not cold), less=on(not more), low=on(not high), high=on(high),
                   straight=on(channel == CLEAN and mode == GREEN), through=on(not (channel == CLEAN and mode == GREEN)))
    top, bottom = split(200e3, master)
    shared = dict(master_top=top, master_bottom=bottom, presence=ohms(10e3 * audio_taper(1 - presence)), resonance=ohms(10e3 * audio_taper(1 - resonance)))
    return "\n".join(("Marechal JVM410", source, NETLIST.format(**values, **relays, **shared, supply=SUPPLY, bias=BIAS), output(*TRANSFORMER, load or SPEAKER), models))


CASES = {
    "clean": (0.10, dict(source=pluck(196.0, 0.1, 6), channel=CLEAN, mode=GREEN, gain=0.5, treble=0.6, master=0.4)),
    "pushed": (0.10, dict(source=pluck(196.0, 0.1, 6), channel=CLEAN, mode=RED, gain=0.4, volume=0.4, middle=0.7, master=0.4, resonance=0.7)),
    "crunch": (0.10, dict(source=pluck(110.0, 0.15, 5), channel=CRUNCH, mode=ORANGE, gain=0.7, volume=0.5, master=0.5, presence=0.7)),
    "lead": (0.10, dict(source=pluck(329.6, 0.05, 6), channel=OD1, mode=ORANGE, gain=0.5, volume=0.5, middle=0.6, master=0.4)),
    "full": (0.12, dict(source=pluck(110.0, 0.2, 5), channel=OD2, mode=RED, gain=0.7, treble=0.7, middle=0.4, bass=0.6, volume=0.8, master=0.8, presence=0.8, resonance=0.8)),
}

if __name__ == "__main__":
    create("marechal_jvm", CASES, build, MODELS, MODELS, method="gear")
