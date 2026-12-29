"""Tubes, output transformer and speaker for the SPICE references of the amps. The same laws and values as in core/dsp/Tube.h."""

from math import asin, pi, sin, sqrt

from reference import ohms

SOFT = "(ln(1+exp({c}*({v})))/{c})"
PENTODES = {      # gain, sharpness, exponent, mu of screen and anode, share, knee per drive, knee; gain, sharpness, exponent of the grid; pF at grid and to anode
    "EL34": (1.535e-3, 0.1324, 1.664, 11.39, 155.2, 0.916, 2.123e-3, 0.01251, 6e-4, 6, 1.5, 15.2, 1.1),
    "6L6GC": (7.604e-4, 0.09882, 1.603, 8.396, 310.1, 0.9384, 0, 0.03128, 1e-3, 6, 1.1, 10, 0.6),
    "5881": (6.439e-4, 0.1446, 1.638, 8.159, 187.9, 0.9558, 0, 0.07899, 1e-3, 6, 1.1, 10.8, 0.6),
    "6550": (1.238e-3, 0.1418, 1.638, 8.003, 265.8, 0.9422, 4.038e-3, 0.01262, 1e-3, 6, 1.1, 15, 0.85),
    "KT88": (8.247e-4, 0.3, 1.641, 6.814, 101.9, 0.8934, 0, 0.04827, 1e-3, 6, 1.1, 9.3, 1.2),       # and 6.7 pF from grid to screen
    "KT66": (7.868e-4, 0.1188, 1.646, 8.209, 194.7, 0.946, 0, 0.05157, 1e-3, 6, 1.1, 14.5, 1.1),
    "6V6GT": (6.895e-4, 0.2118, 1.55, 9.32, 206.3, 0.933, 5.484e-3, 0.01889, 5.5e-4, 6, 1.1, 9, 0.7),
    "EL84": (4.714e-3, 0.4986, 1.41, 20.59, 399.0, 0.9331, 4.087e-3, 0.01714, 6e-4, 6, 1.5, 10.8, 0.5),
    "6973": (2.456e-3, 0.1752, 1.286, 10.78, 212.5, 0.9415, 0.01015, 0.02078, 6e-4, 6, 1.5, 9, 0.4),
    "6AN8P": (1.191e-3, 0.9623, 2.113, 32.37, 493.3, 0.827, 1.0, 1.0, 6.177e-4, 9.901, 1.314, 7, 0.04),       # the pentode in a 6AN8
    "EF86": (1.84e-3, 2.168, 1.187, 37.5, 3060, 0.8297, 1e-3, 0.1587, 6.177e-4, 9.901, 1.314, 3.8, 0.05),
}


def triode(name, gain, sharpness, exponent, mu, to_plate=2.3, to_cathode=1.6):
    """Pins: plate, grid, cathode."""
    grid = f"6.177e-4*{SOFT.format(c=9.901, v='V(g,k)')}^1.314+8.025e-8"
    guard = "+1e-12" if exponent < 1 else ""         # its slope would be infinite at zero, where a tube that is far off ends up
    return f""".subckt {name} p g k
Bg g k I={grid}
Bp p k I={gain}*({SOFT.format(c=sharpness, v=f'V(g,k)+V(p,k)/{mu}')}{guard})^{exponent}-({grid})
Cgp g p {to_plate}p
Cgk g k {to_cathode}p
.ends"""


def pentode(name, count):
    """That many tubes in parallel. Pins: anode, grid, screen, cathode."""
    g, c, x, mu_screen, mu_anode, share, per_drive, knee, grid, grid_c, grid_x, farads, to_anode = PENTODES[name]
    return f""".subckt {name}X{count} a g s k
Bd d 0 V=V(g,k)+V(s,k)/{mu_screen}+V(a,k)/{mu_anode}
Bc c 0 V={count}*{g}*{SOFT.format(c=c, v='V(d)')}^{x}
Bo o 0 V=max(V(a,k),0)*max(V(d)*{per_drive},0)+(max(V(a,k),0)*{knee})^2
Bh h 0 V={share}*V(o)/(1+V(o))
Ba a k I=V(c)*V(h)
Bs s k I=V(c)*(1-V(h))
Bg g k I={count}*{grid}*{SOFT.format(c=grid_c, v='V(g,k)')}^{grid_x}
Cg g k {count * farads}p
Cga g a {count * to_anode}p
.ends"""


