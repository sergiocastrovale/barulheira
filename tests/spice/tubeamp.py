"""Tubes, output transformer and speaker for the SPICE references of the amps. The same laws and values as in core/dsp/Tube.h."""

from math import pi, sqrt

from reference import ohms

SOFT = "(ln(1+exp({c}*({v})))/{c})"
PENTODES = {      # gain, sharpness, exponent, mu of screen and anode, share, knee per drive, knee; gain, sharpness, exponent of the grid; pF at grid and to anode
    "EL34": (1.535e-3, 0.1324, 1.664, 11.39, 155.2, 0.916, 2.123e-3, 0.01251, 6e-4, 6, 1.5, 15.2, 1.1),
    "6L6GC": (7.604e-4, 0.09882, 1.603, 8.396, 310.1, 0.9384, 0, 0.03128, 1e-3, 6, 1.1, 10, 0.6),
    "6V6GT": (6.895e-4, 0.2118, 1.55, 9.32, 206.3, 0.933, 5.484e-3, 0.01889, 5.5e-4, 6, 1.1, 9, 0.7),
    "EL84": (4.714e-3, 0.4986, 1.41, 20.59, 399.0, 0.9331, 4.087e-3, 0.01714, 6e-4, 6, 1.5, 10.8, 0.5),
    "EF86": (1.84e-3, 2.168, 1.187, 37.5, 3060, 0.8297, 1e-3, 0.1587, 6.177e-4, 9.901, 1.314, 3.8, 0.05),
}


def triode(name, gain, sharpness, exponent, mu):
    """Pins: plate, grid, cathode."""
    grid = f"6.177e-4*{SOFT.format(c=9.901, v='V(g,k)')}^1.314+8.025e-8"
    return f""".subckt {name} p g k
Bg g k I={grid}
Bp p k I={gain}*{SOFT.format(c=sharpness, v=f'V(g,k)+V(p,k)/{mu}')}^{exponent}-({grid})
Cgp g p 2.3p
Cgk g k 1.6p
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


def output(primary, henries, leakage, primary_ohms, secondary_ohms, secondary_nominal, farads, feedback, speaker, flip=False):
    """Transformer and speaker between the nodes ht, au, al and out. Everything is scaled to a speaker of 16 ohms. The node
    fb has the voltage of the winding for that many ohms."""
    nominal, coil, le, ll, rl, hz, peak, quality = speaker
    k, w = 16 / nominal, 2 * pi * hz
    ends = ("au", "hu", "hl", "al") if flip else ("hu", "au", "al", "hl")
    return f"""RPu ht hu {primary_ohms / 2}
RPl ht hl {primary_ohms / 2}
LPu {ends[0]} {ends[1]} {henries / 4}
LPl {ends[2]} {ends[3]} {henries / 4}
LS 0 s0 {henries / 4 * 16 / (primary / 4)}
K1 LPu LPl 0.9999999
K2 LPu LS 0.9999999
K3 LPl LS 0.9999999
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


def split(total, share):
    """Both parts of a pot, the upper one first."""
    return ohms(total * (1 - share)), ohms(total * share)
