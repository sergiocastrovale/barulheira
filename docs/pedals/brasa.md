# Brasa

<img src="images/brasa.webp" alt="Brasa" height="360">

Distortion after the Boss DS-1. Origins are explained in the [index](../README.md).

## How to use it

Hard distortion with a bright edge. It is loud in the highs, so the Tone knob matters more than the others.

- **Place:** after compressor, octave and overdrives, before modulation and echo.
- **Tone:** left of the middle for most amps. In the middle it has a hole around 700 Hz, which sounds big alone and gets lost in a band.
- **Into a loud amp:** Distortion low, Level high. That is how it was often used on stage.
- **After Grito:** Grito's mids fill the hole.

| To get | Tone | Level | Distortion | Factory preset |
|---|---|---|---|---|
| Middle of the road | 50% | 75% | 50% | |
| Grunge chorus into a clean Fender | 38% | 70% | 72% | Smells Like Rain |
| Grunge record of 1991, into a clean Mesa preamp | 40% | 100% | 70% | Scent of Teen Soul |
| Solo into a loud Marshall | 42% | 85% | 25% | Orange Sunrise |

## 1. Exact model

| | |
|---|---|
| Maker and model | Boss (Roland), DS-1 Distortion |
| Version | First version, 1978 to 1994, with a TA7136AP. Later ones use BA728N, M5223 and NJM2904 chips and other values around them |
| Circuit we follow | Factory drawing "DS-1 BOARD ASSY 7520551007 (pcb 2291032607)" |
| Second source | P. Schmidt's drawing of the same version |
| Looks | Drawn after Boss's own photo from above and photos of a unit made in Japan in 1985 [6, 7] |

### Where the sources disagree

| Part | Factory drawing | Others | We use |
|---|---|---|---|
| C8, below the gain leg | 1 µF | 0.47 µF in [2, 3, 4] | 1 µF. The difference is at most 2 dB at 80 Hz, and nothing above 300 Hz |
| R12, bias of the chip | 27 kΩ | 21 kΩ in [2] | 27 kΩ. The formula in the chip's data sheet gives 25 kΩ for its 300 µA |
| C7, across DIST | 250 pF | 100 pF in later versions | 250 pF |
| R21, R22 at the output | 10 kΩ to ground, 1 kΩ in series | swapped in [2] | as in the factory drawing, the only way that makes sense |

A third drawing on the web, called "boss_ds1_dist", shows another pedal with one chip and was not used.

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Controls | Tone, Level, Distortion | the pedal itself |
| Input, output | 470 kΩ, 1 kΩ | factory drawing |
| Current | 4 mA at 9 V | factory drawing |
| Chip | 92 dB gain, 3.1 mA, 2.65 V peak at ±4.5 V, at most 0.5 µA into each input | data sheet [5], typical |

## 3. Circuit

Signal path: transistor as input buffer, transistor booster, amplifier chip with the DIST pot, two diodes to half the supply, tone, Level, transistor as output buffer.

### Parts (all values: factory drawing)

| Part | Value | Function | In our model |
|---|---|---|---|
| R1, C1, R2 | 1 kΩ, 47 nF, 470 kΩ | Input | yes |
| Q1, R3 | 2SC2240, 10 kΩ | Input buffer | yes |
| C2, R4, R5 | 470 nF, 100 kΩ, 1 MΩ | Coupling | yes |
| Q6, Q7 | 2SK30A | Bypass switches, on | as 300 Ω each |
| C3, R6, R7, C4 | 47 nF, 100 kΩ, 470 kΩ, 250 pF | Bias and feedback of the booster | yes |
| Q2, R8, R9 | 2SC2240, 10 kΩ, 22 Ω | Booster | yes |
| C5, R10 | 470 nF, 100 kΩ | Coupling | yes |
| IC, R12 | TA7136AP, 27 kΩ | Amplifier | yes, see section 5 |
| C6, C24 | 150 pF, 150 pF | Compensation of the chip | yes |
| R11, C7 | 100 kΩ, 250 pF | Feedback | yes |
| DIST | 100 kΩ linear | Between output and gain leg | yes |
| R13, C8 | 4.7 kΩ, 1 µF | Gain leg | yes |
| R14, C9 | 2.2 kΩ, 470 nF | Into the diodes | yes |
| D4, D5 | 1S2473 or 1S1588, one each way | Clipping | yes |
| C10 | 10 nF | Rounds the edges | yes |
| R16, C12 | 6.8 kΩ, 100 nF | Dark branch of the tone control | yes |
| C11, R15, R17 | 22 nF, 2.2 kΩ, 6.8 kΩ | Bright branch | yes |
| TONE | 20 kΩ linear | Fades between the branches | yes |
| LEVEL | 100 kΩ linear | Level | yes |
| R18, R19, C13, R20 | 10 kΩ, 1 MΩ, 47 nF, 1 MΩ | Coupling | yes |
| Q3, R21, R22, C14, R23 | 2SC732TM, 10 kΩ, 1 kΩ, 1 µF, 100 kΩ | Output buffer | yes |
| Q4, Q5, Q8 and around | flip-flop | Electronic bypass switch | no, it passes the signal unchanged |

