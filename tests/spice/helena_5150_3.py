"""Creates the SPICE reference that the Helena 5150-3 circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, pluck
from tubeamp import DIODES, ECC83, SOFT, output, pentode, split

# EVH 5150 III, Fender's service drawings of 2006. The whole amp at once with all three channels, and with real windings. The
# plugin cuts it in front of the grids of most tubes, and behind V5b, V6b, V3b and V7a. docs/amps/helena_5150_3.md tells where the values
# come from that are not on the drawings.
NETLIST = """R49 in 0 1meg
R50 in g1b 10k
X1B p1b g1b k1b ECC83
R34 w p1b 100k
R51 k1b 0 1.5k
C29 k1b 0 1u
C13 p1b a1 750p
R25 a1 a2 180k
R26 a2 0 150k
R6a a2 a3 {gain2_top}
R6b a3 0 {gain2_bottom}
C6 p1b tp3 4.7n
C11 tp3 a4 220p
R22 a4 a5 220k
R24 tp3 a5 330k
R23 a5 0 33k
R1a a5 a6 {gain1_top}
R1b a6 0 {gain1_bottom}
RK2A1 a6 a7 {one}
RK2A2 a3 a7 {two}
R52 a7 0 1meg
C23 a7 g2a 0.1u
R53 g2a 0 1meg
X2A p2a g2a k2a ECC83
R83 w p2a 100k
R36 k2a 0 1.5k
C18 k2a 0 22u
C35 p2a tp5 0.01u
R35 tp5 0 {r35}
R80 tp5 g2b 390k
R55 g2b 0 {r55}
R56 g2b 0 180k
X2B p2b g2b k2b ECC83
R77 w p2b 100k
C24 w p2b 270p
R54 k2b 0 1.5k
C25 p2b tp7 3.3n
R84 tp7 g3a 390k
R57 g3a 0 180k
X3A p3a g3a k3a ECC83
R85 x p3a 100k
R37 k3a 0 1.5k
R59 p3a g3b 430k
R58 g3b b1 150k
R60 b1 0 430k
C30 b1 0 0.22u
X3B x g3b k3b ECC83
R45 k3b 0 100k
C7 k3b d1 250p
R4a d1 d2 {high1_top}
R4b d2 d3 {high1_bottom}
R16 k3b d4 100k
C12 d4 d3 0.1u
R2 d3 d5 {low1}
C1 d4 d6 0.022u
R3a d5 d6 {middle1_top}
R3b d6 0 {middle1_bottom}
R5a d2 d7 {volume1_top}
R5b d7 0 {volume1_bottom}
R38 k3b e0 43k
R17 e0 e8 43k
C10 e8 0 0.01u
C8 e0 e1 470p
R9a e1 e2 {high2_top}
R9b e2 e3 {high2_bottom}
R18 e0 e4 47k
C14 e4 e3 0.1u
R7 e3 e5 {low2}
C2 e4 e6 0.022u
R8a e5 e6 {middle2_top}
R8b e6 0 {middle2_bottom}
R10a e2 e7 {volume2_top}
R10b e7 0 {volume2_bottom}
RK3A d7 loop {one}
RK3B e7 loop {two}
R47 in j3 10k
C22 j3 0 39p
R48 j3 g1a 68k
X1A p1a g1a k1a ECC83
R82 w p1a 220k
C33 w f1 830p
R81 f1 p1a 68k
R33 k1a 0 1.8k
C17 k1a 0 1u
C16 p1a f2 470p
R28 f2 0 1meg
R11a f2 f3 {gain3_top}
R11b f3 0 {gain3_bottom}
C15 f2 f3 1n
R29 f3 0 1meg
R61 f3 f4 470k
CZ f4 0 30p
R62 f4 g4a 10k
X4A p4a g4a k4a ECC83
R87 w p4a 100k
R39 k4a 0 1.8k
C19 k4a 0 1u
C32 p4a h1 1n
R64 h1 g4b 470k
R63 g4b 0 820k
X4B p4b g4b k4b ECC83
R78 w p4b 100k
C26 w p4b 1n
R65 k4b 0 18k
C27 p4b h2 0.022u
R66 h2 0 330k
R67 h2 g5a 220k
X5A p5a g5a k5a ECC83
R86 x p5a 220k
R41 k5a 0 1.8k
C20 k5a 0 1u
C38 p5a h3 0.022u
R69 h3 g5b 1meg
R68 g5b 0 100k
X5B p5b g5b k5b ECC83
R79 x p5b 220k
R70 k5b 0 2.2k
C28 p5b tp22 0.022u
R71 tp22 g6a 1meg
R73 g6a 0 1meg
R72 g6a h4 1meg
C37 h4 p6a 0.022u
X6A p6a g6a k6a ECC83
R89 x p6a 100k
R42 k6a 0 2.2k
R74 p6a g6b 560k
R75 g6b h5 220k
R76 h5 0 330k
C31 h5 0 0.22u
X6B x g6b k6b ECC83
R44 k6b 0 100k
R43 k6b m0 43k
R19 m0 m8 33k
C5 m8 0 0.01u
C9 m0 m1 470p
R14a m1 m2 {high3_top}
R14b m2 m3 {high3_bottom}
R20 m0 m4 47k
C3 m4 m3 0.022u
R12 m3 m5 {low3}
C4 m4 m6 0.022u
R13a m5 m6 {middle3_top}
R13b m6 0 {middle3_bottom}
R15a m2 m7 {volume3_top}
R15b m7 0 {volume3_bottom}
RK1A m7 loop {three}
R157 loop q1 680k
R156 q1 0 330k
C61 q1 q2 0.01u
R155 q2 q3 1meg
R154 q2 g7a 10k
X7A x g7a k7a ECC83
R139 k7a q3 1.5k
C54 k7a q3 22u
R140 q3 0 100k
C53 k7a fx 0.68u
R160 fx 0 100k
R153 fx 0 220k
R158 fx g7b 10k
X7B p7b g7b k7b ECC83
R185 x p7b 68k
R152 k7b 0 3.3k
C60 k7b 0 3.3n
C64 p7b i1 0.022u
R151 i1 tl 1meg
R150 i1 g8 100k
X8A p8 g8 k8 ECC83
X8B p8b g8b k8 ECC83
R133 y p8 82k
R184 y p8b 100k
C71 p8 p8b 47p
R148 k8 tl 470
R147 tl ft 10k
R149 tl g8b 1meg
C63 g8b ft 0.047u
R138 ft 0 4.7k
R456 fb r1 {feedback}
C234 fb r1 6.8n
C8X r1 r2 220u
R8X r2 ft 39k
C1X ft r3 0.136u
R123 r3 0 {presence}
C52 p8 u 0.047u
C47 p8b lo 0.047u
R111 u bias 220k
R110 lo bias 220k
Vbias bias 0 {bias}
R143 u gu 750
R146 lo gl 750
R134 hs su 50
R137 hs sl 50
X9 au gu su 0 6L6GCX2
X12 al gl sl 0 6L6GCX2
Vps ps 0 {supply}
Dps ps pd DP
.model DP D(IS=1e-6 N=0.1)
RPS pd ht 100
CHT ht 0 75u
R19X ht hs 390
CHS hs 0 75u
R1417 hs y 5k
C39 y 0 47u
R96 y x 5k
C40 x 0 47u
R95 x w 10k
C36 w 0 22u
""" + DIODES + f"\nBz f4 0 I=0.02*({SOFT.format(c=20, v='V(f4)-16.7')}-{SOFT.format(c=20, v='-V(f4)-16.7')})\n"
MODELS = "\n".join((ECC83, pentode("6L6GC", 2)))
TRANSFORMER = (2520, 13.12, 11.8e-3, 47.3, 0.320, 16, 2e-9, 8)
SPEAKER = (16, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0)
SUPPLY, BIAS = 495.13, -56.4
HALF = dict(gain=0.5, low=0.5, middle=0.5, high=0.5, volume=0.5, presence=0.5)


def build(models, source, channel, load=None, **knobs):
    values = {}
    for i, (gain, gain_half, low, low_half) in enumerate(((250e3, 0.3, 250e3, 0.15), (250e3, 0.3, 250e3, 0.15), (1e6, 0.05, 1e6, 0.05)), 1):
        k = HALF | (knobs if i == channel else {})
        for name, total, share in (("gain", gain, audio_taper(k["gain"], gain_half)), ("high", 250e3, k["high"]), ("middle", 25e3, k["middle"]), ("volume", 1e6, audio_taper(k["volume"], 0.3))):
            values[f"{name}{i}_top"], values[f"{name}{i}_bottom"] = split(total, share)
        values[f"low{i}"] = ohms(low * audio_taper(k["low"], low_half))
        if i == channel:
            values["presence"] = ohms(10e3 * (1 - audio_taper(k["presence"], 0.2)))

    # The relays that choose between One and Two stay with the last of them when Three is on. Here that is One.
    relays = dict(one="1" if channel == 1 else "1e9", two="1" if channel == 2 else "1e9", three="1" if channel == 3 else "1e9",
                  r35="330k" if channel == 2 else "1e9", r55="1e9" if channel == 2 else "68k", feedback="150k" if channel == 1 else "120k")
    return "\n".join(("Helena 5150-3", source, NETLIST.format(**values, **relays, supply=SUPPLY, bias=BIAS), output(*TRANSFORMER, load or SPEAKER), models))


CASES = {
    "clean": (0.10, dict(source=pluck(196.0, 0.05, 6), channel=1, gain=0.7, volume=0.6)),
    "crunch": (0.12, dict(source=pluck(110.0, 0.4, 5), channel=2, gain=0.7, low=0.4, middle=0.7, high=0.6, volume=0.8, presence=0.8)),
    "lead": (0.10, dict(source=pluck(196.0, 0.05, 6), channel=3, volume=0.4)),
    "full": (0.12, dict(source=pluck(110.0, 0.2, 5), channel=3, gain=1.0, low=0.6, middle=0.8, high=0.7, volume=1.0, presence=0.9)),
}

if __name__ == "__main__":
    create("helena_5150_3", CASES, build, MODELS, MODELS, method="gear")
