"""SPICE reference for Remoinho: a Shin-ei Uni-Vibe, Univox U-915.

The sound is compared while the four photocells keep their resistance. The case "cell" is about the light: oscillator, lamp
and first cell run for a while, and its output is how the resistance of the cell moves from then on: log10 (ohms) - 5, from
the moment when it rises through 100 kilohms.
"""

import argparse
import math
import subprocess
import tempfile
from pathlib import Path

from reference import HERE, RATE, audio_taper, create, ohms, pluck, write_wav

PAIR = """
Ra{n} vcc h{n} 100k
Rb{n} h{n} 0 47k
Rc{n} h{n} b{n} 100k
Cb{n} h{n} e{n} 1u
Q{n}a vcc b{n} i{n} Q
Q{n}b c{n} i{n} e{n} Q
Rd{n} vcc c{n} 4.7k
Re{n} e{n} 0 4.7k"""

TURN = """
Ct{n} c{n} b{to} {farads}
Cu{n} e{n} s{n} 1u
Rl{n} s{n} t{n} {cell}
Rr{n} t{n} b{to} 4.7k"""

SOUND = """remoinho
{source}
Vcc vcc 0 17
{guitar}
* preamp
R1 jack a 22k
R2 a 0 47k
C1 a b0 1u
R3 b0 k 1.2meg
R4 vcc f 100k
C2 f 0 1u
R5 f x 1.2meg
Q1 x b0 j Q1
Q2 y x k Q
R6 k 0 6.8k
C3 k 0 1u
R7 vcc y 47k
C4 y 0 330p
Q3 c1 y e1 Q
R8 vcc c1 4.7k
R9 e1 j 3.3k
R10 j 0 1.2k
{stages}
* last follower and mixer
R11 vcc h5 68k
R12 h5 0 47k
R13 h5 b5 100k
C5 h5 e5 1u
Q10 vcc b5 e5 Q
R14 e5 0 22k
C6 e5 wet 1u
C7 e1 dry 1u
R15 dry mix 100k
R16 wet mix 100k
R17 wet alone 47k
R18 alone 0 220k
Rs {chosen} top 1
R19 top out {volume_top}
R20 out 0 {volume_bottom}
Rnext out 0 1meg
{models}
"""

ANOTHER_PEDAL = "Rg in jack 992.06\nCg in jack 470p\nRg2 jack 0 10meg"
GUITAR = "Rg in g 5.8k\nLg g jack 2.2\nCg in jack 470p\nRg3 in jack 125k\nRg2 jack 0 10meg"

LIGHT = """remoinho light
Vcc vcc 0 PWL(0 10 50m 10 51m 21)
R1 vcc half 3.3k
R2 half 0 4.7k
R3 half b 2.2meg
C1 b n1 1u
C2 n1 n2 1u
C3 n2 0 1u
R4 n1 e {speed}
R5 n2 e {speed}
D1 n1 n2 D
D2 n2 n1 D
Q11 vcc b i Q
Q12 vcc i e Q
R6 e 0 4.7k
C4 e pot 10u
R7 pot w {intensity_top}
R8 w 0 {intensity_bottom}
C5 w v 10u
R9 v b13 4.7k
R10 b13 c 100k
R11 b13 0 47k
Q13 c b13 e13 Q13
R12 e13 0 208
* a node with as many volts as the filament has kelvins, and one with as many as the cell has microsiemens
Blamp vcc c I=V(vcc,c)/(70.9*(V(t)/300)^1.2)
Ct t 0 8.25u
Bt 0 t I=V(vcc,c)^2/(70.9*(V(t)/300)^1.2)-5.85e-14*(V(t)^4-300^4)
Cn n 0 1
Bn 0 n I={light}*exp(23570*(1/1300-1/V(t)))-{recombination}*V(n)^1.698
Bout out 0 V=log(1e6/(V(n)+0.12)+{floor})/log(10)-5
.ic v(t)=1050 v(n)=3
{models}
"""

