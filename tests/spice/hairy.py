"""Creates the SPICE reference that the Hairy circuit model is tested against.

    python3 tests/spice/hairy.py [--ngspice PATH] [--models full]

Runs the traced schematic in ngspice and stores the output voltages in tests/spice/hairy_*.wav
(32-bit float, 192 kHz, 1.0 = 1 volt, channel 1 = input, channel 2 = output of the fuzz core).
--models full uses complete transistor and diode models instead of the ones the plugin uses,
and only prints how much that changes.
"""

import argparse
import math
import re
import struct
import subprocess
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
RATE = 192000

# Traced by Kit Rae: Version 7C, "Tall Font Green Russian", bigmuffpage.com
NETLIST = """Hairy fuzz core
{source}
VCC vcc 0 9
* input booster
R2 in n1 39k
C1 n1 b4 100n
R14 b4 0 100k
R9 b4 c4 470k
R13 vcc c4 12k
R22 e4 0 390
Q4 c4 b4 e4 QN
* sustain
C4 c4 s3 100n
RSU s3 w {sustain_top}
RSL w s1 {sustain_bottom}
R23 s1 0 1k
C5 w n2 100n
R19 n2 b3 10k
* first clipping stage
R20 b3 0 100k
R17 b3 c3 470k
R18 vcc c3 12k
R21 e3 0 390
Q3 c3 b3 e3 QN
C6 b3 d3 47n
D3 c3 d3 DN
D4 d3 c3 DN
* second clipping stage
C13 c3 n3 100n
R12 n3 b2 10k
R16 b2 0 100k
R15 b2 c2 470k
R11 vcc c2 12k
R10 e2 0 390
Q2 c2 b2 e2 QN
C7 b2 d2 47n
D1 d2 c2 DN
D2 c2 d2 DN
* tone
C9 c2 t3 3.9n
R5 t3 0 22k
R8 c2 t1 20k
C8 t1 0 10n
RTU t3 t2 {tone_top}
RTL t2 t1 {tone_bottom}
C3 t2 b1 100n
* output stage
R7 vcc b1 470k
R3 b1 0 100k
R6 vcc c1 10k
R4 e1 0 2.7k
Q1 c1 b1 e1 QN
C2 c1 out 100n
R26 out 0 100k
* feedback capacitors, lifted by Wicker
{filters}
{models}
.options reltol=1e-5 abstol=1e-13 vntol=1e-8 method=trap
.tran {step} {stop} 0 {step}
.control
run
linearize v(in) v(out)
wrdata {output} v(in) v(out)
.endc
.end
"""

FILTERS = "C10 b4 c4 500p\nC12 b3 c3 500p\nC11 b2 c2 500p"

SIMPLE = """.model QN NPN(IS=5.911f BF=1122 NE=1.394 ISE=5.911f VAF=62.37 BR=1.271 CJC=2.5p MJC=0)
.model DN D(IS=2.52n N=1.752 CJO=4p M=0)"""
FULL = """.model QN NPN(IS=5.911f BF=1122 NE=1.394 ISE=5.911f VAF=62.37 IKF=14.92m BR=1.271 NC=2 RC=1.61 RB=10
+ CJC=4.017p MJC=0.3174 VJC=0.75 CJE=4.973p MJE=0.4146 VJE=0.75 TF=821.7p TR=4.673n)
.model DN D(IS=2.52n N=1.752 RS=0.568 CJO=4p M=0.4 TT=20n)"""

PLUCK = "{a}*(1-exp(-V(clk)*900))*exp(-V(clk)*{d})*(sin({w}*V(clk))+0.6*sin(2*{w}*V(clk))+0.35*sin(3*{w}*V(clk))+0.2*sin(5*{w}*V(clk)))"


def pluck(hz, volts, decay):
    return "Vclk clk 0 PWL(0 0 10 10)\nBin in 0 V=" + PLUCK.format(a=volts, d=decay, w=2 * math.pi * hz)


# name: source, sustain, tone, wicker, seconds
CASES = {
    "guitar": (pluck(196.0, 0.25, 6), 0.7, 0.5, False, 0.12),
    "bass": (pluck(41.2, 0.4, 4), 1.0, 0.3, False, 0.15),
    "wicker": (pluck(329.6, 0.15, 5), 0.5, 0.8, True, 0.10),
    "quiet": (pluck(110.0, 0.004, 5), 0.0, 0.5, False, 0.12),
    "hot": (pluck(82.4, 2.0, 5), 1.0, 1.0, True, 0.12),
}


def simulate(ngspice, case, models, oversample=8):
    source, sustain, tone, wicker, seconds = case
    pot = lambda share: f"{max(share * 100e3, 1.0):.3f}"
    with tempfile.TemporaryDirectory() as folder:
        table = Path(folder) / "out.txt"
        text = NETLIST.format(source=source, models=models, filters="" if wicker else FILTERS,
                              sustain_top=pot(1 - sustain), sustain_bottom=pot(sustain),
                              tone_top=pot(1 - tone), tone_bottom=pot(tone),
                              step=repr(1 / (RATE * oversample)), stop=repr(seconds), output=table)
        deck = Path(folder) / "deck.cir"
        deck.write_text(text)
        log = subprocess.run([ngspice, "-b", str(deck)], capture_output=True, text=True)
        if not table.exists():
            raise SystemExit(log.stdout[-2000:] + log.stderr[-2000:])
        rows = [[float(v) for v in line.split()] for line in table.read_text().splitlines()]
    return [(r[1], r[3]) for r in rows[::oversample]]


def write_wav(path, frames):
    data = b"".join(struct.pack("<ff", *f) for f in frames)
    fmt = struct.pack("<HHIIHH", 3, 2, RATE, RATE * 8, 8, 32)
    path.write_bytes(b"RIFF" + struct.pack("<I", 36 + len(data)) + b"WAVEfmt " + struct.pack("<I", 16) + fmt + b"data" + struct.pack("<I", len(data)) + data)


def error_db(a, b):
    signal = sum(y * y for _, y in a)
    return 10 * math.log10(sum((p[1] - q[1]) ** 2 for p, q in zip(a, b)) / signal + 1e-30)


def main():
    from concurrent.futures import ThreadPoolExecutor
    parser = argparse.ArgumentParser()
    parser.add_argument("--ngspice", default="ngspice")
    parser.add_argument("--models", choices=("simple", "full"), default="simple")
    args = parser.parse_args()
    with ThreadPoolExecutor(len(CASES)) as pool:
        jobs = {n: pool.submit(simulate, args.ngspice, c, SIMPLE) for n, c in CASES.items()}
        full = {n: pool.submit(simulate, args.ngspice, c, FULL) for n, c in CASES.items()} if args.models == "full" else {}
    for name, job in jobs.items():
        frames = job.result()
        peak = max(abs(y) for _, y in frames)
        note = f", complete device models change it by {error_db(frames, full[name].result()):.1f} dB" if full else ""
        print(f"{name:7} {len(frames)} frames, output peak {peak:.3f} V{note}")
        if not full:
            write_wav(HERE / f"hairy_{name}.wav", frames)


main()