### What the stages compute to (derived)

Gain for very small signals from input to output, Level at 100 %, in dB:

| | 50 Hz | 100 Hz | 200 Hz | 400 Hz | 720 Hz | 1 kHz | 2 kHz | 3 kHz | 5 kHz | 10 kHz |
|---|---|---|---|---|---|---|---|---|---|---|
| Distortion 0 %, Tone 0 % | 8.7 | 14.6 | 19.1 | 21.1 | 20.1 | 18.6 | 13.8 | 10.4 | 5.5 | -2.8 |
| Tone 25 % | 6.7 | 12.5 | 16.8 | 18.3 | 16.8 | 15.6 | 15.0 | 15.0 | 14.6 | 12.5 |
| Tone 50 % | 4.4 | 10.1 | 14.2 | 15.1 | 15.4 | 17.0 | 20.0 | 20.5 | 20.4 | 18.3 |
| Tone 75 % | 1.4 | 7.0 | 10.8 | 12.5 | 17.5 | 20.4 | 23.6 | 24.1 | 24.0 | 21.9 |
| Tone 100 % | -3.2 | 2.3 | 6.4 | 13.2 | 20.7 | 23.5 | 26.5 | 27.0 | 26.8 | 24.7 |
| Tone 50 %, Distortion 50 % | 10.0 | 15.7 | 19.8 | 20.8 | 21.0 | 22.7 | 25.5 | 26.0 | 25.6 | 22.5 |
| Tone 50 %, Distortion 100 % | 29.7 | 36.6 | 41.0 | 42.0 | 42.2 | 43.9 | 46.4 | 46.4 | 44.9 | 39.1 |

- The booster has up to 36 dB, with lows cut below 300 Hz. It is already bent by a guitar of 50 mV.
- The tone control has its hole at 720 Hz, 18 dB below what goes in. Analyses that leave out the load of the pots name 500 Hz.

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Tone | 20 kΩ linear | 50 % | right is brighter | schematic |
| Level | 100 kΩ linear | 75 % | divider | schematic |
| Distortion | 100 kΩ linear | 50 % | moves the point between output and gain leg | schematic |

