"""Creates the SPICE reference that the Feiticeiro 002 circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, pluck
from tubeamp import ECC83, T5751, output, pentode, split

# Dumble Steel String Singer 002, after the drawing of The Tone Geek and The Amp Garage, and the wiring plan that goes with it. The
# whole amp at once, with real windings. The tubes of the reverb draw their current, load the signal and take part in the mix, but
# they have no signal, as with both reverb knobs at zero. docs/amps/feiticeiro_002.md tells where the values come from that are not on the drawing.
NETLIST = """RIN in 0 1meg
R22 in g1 34k
X1 p1 g1 k1 T5751
R1 k1 f1 1.5k
C2 k1 f1 5u
R62 f1 0 100
R2 e p1 100k
C1 p1 tt 360p
R3 p1 ts 100k
C34 ts tm 0.047u
RM tm 0 {middle}
C3 ts bt 0.1u
RBa bt bw {bass_top}
RBb bw bf {bass_bottom}
R7 bf 0 1.8k
RTa tt tw {treble_top}
RTb tw tb {treble_bottom}
{voice}
RVa tw vw {volume_top}
RVb vw 0 {volume_bottom}
Cbright tw vw {bright}
RD1 bw dd {deep}
RD2 dd vw {deep}
C36 dd de 0.01u
R66 dd de 1meg
R67 de 0 10k
R69 vw g4 68k
R35 vw g20 68k
X4 p4 g4 k4 T5751
R4 k4 f4 1.5k
C5 k4 f4 5u
R68 f4 0 100
R5 e p4 100k
C18 p4 lb 0.1u
R91 lb f1 100k
C6 p4 fa 0.01u
R53 fa fl 100k
L2 fl lo1 0.3
C37 fa hi 1n
R34 lo1 hi 470k
R70 hi g37 820k
Cbridge hi g37 {bridge}
Ccut g37 0 {cut}
R71 g37 0 100k
R79 g37 tap 270k
RLa lo1 tap {low_above}
RLb tap flo {low_below}
C45 lo1 flo 0.01u
R78 flo 0 12k
X37 p37 g37 k37 ECC83
R81 k37 0 1k
C46 k37 0 1u
R80 d p37 100k
X38 d p37 k38 ECC83
R83 k38 0 100k
C47 k38 lc 0.22u
R82 lc f4 470k
R84 k38 m 220k
R85 m k40 220k
C49 m mt 0.01u
RLva mt mw {level_top}
RLvb mw 0 {level_bottom}
Caccent mt mw {accent}
C9 mw g6 0.02u
X20 p20 g20 k20 ECC83
R38 d p20 100k
R36 k20 f20 1.5k
C19 k20 f20 5u
R37 f20 0 95.65
X28 p28 0 k28 ECC83
R45 d p28 100k
R42 k28 0 1.6k
X39 p39 0 k39 ECC83
R86 d p39 100k
R87 k39 0 1k
X40 d p39 k40 ECC83
R88 k40 0 100k
R58 hs h6 22k
C26 h6 0 20u
Xd1 h6 0 k25 T5751
Xd2 h6 0 k25 T5751
R43 k25 0 2.2k
X6 p6 g6 k6 ECC83
X7 p7 g7 k6 ECC83
R14 c p6 108.75k
R13 c p7 116.25k
R12 k6 tl 820
R9 tl ft 18k
R10 g6 tl 1meg
R11 g7 tl 1meg
C8 g7 ft 0.1u
R8 ft 0 270
R20 fb ft 2.7k
C10 p6 g12 0.1u
C11 p7 g13 0.1u
C14 p6 p7 68p
R25 g12 bias 1meg
R26 g13 bias 1meg
Vbias bias 0 {bias_volts}
X12 hs g12 k12 ECC83
X13 hs g13 k13 ECC83
Vneg neg 0 -310.7
R15 k12 neg 220k
R16 k13 neg 220k
R31 k12 0 235k
R47 k13 0 235k
R30 k12 gu 750
R46 k13 gl 750
R29 hs su 235
R33 hs sl 235
X14 au gu su 0 6L6GCX2
X15 al gl sl 0 6L6GCX2
Vps ps 0 {supply}
Dps ps pd DP
.model DP D(IS=1e-6 N=0.1)
RPS pd ht 100
CHT ht 0 23.5u
RCH ht hc 100
LCH hc hs 4
CHS hs 0 50u
R6 hs c 1.8k
C7 c 0 20u
R21 c d 4.7k
C12 d 0 20u
R59 d e 1k
C32 e 0 20u
IB1 ht 0 0.81m
IB2 hs 0 0.81m
IFET e 0 2.15m
"""
MODELS = "\n".join((ECC83, T5751, pentode("6L6GC", 2)))
TRANSFORMER = (2000, 2.5, 1.31e-3, 22.8, 0.410, 4, 2e-9, 8)
SPEAKER = (8, 5.4, 0.4e-3, 0.87e-3, 12.0, 100.0, 60.0, 4.4)
SUPPLY, BIAS = 454.17, -50.65
BRIDGE = ("0.1p", "150p", "330p", "1n", "2.4n", "5.1n", "10n")
ABOVE = (1047e3, 657e3, 387e3, 207e3, 107e3, 39e3, 1)
GUITAR = "RTE tb bw 1"
MICROPHONE = "C35 tb 0 4.7n\nR63 bw tw 100k"


def build(models, source, volume=0.5, treble=0.5, middle=0.5, bass=0.5, level=0.5, high=3, low=3, bright=False, deep=False, microphone=False, accent=False, load=None):
    values = {}
    for name, total, turn in (("treble", 250e3, treble), ("bass", 250e3, bass), ("volume", 1e6, volume), ("level", 1e6, level)):
        values[f"{name}_top"], values[f"{name}_bottom"] = split(total, audio_taper(turn, 0.1))
    values |= dict(middle=ohms(100e3 * middle), voice=MICROPHONE if microphone else GUITAR, bright="250p" if bright else "0.1p", accent="1n" if accent else "0.1p",
                   deep="270k" if deep else "1000meg", bridge=BRIDGE[high], cut="3n" if high == 0 else "0.1p",
                   low_above=ohms(ABOVE[low]), low_below=ohms(1047e3 - ABOVE[low]))
    return "\n".join(("Feiticeiro 002", source, NETLIST.format(**values, supply=SUPPLY, bias_volts=BIAS), output(*TRANSFORMER, load or SPEAKER), models))


CASES = {
    "clean": (0.10, dict(source=pluck(196.0, 0.1, 6), treble=0.6, bass=0.4, high=4, low=4, deep=True)),
    "mic": (0.10, dict(source=pluck(196.0, 0.15, 6), volume=0.6, bass=0.6, level=0.6, high=2, low=2, bright=True, microphone=True, accent=True)),
    "loud": (0.12, dict(source=pluck(110.0, 0.4, 5), volume=0.7, treble=0.6, middle=0.6, level=0.7, high=5, low=5, bright=True)),
    "full": (0.12, dict(source=pluck(110.0, 0.4, 5), volume=1.0, treble=0.8, middle=0.7, level=1.0, high=6, low=6, bright=True, deep=True, accent=True)),
}

if __name__ == "__main__":
    create("feiticeiro_002", CASES, build, MODELS, MODELS)
