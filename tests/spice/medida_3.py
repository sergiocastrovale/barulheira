"""Creates the SPICE reference that the Medida 3+ circuit model is tested against. See reference.py."""

from banco_quadruplo import MODELS, NETLIST as BANCO, SPEAKER, SUPPLY, TRANSFORMER
from reference import audio_taper, create, ohms, pluck
from tubeamp import output, split

# The lead sound of a CAE 3+ SE and one side of a Mesa/Boogie 2:90, from the guitar to the speaker, all at once and with real
# windings. The plugin cuts it in front of the third and the fourth tube and in front of the power amp. docs/amps/medida_3.md tells
# where the values come from.
PREAMP = """RIN in 0 1meg
RM1 in g1 68k
X1A p1 g1 k1 ECC83
RM2 k1 0 2.7k
CM1 k1 0 0.68u
RM3 ra p1 220k
CM2 ra p1 470p
CM3 p1 a1 100n
RM4 a1 gt 1meg
CM4 a1 gt 1n
RT1 gt gw {gain_top}
RT2 gw 0 {gain_bottom}
CM5 gt ge 470p
RT3 ge gw {bright}
RM5 gw g2 475k
X1B p2 g2 k2 ECC83
RM6 k2 0 15k
RM7 ra p2 221k
CM6 ra p2 470p
CM7 p2 a2 22n
RM8 a2 g3 475k
RM9 g3 0 475k
X2A p3 g3 k3 ECC83
RM10 k3 0 2.7k
RM11 k3 kf 10k
CM8 kf 0 220n
RM12 ra p3 100k
CM9 ra p3 470p
CM10 p3 a3 22n
RM13 a3 ax 475k
RM14 ax 0 475k
RM15 ax g4 221k
X2B p4 g4 k4 ECC83
RM16 k4 0 1k
CM11 k4 0 1u
RM17 rb p4 100k
RM18 rc pf 10k
X4A pf p4 cf ECC83
RM19 cf 0 100k
CM12 cf tt 470p
RM20 cf ts 47.5k
CM13 ts tb 22n
CM14 ts tm 22n
RT4 tt tw {treble_top}
RT5 tw tb {treble_bottom}
RT6 tb tf {bass}
RT7 tf tm {middle_top}
RT8 tm 0 {middle_bottom}
RM21 tw ma 332k
RT9 ma mw {master_top}
RT10 mw 0 {master_bottom}
EM1 oy 0 mw 0 1
RM22 oy gp 5.7k
R76 gp 0 1.5k
RM23 rq ra 10k
CM15 ra 0 50u
VMa rq 0 220
VMb rb 0 200
VMc rc 0 310
"""


def build(models, source, gain=0.5, bass=0.5, middle=0.5, treble=0.5, master=0.5, bright=False, power_presence=0.5, load=None):
    values = dict(bass=ohms(1e6 * audio_taper(bass)), bright=100 if bright else 1e10, presence=ohms(250e3 * audio_taper(power_presence)), supply=SUPPLY)
    for name, total, share in (("gain", 1e6, audio_taper(gain)), ("treble", 220e3, treble), ("middle", 25e3, middle), ("master", 220e3, audio_taper(master))):
        values[f"{name}_top"], values[f"{name}_bottom"] = split(total, share)
    return "\n".join(("Medida 3", source, (PREAMP + BANCO[BANCO.index("XP pp"):]).format(**values), output(*TRANSFORMER, load or SPEAKER), models))


CASES = {
    "low": (0.10, dict(source=pluck(196.0, 0.02, 6), gain=0.3, treble=0.6, bass=0.4, master=0.4)),
    "lead": (0.10, dict(source=pluck(110.0, 0.1, 5), gain=0.6, middle=0.7, treble=0.6, master=0.4, bright=True)),
    "full": (0.10, dict(source=pluck(110.0, 0.2, 5), gain=1.0, middle=0.4, treble=0.8, bass=0.7, master=0.7, bright=True, power_presence=0.9)),
}

if __name__ == "__main__":
    create("medida_3", CASES, build, MODELS, MODELS, method="gear cshunt=1e-13")      # as for the Banco Quadruplo
