"""Simulates the oscillator of the Electric Mistress in ngspice and prints its triangle.

    python3 tests/spice/amante_sweep.py [NGSPICE]

The numbers belong to docs/pedals/amante.md. The flip-flop is a smooth one, because ngspice loses its way in a sudden one,
and also in this one with less than about 20k. The clock
itself is not simulated: AmanteCircuit takes the curve that Ralf Metzger measured.
"""

import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

DECK = """Mistress oscillator
V1 v 0 13
* the divider that both comparators look at
R1 v b1 2.2k
R2 b1 p5 10k
R3 p5 p11 12k
R4 p11 n8 680
R5 n8 0 150
* LM339: open collector, sinks while p is below m
.subckt CMP p m o
B1 g 0 V=1/(1+exp(-(V(p)-V(m))/0.0005))
Rg g g1 1k
Cg g1 0 0.5n
B2 o 0 I=(1-V(g1))*16m*tanh(V(o)/0.15)
.ends
X1 p5 m4 out CMP
R6 v out 4.7k
C1 out m4 2.25u IC=5
C2 m4 0 0.22u IC=6.6
C3 out 0 0.5u IC=11.6
X2 p11 out s CMP
R7 v s 100k
R8 s p11 470k
R9 out r 680k
R10 r 0 1meg
* flip-flop, set by s and reset by r
B3 d 0 V=min(1,max(0, 0.5+0.5*tanh((V(q)-0.5)*20) + 3*(0.5+0.5*tanh((V(s)-6.5)/0.05)) - 2*(0.5+0.5*tanh((V(r)-6.2)/0.02))))
Rd d q 1k
Cq q 0 10n IC=1
Bq qp 0 V=13*(0.5+0.5*tanh((V(q)-0.5)/0.05))
Bn qn 0 V=13*(0.5-0.5*tanh((V(q)-0.5)/0.05))
Rq qp q1 400
Rn qn q2 400
R11 q1 x 33k
R12 q2 x 10k
R13 x m4 {rate}
Rl out 0 105k
.options reltol=1e-4 method=gear rshunt=1e12
.tran {step} {seconds} 0 {step} uic
.control
run
set wr_singlescale
wrdata {table} v(out)
.endc
.end
"""

ngspice = sys.argv[1] if len(sys.argv) > 1 else "ngspice"


def sweep(case):
    rate, seconds = case
    with tempfile.TemporaryDirectory() as folder:
        table, deck = Path(folder) / "out.txt", Path(folder) / "deck.cir"
        deck.write_text(DECK.format(rate=rate, seconds=seconds, step=seconds / 60000, table=table))
        subprocess.run([ngspice, "-b", str(deck)], capture_output=True)
        rows = [[float(v) for v in line.split()] for line in table.read_text().splitlines()]
    if rows[-1][0] < 0.99 * seconds:
        return f"RATE {rate:8.0f} ohms: ngspice gave up at {rows[-1][0]:.2f} s"
    settled = [r for r in rows if r[0] > 0.2 * seconds]
    rising = [a[0] for a, b in zip(settled, settled[1:]) if a[1] < 5.0 <= b[1]]
    return f"RATE {rate:8.0f} ohms: {(len(rising) - 1) / (rising[-1] - rising[0]):6.4f} Hz, {min(r[1] for r in settled):.2f} to {max(r[1] for r in settled):.2f} V"


with ThreadPoolExecutor() as pool:
    print("\n".join(pool.map(sweep, [(1.0e6, 60.0), (1.5e5, 14.0), (3.0e4, 4.0)])))
