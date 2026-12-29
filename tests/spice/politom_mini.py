"""Creates the SPICE reference that the Politom Mini circuit model is tested against. See reference.py."""

from reference import audio_taper, create, opamp, pluck
from tubeamp import split

# Polytone Mini-Brute II: factory drawing of the preamp for "Mini-Brutes I-IV" and that of the power amplifier PA378B, part by part.
# The photo resistors that switch are plain resistors here. Reverb is at zero. docs/amps/politom_mini.md tells where the values come
# from that are not on the drawings.
PREAMP = """VCC cc 0 15
VEE ee 0 -15
R1 in a {input}
RLO a 0 {divider}
C1 a p1 4700p
C2 p1 0 10p
R3 p1 0 680k
XU1B p1 n1 o1 cc ee CHIP
C4 n1 o1 33p
R4 n1 o1 100k
R5 n1 0 47k
C5 n1 s1 0.01u
R6 s1 s2 10k
R7 s2 0 1meg
C6 o1 t 1u
R8 t s3 47k
RSD s3 s2 {dark}
RSB s2 0 {brite}
R9 t b1 10k
RB1 b1 bw {bass_top}
RB2 bw b2 {bass_bottom}
C7 b1 bw 0.039u
C8 bw b2 0.039u
R11 b2 q 10k
R14 bw n2 10k
R10 t m1 4.7k
RM1 m1 mw {middle_top}
RM2 mw m2 {middle_bottom}
C9 m1 m2 0.01u
R12 m2 q 4.7k
C10 mw m3 0.01u
R13 m3 n2 4.7k
RT1 t tw {treble_top}
RT2 tw q {treble_bottom}
C13 tw t3 4700p
R15 t3 n2 10k
C34 n2 q 33p
XU1A 0 n2 q cc ee CHIP
C3 q v1 1u
RV1 v1 vw {volume_top}
RV2 vw 0 {volume_bottom}
RP4 vw cl {clean}
R16 cl bus 10k
R22 cl 0 10k
* distortion
RP1 q d0 {dirty}
R36 d0 d1 1k
C24 d1 d2 0.01u
R37 d2 0 470k
XU4 d2 d3 d4 cc ee DRIVEN
R38 d3 d5 4.7k
R69 d5 d4 {drive}
D11 d4 e1 D4002
D12 e1 e2 D4002
D13 e2 d3 D4002
C25 d3 d4 0.001u
R39 d3 0 1.5k
C26 d4 d6 0.01u
R41 d4 d6 22k
R42 d6 0 680
R43 d6 d7 22k
XU5B 0 d7 d8 cc ee CHIP
R40 d7 d8 82k
C29 d7 d8 0.001u
C30 d8 d9 1u
RP2 d9 g1 {dirty}
RG1 g1 gw {gain_top}
RG2 gw 0 {gain_bottom}
R17 gw bus 10k
R23 gw 0 10k
* sum
R25 bus rv 12k
RRV rv 0 1
XU3A 0 bus o3 cc ee CHIP
C15 bus o3 68p
R18 bus o3 100k
C16 o3 ln 1u
R20 ln 0 100k
R21 ln send 47
"""

POWER = """RA1 send i1 1k
CA1 i1 0 3300p
CA2 i1 i2 10u
RA2 i2 0 15k
Q1 c1 i2 e1x N5210
Q1A vp fb e1x N5210
RA3 vp c1 470
RA4 e1x e2x 4.7k
RA5 e2x vn 4.7k
CA5 e2x 0 1u
Q2 c2 c1 vp MJE172
RA7 c1 c7 100
CA7 c7 c2 100p
CA8 fb c2 100p
RA8 fb out 10k
CA6 fb m 50u
RA6 m 0 470
RA9 m sense 470
CA9 out x 50u
RA10 x vn 470
RA12 x bn 2.2k
RA11 c2 bp 100
DA1 out bp D4004
DA2 bn out D4004
DA3 bp y D4004
DA4 y bn D4004
RA13 y bn {trim}
Q3 c3 bp o1x MJE182
Q5 o1x c3 vp MJ4502
RA15 vp c3 100
Q4 c4 bn o2x MJE172
Q6 o2x c4 vn MJ802
RA16 c4 vn 100
RA17 o1x out 0.075
RA18 out o2x 0.075
RA19 out z 3.3
CA12 z 0 0.1u
RA20 foot 0 0.15
RA22 foot sense 220
RA23 sense 0 220
VP sp 0 {volts}
RVP sp vp {ohms}
CA10 vp 0 4000u
VN sn 0 -{volts}
RVN sn vn {ohms}
CA11 vn 0 4000u"""

