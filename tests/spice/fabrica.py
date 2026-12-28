"""SPICE reference for Fabrica: a ZVEX Fuzz Factory with two AC128.

Drawing: M. Chittum, revision 1.1 of 2008. Two layouts that were built and compared with real ones, and Aion FX's "Flare", have the same parts.
The AC128 are those of careta.py, with other gains. What the guitar is counts too, because the first transistor loads it: see careta.py.
Cnext and Rnext are the input of what comes next. Without Cnext, C5 would hold a voltage at the output for seconds after a turn of Volume.
"""

from careta import GERMANIUM
from reference import audio_taper, create, ohms, pluck

NETLIST = """fabrica
{source}
Vcc batt 0 9
Rs batt va {stab}
R9 in g1 {pickup_ohms}
L9 g1 g2 {pickup_henries}
C9 in g2 470p
R8 in g2 125k
Rt g2 g3 {guitar_top}
Rb g3 0 {guitar_bottom}
C1 g3 b1 10u
R1 c1 b1 220k
R2 va c1 10k
Q1 c1 b1 0 Q0
C2 c1 b2 100n
R3 b2 e3 47k
Q2 c2 b2 va Q1
R4 c2 g 470
Rg g 0 {gate}
Q3 c3 c2 e3 Q2
Rc va e3 {comp}
Rd1 va w {drive_top}
Rd2 w e3 {drive_bottom}
C4 va w 10u
R5 c3 v 5.1k
Rv1 v x {volume_top}
Rv2 x 0 {volume_bottom}
C5 x o 10u
R6 o 0 220k
Cnext o out 100n
Rnext out 0 1meg
{models}
"""

NPN = "\n.model Q0 NPN(IS=6.7f BF=250 BR=0.7 VAF=74 {more})"


def parts(more, npn):
    return GERMANIUM.format(more=more).replace("BF=50", "BF=80").replace("BF=100", "BF=120") + NPN.format(more=npn)


SIMPLE = parts("", "")
FULL = parts("RB=25 RE=0.2 RC=0.5", "RB=10 RC=1 CJE=4.5p CJC=3.6p TF=0.3n TR=240n IKF=0.07")


def build(models, source, volume, gate, comp, drive, stab, guitar=1.0):
    """guitar: position of the guitar's volume knob, or None for a pedal in front."""
    share = 1.0 if guitar in (None, 1.0) else audio_taper(guitar)
    return NETLIST.format(source=source, models=models, pickup_ohms=1000 if guitar is None else 5800, pickup_henries=1e-6 if guitar is None else 2.2,
                          guitar_top=ohms(250e3 * (1 - share)), guitar_bottom="10meg" if share == 1.0 else ohms(250e3 * share),
                          stab=ohms(5e3 * (1 - stab)), gate=ohms(10e3 * (1 - gate)), comp=ohms(10e3 * (1 - comp)),
                          drive_top=ohms(10e3 * drive), drive_bottom=ohms(10e3 * (1 - drive)),
                          volume_top=ohms(5e3 * (1 - volume)), volume_bottom=ohms(5e3 * volume))


def clock(hours):
    """Knob position of a time on the clock, as in the maker's manual: 7:00 is left, 5:00 is right."""
    return ((hours - 7) % 12) / 10


CASES = {
    "compression": (0.15, dict(source=pluck(196.0, 0.25, 6), volume=clock(10), gate=clock(3), comp=clock(9), drive=clock(5), stab=clock(5))),
    "smooth": (0.15, dict(source=pluck(110.0, 0.20, 5), volume=clock(10), gate=clock(7), comp=clock(3), drive=clock(5), stab=clock(5))),
    "octave": (0.15, dict(source=pluck(329.6, 0.15, 5), volume=clock(10), gate=clock(2.5), comp=clock(7), drive=clock(7), stab=clock(5))),
}

if __name__ == "__main__":
    create("fabrica", CASES, build, SIMPLE, FULL)
