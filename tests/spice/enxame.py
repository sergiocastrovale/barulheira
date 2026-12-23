"""Creates the SPICE reference that the Squarer of Enxame is tested against. See reference.py."""

from reference import create, pluck

# Madbean Tone Virus, after the EarthQuaker Devices Data Corrupter: the amplifiers in front of the logic.
NETLIST = """Enxame
{source}
VDD vdd 0 9
C14 in b 100n
R3 b 0 1meg
EB f 0 b 0 1
C2 f i1 1u
XD i1 o1 vdd INV
R4 i1 o1 470k
C4 o1 i2 100n
XE i2 o2 vdd INV
R5 i2 o2 1meg
C3 i2 o2 22n
C5 o2 i3 100n
XF i3 out vdd INV
R6 i3 out 470k
.subckt INV i o v
MN o i 0 0 NM W=1u L=1u
MP o i v v PM W=1u L=1u
{load}
.ends
{models}
"""

SIMPLE = """
.model NM NMOS(LEVEL=1 KP=0.88m VTO=1.7 LAMBDA=0.03)
.model PM PMOS(LEVEL=1 KP=0.88m VTO=-1.7 LAMBDA=0.03)"""


def build(models, source):
    # The complete model adds the capacitances of the chip.
    return NETLIST.format(source=source, models=SIMPLE, load="CI i 0 6p\nCF i o 3p\nCO o 0 15p" if models == "full" else "")


CASES = {
    "loud": (0.12, dict(source=pluck(110.0, 0.40, 5))),
    "soft": (0.12, dict(source=pluck(329.6, 0.004, 5))),
    "tiny": (0.12, dict(source=pluck(196.0, 0.0002, 5))),
}

create("enxame", CASES, build, "simple", "full", method="gear")
