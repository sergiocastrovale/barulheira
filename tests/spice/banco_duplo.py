"""Creates the SPICE reference that the Banco Duplo circuit model is tested against. See reference.py."""

from reference import audio_taper, create, ohms, pluck
from tubeamp import ECC83, output, pentode, rectifier, split

# Mesa/Boogie Dual Rectifier Solo Head with two channels, drawing of May 1993. The whole amp at once, with both channels, every light
# dependent resistor and real windings. The plugin calculates one channel, and cuts the amp in front of V2A, V2B, V3A, V5 and the power
# tubes. docs/amps/banco_duplo.md tells where the values come from that are not on the drawing.
NETLIST = """RIN in g1 1k
R211 g1 0 1meg
X1A p1 g1 k1 ECC83
R221 he p1 220k
R291 k1 0 1.8k
C31 k1 f1 1u
R271 f1 0 47k
RL3a f1 0 {ldr3}
C21 p1 s 0.02u
R321 s 0 2.2meg
C9 s q 2n
R110 s q 680k
RL4 q t {ldr3}
C10 s t 82p
R322 s t 2.2meg
RL1 t rt {red}
RL2 t ot {orange}
CG1 rt rw 1n
RP1a rt rw {red_gain_top}
RP1b rw 0 {red_gain_bottom}
CG2 ot ow 1n
RP2a ot ow {orange_gain_top}
RP2b ow 0 {orange_gain_bottom}
RL5 rw m {red}
RL6 ow m {orange}
R241 m g2a 470k
C12 g2a 0 20p
X2A p2a g2a k2a ECC83
R201 hd p2a 100k
R292 k2a 0 1.8k
C32 k2a f2 1u
R272 f2 0 47k
RL3b f2 0 {ldr3}
C22 p2a o1 0.02u
R242 o1 g2b 470k
R212 g2b 0 1meg
X2B p2b g2b k2b ECC83
R202 hd p2b 100k
C6 hd p2b 1n
R103 k2b 0 39k
C27 p2b o2 0.02u
R106 o2 0 330k
R225 o2 g3a 220k
X3A p3a g3a k3a ECC83
R224 hc p3a 220k
R293 k3a 0 1.8k
C33 k3a f3 1u
R277 f3 0 47k
RL10 f3 0 {ldr3}
X3B hc p3a k3b ECC83
R203 k3b 0 100k
RL8 k3b rh {red}
RL9 k3b oh {orange}
R215 rh oh 1meg
C4 rh r1 680p
RT1a r1 r2 {red_treble_top}
RT1b r2 r3 {red_treble_bottom}
R273 rh r4 47k
C23 r4 r3 0.02u
C24 r4 r6 0.02u
RB1 r3 r5 {red_bass}
RM1a r5 r6 {red_mid_top}
RM1b r6 0 {red_mid_bottom}
R254 r2 r7 22k
C8 r7 r8 3n
RPR1 r8 0 {red_presence}
RV1a r2 r9 {red_master_top}
RV1b r9 0 {red_master_bottom}
RL14 r9 j {red}
C5 oh a1 500p
RT2a a1 a2 {orange_treble_top}
RT2b a2 a3 {orange_treble_bottom}
R274 oh a4 47k
C25 a4 a3 0.02u
C26 a4 a6 0.02u
RB2 a3 a5 {orange_bass}
RM2a a5 a6 {orange_mid_top}
RM2b a6 0 {orange_mid_bottom}
R253 a2 a7 22k
C7 a7 a8 3n
RL7 a8 0 {ldr7}
R354 a8 0 10k
R263 a2 ab 82k
C10b a2 ab 82p
RL16 ab a9 {ldr16}
RV2a a2 a9 {orange_master_top}
RV2b a9 0 {orange_master_bottom}
RL15 a9 j {orange}
C28 j g5 0.02u
R214 g5 tl 1meg
X5B p5 g5 k5 ECC83
X5A p5a g5a k5 ECC83
R281 hc p5 82k
C1 hc p5 120p
R104 hc p5a 90k
C2 hc p5a 120p
C3 p5 p5a 75p
R341 k5 tl 470
R353 tl ft 10k
R213 tl g5a 1meg
C40 g5a ft 0.1u
R372 ft 0 4.7k
C41 fb fc 0.1u
R275 fc fd 47k
R276 fc fe 47k
RL20 fe fd {ldr16}
RL19 fd ft {ldr19}
C52 ft pw 0.1u
RPR2 pw 0 {orange_presence}
C31b p5 u 0.047u
C32b p5a lo 0.047u
R223 u bias 220k
R222 lo bias 220k
Vbias bias 0 -51
RG1 u gu 750
RG2 lo gl 750
RS1 hb su 500
RS2 hb sl 500
X6 au gu su 0 6L6GCX2
X8 al gl sl 0 6L6GCX2
CA ht 0 110u
RA ht 0 300k
LCH ht hx 5
RCH hx hb 360
C64 hb 0 30u
R502 hb hc 2.7k
C63 hc 0 30u
RV4 hc 0 136k
R261 hc hd 15k
C62 hd 0 30u
R252 hc he 22k
C61 he 0 30u
"""
MODELS = "\n".join((ECC83, pentode("6L6GC", 2)))
TRANSFORMER = (2000, 10.41, 9.36e-3, 37.5, 0.320, 16, 2e-9, 8)
SPEAKER = (16, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0)
LIT, DARK = "250", "50meg"
KNOBS = dict(gain=0.5, treble=0.5, mid=0.5, bass=0.5, presence=0.5, master=0.5)


