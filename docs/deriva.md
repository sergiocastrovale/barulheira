# Deriva

Random vibrato and chorus after the Fairfield Circuitry Shallow Water. Origins are explained in the [index](README.md).

## 1. Exact model

| | |
|---|---|
| Maker and model | Fairfield Circuitry, Shallow Water, "k-field modulator" |
| Circuit we follow | PedalPCB "Low Tide Abstract Modulator", a clone sold as a circuit board, with a public schematic [1] |
| Is it the same? | The Low Tide is sold as a Shallow Water clone and matches everything the maker says about the original: 1024-stage delay chip, random steps from a small processor, DAMP as a double filter, a low-pass that follows the level, boost of 6 dB on a switch |
| Digital part | One 8-pin processor makes the random steps. Its program is not public |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Controls | Volume, Mix, Damp, Rate, Depth, LPG | maker's sheet [2] |
| Inside | Boost switch of 6 dB (on when it leaves the factory), pad switch, LPG trimmer | maker's sheet [2] |
| Impedances | 1 MΩ in, 2 kΩ out | maker's sheet [2] |
| Supply | 9 to 9.6 V, 40 mA | maker's sheet [2] |
| Modulation | "steps of random voltages, separated by random time intervals. The RATE control effectively sets the overall range of these time intervals" | maker's sheet [2] |
| Damp | "As DAMP is increased, the random steps become slow and sluggish, instead of sharp and abrupt" | maker's sheet [2] |
| LPG | "The amount of envelope is set by the LPG control, yielding bouncy, lo-fi responses to quick and snappy gate-like behaviours" | maker's sheet [2] |
| Volume | about as loud as bypass at noon | review [3] |

## 3. Circuit

Signal path: amplifier, filter, delay chip, low-pass gate, Mix with the clean signal, Volume, output amplifier. Beside it: the level detector for the gate, and the random clock for the chip.

All values: schematic [1].

### Input and delay

| Part | Value | Function | In our model |
|---|---|---|---|
| R1, C20 | 2 MΩ, 680 pF | Input to ground | no, our source has no impedance |
| C1, R2, R5 | 47 nF, 100 kΩ, 2 MΩ | Input | yes |
| R53, switch 1 | 100 kΩ | Pad | no, off as delivered |
| Q1, R4, R3 | 2SK208-Y, 10 kΩ, 2.2 kΩ | Amplifier | yes |
| R52, C19, switch 2 | 1 kΩ, 22 µF | Boost | yes, always on, as delivered |
| Q2, R6, R7 | 2N3904, 3.3 kΩ, 1.8 kΩ | Follower. The clean signal leaves at 1.8 / 5.1 | yes, without its own flaws |
| C2, R8, C3, R9, R10, C4, IC4 | 100 nF, 100 kΩ, 1 nF, 12 kΩ, 68 kΩ, 220 pF, LM258 | Low-pass at 11.9 kHz, 18 dB quieter | yes, ideal op amp |
| R11, C23 | 16 kΩ, 1 nF | Low-pass at 9.9 kHz | yes |
| IC7 | V3207D, 1024 stages, 5 V | Delay | yes |
| R58 to R61, C26 | 10 kΩ, 100 kΩ, 1 nF | Adds both outputs of the chip | yes |

### Low-pass gate

| Part | Value | Function | In our model |
|---|---|---|---|
| C25, R57, R24 | 1 µF, 10 kΩ, 10 kΩ | Into the first amplifier | yes |
| IC3 | LM13700 | Two amplifiers whose gain is a current | yes, see section 5 |
| R71, R56 | 100 kΩ | Current for the diodes that make them linear | yes |
| R20, R23 / R21, R26, R27, R25 | 100 kΩ, 10 kΩ | Feedback: gain of 4.4 and 1 | yes |
| C9, C24 | 1 nF, 4.7 nF | The capacitors of the filter | yes |
| R29 | 2.2 kΩ | Turns the control voltage into the current for both | yes |

### Level detector

