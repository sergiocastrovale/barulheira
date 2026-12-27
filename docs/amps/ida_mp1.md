# Ida MP-1

<img src="images/ida_mp1.webp" alt="Ida MP-1" width="720">

Rack preamp after the ADA MP-1, with a 90 watt power amp after the Mesa/Boogie 2:90. Origins are explained in the [index](../README.md).

## How to use it

The sound of many racks of the late eighties: tight lows, a lot of gain, and an equalizer that reaches far.

- **Place:** after overdrives and fuzz, before delay and reverb.
- **Voicing:** Dist cuts lows and highs in front of the tubes and gives them full gain. Clean leaves both, with little gain. With both Overdrives up it distorts too, in a rounder way.
- **Overdrive 1:** what reaches the first tubes. **Overdrive 2:** what reaches the last two.
- **Master and Output:** how loud it is. Below the power amp's limit they sound alike.
- **Bass, Mid, Treble, Presence:** 0 dB in the middle. They sit behind all the gain, so they change the tone and not the distortion.
- **Power Amp Presence:** treble of the power amp.

These are programs that ADA stored in the unit, in the numbers of its display [3]:

| Program | Voicing | Overdrive 1, 2 | Master | Bass, Mid, Treble, Presence |
|---|---|---|---|---|
| 1, "Marshall", our default | Dist | 5.0, 5.0 | 6.0 | 6, 4, 4, 12 dB |
| 4, Edge Rhythm | Clean | 4.6, 4.4 | 7.5 | 0, 0, 4, 4 dB |
| 7, Clean & Warm | Clean | 3.0, 3.0 | 9.5 | 6, 4, 2, 12 dB |
| 17, Tubular Metal | Dist | 10.0, 3.6 | 7.5 | 2, 12, 2, 2 dB |
| 23, Dry Lead | Dist | 7.0, 5.5 | 5.5 | 4, 4, 9, 8 dB |

## 1. Exact model

| | |
|---|---|
| Maker and model | ADA Signal Processors, Oakland, California, MP-1, rack preamp with 128 programs |
| Version | The drawings of 1987, revision A |
| Tubes | Two ECC83 |
| Power amp | Not part of the MP-1. Ours is one side of a Mesa/Boogie 2:90, the same as in [Banco Quádruplo](banco_quadruplo.md) |
| Looks | Our own. We found no photo that we could follow. The real one is a rack unit with buttons and a display instead of knobs. The names of the controls and their order are those of the manual [3] |

## 2. Published specs

| | |
|---|---|
| Bass, Treble | 16 dB up and down, in steps of 2 dB [3] |
| Mid, Presence | 12 dB up and down, in steps of 2 dB [3] |
| Input | 1 MΩ [3] |
| Factory alignment | 0.6 V peak to peak at 2 kHz gives 15 V behind the first op amp with Overdrive 1 at 10. In the clean voicing the tubes give less than 10 V with Overdrive 2 at 0, and a square wave of at least 20 V with it at 10 [2] |

## 3. Circuit

From ADA's own drawings [1].

| Part | Value | Function | In our model |
|---|---|---|---|
| Q6, Q7 | | Input buffer | left out, it changes nothing you can hear |
| U5, R83, U4, R74, T2, C32 | optocoupler, 1 MΩ, op amp, 20 kΩ, 20 kΩ trimmer, 270 pF | Overdrive 1 | yes, trimmer in its middle |
| D9, D10, D44 to D46, R84 | 8.2 V Zener in a bridge, 2.2 kΩ | Limiter | yes, 9.4 V |
| C31, R69, R70, R73, C29, Q5 | 33 nF, 2.2 kΩ twice, 100 kΩ, 33 nF | Cut lows and highs in the Dist voicing | yes |
| V1a, R6, R25, C15, R24 | ECC83, 100 kΩ, 16 kΩ, 10 nF, 4.7 kΩ | First tube | yes |
| C16, C12, Q3, Q4 | 33 µF twice | Full gain in the Dist voicing | yes, fading within 30 ms |
| C10, C11, R20, R21 | 6.8 nF, 100 pF, 750 kΩ, 270 kΩ | Way to the second tube | yes |
| V1b, R5, R22, C14 | ECC83, 100 kΩ, 16 kΩ, 2.7 nF | Second tube | yes |
| R26, C13 | 3.9 kΩ to -15 V, 33 µF | Both cathodes | yes |
| C9, R19, R18, R43, U3 | 6.8 nF, 510 kΩ, 1 MΩ twice, optocoupler | Overdrive 2 | yes |
| V2a, V2b, R2, R3, R15, R16, C6, C7 | ECC83, 100 kΩ, 1.1 kΩ, 33 µF | Third and fourth tube | yes |
| C3, C4, R13, R14, C5, R17 | 6.8 nF, 100 pF, 750 kΩ, 270 kΩ, 15 nF, 430 kΩ | Between and behind them | yes |
| R1, R4, C2, C8 | 10 kΩ, 10 µF, one pair for each tube | Supply | yes |
| U13, R256 | electronic attenuator, 10 kΩ | Master | yes |
| U17, U18, U13 | Four filters and two op amps | Equalizer | yes |
| U7, U8 | NE572 and diodes | Third voicing, without tubes | left out |
| U21 to U25 | MN3007 | Chorus | left out |

## 4. Controls

