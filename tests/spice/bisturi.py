"""Creates the SPICE reference that the Bisturi circuit model is tested against. See reference.py.

--models full gives the op amps the bandwidth of an RC4558. The amplifiers that can reach the end of their supply have a source
behind them that stops them there, because ngspice finds no way through an ideal one that does it by itself.
"""

from reference import audio_taper, create, ohms, pluck

# Part numbers of Furman's drawing PQ-401 of 1982. docs/pedals/bisturi.md tells where the values come from.
NETLIST = """Bisturi
{source}
* preamp
R101 in a1 2.2k
R102 a1 0 100k
X101A a1 a2 a3 AMP
R103 a2 0 220
R104 a3 a2 2.2k
B101 a4 0 V={clip_first}
RP1A a4 a5 {level_top}
RP1B a5 0 {level_bottom}
R112 a5 a6 11k
R113 a6 a7 22k
X102B 0 a6 a7 AMP
B102 i1 0 V={clip_level}
{bands}
* the last band goes into the output amplifier
R331 i3 o1 11k
R330 y3 o1 9.1k
C330 o1 o2 33u
R332 o2 o3 11k
X110A 0 o2 o3 AMP
B110 o4 0 V={clip_output}
C334 o4 out 47u
R335 out 0 6.2k
{models}
"""

# The pot of the equalization with its two trimmers: from its hot end to the wiper, and from there to ground.
BAND = """* band {n}
R{n}16 i{n} b{n} 11k
R{n}22 m{n} b{n} 11k
R{n}23 b{n} 0 {width}
R{n}17 l{n} c{n} 11k
R{n}18 h{n} c{n} 11k
X{n}03A b{n} c{n} h{n} AMP
R{n}20A h{n} d{n} {timing}
C{n}19 d{n} m{n} {first}
X{n}03B 0 d{n} m{n} AMP
R{n}20B m{n} e{n} {timing}
C{n}21 e{n} l{n} {second}
X{n}04B 0 e{n} l{n} AMP
R{n}29A m{n} w{n} {hot}
R{n}29B w{n} 0 {cold}
R{n}25 m{n} v{n} 2.2k
R{n}26 v{n} x{n} 20k
X{n}04A w{n} v{n} x{n} AMP
B{n}04 y{n} 0 V={clip}"""

MIXER = """
R{n}31 i{n} s{n} 11k
R{n}30 y{n} s{n} 9.1k
R{n}32 s{n} t{n} 11k
X{n}07 0 s{n} t{n} AMP
B{n}07 i{next} 0 V={clip_mixer}"""

IDEAL = ".subckt AMP p m o\nE1 o 0 p m 1e7\n.ends"
FULL = ".subckt AMP p m o\nG1 0 x p m 1\nR1 x 0 200k\nC1 x 0 53n\nE1 o 0 x 0 1\n.ends"       # 3 MHz

CAPACITORS = [("10n", "220n"), ("2.2n", "47n"), ("470p", "10n")]
MIXED, RAISED = 11 / 9.1, 20 / 2.2
REST = (MIXED - 1) / (MIXED * (RAISED + 1))         # what the trimmer keeps between the hot end and the wiper
MOST = MIXED * (RAISED + 1) * (1 - REST)


def clip(node):
    return f"V({node})/(1+(V({node})/13.5)^8)^0.125"


def build(models, source, level, bands):
    """bands: of each the share of its frequency pots, the position of its bandwidth pot, and its boost as a factor."""
    parts = []
    for n, ((pot, width, boost), (first, second)) in enumerate(zip(bands, CAPACITORS), 1):
        share = REST + (1 - REST) * boost / MOST
        parts.append(BAND.format(n=n, width=ohms(320 + 100e3 * audio_taper(width)), timing=ohms(6200 + 100e3 * pot), first=first, second=second,
                                 hot=ohms(1e4 * share), cold=ohms(1e4 * (1 - share)), clip=clip(f"x{n}")))
        if n < 3:
            parts[-1] += MIXER.format(n=n, next=n + 1, clip_mixer=clip(f"t{n}"))
    lower = 1e4 * audio_taper(level)
    return NETLIST.format(source=source, models=models, bands="\n".join(parts), level_top=ohms(1e4 - lower), level_bottom=ohms(lower),
                          clip_first=clip("a3"), clip_level=clip("a7"), clip_output=clip("o3"))


def db(value):
    return 10 ** (value / 20)


CASES = {
    "guitar": (0.20, dict(source=pluck(110.0, 0.25, 12), level=0.30, bands=[(0.285, 0.8, db(-15)), (0.33, 0.35, db(3)), (0.10, 0.5, db(6))])),
    "narrow": (0.20, dict(source=pluck(329.6, 0.10, 12), level=0.265, bands=[(0.135, 0.0, db(12)), (0.285, 0.0, 0.0), (0.69, 0.0, db(18))])),
    "broad": (0.20, dict(source=pluck(196.0, 0.10, 12), level=0.4, bands=[(0.10, 1.0, db(-12)), (0.135, 1.0, MOST), (0.03, 1.0, db(-9))])),
    "loud": (0.20, dict(source=pluck(110.0, 1.00, 8), level=0.8, bands=[(0.285, 0.6, db(6)), (0.135, 0.5, db(12)), (0.33, 0.7, db(-6))])),
}

if __name__ == "__main__":
    create("bisturi", CASES, build, IDEAL, FULL)
