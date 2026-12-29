"""Simulates one of the two clock generators of the Boss DC-2 in ngspice and prints the tables of DimensaoCircuit.

    python3 tests/spice/dimensao_clock.py [NGSPICE]         needs numpy

The numbers belong to docs/pedals/dimensao.md. Part numbers of the lower one, around IC5b. The upper one has 5.6k in place of R47.
Q7 fills C32 until the op amp turns over. Two inverters of the MN3102 follow it and empty C32 through D6, and the MN3102 divides
by two. The BA718 is slow, so most of the period is the op amp on its way.
"""

import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import numpy as np

DECK = """clock
Vdd v 0 6.6
Vc c 0 {control}
R47 c p {series}
R44 p 0 4.7k
R46 o p 100k
R41 v b 1.5k
R40 b 0 10k
R42 v e 8.2k
Q7 m b e QP
R43 r m 6.8k
C32 r 0 100p
D6 r ox3 DS
* BA718: 0.7 V/us, 700 kHz
B1 0 g I=70u*tanh(V(p,m)/0.16)
Cg g 0 100p
Dh g h DI
Vh h 0 5.1
Dl l g DI
Vl l 0 0.1
Eo o1 0 g 0 1
Ro o1 o 100
* MN3102
B2 i1 0 V=6.6/(1+exp((V(o)-3.3)/0.1))
T1 i1 0 i2 0 Z0=1k TD=50n
Ri i2 0 1k
B3 i3 0 V=6.6/(1+exp((V(i2)-3.3)/0.1))
Ro3 i3 ox3 500
.model QP PNP(IS=2e-14 BF=250 VAF=100 CJC=4p CJE=10p)
.model DS D(IS=2.52n N=1.752 RS=0.568 CJO=2p M=0.4 TT=4n)
.model DI D(IS=1e-14 N=0.02)
.ic v(r)=0.5 v(g)=0.1
.tran 10n 160u 60u 10n uic
.control
run
set wr_singlescale
wrdata {table} v(o)
.endc
.end
"""

ngspice = sys.argv[1] if len(sys.argv) > 1 else "ngspice"


def delay(case):
    """Milliseconds that the chip delays."""
    series, control = case
    with tempfile.TemporaryDirectory() as folder:
        table, deck = Path(folder) / "out.txt", Path(folder) / "deck.cir"
        deck.write_text(DECK.format(series=series, control=control, table=table))
        subprocess.run([ngspice, "-b", str(deck)], capture_output=True, check=True)
        t, out = np.loadtxt(table).T
    middle = 0.5 * (out.min() + out.max())
    up = t[1:][(out[1:] > middle) & (out[:-1] <= middle)]
    return 1024 * np.mean(np.diff(up)) * 1e3 if len(up) > 2 else float("nan")


volts = np.arange(1.0, 5.6, 0.25)
with ThreadPoolExecutor(16) as pool:
    for series in (4700, 5600):
        print(series, "ohms, ms from 1 V in steps of 0.25 V:", ", ".join("%.2f" % d for d in pool.map(delay, [(series, v) for v in volts])))
