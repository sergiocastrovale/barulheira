"""Creates the SPICE reference that the Ângulo 530 circuit model is tested against. See reference.py."""

from banco_quadruplo import MODELS, NETLIST as BANCO, SPEAKER, SUPPLY, TRANSFORMER
from reference import audio_taper, create, ohms, pluck
from tubeamp import output, split

# Engl E530 after Engl's drawing, and one side of a Mesa/Boogie 2:90, from the guitar to the speaker, all at once and with real
# windings. The plugin cuts it between the two tubes and in front of the power amp. docs/amps/angulo_530.md tells where the values
# come from that are not on the drawing. The op amp is ideal up to 10.5 volts.
PREAMP = """RIN in 0 1meg
RM1 hv ra 2.2k
CM1 ra 0 22u
X1A p1 in k1 ECC83
RM2 ra p1 100k
RM3 k1 0 1.5k
CM2 k1 0 22u
CM3 p1 a1 47n
RM4 a1 0 2.2meg
CM4 a1 ct 1n
RM5 a1 cs 100k
CM5 cs cl 22n
CM6 cs cf 47n
RT1 ct cw {clean_treble_top}
RT2 cw cl {clean_treble_bottom}
RT3 cl cf {clean_bass}
RT4 cf 0 {clean_middle}
RM6 cw cb 47k
RM7 cb cg 47k
RT5 cg wc {clean_top}
RT6 wc 0 {clean_bottom}
CM7 cb ce 220p
RT7 ce wc {bright}
RT8 a1 g2 {lead_top}
RT9 g2 0 {lead_bottom}
X1B p2 g2 k2 ECC83
RM8 ra p2 100k
RM9 k2 0 1k
CM8 k2 0 22u
CM9 p2 wl 47n
RM10 wl 0 2.2meg
RS1 wc 0 {lead_on}
RS2 wl 0 {clean_on}
RM11 wc g3 220k
RM12 wl g3 220k
RM13 g3 0 470k
X2A p3 g3 k3 ECC83
RM14 hv p3 330k
RM15 k3 0 1k
CM10 p3 a3 47n
RM16 a3 0 10meg
RS3 wc sel {clean_straight}
RS4 wl sel {lead_straight}
RS5 a3 sel {boost_on}
RM17 sel g4 330k
RM18 g4 0 1meg
X2B p4 g4 k4 ECC83
RM19 hv p4 100k
RM20 k4 0 1k
CM11 k4 0 22u
CM12 p4 a4 47n
RM21 a4 0 1meg
RS6 a4 oc {clean_on}
RM22 oc od 220k
RT10 od oe {clean_volume_top}
RT11 oe 0 {clean_volume_bottom}
RS7 a4 lx {lead_on}
CM13 lx lt 1n
RM23 lx lz 100k
CM14 lz lb 47n
CM15 lz lf 47n
RT12 lt lw {lead_treble_top}
RT13 lw lb {lead_treble_bottom}
RT14 lb lf {lead_bass}
RT15 lf 0 {lead_middle}
RT16 lw lc {post_treble}
CM16 lc 0 10n
RM24 lw lv 220k
RT17 lv ly {lead_volume_top}
RT18 ly 0 {lead_volume_bottom}
RS8 oe oo {clean_on}
RS9 ly oo {lead_on}
RM25 oo ox 100k
RM26 ox 0 47k
EM1 oy 0 ox 0 {amplifier}
RM27 oy gp 5.7k
R76 gp 0 1.5k
BM1 gp 0 I={limit}
Vhv hv 0 280
"""

ON, OFF = 100, 1e10
SOFT = "ln(1+exp(20*({v})))/20"
LIMIT = "0.02*(" + SOFT.format(v="V(gp)-2.1875") + "-" + SOFT.format(v="-V(gp)-2.1875") + ")"      # of the op amp, seen from the grid


def build(models, source, lead=False, boost=False, bright=False, gain=0.5, bass=0.5, middle=0.5, treble=0.5, volume=0.5, post_treble=0.5, level=0.5, power_presence=0.5, load=None):
    """The knobs are those of the channel that is on. The other one stands at 0.5."""
    mine = dict(gain=gain, bass=bass, middle=middle, treble=treble, volume=volume)
    clean, hot = (dict.fromkeys(mine, 0.5), mine) if lead else (mine, dict.fromkeys(mine, 0.5))
    values = dict(clean_bass=ohms(250e3 * audio_taper(clean["bass"])), clean_middle=ohms(10e3 * audio_taper(clean["middle"])), bright=ON if bright else OFF,
                  lead_bass=ohms(1e6 * audio_taper(hot["bass"])), lead_middle=ohms(20e3 * hot["middle"]), post_treble=ohms(1e6 * audio_taper(post_treble)),
                  lead_on=ON if lead else OFF, clean_on=OFF if lead else ON, boost_on=ON if boost else OFF, clean_straight=OFF if lead or boost else ON,
                  lead_straight=ON if lead and not boost else OFF, amplifier=1.1 + 5 * level, limit=LIMIT, presence=ohms(250e3 * audio_taper(power_presence)), supply=SUPPLY)
    for name, total, share in (("clean", 1e6, audio_taper(clean["gain"])), ("lead", 1e6, audio_taper(hot["gain"])), ("clean_treble", 250e3, clean["treble"]),
                               ("lead_treble", 250e3, hot["treble"]), ("clean_volume", 50e3, clean["volume"]), ("lead_volume", 50e3, audio_taper(hot["volume"]))):
        values[f"{name}_top"], values[f"{name}_bottom"] = split(total, share)
    return "\n".join(("Angulo 530", source, (PREAMP + BANCO[BANCO.index("XP pp"):]).format(**values), output(*TRANSFORMER, load or SPEAKER), models))


CASES = {
    "clean": (0.10, dict(source=pluck(196.0, 0.05, 6), gain=0.5, treble=0.6, bass=0.4, volume=0.6, bright=True)),
    "crunch": (0.10, dict(source=pluck(196.0, 0.05, 6), boost=True, gain=0.6, middle=0.7, volume=0.5)),
    "low_lead": (0.10, dict(source=pluck(110.0, 0.1, 5), lead=True, gain=0.6, treble=0.6, middle=0.4, volume=0.6, power_presence=0.7)),
    "high_lead": (0.10, dict(source=pluck(110.0, 0.2, 5), lead=True, boost=True, gain=0.8, bass=0.6, treble=0.7, volume=0.7, post_treble=0.8, level=0.8, power_presence=0.9)),
}

if __name__ == "__main__":
    create("angulo_530", CASES, build, MODELS, MODELS, method="gear cshunt=1e-13")      # as for the Banco Quadruplo