Defaults are ours. Level 75 % is about as loud as the clean signal.

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/brasa/BrasaCircuit.h` | The circuit, part by part |
| `pedals/brasa/Brasa.cpp` | Knobs, defaults, layout |
| `render/pedals/brasa.json` | The looks, measured on the photos |

- Three sections, split where nothing flows back: input buffer with booster and chip, diodes with tone and Level, output buffer.
- 8× oversampling at 44.1 and 48 kHz. Knobs glide over 30 ms.
- The first section uses `FineSection` (`core/dsp/Section.h`). Where the chip hits its limits or turns round, a step is divided into six. Without that, edges came up to 0.3 µs early or late, a dirty noise 50 dB below the tone. Now it is at 80.
- Q1 never saturates, so it is solved with its emitter current only.

### The chip

A usual op amp model is wrong here by more than 1 dB at full Distortion. When this chip is driven hard, the first transistor of its input pair saturates and takes current out of the booster. That moves the bias, and the pulses get narrower on one side. So we built it twice:

1. In SPICE from the equivalent circuit in the data sheet, 13 transistors. The data sheet gives no resistor values. Ours were chosen until it met the published numbers: 3.06 mA (3.1), 94 dB (92), 2.63 V (2.65), 0.29 µA (below 0.5).
2. As the shorter model in our code, fitted to the first.

| Constant of the short model | Value | Origin |
|---|---|---|
| Current of the input pair | 95 µA | from the noise and bias numbers of the data sheet, then the transistor version |
| Output range | 0.1 V above ground to 1.87 V below the supply | transistor version |
| Output resistance | 400 Ω | the same |
| Speed | 0.63 V/µs | 95 µA into C6 |

| Other constant | Value | Origin |
|---|---|---|
| 2SC2240, 2SC732 | gain 300, 2e-14 A | ours: the middle of their GR group |
| Diodes | shared silicon model | see the index |

Left out: the load of the next pedal, supply sag, noise.

### Differences in the looks

- Other names, in similar letters. The big word is the one of the original.
- The box is as high as all our pedals, and the camera leans 12 degrees towards the player.
- A few chips in the paint, as on the unit from 1985.
- INPUT and OUTPUT are small and run up the sides, without arrows. So the lid is 1 cm shorter, with the jacks further down, and the knobs have more room.
- The name of the type has no number.

## 6. Checks

`tests/ClassicPedalTests.cpp`, groups "Brasa", "Brasa circuit" and "Brasa cost". References from `tests/spice/brasa.py`. All inputs are plucked notes.

| Case | Note, peak voltage | Tone / Level / Distortion | Output peak | Difference to SPICE | Test limit | What finer device models change |
|---|---|---|---|---|---|---|
| guitar | 196 Hz, 0.25 V | 50 / 50 / 60 | 0.119 V | -53.7 dB | -50 | -40.9 dB |
| full | 82.4 Hz, 0.5 V | 100 / 100 / 100 | 0.638 V | -45.5 dB | -43 | -24.2 dB |
| low | 329.6 Hz, 0.1 V | 60 / 70 / 0 | 0.148 V | -57.7 dB | -54 | -43.7 dB |
| quiet | 110 Hz, 0.5 mV | 30 / 50 / 80 | 0.012 V | -65.2 dB | -62 | -56.8 dB |
| bass | 41.2 Hz, 0.4 V | 0 / 60 / 40 | 0.247 V | -54.3 dB | -50 | -41.6 dB |

The differences are larger than in our other pedals because this one makes steep edges. An edge that comes 1 µs later counts as much as a wrong sound, and nobody hears it. The last column is the same comparison with the transistor version of the chip.

| Check | Limit | Measured |
|---|---|---|
| What is left between the harmonics at full gain, -12 dBFS tone at 440 / 1318.5 / 2637 Hz | -76 / -76 / -74 dB | -80 to -83 / -80 to -82 / -77 to -80 dB |
| Distortion knob, gain added at 1 kHz | 22 to 27.5 dB | passes |
| Hole: 2 kHz over 500 Hz, Tone in the middle | 3 to 14 dB | passes |
| Processing cost, stereo 48 kHz | 18 % of a core | 10 to 12 %, with AVX2 |

## 7. Caveats and open questions

- **Never compared with a real DS-1.**
- **The chip at its limit.** The transistor version meets the published numbers, but its resistor values are ours. At full Distortion that is the least certain part.
- **Versions.** Pedals made after 1994 have other chips and values and are not modelled.

## 8. Sources

1. [Boss, DS-1 BOARD ASSY 7520551007](https://www.hobby-hour.com/electronics/s/boss-ds1-distortion.php): factory drawing. All part values.
2. [P. Schmidt, DS-1](https://www.thermionic-studios.com/wiki/index.php?title=DS-1): second drawing of the same version.
3. M. Iqbal, drawing of a later version with a dual op amp, on the same page as [2].
4. [ElectroSmash, Boss DS-1 Analysis](https://web.archive.org/web/2023/https://www.electrosmash.com/boss-ds1-analysis): how the stages work.
5. [Toshiba, TA7136AP](https://www.datasheetcafe.com/ta7136p-datasheet-pdf-amplifier/): data sheet of the chip.
6. [Boss, DS-1](https://www.boss.info/global/products/ds-1/): photo straight from above, the main one for the artwork.
7. [Chicago Music Exchange, Boss DS-1 Distortion MIJ 1985](https://www.chicagomusicexchange.com/products/boss-ds-1-distortion-mij-1985-1422507): photos of an early unit, for knobs, screws and wear.
