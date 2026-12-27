"""SPICE reference for Catavento: the Fender Fuzz-Wah, after the factory drawing 011747 revision A.

The fuzz loads the guitar with about 60 kilohms, so the impedance of the guitar belongs to the circuit, see careta.py.
"""

from reference import audio_taper, create, ohms, opamp, pluck

GUITAR = """catavento
{source}
Vcc vcc 0 9
Vh half 0 4.5
R99 in g1 {pickup_ohms}
L99 g1 g2 {pickup_henries}
C99 in g2 470p
R98 in g2 125k
Rt g2 plug {guitar_top}
Rb plug 0 {guitar_bottom}
"""

FUZZ = """C3 plug b 100n
R4 vcc b 220k
R5 b 0 100k
Q1 c b e QN
R7 vcc c 10k
R8 e 0 10k
C6 c m 100n
R11 half m 10k
R10 half p 10k
XA p m o vcc 0 SLOW
R13 m t 100k
C9 t 0 25u
R16 t o 100k
R15 m o 10meg
C10 m o 22p
R18 o x 56k
C15 x d 10u
D1 0 d DS
D2 d 0 DS
R21a d f {fuzz_top}
R21b f 0 {fuzz_bottom}
C7 e y 100n
R22a f line {to_fuzz}
R22b line y {to_clean}
"""

WAH = """R12 line 0 1meg
C1 line w1 22n
R1 w1 w3 820k
R6 w3 half 120k
XB w3 w2 wo vcc 0 SLOW
R9 half w2 100k
R14 w2 wo 120k
C8 w2 wo 220p
C11 w2 wx 22n
C12 wx wy 22n
C13 wy wo 22n
R17 wx wz 10k
R19a wz 0 {wah_near}
R19b wy 0 {wah_far}
C14 wo ww 1u
R20a ww out {wah_top}
R20b out 0 {wah_bottom}
"""

VOLUME = """R12a line out {volume_top}
R12b out 0 {volume_bottom}
"""

END = """Rnext out 0 1meg
{amp}
.model QN NPN(IS=1e-14 BF=400 BR=4 VAF=80 {npn})
.model DS D(IS=2.52n N=1.752 {silicon})
"""

SIMPLE = dict(npn="", silicon="")
FULL = dict(npn="RB=100 RE=0.5 RC=1 TF=0.5n TR=10n CJE=10p CJC=5p", silicon="RS=0.6 TT=4n CJO=2p")


def build(models, source, fuzz, wah, blend, pedal, guitar):
    """fuzz: its level, or None when switched off. wah: the same. blend: 0 = clean, 1 = fuzz.
    pedal: 0 = heel down. guitar: position of its volume knob, or None for a pedal in front."""
    share = 1.0 if guitar in (None, 1.0) else audio_taper(guitar)
    parts = [GUITAR, "Rs plug line 1\n" if fuzz is None else FUZZ, VOLUME if wah is None else WAH, END]
    level, second = audio_taper(fuzz or 0.0), audio_taper(wah or 0.0)
    up = TRAVEL * pedal
    return "".join(parts).format(source=source, **models, amp=opamp("SLOW", 1.0e6, 0.5e6, ROOM),
                                 pickup_ohms=1000 if guitar is None else 5800, pickup_henries=1e-6 if guitar is None else 2.2,
                                 guitar_top=ohms(250e3 * (1 - share)), guitar_bottom="10meg" if share == 1.0 else ohms(250e3 * share),
                                 fuzz_top=ohms(1e6 * (1 - level)), fuzz_bottom=ohms(1e6 * level), to_fuzz=ohms(1e6 * (1 - blend)), to_clean=ohms(1e6 * blend),
                                 wah_near=ohms(10e3 * up), wah_far=ohms(10e3 * (1 - up)), wah_top=ohms(1e6 * (1 - second)), wah_bottom=ohms(1e6 * second),
                                 volume_top=ohms(1e6 * (1 - up)), volume_bottom=ohms(1e6 * up))


TRAVEL = 0.98       # how far the treadle turns its two pots, which are linear
ROOM = 1.63         # volts between the supply and the diode that holds the output. It comes about 0.63 V closer in the end

CASES = {
    "fuzz": (0.12, dict(source=pluck(147.0, 0.25, 5), fuzz=0.5, wah=None, blend=1.0, pedal=1.0, guitar=1.0)),
    "blend": (0.12, dict(source=pluck(220.0, 0.10, 6), fuzz=0.7, wah=None, blend=0.4, pedal=0.6, guitar=0.8)),
    "heel": (0.12, dict(source=pluck(110.0, 0.40, 5), fuzz=None, wah=1.0, blend=0.0, pedal=0.05, guitar=1.0)),
    "toe": (0.12, dict(source=pluck(196.0, 0.40, 6), fuzz=None, wah=0.8, blend=0.0, pedal=0.95, guitar=None)),
    "both": (0.12, dict(source=pluck(82.4, 0.60, 5), fuzz=1.0, wah=1.0, blend=1.0, pedal=0.5, guitar=1.0)),
}

if __name__ == "__main__":
    create("catavento", CASES, build, SIMPLE, FULL)