| Part | Value | Function | In our model |
|---|---|---|---|
| C18, LPG | 10 nF, 100 kΩ log | Sensitivity, cuts below 159 Hz | yes |
| R51, C17, C15 | 470 kΩ, 100 nF, 1 nF | Treble counts more than bass | yes |
| Q3, R48 to R50, R65 | 2N3904, 620 kΩ, 1 MΩ, 4.7 kΩ, 4.7 kΩ | Puts the signal out upright and upside down | yes, limited to 1 V |
| C12, C14, R47, R66, D1, D2 | 100 nF, 10 kΩ, BAT48 | Rectifier | yes |
| R44, C11, R45 | 4.7 kΩ, 1 µF, 100 kΩ | Rises in 4.7 ms, falls in 100 ms | yes |
| IC4, R30, R31, R46 | LM258, 1 MΩ, 470 kΩ, 4.7 kΩ | 216 times gain: 30 mV open the gate fully | yes |
| TRIM2 | 1 kΩ | Resting point | set to 1.0 V: just closed (ours) |

### Random clock

| Part | Value | Function | In our model |
|---|---|---|---|
| RATE, IC2 | 10 kΩ linear, processor | Random steps | yes, our own program |
| SLEW.1, R63, C36 | 1 MΩ log, 3.3 kΩ, 1 µF | First filter of DAMP | yes |
| R64, R40, R39, SLEW.2, C38 | 220 kΩ, 220 kΩ, 470 kΩ, 1 MΩ log, 100 nF | Second filter, with 1 to 2.45 times gain to make up for the first | yes |
| R41, R42 | 9.1 kΩ, 6.8 kΩ | Middle of the movement: 2.14 V | yes |
| R38, C37 | 10 kΩ, 10 nF | Filter at 1.6 kHz | no, far above the other two |
| DEPTH, R36, R37 | 100 kΩ log, 3.3 kΩ, 1.8 kΩ | Between the movement and a fixed 1.76 V | yes |
| IC6, C27, R62, R43 | CD4046, 220 pF, 10 kΩ, 100 kΩ | Clock | yes, by formula |

### Mix and output

| Part | Value | Function | In our model |
|---|---|---|---|
| C7, C8, MIX | 1 µF, 1 µF, 100 kΩ linear | Mix | yes |
| LEVEL, R16 | 100 kΩ log, 100 kΩ | Volume | yes |
| Q4, R15, R14 | J201, 16 kΩ, 1 kΩ | Amplifier | yes |
| Q5, R17, C6, R18, R19 | 2N3904, 2.2 kΩ, 100 nF, 1 kΩ, 220 kΩ | Follower | yes, without its own flaws |

### What it computes to (derived)

The clock follows the data sheet formula of the CD4046, with 32 pF inside the chip. The delay is 512 divided by the clock.

| Voltage | Clock | Delay |
|---|---|---|
| 0 to 1 V | 40 kHz | 12.9 ms |
| 1.76 V (Depth at zero) | 116 kHz | 4.4 ms |
| 2.14 V (middle of the movement) | 153 kHz | 3.3 ms |
| 3 V | 238 kHz | 2.2 ms |
| 5 V | 437 kHz | 1.2 ms |

| Stage | Value |
|---|---|
| Input amplifier | 6.9 times, 3.4 without boost: 6.2 dB apart, the maker says 6 |
| Gate, fully open | low-pass at 24 kHz with a Q of 0.41. It moves in proportion to the current |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Rate | 10 kΩ linear | 50 % | 2 s to 30 ms between two steps on average, exponential. Each wait is 0.25 to 1.75 times that | ours |
| Damp | 2 × 1 MΩ log | 45 % | time constants from 3 to 1000 ms and from 22 to 54 ms | schematic |
| Depth | 100 kΩ log | 45 % | share of the movement | schematic |
| LPG | 100 kΩ log | 65 % | sensitivity of the gate. Below about 40 % a guitar hardly opens it | schematic |
| Mix | 100 kΩ linear | 60 % | clean to delayed | schematic |
| Volume | 100 kΩ log | 36 % | level | schematic |

With a bass the gate needs LPG at 65 % or more: the detector cuts below 159 Hz (C18). At 55 % and with Mix fully right a bass is 25 dB too quiet. That is the circuit, not a fault.

Defaults are ours. Volume 36 % is about as loud as the clean signal.

