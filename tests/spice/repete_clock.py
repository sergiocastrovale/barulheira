"""Simulates the clock of the Boss DD-2 (IC8) in ngspice and prints how its speed follows D. TIME.

    python3 tests/spice/repete_clock.py [NGSPICE]         needs numpy

The numbers belong to docs/pedals/repete.md. Two gates and C46 make a pulse whenever the voltage at C46 reaches the middle of the
supply, and the third one empties C46 through D10. R56 and the voltage of D. TIME fill it again. The two trimmers are set as the
calibration says: 5.18 MHz at one end, 1.28 MHz at the other. Cin is what the gates and the board add: our
estimate, because with less than 15 pF or more than 25 pF the trimmers do not reach both ends.
"""

import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import numpy as np

DECK = """clock
V5 v 0 5
R56 v n 22k
D8 r n DS
R68 q r 2.7k
C52 q 0 27n IC={start}
RT1 q w {high}
RP1 v w {top}
RP2 w l {bottom}
RT2 l 0 {low}
D10 n o3 DS
C46 n o2 33p IC=0
Cin n 0 18p
DC1 n v DS
DC2 0 n DS
.subckt GATE in out PARAMS: AT=0
B1 a 0 V=2.5-2.5*tanh((V(in)-2.5)/0.1)
R1 a b 1k
C1 b 0 10p IC={{AT}}
B2 c 0 V=2.5+2.5*tanh((V(b)-2.5)/0.2)
R2 c out 60
C2 out 0 5p IC={{AT}}
.ends
X1 n o1 GATE PARAMS: AT=5
X2 o1 o2 GATE PARAMS: AT=0
X3 o2 o3 GATE PARAMS: AT=5
.model DS D(IS=2.52n N=1.752 RS=0.568 CJO=2p M=0.4 TT=4n)
.tran 0.5n {seconds} {skip} 0.5n uic
.options method=gear
.control
run
set wr_singlescale
wrdata {table} v(o2)
.endc
.end
"""

ngspice = sys.argv[1] if len(sys.argv) > 1 else "ngspice"


def megahertz(turned, high, low):
    """turned: share of the 10k between +5 V and the wiper."""
    top, bottom = max(1.0, 10e3 * turned), max(1.0, 10e3 * (1 - turned))
    with tempfile.TemporaryDirectory() as folder:
        table, deck = Path(folder) / "out.txt", Path(folder) / "deck.cir"
        deck.write_text(DECK.format(top=top, bottom=bottom, high=high, low=3.3e3 + low, start=5 * (bottom + 3.3e3 + low) / (top + bottom + 3.3e3 + low), seconds="22u", skip="14u", table=table))
        subprocess.run([ngspice, "-b", str(deck)], capture_output=True)
        t, out = np.loadtxt(table).T
    up = t[1:][(out[1:] > 2.5) & (out[:-1] <= 2.5)]
    return 1e-6 / np.mean(np.diff(up)) if len(up) > 2 else 0.0


def find(speed, wanted, first, last):
    """The trimmer that gives this speed. More ohms: first() is slower or faster at both ends."""
    for _ in range(10):
        middle = 0.5 * (first + last)
        first, last = (middle, last) if (speed(middle) > wanted) == (speed(first) > wanted) else (first, middle)
    return 0.5 * (first + last)


if __name__ == "__main__":
    high = find(lambda ohms: megahertz(0.0, ohms, 1e3), 5.18, 1.0, 2.2e3)
    low = find(lambda ohms: megahertz(1.0, high, ohms), 1.28, 1.0, 10e3)
    print(f"CLOCK HIGH {high:.0f} ohms, CLOCK LOW {low:.0f} ohms")
    turns = np.linspace(0, 1, 11)
    with ThreadPoolExecutor() as pool:
        speeds = list(pool.map(lambda x: megahertz(x, high, low), turns))
    for x, f in zip(turns, speeds):
        print(f"{x:4.2f} of the 10k: {f:5.2f} MHz, a straight line would give {5.18 - 3.90 * x:5.2f}")
