"""Simulates the oscillator and the clock current of the big flanger in ngspice and prints the sweep.

    python3 tests/spice/ciclone_sweep.py [NGSPICE]

The numbers belong to docs/pedals/ciclone.md. The clock itself (C23, IC7 and Q5) is not simulated:
its period is charge / current + refill, with the two constants of CicloneCircuit::chipSamples().
"""

import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

DECK = """Ciclone sweep
VCC vcc 0 15
* IC5 between 1 and 14 V
.subckt AMP p m o
EA a 0 p m 1e5
RA a b 1k
CA b 0 10n
DH b h DI
VH h 0 14
DL l b DI
VL l 0 1
EO o 0 b 0 1
.ends
R33 vcc ref 15k
R37 ref 0 16k
R32 ref m 100k
C19 m sq 10n
R29 tri p 75k
R30 sq p 100k
XA p m sq AMP
RS sq i {speed}
R31 i j 4.7k
C20 j tri 7.5u IC=0
XB ref j tri AMP
RM1 vcc w {manual_top}
RM2 w 0 {manual_bottom}
R35 w v 100k
R34 vcc v 470k
R36 v 0 470k
E6 low 0 v 0 1
RW1 tri x {width_top}
RW2 x low {width_bottom}
R38 x e 1meg
C22 e 0 10u IC=0.6
RT1 vcc y 335k
RT2 y 0 165k
R40 y d 470k
R39 d e 22k
Q2 d d 0 QN
VM c 0 1.5
Q4 c e 0 QN
.model QN NPN(IS=3.28e-15 BF=400)
.model DI D(IS=1e-12 N=0.05)
.options reltol=1e-5
.tran 1m {seconds} 0 1m uic
.control
run
wrdata {table} v(tri) i(VM)
.endc
.end
"""


def audio_taper(turn):
    base = (1 / 0.15 - 1) ** 2
    return (base ** turn - 1) / (base - 1)


ngspice = sys.argv[1] if len(sys.argv) > 1 else "ngspice"


def sweep(case):
    manual, width, speed = case
    seconds = 40 if speed < 0.6 else 12
    split = lambda turn: (max(1.0, 50e3 * (1 - turn)), max(1.0, 50e3 * turn))
    with tempfile.TemporaryDirectory() as folder:
        table, deck = Path(folder) / "out.txt", Path(folder) / "deck.cir"
        deck.write_text(DECK.format(speed=max(1.0, 500e3 * audio_taper(1 - speed)), manual_top=split(manual)[0], manual_bottom=split(manual)[1],
                                    width_top=split(width)[0], width_bottom=split(width)[1], seconds=seconds, table=table))
        subprocess.run([ngspice, "-b", str(deck)], capture_output=True, check=True)
        rows = [[float(v) for v in line.split()] for line in table.read_text().splitlines()]

    settled = [(r[0], r[1], -r[3]) for r in rows if r[0] > 3]
    rising = [a[0] for a, b in zip(settled, settled[1:]) if a[1] < 7.742 <= b[1]]
    delay = lambda current: 1024 * (55e-12 * 8.1 / current + 0.3e-6) * 1e3
    currents = [c for _, _, c in settled]
    return (f"MANUAL {manual:4.2f} WIDTH {width:4.2f} SPEED {speed:4.2f}: {(len(rising) - 1) / (rising[-1] - rising[0]):6.3f} Hz, {delay(max(currents)):.3f} to {delay(min(currents)):.3f} ms, "
            f"triangle {min(r[1] for r in settled):.2f} to {max(r[1] for r in settled):.2f} V, {min(currents) * 1e6:.0f} to {max(currents) * 1e6:.0f} uA")


CASES = [(0.0, 0.0, 0.5), (0.5, 0.0, 0.5), (1.0, 0.0, 0.5), (0.4, 0.4, 0.4), (0.0, 0.5, 0.0), (0.0, 1.0, 0.0), (0.0, 1.0, 0.5), (0.0, 1.0, 1.0)]

with ThreadPoolExecutor() as pool:
    print("\n".join(pool.map(sweep, CASES)))
