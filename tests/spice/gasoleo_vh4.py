"""Creates the SPICE reference that the Gasoleo VH4 circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, pluck
from tubeamp import ECC83, output, pentode, split

# Diezel VH4, after a drawing that a builder traced in 2012 and corrected in 2016. The whole amp at once with all four channels, all
# of their tone controls, and with real windings. The plugin cuts it in front of the grids of the tubes, and draws the tone controls of
# the three channels that are off as one. docs/amps/gasoleo_vh4.md tells where the values come from that are not on the drawing.
STACK = """R{n}a bus s{n}a 10k
C{n}a s{n}a s{n}b 560p
R{n}ta s{n}b s{n}w {{treble{n}_top}}
R{n}tb s{n}w s{n}c {{treble{n}_bottom}}
R{n}s s{n}a s{n}d 39k
C{n}b s{n}d s{n}c 22n
R{n}b s{n}c s{n}e {{bass{n}}}
C{n}c s{n}d s{n}e 22n
R{n}m s{n}e 0 {{middle{n}}}
R{n}v s{n}w s{n}f 470k
R{n}va s{n}f s{n}g {{volume{n}_top}}
R{n}vb s{n}g 0 {{volume{n}_bottom}}
R{n}k s{n}g 0 {{mute{n}}}
R{n}x s{n}g g4 {mix}
"""
NETLIST = """R1 in 0 1meg
X1A p1a in k1a ECC83
R3 x p1a 120k
R2 k1a 0 2.2k
C2 k1a 0 47u
C3 p1a a 220n
R4 a b 470k
C4 a b 2.2n
R7 b 0 220k
R5 b c 470k
C5 b c 220p
R6 c d 470k
C6 c d 220p
C7 a dd 68p
RB1 dd d {bright1}
RG1 d 0 {gain1}
RK1 d g3x {one}
C8 p1a e 10n
R8 e 0 220k
R9 e g2b 3.3meg
C9 e g2b 680p
RG2 g2b 0 {gain2}
X2B p2b g2b k2b ECC83
R11 x p2b 120k
R10 k2b 0 680
C10 k2b 0 1u
C11 p2b e1 4.7n
R12 e1 e2 470k
C12 e1 e3 470p
RB2 e3 e2 {bright2}
R13 e2 0 1meg
RK2 e2 g3x {two}
C13 p1a f 1n
R14 f g 220k
RG3 g 0 {gain3}
RK3 g g2x {three}
C14 p1a h 1n
R15 h g1b 220k
R16 g1b 0 220k
RG4 g1b 0 {gain4}
X1B p1b g1b k1b ECC83
R18 x p1b 120k
R17 k1b 0 3.3k
C15 k1b 0 1u
C16 p1b h1 2.2n
R19 h1 h2 470k
R20 h2 0 220k
RK4 h2 g2x {four}
R21 g2x g2a 47k
R22 g2a 0 3.3meg
X2A p2a g2a k2a ECC83
R24 x p2a 120k
R23 k2a 0 680
C17 k2a 0 1u
C18 p2a j 4.7n
R24B j 0 1meg
RK5 j g3x {both}
R25 g3x 0 {r25}
R26 g3x g3 470k
X3A p3 g3 k3 ECC83
R28 x p3 120k
R27 k3 0 680
C19 k3 0 2.2u
X3B x p3 k3b ECC83
R29 k3b 0 120k
C20 k3b bus 220n
R30 bus 0 1meg
C20B bus r31 10n
R31 r31 0 47k
""" + "".join(STACK.format(n=n, mix="56k" if n == 1 else "680k") for n in (1, 2, 3, 4)) + """X4A p4 g4 k4 ECC83
RP4 x p4 120k
RC4 k4 0 640
X4B x p4 k4b ECC83
RF4 k4b 0 120k
CS k4b o1 220n
RS1 o1 o2 100k
RS2 o2 0 4.7k
CR o2 g6 47n
RR g6 0 1meg
X6A p6 g6 k6 ECC83
RP6 x p6 120k
RC6 k6 0 680
CM p6 m1 0.1u
RM1 m1 m2 220k
RM2 m2 0 220k
RMA m2 0 {master}
C1 m2 g7 22n
RL1 g7 tl 1meg
X7A p7 g7 k7 ECC83
X7B p7b g7b k7 ECC83
RP7A y p7 120k
RP7B y p7b 100k
R5T k7 tl 680
R3T tl ft 10k
R4T tl g7b 1meg
C2T g7b ft 100n
R19T ft 0 4.7k
C6F fb f1 100n
R18F f1 ft 22k
C7P ft q1 100n
R20P q1 q2 680
RPRES q2 0 {presence}
C7D ft q3 2.2u
RDEEP q3 q4 {deep}
L1D q4 0 0.5
C4O p7 u 22n
C5O p7b lo 22n
C3O u lo 100p
R8O u bias 220k
R9O lo bias 220k
Vbias bias 0 {bias}
R10O u gu 5k
R14O lo gl 5k
R12S hs su 500
R16S hs sl 500
X8 au gu su 0 EL34X2
X10 al gl sl 0 EL34X2
Vps ps 0 {supply}
Dps ps pd DP
.model DP D(IS=1e-6 N=0.1)
RPS pd ht 40
CHT ht 0 100u
LCH ht hc 12
RCH hc hs 140
CHS hs 0 100u
R47S hs y 4.7k
C39 y 0 100u
R1KS y x 1k
C40 x 0 100u
RV6B x v6p 120k
X6B v6p 0 v6k ECC83
RV6K v6k 0 680
"""
MODELS = "\n".join((ECC83, pentode("EL34", 2)))
TRANSFORMER = (1700, 8.85, 7.97e-3, 31.9, 0.320, 16, 2e-9, 8)
SPEAKER = (16, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0)
SUPPLY, BIAS = 470.0, -41.0
HALF = dict(gain=0.5, volume=0.5, treble=0.5, middle=0.5, bass=0.5)


def build(models, source, channel, load=None, bright=False, master=0.5, presence=0.5, deep=0.5, **knobs):
    values = {}
    for i in (1, 2, 3, 4):
        k = HALF | (knobs if i == channel else {})
        values[f"gain{i}"] = ohms(250e3 * audio_taper(k["gain"]))
        values[f"treble{i}_top"], values[f"treble{i}_bottom"] = split(220e3, k["treble"])
        values[f"bass{i}"], values[f"middle{i}"] = ohms(1e6 * audio_taper(k["bass"])), ohms(22e3 * k["middle"])
        values[f"volume{i}_top"], values[f"volume{i}_bottom"] = split(470e3, audio_taper(k["volume"]))
        values[f"mute{i}"] = "1e9" if i == channel else "1"

    on = lambda *channels: "1" if channel in channels else "1e9"
    relays = dict(one=on(1), two=on(2), three=on(3), four=on(4), both=on(3, 4), r25="1e9" if channel == 1 else "1meg",
                  bright1="1" if bright and channel == 1 else "10meg", bright2="1" if bright and channel == 2 else "10meg")
    shared = dict(master=ohms(1e6 * audio_taper(master)), presence=ohms(22e3 * (1 - presence)), deep=ohms(22e3 * (1 - deep)))
    return "\n".join(("Gasoleo VH4", source, NETLIST.format(**values, **relays, **shared, supply=SUPPLY, bias=BIAS), output(*TRANSFORMER, load or SPEAKER), models))


CASES = {
    "one": (0.10, dict(source=pluck(196.0, 0.08, 6), channel=1, gain=0.6, treble=0.6, volume=0.5, bright=True, master=0.6)),
    "two": (0.12, dict(source=pluck(110.0, 0.2, 5), channel=2, gain=0.6, bass=0.4, middle=0.6, volume=0.6, master=0.5, presence=0.7)),
    "three": (0.10, dict(source=pluck(196.0, 0.05, 6), channel=3, volume=0.5, master=0.5, deep=0.8)),
    "four": (0.10, dict(source=pluck(329.6, 0.05, 6), channel=4, gain=0.5, volume=0.5, middle=0.7, master=0.4)),
    "full": (0.12, dict(source=pluck(110.0, 0.2, 5), channel=3, gain=1.0, treble=0.7, middle=0.8, bass=0.6, volume=1.0, master=1.0, presence=0.9, deep=0.7)),
}

if __name__ == "__main__":
    create("gasoleo_vh4", CASES, build, MODELS, MODELS, method="gear")
