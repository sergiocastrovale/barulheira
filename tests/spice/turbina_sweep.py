"""Simulates the oscillator and the clock current of the Micro Flanger in ngspice and prints the sweep.

    python3 tests/spice/turbina_sweep.py [NGSPICE]

The numbers belong to docs/pedals/turbina.md. The clock itself (C15, the inverters and Q3) is not simulated:
its period is charge / current + refill, with the two constants of TurbinaCircuit::chipSamples().
"""

import subprocess
import sys
import tempfile
from pathlib import Path

DECK = """Turbina sweep
VCC vcc 0 9
* TL061 between 0.8 and 8.2 V
EA a 0 p m 1e5
RA a b 1k
CA b 0 10n
DH b h DI
VH h 0 {high}
DL l b DI
VL l 0 {low}
EO o 0 b 0 1
C17 m o 10n
R31 t m 150k
R36 o p 470k
R37 vcc p 1meg
R38 p 0 1meg
R35 o r 4.7k
R33 r t 200k
R32 r t {rate}
C18 t 0 15u IC=4.5
R30 vcc t 1meg
R41 t e 1meg
C20 e 0 3.3u IC=0.56
R39 vcc d 1meg
Q4 d d 0 QN
R40 d e 22k
VM c 0 4.5
Q5 c e 0 QN
.model QN NPN(IS=3.28e-15 BF=500)
.model DI D(IS=1e-12 N=0.05)
.options reltol=1e-5
.tran 1m {seconds} 0 1m uic
.control
run
wrdata {table} v(t) i(VM)
.endc
.end
"""


def audio_taper(turn):
    base = (1 / 0.15 - 1) ** 2
    return (base ** turn - 1) / (base - 1)


ngspice = sys.argv[1] if len(sys.argv) > 1 else "ngspice"

for knob in (0.0, 0.25, 0.5, 0.75, 1.0):
    seconds = 30 if knob < 0.6 else 10
    with tempfile.TemporaryDirectory() as folder:
        table, deck = Path(folder) / "out.txt", Path(folder) / "deck.cir"
        deck.write_text(DECK.format(high=8.2, low=0.8, rate=max(1.0, 500e3 * audio_taper(1 - knob)), seconds=seconds, table=table))
        subprocess.run([ngspice, "-b", str(deck)], capture_output=True, check=True)
        rows = [[float(v) for v in line.split()] for line in table.read_text().splitlines()]

    settled = [(r[0], r[1], -r[3]) for r in rows if r[0] > 3]
    middle = 4.5
    rising = [a[0] for a, b in zip(settled, settled[1:]) if a[1] < middle <= b[1]]
    delay = lambda current: 512 * (80e-12 * 5.1 / current + 85e-9) * 1e3
    currents = [c for _, _, c in settled]
    print(f"RATE {knob:4.2f}: {(len(rising) - 1) / (rising[-1] - rising[0]):5.2f} Hz, {delay(max(currents)):.3f} to {delay(min(currents)):.3f} ms, "
          f"C18 {min(r[1] for r in settled):.2f} to {max(r[1] for r in settled):.2f} V, {min(currents) * 1e6:.0f} to {max(currents) * 1e6:.0f} uA")