SIMPLE = """.model Q NPN(IS=2e-14 BF=250 BR=5 VAF=100)
.model Q1 NPN(IS=2e-14 BF=400 BR=5 VAF=100)
.model Q13 NPN(IS=3e-14 BF=200 BR=5)
.model D D(IS=2.52n N=1.752)"""
FULL = """.model Q NPN(IS=2e-14 BF=250 BR=5 VAF=100 RB=50 RC=2 CJE=10p CJC=5p TF=0.7n TR=50n)
.model Q1 NPN(IS=2e-14 BF=400 BR=5 VAF=100 RB=50 RC=2 CJE=10p CJC=5p TF=0.7n TR=50n)
.model Q13 NPN(IS=3e-14 BF=200 BR=5 VAF=100 RB=50 RC=2 CJE=10p CJC=5p TF=0.7n TR=50n)
.model D D(IS=2.52n N=1.752 RS=0.6 CJO=4p TT=4n)"""


def build(models, source, cells, vibrato=False, volume=1.0, guitar=ANOTHER_PEDAL):
    stages = TURN.format(n=1, to=2, farads="15n", cell=cells[0])
    for n, farads in ((2, "220n"), (3, "470p"), (4, "4.7n")):
        stages += PAIR.format(n=n) + TURN.format(n=n, to=n + 1, farads=farads, cell=cells[n - 1])
    return SOUND.format(source=source, guitar=guitar, stages=stages, models=models, chosen="alone" if vibrato else "mix",
                        volume_top=ohms(100e3 * (1 - volume)), volume_bottom=ohms(100e3 * volume))


CASES = {
    "bright": (0.15, dict(source=pluck(196.0, 0.25, 5), cells=("15k", "8k", "9k", "7k"))),
    "middle": (0.15, dict(source=pluck(110.0, 0.25, 5), cells=("200k", "90k", "110k", "80k"))),
    "dark": (0.15, dict(source=pluck(329.6, 0.25, 5), cells=("2meg", "1.5meg", "2meg", "2.5meg"))),
    "vibrato": (0.15, dict(source=pluck(196.0, 0.25, 5), cells=("60k", "25k", "30k", "20k"), vibrato=True, volume=0.6)),
    "quiet": (0.15, dict(source=pluck(246.9, 0.002, 5), cells=("60k", "25k", "30k", "20k"))),
    "loud": (0.15, dict(source=pluck(146.8, 1.50, 5), cells=("40k", "20k", "20k", "15k"))),
    "guitar": (0.15, dict(source=pluck(659.3, 0.25, 5), cells=("40k", "20k", "20k", "15k"), guitar=GUITAR)),
}


def light(ngspice, models, speed=0.7, intensity=0.8, wait=9.0, seconds=0.5, step=10e-6):
    pot = 4.7e3 + 100e3 * audio_taper(1 - speed)
    netlist = LIGHT.format(models=models, speed=ohms(1 / (1 / pot + 1 / 220e3)), intensity_top=ohms(50e3 * (1 - intensity)),
                           intensity_bottom=ohms(50e3 * intensity), light="9.0e4", recombination="15.9", floor="8.9e3")
    with tempfile.TemporaryDirectory() as folder:
        table, deck = Path(folder) / "out.txt", Path(folder) / "deck.cir"
        deck.write_text(f"""{netlist}
.options reltol=1e-5 abstol=1e-12 vntol=1e-7
.control
tran {step} {wait + seconds + 1.0} {wait} {step}
linearize v(out)
wrdata {table} v(out)
.endc
.end
""")
        subprocess.run([ngspice, "-b", str(deck)], capture_output=True, text=True, check=True)
        rows = [[float(v) for v in line.split()] for line in table.read_text().splitlines()]
    out = [r[1] for r in rows]
    start = next(i + out[i] / (out[i] - out[i + 1]) for i in range(len(out) - 1) if out[i] < 0 <= out[i + 1])
    frames = []
    for i in range(int(seconds * RATE)):
        at = start + i / RATE / step
        k = int(at)
        frames.append((0.0, out[k] + (at - k) * (out[k + 1] - out[k])))
    return frames


if __name__ == "__main__":
    parser = argparse.ArgumentParser(add_help=False)
    parser.add_argument("--ngspice", default="ngspice")
    parser.add_argument("--models", default="simple")
    args = parser.parse_known_args()[0]
    cell = light(args.ngspice, SIMPLE)
    if args.models == "simple":
        write_wav(HERE / "remoinho_cell.wav", cell)
    else:
        other = light(args.ngspice, FULL)
        error = sum((a[1] - b[1]) ** 2 for a, b in zip(cell, other)) / sum(a[1] ** 2 for a in cell)
        print(f"cell: complete device models change it by {10 * math.log10(error + 1e-30):.1f} dB")
    create("remoinho", CASES, build, SIMPLE, FULL)