| Rate knob | Average time between steps |
|---|---|
| 0 % | 2.0 s |
| 25 % | 0.70 s |
| 50 % | 0.24 s |
| 75 % | 0.09 s |
| 100 % | 0.03 s |

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/deriva/DerivaCircuit.h` | The circuit, part by part |
| `pedals/deriva/Drift.h` | Random steps, both filters, clock |
| `pedals/deriva/Deriva.cpp` | Knobs, defaults, layout |
| `core/dsp/BucketBrigade.h` | The delay chip, shared with Saudade and Turbina |
| `core/dsp/Section.h` | `JfetAmplifier`, made for this pedal: a FET that runs out of supply |

- The delay chip takes its samples at the moments of its own clock, so pitch changes, aliasing and dulling happen as in the chip.
- The gate is solved by hand, because its resistances change all the time.
- The random numbers start from the same place whenever playback is reset, so two renders of a song are identical. Left and right move together: the original is mono.
- 4× oversampling at 44.1 and 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| Random voltages | evenly spread from 0 to 5 V | ours |
| Largest signal in the chip | 0.7 V | ours, for a MN3207 type at 5 V |
| Charge that stays behind in the chip | 3.5 % | the value of Saudade, scaled to 1024 stages |
| 2SK208-Y | 1.2 mA/V², threshold -1.3 V | ours, the middle of the Y group |
| J201 | 0.94 mA/V², threshold -0.8 V | ours, typical data sheet values. With them the output rests in the middle of the supply, which speaks for them |
| BAT48 | 20 nA, n = 1.05 | ours: 0.23 V at 0.1 mA |
| Where the control current starts | 1.25 V | ours, two junctions in a row |
| Linear range of the amplifiers | 0.33 V and 0.39 V, before the 10:1 dividers | derived from R71, R56 and the resistors around |

Left out: noise of the chip and of the gate, the thump the control current can cause, clock whine.

## 6. Checks

`tests/TimePedalTests.cpp`, groups "Deriva", "Deriva circuit" and "Deriva cost". References from `tests/spice/deriva.py`, with the clock at rest and the chip as a perfect delay.

| Case | Note, peak voltage | LPG / Mix / Volume | Difference to SPICE | Test limit | What finer device models change |
|---|---|---|---|---|---|
| dry | 196 Hz, 0.2 V | 0 / 0 / 50 | -112.6 dB | -100 | -44.2 dB |
| wet | 196 Hz, 0.15 V | 100 / 100 / 50 | -47.4 dB | -43 | -43.6 dB |
| gate | 110 Hz, 0.1 V | 45 / 100 / 60 | -80.2 dB | -70 | -42.3 dB |
| loud | 82.4 Hz, 0.6 V | 70 / 50 / 100 | -56.0 dB | -50 | -43.1 dB |

| Check | Limit | Measured |
|---|---|---|
| Delay without Depth | 4.43 ms ± 0.3 | passes |
| Pitch of a 500 Hz tone without Depth | steady within 1 cent | 0.02 cents |
| Pitch at Depth 40 % / 100 % / 100 % with Damp 80 % | more with Depth, less with Damp | strays by 7 / 190 / 49 cents on average, up to 21 / 1545 / 309 |
| LPG at zero | delayed signal gone | what remains is clean signal, 49 dB down, through C8. The circuit does that too |
| Brightness at LPG 45 %, 3 kHz against 300 Hz | opens with the level | -20 dB for soft notes, -0.6 dB for hard ones |
| CPU, stereo at 48 kHz | 5 % of one core | 2.6 % |

## 7. Caveats

- Nobody has compared it with a real Shallow Water, and nobody has judged it by ear yet.
- The times of the random steps are our guess. If Rate feels wrong, change `longest` and `shortest` in `Drift.h`.
- The clean signal is as loud as bypass at about 30 % Volume. A review says noon. Either the FETs of real units have less gain, or their log pot starts more slowly than ours.
- The clone may differ from the original in parts we cannot see.
- The formula for the clock is a straight line. Real CD4046 chips bend at both ends and differ by some 10 %.

## 8. Sources

1. PedalPCB, Low Tide schematic: https://docs.pedalpcb.com/project/LowTide-Schematic-PedalPCB.pdf
2. Fairfield Circuitry, information sheet of the Shallow Water, found through their product page: https://fairfieldcircuitry.com/products/shallow-water
3. Loopy Demos, review of the Shallow Water with control descriptions and settings: https://loopydemos.com
4. Page that links the clone's schematic to the Shallow Water: https://dirtboxlayouts.blogspot.com/2026/10/fairfield-circuitry-shallow-water.html
5. CD4046B data sheet, Texas Instruments: https://www.ti.com/lit/ds/symlink/cd4046b.pdf
