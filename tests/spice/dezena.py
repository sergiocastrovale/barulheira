"""Creates the SPICE reference that the Dezena circuit model is tested against. See reference.py."""

import math

from reference import create, ohms, opamp, pluck

# MXR M-108 of 1977 as traced by George Giblet, revision 1.0. The resistors R2, R3 and R8 have a question mark there.
# Gain and Volume are ideal, and the op amps stop where those of today's M108S do.
NETLIST = """Dezena
{source}
VP vp 0 9
VN vn 0 -9
C2 in a1 47n
R1 a1 0 1meg
Bg a2 0 V={gain}*V(a1)
X6A a2 a3 a4 vp vn AMP
R3 a3 a5 470
C3 a5 0 10n
R4 a3 a4 4.7k
R5 a4 p 2.4k
X5A p m e vp vn AMP
R6 m e 2.4k
{bands}
R7 e f1 4.7k
C5 f1 0 10n
Bv f2 0 V={volume}*V(f1)
X4A f2 f3 f3 vp vn AMP
R8 f3 g1 470
C6 g1 out 10u
R9 out 0 10k
{models}
"""

# Hz as printed, capacitor in series, capacitor and resistor of the coil
BANDS = [(31.25, 4.7e-6, 100e-9, 100e3), (62.5, 2.2e-6, 47e-9, 120e3), (125, 1e-6, 33e-9, 100e3), (250, 680e-9, 15e-9, 91e3),
         (500, 330e-9, 10e-9, 68e3), (1000, 150e-9, 6.8e-9, 51e3), (2000, 68e-9, 4.7e-9, 43e3), (4000, 33e-9, 3.3e-9, 33e3),
         (8000, 22e-9, 1.5e-9, 27e3), (16000, 22e-9, None, None)]
TRACK = 50e3

# As fast as needed not to matter, and a hard limit. ngspice cannot solve one that clips with the higher gain.
OPEN_LOOP = {"clean": 400000, "clipping": 20000}
SIMPLE = """.subckt AMP p m o vp vn
Bx x 0 V=7.45*tanh(V(p,m)*OPEN_LOOP/7.45)
Rx x y 1k
Cy y 0 CY
Eo o 0 y 0 1
.ends"""
FULL = opamp("AMP", 3e6, 1.7e6, 2.22)      # RC4558


def impedance(band, omega):
    _, series, coil, ground = band
    s = 1j * omega
    return 1 / (s * series) + (470 if coil is None else 470 * (1 + s * ground * coil) / (1 + s * 470 * coil))


def position(index, wanted):
    """Of a slider that alone changes its own frequency by this many dB. The same as DezenaCircuit::positionOf()."""
    hz, series, coil, ground = BANDS[index]
    omega = 2 * math.pi * 16000 if coil is None else 1 / math.sqrt(series * coil * ground * 470)
    others = sum(0.5 / (impedance(b, omega) + 0.25 * TRACK) for i, b in enumerate(BANDS) if i != index)

    def change(up):
        current = 1 / (impedance(BANDS[index], omega) + TRACK * up * (1 - up))
        return 20 * math.log10(abs((1 + 2400 * (others + up * current)) / (1 + 2400 * (others + (1 - up) * current))))

    low, high = 0.5, 1.0
    for _ in range(50):
        middle = (low + high) / 2
        low, high = (middle, high) if change(middle) < abs(wanted) else (low, middle)
    return high if wanted > 0 else 1 - high if wanted < 0 else 0.5


def build(models, source, gain, volume, levels, kind="clean"):
    models = models.replace("OPEN_LOOP", str(OPEN_LOOP[kind])).replace("CY", "200p" if kind == "clean" else "50p")
    lines = []
    for i, ((_, series, coil, ground), level) in enumerate(zip(BANDS, levels)):
        up = position(i, level)
        lines += [f"RU{i} m w{i} {ohms(TRACK * (1 - up))}", f"RD{i} p w{i} {ohms(TRACK * up)}"]
        if coil is None:
            lines += [f"CS{i} w{i} t{i} {series}", f"RS{i} t{i} 0 470"]
        else:
            lines += [f"CS{i} w{i} t{i} {series}", f"CL{i} t{i} b{i} {coil}", f"RL{i} b{i} 0 {ground}",
                      f"XL{i} b{i} c{i} c{i} vp vn AMP", f"RS{i} t{i} c{i} 470"]
    return NETLIST.format(source=source, models=models, bands="\n".join(lines), gain=10 ** (gain / 20), volume=10 ** (volume / 20))


CASES = {
    "flat": (0.10, dict(source=pluck(196.0, 0.25, 6), gain=0, volume=0, levels=[0] * 10)),
    "scoop": (0.12, dict(source=pluck(82.4, 0.3, 5), gain=0, volume=3, levels=[2, 6, 5, -3, -9, -10, -4, 5, 6, 3])),
    "solo": (0.10, dict(source=pluck(329.6, 0.2, 5), gain=6, volume=4, levels=[-12, -8, -3, 0, 3, 7, 6, 2, -4, -8])),
    "wild": (0.10, dict(source=pluck(110.0, 0.15, 5), gain=0, volume=0, levels=[12, -12] * 5)),
    "coils": (0.15, dict(source=pluck(41.2, 1.0, 4), gain=12, volume=-12, levels=[12, 0, 0, 0, 0, 0, 0, 0, 0, 0], kind="clipping")),
    "full": (0.12, dict(source=pluck(82.4, 0.6, 5), gain=12, volume=12, levels=[12] * 10, kind="clipping")),
}

create("dezena", CASES, build, SIMPLE, FULL)
