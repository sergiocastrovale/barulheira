"""Creates the SPICE reference that the Campainha circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, opamp, pluck

# Maestro RM-1A Ring Modulator, the maker's drawing. Its multiplier is an MC1495, here with all the transistors that Motorola
# shows in the data sheet. Trimmers as the maker's own instructions set them. See docs/pedals/campainha.md.
# VCARRIER and VSIGNAL are the trimmers TR4 and TR3, set for silence.
# Left out: C6, a coupling capacitor that passes everything above 0.1 Hz, and the resistors that only balance the input
# currents of the op amps (R5, R10, R42).
NETLIST = """Campainha
VCC vp 0 15
VEE vn 0 -15
VCC2 vp2 0 12
VEE2 vn2 0 -12
{source}
* a Stratocaster pickup with its cable and pots
RG1 in g01 5.8k
LG g01 g02 2.2
CG in g02 470p
RG2 in g02 125k
* preamp
C1 g02 a1 .33u
RVOL1 a1 a2 {volume_top}
RVOL2 a2 0 {volume_bottom}
R1 a2 a3 10k
C2 a3 0 200p
XA1 a3 a4 a vp vn OPA
R2 a4 a5 1k
C3 a5 0 20u
R3 a4 a 47k
* the squelch: both halves of the wave open the gate
R4 a b1 10k
XA2 0 b1 b2 vp vn OPA
D1 b2 b1 D914
R6 b1 b3 10k
D2 b3 b2 D914
R8 b3 b4 5.1k
R7 a b4 10k
XA3 0 b4 b5 vp vn OPA
R11 b4 b5 100k
R9 b4 b6 100k
RTR1A vn b6 {squelch_top}
RTR1B b6 0 {squelch_bottom}
D3 b5 b7 D914
R12 b7 gate 1k
C4 gate 0 20u
R13 gate 0 10k
* oscillator
XA4 p m osc vp vn OPA
R43 p 0 270k
R41 osc m 4.7k
RTR5 m 0 1165
C8 osc w {farads}
R44 w p {pitch}
C10 p 0 {farads}
R45 p 0 {pitch}
D4 w z DZ
B4 z w I=1e-3*pow(max(V(z,w),0)/2.15,7)
D5 0 z DZ
B5 z 0 I=1e-3*pow(max(V(z,0),0)/2.15,7)
R46 osc 0 14.7k
.ic v(p)={start_p} v(w)={start_w}
* multiplier
R40 a y 18k
R39 y 0 47k
R38 osc x 47k
R37 x 0 47k
VCARRIER null1 0 {null}
VSIGNAL null2 0 -43.587m
XM p1 p2 bias y p5 p6 vn2 null1 x p10 p11 null2 bias p14 M1495
RY p5 p6 10k
RX p10 p11 10k
R48 bias 0 4.7k
R24 vp2 p1 3.3k
R25 vp2 p14 3.3k
R26 vp2 p2 3.3k
C5 p2 c1 20u
R28 c1 0 47k
R27 c1 c2 47k
R21 c2 0 2.7meg
BT1 c2 0 I=0.42e-3*({open}*{open}-V(rest)*V(rest))
BREST rest 0 V=0.155*ln(1+exp((4.75-V(gate))/0.155))
XA5 c2 c3 b vp vn OPA
R20 c3 0 1k
R19 c3 b 47k
* output
R14 a n1 47k
R15 n1 out 47k
R18 b n2 47k
R17 n2 out 47k
R16 out 0 47k
RMOD1 n1 0 {modulation}
RMOD2 n2 0 {less}
RLOAD out 0 1meg
{models}
.subckt M1495 p1 p2 p3 p4 p5 p6 p7 p8 p9 p10 p11 p12 p13 p14
QD1 p1 p1 da N
QD2 p1 p1 db N
Q1A da p4 e1 N
Q1B da e1 p5 N
RE1 e1 p5 4k
Q2A db p8 e2 N
Q2B db e2 p6 N
RE2 e2 p6 4k
Q5 p14 db ca N
Q6 p2 da ca N
Q7 p14 da cb N
Q8 p2 db cb N
Q3A ca p9 e3 N
Q3B ca e3 p10 N
RE3 e3 p10 4k
Q4A cb p12 e4 N
Q4B cb e4 p11 N
RE4 e4 p11 4k
QS1 p5 p3 s1 N
RS1 s1 p7 500
QS2 p6 p3 s2 N
RS2 s2 p7 500
QS3 p3 p3 s3 N
RS3 s3 p7 500
QS4 p10 p13 s4 N
RS4 s4 p7 500
QS5 p11 p13 s5 N
RS5 s5 p7 500
QS6 p13 p13 s6 N
RS6 s6 p7 500
.ends
"""

DEVICES = """.model D914 D(IS=2.52n N=1.752 {diode})
.model DZ D(IS=1e-14 {zener})
.model N NPN(IS=1e-15 BF=100 BR=2 {transistor})"""
SIMPLE = opamp("OPA", 1e6, 1e9, 1.71) + "\n" + DEVICES.format(diode="", zener="", transistor="")
FULL = opamp("OPA", 1e6, 0.5e6, 1.71) + "\n" + DEVICES.format(diode="RS=0.568 CJO=4p M=0.4 TT=20n", zener="CJO=300p", transistor="VAF=100 RB=100 RE=1 CJE=1p CJC=0.7p TF=0.4n")


def build(models, source, volume, pitch, modulation, high, squelch=0.24, null=0.0):
    volume = 50e3 * audio_taper(volume)
    return NETLIST.format(source=source, models=models, volume_top=ohms(50e3 - volume), volume_bottom=ohms(volume), pitch=ohms(4.7e3 + 50e3 * audio_taper(1 - pitch)),
                          farads="0.015u" if high else "0.165u", modulation=ohms(50e3 * (1 - modulation)), less=ohms(50e3 * modulation),
                          squelch_top=ohms(5e3 * (1 - squelch)), squelch_bottom=ohms(5e3 * squelch), null=null - 24.141e-3, start_p=0.0, start_w=2.4,
                          open="0.155*ln(1+exp((4.75-V(gate)+V(c2))/0.155))")


CASES = {
    "bell": (0.12, dict(source=pluck(440.0, 0.20, 5), volume=0.5, pitch=0.35, modulation=1.0, high=True)),
    "half": (0.25, dict(source=pluck(146.8, 0.20, 5), volume=0.45, pitch=0.7, modulation=0.5, high=False)),
    "shake": (0.25, dict(source=pluck(220.0, 0.15, 5), volume=0.5, pitch=0.0, modulation=1.0, high=False)),
    "loud": (0.12, dict(source=pluck(196.0, 0.30, 5), volume=1.0, pitch=0.2, modulation=0.8, high=True)),
    "short": (0.40, dict(source=pluck(329.6, 0.25, 16), volume=0.45, pitch=0.1, modulation=1.0, high=True, squelch=0.2)),
    "leak": (0.20, dict(source=pluck(110.0, 0.05, 5), volume=0.6, pitch=0.6, modulation=1.0, high=False, squelch=0.3, null=0.03)),
}

if __name__ == "__main__":
    create("campainha", CASES, build, SIMPLE, FULL)
