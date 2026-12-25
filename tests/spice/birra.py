"""SPICE reference for Birra: a Vox V846 wah of 1967, or a Cry Baby GCB-95 with its buffer.

The first loads the guitar with less than 70 kilohms, so the impedance of the guitar belongs to the circuit, see careta.py.
"""

from reference import audio_taper, create, ohms, pluck

NETLIST = """birra
{source}
Vcc vcc 0 9
R99 in g1 {pickup_ohms}
L99 g1 g2 {pickup_henries}
C99 in g2 470p
R98 in g2 125k
Rt g2 plug {guitar_top}
Rb plug 0 {guitar_bottom}
{buffer}
R1 {before} a 68k
C1 a b1 10n
R2 b1 tank 1.5k
R7 tank bias 33k
Rl tank coil {coil_ohms}
L1 coil bias {henries}
R8 bias 0 {r8}
C3 bias 0 {c3}
Q1 c1 b1 e1 Q
R4 e1 0 {r4}
R3 vcc c1 22k
R6 c1 bias 470k
C5 c1 out 220n
Rp1 out w {top}
Rp2 w 0 {bottom}
C4 w b2 220n
R5 c1 b2 470k
Q2 c2 b2 e2 Q
R9 vcc c2 1k
R10 e2 0 10k
C2 e2 tank 10n
Rnext out 0 1meg
{models}
"""

BUFFER = """Cin1 plug b0 10n
Rin1 b0 0 2.2meg
Rin2 c0 b0 1.8meg
Cin2 b0 0 22p
Q0a c0 b0 i0 Q0
Q0b c0 i0 e0 Q0
Ri i0 e0 100meg
Rin3 vcc c0 1k
Rin4 e0 0 10k"""

MODELS = """
.model Q NPN(IS={saturation} BF={gain} BR=5 VAF=80 {more})
.model Q0 NPN(IS=5e-14 BF=100 BR=5 VAF=80 {more})"""

SIMPLE = ""
FULL = "RB=100 RE=0.5 RC=1 IKF=0.1 TF=0.5n TR=10n CJE=9p CJC=5p"


def build(models, source, version, pedal, guitar):
    """pedal: 0 = heel down. guitar: position of the guitar's volume knob, or None for a pedal in front."""
    early = version == "early"
    up = 1.0 - pedal
    pot = up if early else (up * up * (3 - 2 * up)) ** 1.7
    share = 1.0 if guitar in (None, 1.0) else audio_taper(guitar)
    return NETLIST.format(source=source, models=MODELS.format(more=models, saturation="5e-14" if early else "8e-14", gain=420 if early else 900),
                          pickup_ohms=1000 if guitar is None else 5800, pickup_henries=1e-6 if guitar is None else 2.2,
                          guitar_top=ohms(250e3 * (1 - share)), guitar_bottom="10meg" if share == 1.0 else ohms(250e3 * share),
                          buffer="" if early else BUFFER, before="plug" if early else "e0",
                          coil_ohms=45 if early else 15, henries=0.51 if early else 0.5, r8="100k" if early else "82k",
                          c3="4u" if early else "4.7u", r4=470 if early else 390,
                          top=ohms(100e3 * (1 - pot)), bottom=ohms(100e3 * pot))


CASES = {
    "heel": (0.12, dict(source=pluck(110.0, 0.20, 5), version="early", pedal=0.0, guitar=1.0)),
    "middle": (0.12, dict(source=pluck(196.0, 0.25, 6), version="early", pedal=0.5, guitar=1.0)),
    "toe": (0.12, dict(source=pluck(196.0, 0.25, 6), version="early", pedal=1.0, guitar=0.6)),
    "quiet": (0.12, dict(source=pluck(82.4, 0.002, 5), version="early", pedal=0.3, guitar=1.0)),
    "loud": (0.12, dict(source=pluck(146.8, 0.80, 5), version="early", pedal=0.35, guitar=None)),
    "buffered": (0.12, dict(source=pluck(196.0, 0.25, 6), version="buffered", pedal=0.4, guitar=1.0)),
    "buffered_loud": (0.12, dict(source=pluck(329.6, 0.80, 5), version="buffered", pedal=0.7, guitar=None)),
}

if __name__ == "__main__":
    create("birra", CASES, build, SIMPLE, FULL)
