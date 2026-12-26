"""Simulates the clock generator of the Boss CE-2 in ngspice and fits the formula of CoroCircuit::chipSamples() to it.
The CH-1 has the same parts on 8 volts, for MareCircuit::chipSamples().

    python3 tests/spice/coro_clock.py [NGSPICE]         needs numpy and scipy

The numbers belong to docs/pedals/coro.md and mare.md. Part numbers of the CE-2. IC4 is two inverters that turn over in the middle of the supply, 30 to 50 ns each.
"""

import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import numpy as np
from scipy.optimize import least_squares

DECK = """clock
Vdd v 0 {volts}
Vb b 0 {base}
Q4 v b e QN
R36 e m 4.7k
R37 m 0 4.7k
D1 m x DS
R38 v x 150k
C22 x o3 47p
Cs x 0 0.5p
DP1 x v DP
DP2 0 x DP
B1 i1 0 V={volts}/(1+exp((V(x)-{half})/0.05))
T1 i1 0 i2 0 Z0=1k TD=50n
Rt i2 0 1k
B2 i3 0 V={volts}/(1+exp((V(i2)-{half})/0.2))
Ro i3 o3 700
R39 o3 qb 33k
R40 v c 2.7k
Q5 c qb 0 QN
D2 x c DS
.model QN NPN(IS=1.4e-14 BF=300 BR=5 VAF=100 CJE=8p CJC=3.5p TF=0.6n TR=60n RB=50 RC=1)
.model DS D(IS=2.52n N=1.752 RS=0.568 CJO=2p M=0.4 TT=4n)
.model DP D(IS=1e-14 CJO=1p)
.ic v(x)=1.5 v(o3)=0
.tran 5n 150u 60u 5n uic
.control
run
set wr_singlescale
wrdata {table} v(o3) v(m)
.endc
.end
"""

ngspice = sys.argv[1] if len(sys.argv) > 1 else "ngspice"


def run(base, volts):
    """Control voltage between R36 and R37 just before the inverters turn over, and the period in microseconds."""
    with tempfile.TemporaryDirectory() as folder:
        table, deck = Path(folder) / "out.txt", Path(folder) / "deck.cir"
        deck.write_text(DECK.format(base=base, volts=volts, half=0.5 * volts, table=table))
        subprocess.run([ngspice, "-b", str(deck)], capture_output=True, check=True)
        t, out, middle = np.loadtxt(table).T
    up = np.where((out[1:] > 0.5 * volts) & (out[:-1] <= 0.5 * volts))[0]
    return np.mean(middle[up[1:] - 20]), np.mean(np.diff(t[up])) * 1e6


# With Depth at zero the base sits at 4.5 V, less what R35 takes.
for name, volts, top, resting in (("CE-2", 8.9, 7.2, 1.81), ("CH-1", 8.0, 6.9, 1.81)):
    with ThreadPoolExecutor(16) as pool:
        control, period = np.array(list(pool.map(lambda base: run(base, volts), np.linspace(1.2, top, 25)))).T

    formula = lambda q: q[0] * np.log((volts - (control - q[1])) / (0.5 * volts)) + q[2]
    fit = least_squares(lambda q: formula(q) - period, [7.0, 0.5, 0.8])
    print("%s: %.2f us * ln((%.1f V - (control - %.2f V)) / %.2f V) + %.3f us, at most %.0f ns off"
          % (name, fit.x[0], volts, fit.x[1], 0.5 * volts, fit.x[2], 1e3 * np.max(np.abs(fit.fun))))
    print("clock with Depth at zero: %.0f kHz" % (500 / np.interp(resting, control, period)))
    for c, p in list(zip(control, period))[::4]:
        print("control %.2f V: %.0f kHz" % (c, 500 / p))
