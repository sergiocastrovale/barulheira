"""Simulates the clock generator of the Boss CE-1 in ngspice and fits the formulas of ConjuntoCircuit to it: its period, and the
current that it pushes back into the voltage that steers it.

    python3 tests/spice/conjunto_clock.py [NGSPICE]         needs numpy

The numbers belong to docs/pedals/conjunto.md. Part numbers of the CE-1.
"""

import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import numpy as np

DECK = """clock
Vm low 0 -14
R34 low n 33
C17 n 0 470u
Vs s 0 {volts}
R35 s c 4k
C22 c 0 20n
D5 0 c DS
R26 0 b3 6.8k
R27 0 b4 6.8k
Q3 a b3 0 QP
Q4 d b4 0 QP
D1 b3 y DS
D2 b4 x DS
C18 a x 250p
C19 d y 250p
D3 x c DS
D4 y c DS
R28 x n 47k
R29 y n 47k
Q5 a b5 n QN
Q6 d b6 n QN
C21 a b6 47p
C20 d b5 47p
R31 b5 n 33k
R32 b6 n 33k
R30 a n 2.2k
R33 d n 2.2k
Cp a 0 100p
Cq d 0 100p
.model QP PNP(IS=1e-14 BF=150 BR=4 VAF=50 CJE=10p CJC=8p TF=0.6n TR=80n RB=100 RC=2)
.model QN NPN(IS=1e-14 BF=150 BR=4 VAF=80 CJE=8p CJC=4p TF=0.6n TR=80n RB=80 RC=2)
.model DS D(IS=2.52n N=1.752 RS=0.568 CJO=2p M=0.4 TT=4n)
.ic v(a)=-0.1 v(d)=-13 v(n)=-13.6 v(x)=0.5 v(y)=-1.2 v(c)={start}
.options method=gear reltol=1e-3 abstol=1e-10 vntol=1e-5
.tran 10n 300u 0 10n
.control
run
set wr_singlescale
wrdata {table} v(a) v(c)
.endc
.end
"""

ngspice = sys.argv[1] if len(sys.argv) > 1 else "ngspice"


def run(volts):
    """Mean of the steering voltage across C22, period in microseconds, current into C22 in milliamperes."""
    with tempfile.TemporaryDirectory() as folder:
        table, deck = Path(folder) / "out.txt", Path(folder) / "deck.cir"
        deck.write_text(DECK.format(volts=volts, start=max(0.5, min(volts, 10.0)), table=table))
        subprocess.run([ngspice, "-b", str(deck)], capture_output=True, check=True)
        t, a, c = np.loadtxt(table).T
    late = t > 180e-6
    t, a, c = t[late], a[late], c[late]
    up = np.where((a[1:] > -6) & (a[:-1] <= -6))[0]
    mean = c[up[0]:up[-1]].mean()
    return mean, np.diff(t[up]).mean() * 1e6, (mean - volts) / 4.0


with ThreadPoolExecutor(16) as pool:
    control, period, current = np.array(list(pool.map(run, np.linspace(-3.0, 9.5, 26)))).T



def fitted(shift):
    """The best straight line between the logarithm and the period, for this voltage in the logarithm, and its worst error."""
    logarithm = np.log((control + shift) / 12.0)
    slope, start = np.polyfit(logarithm, period, 1)
    return np.max(np.abs(slope * logarithm + start - period)), shift, slope, start


off, shift, slope, start = min(fitted(shift) for shift in np.arange(10.0, 18.0, 0.02))
print("period: %.2f us * ln((control + %.2f V) / 12 V) + %.2f us, at most %.0f ns off" % (slope, shift, start, 1e3 * off))
falling, whole = np.polyfit(control, current * period, 1)
print("current: %.3f nC * (%.2f V - control) / period, at most %.3f mA off" % (-falling, -whole / falling, np.max(np.abs((falling * control + whole) / period - current))))
for c, p, i in list(zip(control, period, current))[::4]:
    print("%6.2f V  %6.2f us  delay %.2f ms  %.3f mA" % (c, p, 0.256 * p, i))
