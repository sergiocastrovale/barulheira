# Turbina

<img src="images/turbina.webp" alt="Turbina" height="360">

Flanger after the MXR M152 Micro Flanger. Origins are explained in the [index](../README.md).

## How to use it

Use it for slow jet-like sweeps, a gentle shimmer on clean chords, or a fast warble.

- **Place:** after distortion, where there are many overtones to sweep through. In front of distortion the effect is rougher and less clear.
- **Rate:** slow for sweeps you can follow, fast for a warble.
- **Regen:** low is a soft swirl, high is metallic and ringing.

| To get | Rate | Regen | Factory preset |
|---|---|---|---|
| Slow jet | 25% | 65% | Slow Turbine |
| Gentle movement on clean chords | 20% | 20% | |
| Warble | 80% | 15% | |

## 1. Exact model

| | |
|---|---|
| Maker and model | MXR Innovations, M152 Micro Flanger |
| Version | The original of about 1981. Not the reissue sold by Dunlop today |
| Circuit we follow | MXR's factory drawing C 152-4001, drawn in March 1981, with revisions 102 (June 1981), 103 (August 1981), 104 (November 1981) and 105 (January 1982) |
| Delay chip | Reticon SAD512D |
| Why this one | It is the maker's own document. No schematic of the reissue is public, so what its circuit shares with the original is unknown. The manual of the reissue is used for the ranges only |
| Looks | Drawn after photos of two original units, not the reissue: one from about 1982 [3], and one that its shop dates to the 1980s [6] |

Some original units are said to carry a Reticon R5106 instead of the SAD512D (others [3]). The scan has handwritten notes "ECG-199" and "ECG-159"; these are replacement transistors noted by a repairer, not original parts.

## 2. Published specs

All from the manual of the reissue [2], unless marked.

| Item | Value |
|---|---|
| Knobs | Rate, Regeneration |
| Sweep rate | 0.2 to 5.5 Hz |
| Delay | printed as "3.9 µs to 4 ms". We read the short end as 0.39 ms, see section 7 |
| Input impedance | 1 MΩ |
| Output impedance | 1 kΩ |
| Highest input | -2 dBV at 500 Hz |
| Highest output | +8 dBV (one shop lists +5 dBV) |
| Noise | -88 dBV, A-weighted |
| Bypass | true hardwire bypass |
| Supply | 9 V, 7 mA |

## 3. Circuit

Signal path: input amplifier with treble boost, level shift, low-pass filter, delay chip, low-pass filter, mixer with treble cut. The output feeds back to the input amplifier through Regeneration. A slow triangle oscillator moves the clock of the delay chip.

### Parts (all values: schematic)

**Input and bias**

| Part | Value | Function |
|---|---|---|
| R1 | 10 kΩ | Input series |
| C1 | 0.05 µF | Input coupling |
| R2 | 1 MΩ | Bias |
| R3, R4, R5 | 510 kΩ, 250 kΩ trimmer, 270 kΩ | Bias voltage for the delay chip, adjustable |
| C2 | 0.33 µF | Filters it |
| U1A | ½ TL062 | Input amplifier |
| R6, C3 | 15 kΩ, 150 pF | Feedback |
| R7, C4 | 1.5 kΩ, 0.01 µF | Leg to ground: treble boost |
| CR1 to CR3, R11 | three 1N914 in series, 20 kΩ | Shift the resting voltage down for the delay chip |

**Filters and delay chip**

| Part | Value | Function |
|---|---|---|
| R12, C5 | 15 kΩ, 820 pF | Filter 1, first pole |
| R13, R14, C6, C7, Q1, R15 | 47 kΩ, 47 kΩ, 820 pF, 82 pF, ZTX109C, 47 kΩ | Filter 1, two more poles |
| R16 | 200 kΩ | Bias into the chip |
| A3 | SAD512D, 512 stages | Delay. Both outputs joined |
| R18 | 47 kΩ | Load of the outputs |
| R17, C8 | 15 kΩ, 820 pF | Filter 2, first pole |
| R19, R20, C9, C10, Q2, R21 | 47 kΩ, 47 kΩ, 820 pF, 82 pF, ZTX109C, 47 kΩ | Filter 2, two more poles |