# Resistance, two coils, the loss in the magnet, then the resonance of the cone.
LOAD = """RSP1 out l1 {r}
LSP1 l1 l2 {l}
LSP2 l2 l3 {l2}
RSP2 l2 l3 {r2}
LSP3 l3 foot {lm}
CSP3 l3 foot {cm}
RSP3 l3 foot {rm}"""

MODELS = """.model D4002 D(IS=1.4e-8 N=1.8 RS=0.05 CJO=30p TT=2u)
.model D4004 D(IS=1.4e-8 N=1.8 RS=0.05 CJO=30p)
.model N5210 NPN(IS=5e-15 BF=400 VAF=100 CJC=3p CJE=8p TF=0.5n)
.model MJE172 PNP(IS=2e-13 BF=100 VAF=100 CJC=40p CJE=120p TF=1.5n)
.model MJE182 NPN(IS=2e-13 BF=100 VAF=100 CJC=25p CJE=120p TF=1.5n)
.model MJ802 NPN(IS=5e-12 BF=60 VAF=100 CJC=400p CJE=2n TF=60n)
.model MJ4502 PNP(IS=5e-12 BF=60 VAF=100 CJC=500p CJE=2n TF=60n)
""" + opamp("CHIP", 3e6, 1.7e6, 1.5) + "\n" + opamp("DRIVEN", 3e6, 13e6, 6.2)

# The TL071 has 3.3k in both its supplies, which take some 4.7 V of them.
SPEAKER = (8.0, 6.45, 0.2e-3, 0.45e-3, 12.5, 120.0, 42.5, 6.0)      # the 4x12 V30, as if it had 8 ohms
SUPPLY, TRIM = (34, 2.0), 45
ON, OFF = "300", "1e8"                                              # the photo resistors with and without light


def load(speaker):
    from math import pi
    _, r, l, l2, r2, hz, rm, q = speaker
    lm = rm / (2 * pi * hz * q)
    return LOAD.format(r=r, l=l, l2=l2, r2=r2, lm=lm, cm=1 / ((2 * pi * hz) ** 2 * lm), rm=rm)


def build(models, source, volume=0.5, bass=0.5, middle=0.5, treble=0.5, drive=0.5, gain=0.5, voice=1, distortion=False, high=True, resistor=None):
    pots = {}
    for name, total, share in (("volume", 10e3, audio_taper(volume)), ("gain", 10e3, audio_taper(gain)), ("bass", 100e3, bass), ("middle", 100e3, middle), ("treble", 100e3, treble)):
        pots[name + "_top"], pots[name + "_bottom"] = split(total, share)
    knobs = dict(drive=max(1e6 * audio_taper(drive), 1), dark="1" if voice == 0 else OFF, brite="1" if voice == 2 else OFF, dirty=ON if distortion else OFF, clean=OFF if distortion else ON,
                 input="165k" if high else "330k", divider=OFF if high else "330k")
    return "\n".join(("Politom Mini", source, PREAMP.format(**pots, **knobs), POWER.format(volts=SUPPLY[0], ohms=SUPPLY[1], trim=TRIM),
                      load(SPEAKER) if resistor is None else f"RL out foot {resistor}", models))


CASES = {
    "clean": (0.12, dict(source=pluck(196.0, 0.1, 5), volume=0.45, bass=0.6, treble=0.4)),
    "brite": (0.12, dict(source=pluck(110.0, 0.1, 5), volume=0.4, bass=0.4, middle=0.7, treble=0.7, voice=2)),
    "dirty": (0.12, dict(source=pluck(146.8, 0.1, 5), drive=0.6, gain=0.4, middle=0.6, distortion=True)),
    "full": (0.12, dict(source=pluck(82.4, 0.2, 5), volume=1.0, bass=1.0, middle=1.0, treble=1.0, voice=0)),
}

if __name__ == "__main__":
    create("politom_mini", CASES, build, MODELS, MODELS)
