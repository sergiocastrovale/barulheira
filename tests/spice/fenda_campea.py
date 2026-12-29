"""Creates the SPICE reference that the Fenda Campeã circuit model is tested against. See reference.py."""

from math import pi

from reference import audio_taper, create, pluck
from tubeamp import ECC83, pentode, rectifier, split

# Fender Champ-Amp, model 5F1, factory drawing. It has no part numbers. Here the whole amp is solved at once, with real windings.
# docs/amps/fenda_campea.md tells where the values come from that the drawing does not have.
NETLIST = """Fenda Campea
{source}
{jacks}
* supply
{rectifier}
C1 ht 0 16u
R1 ht b2 10k
C2 b2 0 8u
R2 b2 b3 22k
C3 b3 0 8u
* V1, both halves, with the volume pot between them
R3 k1 0 1.5k
R4 b3 p1 100k
X1 p1 g1 k1 ECC83
C4 p1 w1 0.02u
RVa w1 g2 {top}
RVb g2 0 {bottom}
R5 k2 0 1.5k
R6 b3 p2 100k
X2 p2 g2 k2 ECC83
C5 p2 g3 0.02u
R7 g3 0 220k
Rfb k2 sp 22k
* the power tube
R8 kp 0 470
C6 kp 0 25u
X3 a g3 b2 kp 6V6GTX1
* transformer 8000 to 3.2 ohms, with its secondary the way round that makes the feedback negative
RP ht hp 329.7
LP hp a 20.42
LS 0 sa {secondary}
K1 LP LS 0.9999999
Cw hp a 0.3n
Rs sa s1 0.295
Lleak s1 sp {leakage}
* the speaker, scaled to 3.2 ohms
{speaker}
Eout out 0 sp 0 {to16}
{models}
"""

JACKS = {"loud": "RJ1 in g1 34k", "quiet": "RJ1 in g1 68k\nRJ2 g1 0 68k"}
P8R = (8.0, 7.24, 0.223e-3, 0.268e-3, 2.56, 129.8, 23.7, 8.01)
MODELS = "\n".join((ECC83, pentode("6V6GT", 1)))


def speaker(parts, ohms):
    nominal, coil, le, ll, rl, hz, peak, quality = parts
    k, w = ohms / nominal, 2 * pi * hz
    return f"""Re sp c1 {coil * k}
Le c1 c2 {le * k}
Rl c2 c3 {rl * k}
Ll c2 c3 {ll * k}
Rc c3 0 {peak * k}
Lc c3 0 {peak * k / (w * quality)}
Cc c3 0 {quality / (w * peak * k)}"""


def build(models, source, jacks, volume):
    top, bottom = split(1e6, audio_taper(volume))
    return NETLIST.format(source=source, models=models, jacks=JACKS[jacks], rectifier=rectifier("ht", 297.3, 141, 200), top=top, bottom=bottom,
                          secondary=20.42 * 3.2 / 8000, leakage=74.48e-3 * 3.2 / 8000, speaker=speaker(P8R, 3.2), to16=(16 / 3.2) ** 0.5)


CASES = {
    "clean": (0.12, dict(source=pluck(196.0, 0.05, 6), jacks="quiet", volume=0.4)),
    "record": (0.12, dict(source=pluck(146.8, 0.15, 5), jacks="loud", volume=0.6)),
    "full": (0.12, dict(source=pluck(82.4, 0.5, 5), jacks="loud", volume=1.0)),
    "quiet": (0.08, dict(source=pluck(440.0, 0.01, 5), jacks="loud", volume=0.5)),
}

if __name__ == "__main__":
    create("fenda_campea", CASES, build, MODELS, MODELS)