**Mixer, output and regeneration**

| Part | Value | Function |
|---|---|---|
| U1B | ½ TL062 | Inverting mixer |
| R10 | 150 kΩ | Dry signal in |
| C11, R22 | 0.05 µF, 150 kΩ | Delayed signal in |
| R24 | 150 kΩ | Feedback |
| C12, R23 | 0.001 µF, 15 kΩ | Treble cut |
| C13 | 20 pF | Stability |
| C14, R25, R26 | 0.33 µF, 47 kΩ, 470 Ω | Output |
| C16 | 0.005 µF | Regeneration coupling, thins out the lows |
| R9 | 500 kΩ | REGENERATION |
| R8 | 4.7 kΩ | Smallest regeneration resistance |

**Sweep and clock**

| Part | Value | Function |
|---|---|---|
| U4 | TL061 | Oscillator |
| R32 | 500 kΩ | RATE |
| R33 | 200 kΩ | Across RATE |
| R35 | 4.7 kΩ | Smallest rate resistance |
| C18 | 15 µF | Timing capacitor |
| R36, R37, R38 | 470 kΩ, 1 MΩ, 1 MΩ | Set the two switching voltages |
| R34, C19 | 1 kΩ, 10 µF | Supply filter |
| R30, R31, C17 | 1 MΩ, 150 kΩ, 0.01 µF | Bias around the oscillator |
| Q4, Q5 | ZTX109C | Turn the triangle into an exponential current |
| R39, R40, R41 | 1 MΩ, 22 kΩ, 1 MΩ | Scale it |
| C20 | 3.3 µF | Smooths the sweep |
| U2 | 4069 | Clock oscillator |
| C15, R29, R27, R28, Q3 | 50 pF, 1 kΩ, 30 kΩ, 10 kΩ, 2N4126 | Clock timing |
| C21, CR4, DS1, R42 | 0.1 µF, 1N270, LED, 2.2 kΩ | Supply and light |

### What the stages compute to (derived)

| Stage | Value |
|---|---|
| Treble boost of the input amplifier | from 965 Hz to 10.6 kHz, up to × 11 (20.8 dB) |
| Its upper limit R6, C3 | 71 kHz |
| Treble cut of the mixer | from 965 Hz to 10.6 kHz: the exact mirror of the boost |
| Its upper limit | 53 kHz |
| Each filter | one pole at 12.9 kHz, two poles at 13.1 kHz with Q 1.58 |
| Dry and delayed gain in the mixer | 1 each |
| Regeneration at full knob | about 0.9 around the loop above 1 kHz: strong ringing, no howl |
| Bias range at 9 V | 2.4 to 4.5 V |
| Smoothing of the sweep by C20 | 73 ms. At the fastest rates the sweep gets shallower, to roughly a third at 5.5 Hz |

Sweep rate, assuming the oscillator swings from 0.8 to 8.2 V:

| | Rate fully left | Rate fully right |
|---|---|---|
| Timing resistance | 148 kΩ | 4.7 kΩ |
| Period | 5.0 s | 0.16 s |
| Rate | 0.2 Hz | 6.2 Hz |

This agrees with the manual's 0.2 to 5.5 Hz, which supports the reading of R32, R33, R35 and C18.

Delay = 512 / clock frequency:

| Clock | Delay | Origin |
|---|---|---|
| 128 kHz | 4.0 ms | manual, its long end |
| 1.31 MHz | 0.39 ms | manual, corrected reading of its short end |
| 133 kHz | 3.85 ms | one unit measured on a forum [4] |
| 850 kHz | 0.60 ms | the same unit |

### Values that were in doubt