def build(models, source, use_red, mode, orange={}, red={}, silicon=False):
    lights = {name: LIT if on else DARK for name, on in dict(red=use_red, orange=not use_red, ldr3=mode != "clean", ldr7=mode != "modern",
                                                             ldr16=mode == "clean", ldr19=mode != "modern").items()}
    pots = {}
    for channel, knobs in (("orange", {**KNOBS, **orange}), ("red", {**KNOBS, **red})):
        for name, total, share in (("gain", 250e3, audio_taper(knobs["gain"])), ("treble", 250e3, knobs["treble"]), ("mid", 25e3, knobs["mid"]),
                                   ("master", 1e6, audio_taper(knobs["master"]))):
            pots[f"{channel}_{name}_top"], pots[f"{channel}_{name}_bottom"] = split(total, share)
        pots[channel + "_bass"] = ohms(1e6 * audio_taper(knobs["bass"]))
        pots[channel + "_presence"] = ohms(25e3 * (knobs["presence"] if channel == "red" else 1 - knobs["presence"]))

    return "\n".join(("Banco Duplo", source, NETLIST.format(**lights, **pots), rectifier("ht", 350, 40, 2.5 if silicon else 75),
                      output(*TRANSFORMER, SPEAKER), models))


CASES = {
    "clean": (0.10, dict(source=pluck(196.0, 0.05, 6), use_red=False, mode="clean", orange=dict(gain=0.6, master=0.4))),
    "vintage": (0.12, dict(source=pluck(110.0, 0.2, 5), use_red=False, mode="vintage", orange=dict(gain=0.7, treble=0.6, mid=0.7, bass=0.4, presence=0.8, master=0.6))),
    "modern": (0.10, dict(source=pluck(82.4, 0.1, 6), use_red=True, mode="modern", red=dict(gain=0.6, mid=0.3, master=0.4), silicon=True)),
    "full": (0.12, dict(source=pluck(110.0, 0.3, 5), use_red=True, mode="vintage", red=dict(gain=1.0, treble=0.7, mid=0.8, bass=0.6, presence=0.9, master=1.0))),
}

if __name__ == "__main__":
    create("banco_duplo", CASES, build, MODELS, MODELS)
