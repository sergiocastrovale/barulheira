# Grito

<img src="images/grito.webp" alt="Grito" height="360">

Overdrive after the Ibanez TS808 Tube Screamer. Origins are explained in the [index](../README.md).

## How to use it

It is not made to sound good alone, but to push an amp that is already close to breaking up. It takes lows away and adds mids, so a loud amp stays clear.

- **Place:** first, or after compressor and octave, in front of the amp.
- **To push an amp:** Overdrive low, Level high.
- **To tighten a high-gain amp:** Overdrive at 0, Level at 80 % or more. The amp distorts, Grito only thins the lows in front of it.
- **More gain, rougher:** take [Faísca](faisca.md), its relative with uneven clipping.
- **On bass:** it takes lows away for good. Use Quimera instead, or play it on a second amp.

| To get | Overdrive | Tone | Level | Factory preset |
|---|---|---|---|---|
| Middle of the road | 45% | 50% | 47% | |
| Blues lead into a loud Fender | 22% | 45% | 78% | Flood Warning |
| Tight metal rhythm | 0% | 55% | 85% | Tightened Screws |

## 1. Exact model

| | |
|---|---|
| Maker and model | Ibanez (made by Maxon), Tube Screamer Overdrive Pro TS808 |
| Version | The one from about 1980 to 1982 with a JRC4558D |
| Circuit we follow | "Tube Screamer TS-808", drawn by Steve Cerutti |
| Second source | R.G. Keen, "TS-9, -10, -808 Signal Path". It has the same parts with the same values |
| Looks | Drawn after photos of two units [4, 5] |

The TS9 is the same circuit with 470 Ω and 100 kΩ at the output instead of 100 Ω and 10 kΩ. That only matters for what comes after it, so it is not a separate version here.

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Controls | Overdrive, Tone, Level | the pedal itself |
| Supply | 9 V | drawings [1, 2] |
| Corner of the bass cut | 720 Hz, the number everybody quotes | derived from 4.7 kΩ and 0.047 µF, and the same here |

## 3. Circuit

Signal path: transistor as input buffer, amplifier with two diodes in its feedback, tone, Level, transistor as output buffer.

### Parts (all values: schematic, both sources agree)

| Part | Value | Function | In our model |
|---|---|---|---|
| C, R | 0.02 µF, 1 kΩ | Input | yes |
| Q1 | 2SC1815, 510 kΩ to half the supply, 10 kΩ at the emitter | Input buffer | yes |
| C, R | 1 µF, 10 kΩ | Into the amplifier | yes |
| IC, first half | JRC4558D | Amplifier | yes |
| R, C | 4.7 kΩ, 0.047 µF | Gain leg. One drawing connects it to half the supply, the other to ground, which is the same for the signal | yes |
| OVERDRIVE | 500 kΩ log, after 51 kΩ | Feedback | yes |
| C | 51 pF | Across the feedback | yes |
| D1, D2 | 1N914, one each way | Clipping in the feedback | yes |
| R, C, R | 1 kΩ, 0.22 µF, 10 kΩ | Treble cut | yes |
| IC, second half | JRC4558D, 1 kΩ feedback | Tone amplifier | yes |
| TONE | 20 kΩ, "G" taper | Moves the leg below from the input to the feedback of the amplifier | yes |
| C, R | 0.22 µF, 220 Ω | Leg of the tone control | yes |
| C, R | 1 µF, 1 kΩ | Coupling | yes |
| LEVEL | 100 kΩ linear | Level | yes |
| C | 0.1 µF | Coupling | yes |
| Q2 | 2SC1815, 510 kΩ, 10 kΩ | Output buffer | yes |
| R, C, R | 100 Ω, 10 µF, 10 kΩ | Output | yes |
| FETs, flip-flop | 2SK30A and others | Electronic bypass switch | no, it passes the signal unchanged |
| R, R, C, C | 10 kΩ, 10 kΩ, 47 µF, 100 µF | Half of the supply | only as a voltage |

### What the stages compute to (derived)

| Stage | Value |
|---|---|
| Bass cut in front of the diodes | 720 Hz |
| Treble cut after them | 723 Hz without the tone control |
| Gain, Overdrive fully left to fully right | 21 to 41 dB at most |
| Treble cut of the 51 pF at full Overdrive | 5.7 kHz |

The diodes sit in the feedback, so the clean signal always comes through on top of the clipped one. That is why the pedal never gets a square wave out of a chord.

Gain of the first amplifier for small signals, in dB:

| Overdrive | 100 Hz | 400 Hz | 720 Hz | 1 kHz | 3 kHz | 10 kHz |
|---|---|---|---|---|---|---|
| 0 % | 5.6 | 15.3 | 18.5 | 19.7 | 21.2 | 21.3 |
| 25 % | 7.9 | 18.2 | 21.4 | 22.6 | 24.2 | 24.1 |
| 50 % | 11.9 | 22.6 | 25.9 | 27.1 | 28.6 | 28.0 |
| 75 % | 17.6 | 28.5 | 31.8 | 33.0 | 34.2 | 31.8 |
| 100 % | 24.2 | 35.2 | 38.5 | 39.6 | 39.9 | 34.0 |