| Value | Problem | Decision |
|---|---|---|
| R7 | The print reads 1.5K or 15K | 1.5 kΩ. The boost then starts at 965 Hz and ends at 10.6 kHz, exactly like the cut made by C12, R23 and R24. With 15 kΩ nothing would match |
| Delay per clock | A chip with 512 stages holds 256 samples. That is 256 or 512 periods of the oscillator, depending on whether something divides it by two | 512 / clock. It fits the manual's 4 ms with the measured 133 kHz. The data sheet of the SAD512D could not be obtained |

## 4. Controls

| Control | Pot | Mapping | Origin |
|---|---|---|---|
| Rate | 500 kΩ | in parallel with 200 kΩ, plus 4.7 kΩ. More resistance is slower | schematic. Taper not marked: reverse audio is ours |
| Regeneration | 500 kΩ | in series with 4.7 kΩ and C16. Less resistance is more | schematic. Taper not marked: reverse audio is ours |

The original has no control for depth, delay or mix. The bias trimmer is internal and set for the least distortion.

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/turbina/TurbinaCircuit.h` | The circuit, part by part, and the sweep |
| `pedals/turbina/Turbina.cpp` | Knobs, defaults, layout |
| `core/dsp/BucketBrigade.h` | The delay chip |
| `core/CircuitStage.h`, `core/dsp/Netlist.h`, `core/dsp/Section.h` | Oversampling and the equations of the circuit |
| `render/pedals/turbina.json` | The looks, measured on the photos |

- Runs at about 192 kHz: 4× below 60 kHz, 2× at 88 and 96 kHz, 1× above.
- **Amplifiers and regeneration are one network**: U1A, the mixer U1B, the output and the path through C16 and REGENERATION. So the regeneration takes the clean signal back too, as in the drawing.
- **Filters** before and after the chip are solved part by part. The emitter followers Q1 and Q2 count as perfect.
- **Delay chip:** 256 samples. It takes them at the moments of its own clock and holds each one until the next, so aliasing, treble loss and pitch bend come out by themselves.
- **Sweep:** the oscillator with C17 and C18, and the two transistors with C20, are calculated 12,000 times per second. In between, the clock moves in a straight line.
- **Polarity:** the output is inverted, as in the circuit.
- **At rest:** the sweep always starts at the same point, so a project renders the same every time.

| Constant | Value | Origin |
|---|---|---|
| Bias of the chip | 4.4 V | ours, near the top of the trimmer's 2.4 to 4.5 V |
| TL062 | 1 MHz, output 0 to 9 V, bending 0.95 V before the limits | typical figure; limits ours |
| Clean range of the chip | bends towards 1.9 V, about 1 % distortion at the manual's highest input | ours, set so that the manual's -2 dBV stays clean |
| Gain of the chip | 1, no losses | ours |
| Oscillator output | 0.8 to 8.2 V | ours, typical for a TL061 at 9 V |
| Q4, Q5 | 8.4 µA at 0.56 V, gain 500 | ours, typical for a ZTX109C |
| Clock period | 80 pF × 5.1 V / current + 85 ns | fitted: C15 (50 pF) and 30 pF of stray capacitance, so that slow sweeps reach the manual's 0.39 and 4 ms |
| REGEN and RATE | 15 % at half a turn, reversed | ours |

Left out: R1 (10 kΩ in series with 1 MΩ), noise, the supply filter, the light.

### Differences in the looks

- Other names, in similar letters.
- The light stands in the middle, above the footswitch.
- Both knobs are of the kind that the unit from about 1982 has, and so is the light. The other unit has a replaced knob and no light.
- The box is as high as all our pedals, and the camera leans 12 degrees towards the player.

## 6. Checks

`tests/TimePedalTests.cpp`, groups "Turbina", "Turbina circuit" and "Turbina cost".

**Sweep, against ngspice** (`tests/spice/turbina_sweep.py`, which simulates the oscillator and both transistors):

| Rate knob | ngspice | Plugin |
|---|---|---|
| 0 % | 0.18 Hz, 0.388 to 4.08 ms | 0.18 Hz, 0.389 to 4.02 ms |
| 25 % | 0.26 Hz, 0.389 to 4.02 ms | 0.26 Hz, 0.391 to 3.96 ms |
| 50 % | 0.47 Hz, 0.393 to 3.85 ms | 0.47 Hz, 0.394 to 3.79 ms |
| 75 % | 1.15 Hz, 0.408 to 3.33 ms | 1.14 Hz, 0.409 to 3.29 ms |
| 100 % | 5.67 Hz, 0.622 to 1.71 ms | 5.65 Hz, 0.621 to 1.70 ms |

The manual says 0.2 to 5.5 Hz. The unit measured on the forum had a shortest delay of 0.60 ms, which is what we get at the fastest rate. That was not used to fit anything.

**Sound, against ngspice** (`tests/spice/turbina.py`). The clock stands still there, and the chip is an ideal delay. Plucked notes:

| Case | Note, peak voltage | Delay, Regen | Difference to SPICE | Test limit |
|---|---|---|---|---|
| guitar | 196 Hz, 0.15 V | 1.5 ms, 60 % | -45.6 dB | -42 |
| full | 110 Hz, 0.10 V | 0.7 ms, 100 % | -53.7 dB | -48 |
| hot | 330 Hz, 0.60 V | 3.5 ms, 50 % | -44.2 dB | -41 |
| quiet | 659 Hz, 4 mV | 0.4 ms, 80 % | -32.9 dB | -30 |
| bass | 41 Hz, 0.50 V | 2.5 ms, 0 % | -63.8 dB | -58 |

"quiet" is the worst because its note is the highest: a difference of a microsecond in the delay counts most there.

SPICE's complete diode and op amp models change these cases by another -80 dB at most.

While the clock moves, everything that is neither the note nor a harmonic stays below -100 dB (300 Hz and 1 kHz, up to 0.8 V).

Also checked: silence, clicks, left and right apart, broken input, block sizes, four sample rates. Cost: 1.4 % of a core, stereo at 48 kHz.

## 7. Caveats and open questions

- **Shortest delay.** The manual says 3.9 µs. That would need a clock of 131 MHz, which no such chip can do, and at 0.39 ms the ratio to 4 ms is a normal flanger's 10:1. We treat it as a slip of the decimal. The one measured unit reached only 0.60 ms.
- **The sweep range is not fixed by the drawing.** It depends on the matching of Q4 and Q5, on the capacitance around the clock chip and on its switching voltages. The clock figures in section 3 come from the manual and from one unit.
- **The forum measurement** was read in a search result, because the forum refuses automated readers. The poster and the condition of the unit are unknown.
- **Pot tapers.** Neither is printed. Reverse audio spreads both effects evenly over the turn, but it is our choice.
- **The sweep's shape** is a triangle bent by the exponential converter, so it moves evenly in pitch rather than in time.
- **Distortion and losses of the SAD512D** are unknown to us, as its data sheet could not be obtained.
- **Original against reissue.** Ranges come from the reissue's manual, the circuit from the original. They may not be the same pedal in every detail.

## 8. Sources

1. [MXR M152 drawing](https://schematicsonline.com/wp-content/uploads/2022/11/MXR-M152-Micro-Flanger.pdf), from the [Schematics Online page](https://schematicsonline.com/schematic/mxr-m152-micro-flanger/): every part value and the revision dates.
2. [Manual of the M152 reissue, Dunlop](https://www.jimdunlop.com/content/manuals/M152.pdf), document 92503009394 revision C: published specs.
3. [Crave Guitars, 1982 MXR Micro Flanger](https://craveguitars.co.uk/home/features/effects/feature-1982-mxr-micro-flanger/): year of introduction, SAD512 and R5106, photos of a unit with its first knobs and a light.
4. DIY Stompboxes forum, topic 122932: the clock measurement, seen in a search result only.
5. [GroupDIY, MXR Micro Flanger M-152](https://groupdiy.com/threads/mxr-micro-flanger-m-152.32307/): list of the chips on an original board, seen in a search result only.
6. [The Music Emporium, MXR Micro Flanger, 1980s](https://www.themusicemporium.com/products/mxr-micro-flanger-used-1980s): photo straight from above, the main one for the artwork.
