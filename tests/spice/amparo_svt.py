"""Creates the SPICE reference that the Amparo SVT circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, pluck
from tubeamp import ECC83, T12AU7, T12BH7, output, pentode, split

# Ampeg SVT with 6550 tubes, after the maker's service manual AV9311 of May 1977 (preamp revision D, power amp revision J).
# Resistors and capacitors have its numbers, those of the power amp with a P. Here the whole amp is solved at once, while the
# plugin cuts it into nine sections. docs/amps/amparo_svt.md tells where the values come from that the drawings do not have.
STACK = """RT1{n} {source} bt{n} 220k
RBa{n} bt{n} bw{n} {bass_top}
RBb{n} bw{n} bb{n} {bass_bottom}
CT1{n} bt{n} bw{n} 1n
CT2{n} bw{n} bb{n} 10n
RT2{n} bb{n} 0 22k
RT3{n} bw{n} tw{n} 120k
CT3{n} {source} tt{n} 470p
RTa{n} tt{n} tw{n} {treble_top}
RTb{n} tw{n} tb{n} {treble_bottom}
CT4{n} tb{n} 0 4.7n"""

SIDE = """* driver, cathode follower and three power tubes, {n}
R10P{n} dg{n} 0 470k
XD{n} dp{n} dg{n} dk{n} T12BH7
R12P{n} dk{n} 0 1.8k
R15P{n} drv dp{n} 47k
C5P{n} dp{n} j{n} 47n
R17P{n} j{n} bias 150k
R16P{n} j{n} fg{n} 150k
XF{n} scr fg{n} fk{n} T12BH7
R24P{n} fk{n} neg 47k
R29P{n} fk{n} eg{n} {stopper}
R31P{n} scr sg{n} {screen}
X6{n} a{n} eg{n} sg{n} ek{n} 6550X3
R35P{n} ek{n} 0 1"""

NETLIST = """Amparo SVT
{source}
* supplies
VA raw 0 {raw}
RA raw ht 105
C10P ht 0 50u
R49P ht b 8.2k
C11P b 0 30u
R50P b c 15k
C12P c 0 40u
R47 b pre 8.2k
C23 pre 0 40u
VE rawe 0 {raw_screens}
RE_ rawe scr 417
CE_ scr 0 100u
RH_ scr drv 1k
CH_ drv 0 40u
VN neg 0 -150
VB bias 0 {bias}
{jacks}
* channel 1: a tube, a cathode follower, the bass switch and the volume knob
R4 g1 0 5.6meg
X1a p1 g1 k1 ECC83
R3 pre p1 220k
R5 k1 0 3.3k
X1b pre p1 k2 T12AU7
R6 k2 0 47k
C2 k2 a 0.1u
R7 a 0 100k
R8 a tt 150k
C3 tt 0 2n
R9 tt r9 150k
C4 a n 2n
C5 n vb 2n
R10 n j 820k
R11 j 0 68k
Rsab a vb {through}
Rsbn vb n {through}
Rsr9 r9 vb {low}
Rsnj n j {low}
RV1a vb w1 {volume1_top}
RV1b w1 0 {volume1_bottom}
C6 vb u1 500p
Rsu1 u1 w1 {high1}
* tone controls and the amplifier around the midrange knob
X3a p3 w1 k3 T12AU7
R24 pre p3 47k
R25 k3 0 1.5k
C7 p3 y1 0.1u
{stack1}
C14 tw1 g4 10n
R27 g4 j4 1meg
X3b p4 g4 k4 ECC83
R28 pre p4 220k
R29 k4 j4 560
R30 j4 0 7.5k
C15 p4 g5 10n
R31 g5 0 1meg
X4a p5 g5 k5 ECC83
R32 pre p5 470k
R33 k5 0 3.3k
X4b pre p5 k6 T12AU7
R37 k6 m 47k
R36 m 0 6.8k
R35 k6 k4 56k
C16 k4 m1 0.68u
R34 m1 m2 470
RVma m2 mw {mid_top}
RVmb mw m3 {mid_bottom}
R39 m3 m4 620
C19 m4 m 0.68u
R38 m3 0 220k
Lmid mw lm {henries}
Resr lm lc {wire}
{coil_end}
C20 m q 0.1u
R42 q mix 100k
* channel 2: a tube, the Ultra Lo switch, the volume knob, a tube and tone controls
R15 g2 0 5.6meg
X2a p2 g2 kk2 ECC83
R14 pre p2 220k
R16 kk2 0 3.3k
C9 p2 e 0.1u
C10 e e1 0.1u
R18 e1 e2 68k
R17 e2 0 1meg
Rsl2 e2 0 {low2}
R19 e v2 10meg
C11 e v2 1n
Rsl1 e v2 {low2}
RV2a v2 w2 {volume2_top}
RV2b w2 0 {volume2_bottom}
C12 v2 u2 500p
Rsu2 u2 w2 {high2}
X2b p6 w2 k7 ECC83
R20 pre p6 100k
R21 k7 0 3.3k
C13 p6 y2 0.1u
{stack2}
R23 tw2 mix 100k
* both channels meet, a cathode follower, and two diodes in front of the power amp
C21 mix g8 20n
R43 g8 j8 1meg
X5 pre g8 k8 T12AU7
R44 k8 j8 1k
R45 j8 0 47k
C22 k8 pa 0.1u
R46 pa 0 100k
R51P pa pg 2k
R2P pg 0 470k
D1 pg 0 DS
D2 0 pg DS
* power amp
X1Pa pp1 pg pk1 ECC83
R3P c pp1 220k
R4P pk1 pf 2.2k
R5P pf 0 220
RfbP pf fb 47k
CfbP pf fb 120p
C1P pp1 pg2 0.1u
C2P pg2 0 120p
C7P pp1 pp2 20p
X1Pb pp2 pg2 pk2 T12AU7
R6P c pp2 15k
R8P pk2 pj2 1k
R9P pj2 0 14k
R7P pg2 pj2 1meg
C3P pp2 dgu 0.1u
C4P pk2 dgl 0.1u
{upper}
{lower}
{output}
{models}
"""

COIL = {220: (0.77, None), 800: (0.31, "0.15u"), 3000: (0.088, "33n")}
C15N = (8.0, 6.17, 0.406e-3, 0.943e-3, 6.9, 110.0, 16.2, 5.04)
MODELS = "\n".join((ECC83, T12AU7, T12BH7, pentode("6550", 3), ".model DS D(IS=2.52n N=1.752 RS=0.568 CJO=4p TT=0)"))
TRANSFORMER = (1850, 152, 3.56e-3, 32.0 + 2 * 5.1 / 3, 0.135, 4, 1e-9)
OPEN, CLOSED = 1e9, 100


def jacks(name):
    """The guitar in one of the four jacks. An empty normal jack connects its resistor to ground. "both" is a guitar in the
    bright jack of channel 1 and a cable between the two normal jacks."""
    if name == "both":
        return "RJa1 in g1 100k\nCJ1 in g1 4.7n\nRJ12 g1 g2 94k"
    lines = []
    for number in (1, 2):
        if name == f"bright{number}":
            lines += [f"RJa{number} in g{number} 100k", f"CJ{number} in g{number} 4.7n"]
        lines.append(f"RJb{number} {'in' if name == f'normal{number}' else '0'} g{number} 47k")
    return "\n".join(lines)


def stack(number, source, bass, treble):
    parts = {}
    for name, turn in (("bass", bass), ("treble", treble)):
        parts[name + "_top"], parts[name + "_bottom"] = split(1e6, audio_taper(turn, 0.1))
    return STACK.format(n=number, source=source, **parts)


def build(models, source, jack, volume1=0.0, bass1=0.5, mid=0.5, treble1=0.5, range=800, low1=0, high1=False,
          volume2=0.0, bass2=0.5, treble2=0.5, low2=False, high2=False):
    contact = lambda closed: ohms(CLOSED if closed else OPEN)
    henries, farads = COIL[range]
    tap = {800: "R41", 3000: "R40"}
    values = dict(zip(("volume1_top", "volume1_bottom"), split(1e6, volume1)))
    values |= dict(zip(("volume2_top", "volume2_bottom"), split(1e6, volume2)))
    values |= dict(zip(("mid_top", "mid_bottom"), split(50e3, mid)))
    side = lambda n: SIDE.format(n=n, stopper=ohms(47e3 / 3), screen=ohms(22 / 3))
    return NETLIST.format(source=source, models=models, raw=RAW, raw_screens=RAW_SCREENS, bias=BIAS, jacks=jacks(jack),
                          through=contact(low1 == 0), low=contact(low1 > 0), high1=contact(high1), low2=contact(low2), high2=contact(high2),
                          stack1=stack(1, "y1", bass1, treble1), stack2=stack(2, "y2", bass2, treble2), henries=henries, wire=ohms(150 * (henries / 0.77)**0.5),
                          coil_end="Rend lc 0 1" if farads is None else f"C17 lc 0 {farads}\n{tap[range]} lc 0 220k",
                          upper=side("u"), lower=side("l"), output=output(*TRANSFORMER, 4, C15N, windings=False), **values)


RAW, RAW_SCREENS, BIAS = 677.0, 359.5, -66.4

CASES = {
    "clean": (0.12, dict(source=pluck(82.4, 0.1, 6), jack="normal1", volume1=0.12)),
    "switches": (0.12, dict(source=pluck(110.0, 0.1, 6), jack="bright1", volume1=0.3, bass1=0.8, mid=1.0, treble1=0.3, range=800, low1=1, high1=True)),
    "two": (0.12, dict(source=pluck(98.0, 0.1, 6), jack="normal2", volume2=0.35, bass2=0.6, treble2=0.7, low2=True, high2=True)),
    "both": (0.12, dict(source=pluck(65.4, 0.2, 6), jack="both", volume1=0.15, volume2=0.2, mid=0.2, range=220, low1=-1, treble2=1.0)),
    "full": (0.12, dict(source=pluck(55.0, 0.5, 5), jack="normal1", volume1=1.0, bass1=1.0, mid=0.7, treble1=1.0, range=3000, volume2=1.0, bass2=1.0,
                        treble2=0.0, low2=True)),
}

if __name__ == "__main__":
    create("amparo_svt", CASES, build, MODELS, MODELS)