The tone stage after it, in dB:

| Tone | 100 Hz | 400 Hz | 720 Hz | 1 kHz | 3 kHz | 10 kHz |
|---|---|---|---|---|---|---|
| 0 % | -1.1 | -4.1 | -7.4 | -9.6 | -17.1 | -24.1 |
| 50 % | -0.9 | -1.7 | -3.1 | -4.5 | -11.9 | -22.1 |
| 100 % | -0.8 | -0.2 | 0.3 | 0.5 | -1.0 | -8.4 |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Overdrive | 500 kΩ log | 45 % | 51 kΩ + 500 kΩ × `audioTaper()` | schematic, ours for the exact curve |
| Tone | 20 kΩ "G" | 50 % | `sTaper()`, right is brighter | the same |
| Level | 100 kΩ linear | 47 % | divider | schematic |

Defaults are ours. Level 47 % is about as loud as the clean signal.

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/grito/GritoCircuit.h` | The circuit, part by part |
| `pedals/grito/Grito.cpp` | Knobs, defaults, layout |
| `render/pedals/grito.json` | The looks, measured on the photos |

- Four sections, split where nothing flows back: input buffer, amplifier with diodes, tone, Level with output buffer.
- 8× oversampling at 44.1 and 48 kHz. Knobs glide over 30 ms.

| Constant | Value | Origin |
|---|---|---|
| Bandwidth of the JRC4558D | 3 MHz | its data sheet, typical |
| Its output | up to about 1.2 V from ground and supply | ours, a common value at 9 V |
| 2SC1815 | gain 300, 2e-14 A | ours: the middle of its GR and BL groups |
| Diodes | shared silicon model | see the index |

Left out: the speed limit of the op amp (1 V/µs, never reached at these levels), the load of the next pedal, supply sag, noise.

### Differences in the looks

- Other names, in similar letters.
- The box is as high as all our pedals, and the camera leans 12 degrees towards the player. So the word TONE can be read, which its knob hides on the photo.
- Less worn than the unit on the photo.

## 6. Checks

`tests/ClassicPedalTests.cpp`, groups "Grito", "Grito circuit" and "Grito cost". References from `tests/spice/grito.py`. All inputs are plucked notes.

| Case | Note, peak voltage | Overdrive / Tone / Level | Output peak | Difference to SPICE | Test limit | What finer device models change |
|---|---|---|---|---|---|---|
| guitar | 196 Hz, 0.25 V | 50 / 50 / 50 | 0.315 V | -68.0 dB | -64 | -52.0 dB |
| full | 82.4 Hz, 0.5 V | 100 / 100 / 80 | 0.856 V | -64.0 dB | -60 | -45.4 dB |
| boost | 329.6 Hz, 0.15 V | 0 / 60 / 100 | 0.559 V | -69.9 dB | -66 | -56.7 dB |
| quiet | 110 Hz, 3 mV | 80 / 20 / 50 | 0.032 V | -76.5 dB | -72 | -46.9 dB |
| bass | 41.2 Hz, 0.4 V | 60 / 0 / 60 | 0.476 V | -69.9 dB | -66 | -51.7 dB |

| Check | Limit | Measured |
|---|---|---|
| Aliasing at full gain, -12 dBFS tone at 440 / 1318.5 / 2637 Hz | -110 / -95 / -78 dB | -122 to -142 / -104 to -109 / -84 to -87 dB |
| Overdrive knob, gain added at 1 kHz | 18 to 21 dB | passes |
| Hump: 720 Hz over 82 Hz, and over 5 kHz | 9 to 14, and 6 to 14 dB | passes |
| Processing cost, stereo 48 kHz | 9 % of a core | about 4 %, with AVX2 |

## 7. Caveats and open questions

- **Never compared with a real TS808.**
- **Op amps.** The second drawing names the RC4558, made by others, for the same pedal. Data sheets give the same typical numbers for all of them, so this model cannot tell them apart.
- **Taper curves.** "A" and "G" describe families. The exact shapes are ours.

## 8. Sources

1. [Steve Cerutti, Tube Screamer TS-808](https://schematicheaven.net/effects/ggg_ibanez_ts-808_ORIGINAL.pdf): drawing. All part values.
2. [R.G. Keen, TS-9, -10, -808 Signal Path](https://schematicheaven.net/effects/ts9_ts10_ts808.pdf): second drawing, same values, and the differences between the models.
3. [Nash Reilly, Simulating the TS808 Tube Screamer in LTSpice](https://cushychicken.github.io/ltspice-tube-screamer): how the stages work.
4. [Soundgas, Ibanez TS-808 Tube Screamer](https://soundgas.com/products/ibanez-ts-808-tube-screamer): photos.
5. [Soundgas, Vintage Ibanez TS-808 Tube Screamer BC1982](https://soundgas.com/products/vintage-ibanez-ts-808-tube-screamer-bc1982): photos, the main one for the artwork.
