"""Creates the SPICE reference that the Banco Estrelado circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, pluck
from tubeamp import ECC83, SOFT, output, pentode, split

# Mesa/Boogie Lone Star, Mesa's drawings of 2003, with its effects loop bypassed. The whole amp at once with the channel that is
# on, and with real windings. The tubes of the reverb draw their current and load the signal, but the springs are missing, so the
# Reverb knob is at zero. The tube of the loop is only a current. docs/amps/banco_estrelado.md tells where the values come from that are
# not on the drawings.
NETLIST = """RIN in 0 1meg
X1B p1b in k1b ECC83
R1 e p1b 100k
R2 k1b 0 1.5k
C1 k1b 0 15u
{before}
R10 stack slope 100k
C10 stack top 250p
C11 stack t1 250p
R11 t1 wip {thick}
C12 stack t2 500p
R12 t2 wip {thicker}
C13 slope bot 0.1u
C14 slope m1 0.047u
R13A top wip {treble_top}
R13B wip bot {treble_bottom}
R14 bot m1 {bass}
R15 m1 0 {middle}
R16A wip gw {gain_top}
R16B gw 0 {gain_bottom}
C15 wip t3 120p
R17 t3 gw 82k
R18 gw g2b 100k
X2B p2b g2b k2b ECC83
R19 d p2b 100k
R20 k2b 0 1.5k
C16 k2b 0 15u
C17 p2b sd 0.047u
R21 sd g2a 2.2meg
C18 sd g2a 20p
R22 g2a 0 {pad}
R23 sd g4b 470k
R24 g4b 0 150k
X4B p4b g4b k4b ECC83
R25 k4b 0 1.5k
C19 k4b 0 1u
C20 p4b k4b 750p
R26 hs h4 22k
R27 w1 p4b {tr_primary}
L4M h4 w1 {tr_main}
L4L w1 w2 {tr_leak}
R28 w2 h4 {tr_coil}
X4A p4a 0 k4a ECC83
R29 d p4a 100k
R30 k4a 0 2.2k
R31 g2a 0 720k
IV3 d 0 2.56m
X2A p2a g2a k2a ECC83
R32 d p2a 100k
R33 k2a 0 1.5k
C21 k2a 0 100u
C22 p2a u1 0.047u
R34 u1 mt 220k
R35A mt mw {master_top}
R35B mw 0 {master_bottom}
C23 mw u2 1n
R36 u2 0 {presence}
C24 u2 0 120p
C25 mw g5 3n
R37 g5 tl 330k
X5B p5 g5 k5 ECC83
X5A p5b g5b k5 ECC83
R38 c p5 82k
R39 c p5b 100k
C26 c p5b 120p
R40 k5 tl 470
R41 tl ft 15k
R42 tl g5b 1meg
C27 g5b ft 0.1u
R43 ft 0 100
R44 fb ft 820
C28 p5 u 0.1u
C29 p5b lo 0.1u
R45 u bias 220k
R46 lo bias 220k
Vbias bias 0 -51
R47 u gu {stopper}
R48 lo gl {stopper}
R49 hs su {screen}
R50 hs sl {screen}
X6 au gu su 0 6L6GCX{tubes}
X7 al gl sl 0 6L6GCX{tubes}
Vps ps 0 {supply}
Dps ps pd DP
.model DP D(IS=1e-6 N=0.1)
RPS pd ht 100
CHT ht 0 110u
RCH ht hc 60
LCH hc hs 5
CHS hs 0 30u
R51 hs c 5.6k
CHC c 0 30u
R52 c d 10.3k
CHD d 0 30u
R53 d e 6.8k
CHE e 0 30u
""" + f"BZ mw 0 I=0.02*({SOFT.format(c=20, v='V(mw)-15.7')}-{SOFT.format(c=20, v='-V(mw)-15.7')})\n"
DRIVE = """C2 p1b a1 5n
R3 a1 0 1meg
R4 a1 aw 220k
R5A aw g1a {drive_top}
R5B aw 0 {drive_bottom}
R6 g1a 0 220k
X1A stack g1a k1a ECC83
R7 e stack 100k
R8 k1a 0 1.5k
C3 k1a 0 15u"""
# In the other positions V1a has no signal, and only draws its current.
CLEAN = """RDC p1b stack 1
X1A p1a 0 k1a ECC83
R7 e p1a 100k
R8 k1a 0 1.5k"""
MODELS = "\n".join((ECC83, pentode("6L6GC", 2)))
HALF = "\n".join((ECC83, pentode("6L6GC", 1)))
TRANSFORMER = (2000, 10.41, 9.37e-3, 37.5, 0.320, 16, 2e-9, 4)
SPEAKER = (16, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0)
SUPPLY = 468.57
SPRINGS = dict(tr_primary=157, tr_main=31, tr_leak=4.018, tr_coil=5519)      # as in core/dsp/Springs.cpp


def build(models, source, gain=0.5, treble=0.5, middle=0.5, bass=0.5, presence=0.5, master=0.5, drive=0.5, channel=1, drive_on=False, thick=0, half=False, load=None):
    values = {}
    for name, total, turn in (("treble", 250e3, treble), ("gain", 1e6, gain), ("master", 1e6, master), ("drive", 1e6, drive)):
        values[f"{name}_top"], values[f"{name}_bottom"] = split(total, audio_taper(turn))
    tubes = 1 if half else 2
    values |= dict(bass=ohms(250e3 * audio_taper(bass)), middle=ohms(10e3 * middle), presence=ohms(1e6 * audio_taper(presence)), pad="680k" if channel == 1 else "1010k",
                   thick="1" if thick == 1 else "10meg", thicker="1" if thick == 2 else "10meg", tubes=tubes, stopper=2.2e3 / tubes, screen=470 / tubes)
    before = (DRIVE if drive_on else CLEAN).format(**values)
    return "\n".join(("Banco Estrelado", source, NETLIST.format(before=before, **values, **SPRINGS, supply=SUPPLY), output(*TRANSFORMER, load or SPEAKER), HALF if half else models))


CASES = {
    "clean": (0.10, dict(source=pluck(196.0, 0.1, 6), treble=0.6, bass=0.4)),
    "crunch": (0.12, dict(source=pluck(110.0, 0.4, 5), channel=2, thick=2, half=True, gain=0.9, treble=0.7, middle=0.6, bass=0.3, presence=0.8, master=0.6)),
    "lead": (0.10, dict(source=pluck(196.0, 0.05, 6), channel=2, drive_on=True, thick=1, drive=0.7, gain=0.7, treble=0.7, bass=0.3, presence=0.6, master=0.4)),
    "full": (0.12, dict(source=pluck(110.0, 0.2, 5), channel=2, drive_on=True, drive=1.0, gain=1.0, treble=0.8, middle=0.8, bass=0.5, presence=1.0, master=1.0)),
}

if __name__ == "__main__":
    create("banco_estrelado", CASES, build, MODELS, MODELS, method="trap cshunt=1e-13")      # 0.1 pF at every node, which nobody hears, let ngspice start