# Diodes that keep the anodes of the power tubes from going below ground.
DIODES = "\n".join(f"Bd{side} a{side} 0 I=-0.1*{SOFT.format(c=20, v=f'-V(a{side})')}" for side in "ul")
ECC83 = triode("ECC83", 2.242e-3, 3.4, 1.26, 103.2)
ECC81 = triode("ECC81", 2.1e-3, 0.7384, 1.605, 56.62)
T5751 = triode("T5751", 2.17e-3, 2.329, 1.147, 76.94)
T12AY7 = triode("T12AY7", 1.544e-3, 1.902, 1.112, 43.03, 2.0)
T12AU7 = triode("T12AU7", 1.3238e-3, 0.7927, 1.2158, 17.49, 1.5, 1.6)
T12BH7 = triode("T12BH7", 2.4159e-3, 0.6849, 1.1735, 17.62, 2.5, 3.1)
T6SL7 = triode("T6SL7", 1.951e-3, 3.206, 0.8535, 77.83, 3.5, 3.2)
T6AN8 = triode("T6AN8", 1.697e-3, 0.8761, 1.38, 19.13, 1.5, 2.0)
T6CG7 = triode("T6CG7", 1.292e-3, 0.663, 1.38, 20.85, 4.0, 2.3)


def output(primary, henries, leakage, primary_ohms, secondary_ohms, secondary_nominal, farads, feedback, speaker, flip=False, windings=True):
    """Transformer and speaker between the nodes ht, au, al and out. Everything is scaled to a speaker of 16 ohms. The node
    fb has the voltage of the winding for that many ohms. windings: three coupled inductors. With tens of henries rounding stops
    ngspice there, and an ideal transformer beside one inductor does the same."""
    nominal, coil, le, ll, rl, hz, peak, quality = speaker
    k, w = 16 / nominal, 2 * pi * hz
    ends = ("au", "hu", "hl", "al") if flip else ("hu", "au", "al", "hl")
    if windings:
        core = f"""LPu {ends[0]} {ends[1]} {henries / 4}
LPl {ends[2]} {ends[3]} {henries / 4}
LS 0 s0 {henries / 4 * 16 / (primary / 4)}
K1 LPu LPl 0.9999999
K2 LPu LS 0.9999999
K3 LPl LS 0.9999999"""
    else:
        turns = sqrt(16 / (primary / 4))
        core = f"""LM core 0 {henries / 4}
EPu {ends[0]} {ends[1]} core 0 1
FPu 0 core EPu 1
EPl {ends[2]} {ends[3]} core 0 1
FPl 0 core EPl 1
ES 0 s0 core 0 {turns}
FS 0 core ES {turns}"""
    return f"""RPu ht hu {primary_ohms / 2}
RPl ht hl {primary_ohms / 2}
{core}
Cw au al {farads}
Rs s0 s1 {secondary_ohms * 16 / secondary_nominal}
Lleak s1 out {leakage * 16 / primary}
Efb fb 0 out 0 {sqrt(feedback / 16)}
Re out c1 {coil * k}
Le c1 c2 {le * k}
Rl c2 c3 {rl * k}
Ll c2 c3 {ll * k}
Rc c3 0 {peak * k}
Lc c3 0 {peak * k / (w * quality)}
Cc c3 0 {quality / (w * peak * k)}"""


def rectifier(node, volts, ohms_, drop):
    """A rectifier tube that fills the capacitor at that node, without the hum. The same average as dsp::circuit::Rectifier."""
    peak, points = volts * sqrt(2), []
    for n in range(161):
        v = peak * (0.5 + 0.505 * n / 160)
        total, steps = 0.0, 200
        start = asin(min(v / peak, 1))
        for i in range(steps):
            left = max(peak * sin(start + (i + 0.5) * (pi / 2 - start) / steps) - v, 0)
            root = sqrt(left / drop)
            for _ in range(12 if root > 0 else 0):
                root -= (ohms_ * root**3 + drop * root**2 - left) / (3 * ohms_ * root**2 + 2 * drop * root)
            total += root**3
        points.append(f"{v:.5f},{total * (1 - start * 2 / pi) / steps:.8e}")
    lines = [", ".join(points[i:i + 4]) for i in range(0, len(points), 4)]
    return f"Brect 0 {node} I=pwl(V({node}),\n+ " + ",\n+ ".join(lines) + ")"


def split(total, share):
    """Both parts of a pot, the upper one first."""
    return ohms(total * (1 - share)), ohms(total * share)
