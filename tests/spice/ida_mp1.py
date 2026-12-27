"""Creates the SPICE reference that the Ida MP-1 circuit model is tested against. See reference.py."""

from banco_quadruplo import MODELS, NETLIST as BANCO, SPEAKER, SUPPLY, TRANSFORMER
from reference import audio_taper, create, ohms, pluck
from tubeamp import output, split

# ADA MP-1 after ADA's drawings of 1987, and one side of a Mesa/Boogie 2:90, from the guitar to the speaker, all at once and with real
# windings. The plugin cuts it behind the first op amp, in front of V2, behind V2 and in front of the power amp.
# docs/amps/ida_mp1.md tells where the values come from that are not on the drawings. The op amps reach 10 MHz.
PREAMP = """RMIN in 0 1meg
RMU5 in m {od1}
RM83 in m 1meg
RM74 m d 30k
CM32 m d 270p
RM84 m z 2.2k
BZ z d I={zener}
EU4 xU4 0 0 m 1e5
RPU4 xU4 yU4 1k
CPU4 yU4 0 1.59u
EPU4 d 0 yU4 0 1
RMSA hv ra 10k
CM8 ra 0 10u
CM31 d a 33n
RM70 a n 2.2k
RM69 a b 2.2k
RM73 b 0 100k
CM29 n b 33n
Q5 b 0 {fet}
RM8 n g1 10k
X1A p1 g1 k1 ECC83
RM6 ra p1 100k
RM25 k1 f 16k
CM15 k1 f1 10n
RM24 f1 f 4.7k
CM16 k1 slow1 33u
RM7 slow1 0 100k
Q3 slow1 0 {fet}
RM26 vn f 3.9k
CM13 f 0 33u
CM10 p1 a1 6.8n
CM11 a1 0 100p
RM20 a1 g2 750k
RM21 g2 0 270k
X1B p2 g2 k2 ECC83
RM5 ra p2 100k
RM22 k2 f 16k
CM14 k2 f 2.7n
CM12 k2 slow2 33u
RM23 slow2 0 100k
Q4 slow2 0 {fet}
CM9 p2 a2 6.8n
RM19 a2 g3 510k
RM18 g3 0 1meg
RM43 g3 0 1meg
RMU3 g3 0 {od2}
RMSB hv rb 10k
CM2 rb 0 10u
X2A p3 g3 k3 ECC83
RM3 rb p3 100k
RM15 k3 0 1.1k
CM7 k3 0 33u
CM3 p3 a3 6.8n
CM4 a3 0 100p
RM13 a3 g4 750k
RM14 g4 0 270k
X2B p4 g4 k4 ECC83
RM2 rb p4 100k
RM16 k4 0 1.1k
CM6 k4 0 33u
CM5 p4 a4 15n
RM17 a4 o4 430k
RMU13 o4 0 50k
EO4 o5 0 o4 0 1
RM256 o5 sum1 {master}
EU18 xU18 0 0 sum1 1e5
RPU18 xU18 yU18 1k
CPU18 yU18 0 1.59u
EPU18 ev 0 yU18 0 1
RM147 sum1 ev 5.1k
RM149 ev sum2 5.1k
EU13 xU13 0 0 sum2 1e5
RPU13 xU13 yU13 1k
CPU13 yU13 0 1.59u
EPU13 rs 0 yU13 0 1
RM148 sum2 rs 6.8k
RM168 ev lw 5.1k
CM82 lw 0 0.1u
EB1 b1 0 lw 0 1
RM137 ev ma 11.3k
CM74 ma 0 47n
CM73 ma mb 47n
RM139 mb 0 7.87k
EB2 b2 0 mb 0 2
RM138 b2 ma 8.2k
RM142 ev ta 11k
CM76 ta 0 10n
CM75 ta tb 10n
RM144 tb 0 9.1k
EB3 b3 0 tb 0 2
RM143 b3 ta 8.2k
CM84 ev eg 10n
RM167 eg 0 5.1k
RM166 eg tp 39k
CM83 tp 0 390p
EB4 b4 0 tp 0 1
{bands}
RMVA rs wp {output_top}
RMVB wp 0 {output_bottom}
EU10 wb 0 wp 0 1
RM96 wb gp 4.8k
RM76 gp 0 1.5k
Vhv hv 0 238
Vvn vn 0 -15
""".replace("\nQ", "\nRMQ")

SOFT = "ln(1+exp(20*({v})))/20"
ZENER = "0.02*(" + SOFT.format(v="V(z)-V(d)-9.4") + "-" + SOFT.format(v="V(d)-V(z)-9.4") + ")"      # D45 in its bridge: 8.2 volts and two diodes
BANDS = (("bass", 620, 1.0), ("mid", 1500, 0.802), ("treble", 620, 0.963), ("presence", 1000, 0.748))


def build(models, source, od1=0.5, od2=0.5, master=0.5, bass=0, mid=0, treble=0, presence=0, level=0.5, clean=False, power_presence=0.5, load=None):
    turns = dict(bass=bass, mid=mid, treble=treble, presence=presence)
    bands = []
    for i, (name, least, peak) in enumerate(BANDS):
        if turns[name]:
            value = max(least, 5100 * peak / (10 ** (abs(turns[name]) / 20) - 1))
            bands.append(f"RME{i} b{i + 1} {'sum2' if turns[name] > 0 else 'sum1'} {value}")
    top, bottom = split(50e3, audio_taper(level))
    values = dict(zener=ZENER, od1=1200 * 10 ** (2 * (1 - od1)), od2=500 * 10 ** (3.3 * od2), master=10e3 * 10 ** (2 * (1 - master)), fet="10meg" if clean else "100",
                  output_top=top, output_bottom=bottom, bands="\n".join(bands), presence=ohms(250e3 * audio_taper(power_presence)), supply=SUPPLY)
    return "\n".join(("Ida MP-1", source, (PREAMP + BANCO[BANCO.index("XP pp"):]).format(**values), output(*TRANSFORMER, load or SPEAKER), models))


CASES = {
    "clean": (0.10, dict(source=pluck(196.0, 0.05, 6), od1=0.5, od2=0.3, master=0.7, bass=6, treble=4, clean=True)),
    "crunch": (0.10, dict(source=pluck(196.0, 0.05, 6), od1=0.5, od2=0.4, master=0.6, mid=-8, presence=6)),
    "lead": (0.10, dict(source=pluck(110.0, 0.1, 5), od1=0.8, od2=0.7, master=0.6, bass=8, mid=-6, treble=4, presence=4, power_presence=0.7)),
    "full": (0.10, dict(source=pluck(110.0, 0.2, 5), od1=1.0, od2=1.0, master=1.0, bass=16, mid=12, treble=-10, presence=12, level=0.8, power_presence=0.9)),
}

if __name__ == "__main__":
    create("ida_mp1", CASES, build, MODELS, MODELS, method="gear cshunt=1e-13")      # as for the Banco Quadruplo