| Control | Real part | Range |
|---|---|---|
| Overdrive 1 | optocoupler | 40 dB up to a gain of 25, equal steps in dB |
| Overdrive 2 | optocoupler to ground | 500 Ω to 1 MΩ, equal steps in dB |
| Master | TC9176 | 40 dB, equal steps, silent at 0 |
| Bass, Treble | TC9170 | ±16 dB |
| Mid, Presence | TC9170 | ±12 dB. The parts allow 11.5 dB for Mid |
| Voicing | Three transistors | Dist, Clean |
| Output | 50 kΩ | |
| Power Amp Presence | 250 kΩ | |

Level from input to speaker in dB, quiet signal, with the 4x12 V30. Overdrives at 3, equalizer flat unless named:

| Setting | 50 Hz | 100 Hz | 200 Hz | 400 Hz | 800 Hz | 1.6 kHz | 3.2 kHz | 6.4 kHz |
|---|---|---|---|---|---|---|---|---|
| Clean, flat | -61.4 | -34.5 | -32.3 | -37.1 | -37.9 | -30.5 | -27.1 | -43.8 |
| Dist, flat | -51.9 | -20.6 | -13.3 | -13.5 | -12.0 | -6.2 | -7.8 | -34.0 |
| Bass +16 | -45.5 | -18.9 | -17.8 | -25.2 | -30.0 | -26.7 | -25.7 | -43.4 |
| Mid +12 | -60.6 | -32.0 | -26.2 | -26.6 | -27.5 | -24.7 | -24.8 | -43.1 |
| Treble +16 | -61.3 | -34.1 | -30.9 | -32.9 | -29.0 | -16.2 | -11.9 | -33.8 |
| Presence +12 | -61.4 | -34.4 | -31.9 | -35.6 | -33.7 | -22.5 | -16.0 | -31.8 |

## 5. How our code models it

The preamp is cut behind the first op amp, in front of the third tube and behind the fourth. The first and the last cut are at places that nothing behind them can influence, so they change nothing. Both halves of each ECC83 are solved together.

| Value | | Source |
|---|---|---|
| Supply of the tubes | 238 V | worked out from R9, R33 and R34: 240 kΩ against 15.1 kΩ to -15 V. It fits the 250 V capacitors |
| Overdrive 1 at 10, Overdrive 2 at both ends | | ADA's alignment |
| How far Overdrive 1 and Master reach down | 40 dB each | ours |
| Load of the Master chip | 50 kΩ | ours, gives the 20 V of the alignment |
| Transistors of the voicing | 100 Ω, 10 MΩ | ours |
| ECC83 | See [Marechal 800-2203](marechal_800_2203.md) | see there |
| Power amp | See [Banco Quádruplo](banco_quadruplo.md) | see there |

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "IdaMP1", "IdaMP1 circuit" and "IdaMP1 cost". References from `tests/spice/ida_mp1.py`, where ngspice solves preamp and power amp at once, plucked notes.

| Case | Note, peak voltage | Settings: Overdrive 1, 2, Master, then Bass, Mid, Treble, Presence | Difference to SPICE |
|---|---|---|---|
| clean | 196 Hz, 50 mV | Clean: 5, 3, 7, then 6, 0, 4, 0 dB | -36.0 dB |
| crunch | 196 Hz, 50 mV | Dist: 5, 4, 6, then 0, -8, 0, 6 dB | -28.5 dB |
| lead | 110 Hz, 0.1 V | Dist: 8, 7, 6, then 8, -6, 4, 4 dB | -33.9 dB |
| full | 110 Hz, 0.2 V | Dist: 10, 10, 10, then 16, 12, -10, 12 dB | -20.5 dB |

| Check | Limit | Measured |
|---|---|---|
| Power at 1 kHz, below 12 % distortion | 70 to 135 W | 112 W |
| Power at most | below 220 W | 152 W |
| Unwanted sound, Dist with every knob at 100 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, every rate, without a cabinet | -65 / -48 / -42 dB | -69.7 / -51.0 / -44.2 dB at worst |
| Click when the voicing is switched | -70 dB | -77.4 dB |
| CPU, stereo at 48 kHz, without a cabinet | 25 % of one core | 11 % on Linux with AVX2 |
| Calm with every cabinet, 1152 combinations of settings, notes and rates | | passes |
| Also | silence, stereo against mono, block sizes, damaged input, no memory allocation, every knob does what its name says | passes |

## 7. Caveats

- Nobody has compared it with a real one, and nobody has judged it by ear yet.
- The third voicing, which has no tubes, and the chorus are left out.
- Later units have other values in places. Players also speak of a fixed cut near 7 kHz in the Dist voicing, which is not on the drawings of 1987. Ours does not have it.
- How the numbers on the display become resistance is only known at the ends of the ranges.
- A few digits on the scans are hard to read. R34 could be something else than 5.1 kΩ, which would change the supply voltage.
- The real unit changes in steps. Ours moves smoothly.

## 8. Sources

1. ADA Signal Processors, drawings C470, C471 and B472 of 1987, in an archive of the MP-1 mailing list: https://www.kylheku.com/mp1-files/mp1-schematics/
2. ADA, "MP-1 alignment", in the same archive
3. ADA, owner's manual of the MP-1, with the factory programs
4. Power amp: see [Banco Quádruplo](banco_quadruplo.md)
5. Tubes: see [Marechal 800-2203](marechal_800_2203.md)
