# Faísca

<img src="images/faisca.webp" alt="Faísca" height="360">

Overdrive after the Boss SD-1 Super Overdrive. Origins are explained in the [index](../README.md).

## How to use it

A relative of [Grito](grito.md) and son of [Fagulha](fagulha.md) that clips the two halves of the wave differently. That adds even harmonics, so it sounds a little rougher and more open. It also has more gain and takes away even more bass.

- **Place:** in front of the amp, after wah and compressor.
- **To push an amp:** Drive low, Level high. The usual way in front of a loud Marshall.
- **Tone:** the left half only takes highs away. The right half also adds up to 3 dB around 1 kHz.
- **On bass:** it thins the sound for good. Use Quimera, or play it on a second amp.

| To get | Drive | Tone | Level | Factory preset |
|---|---|---|---|---|
| A bit of dirt, as loud as the guitar alone | 40 % | 50 % | 42 % | |
| A loud Marshall pushed into singing leads, 1991 | 65 % | 50 % | 65 % | Done With Weeping |
| Tighter metal rhythm | 0 % | 60 % | 90 % | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Boss (Roland), SD-1 Super Overdrive. Sold since 1981 [3] |
| Version | Made in Japan, with a uPC4558C |
| Circuit we follow | Drawing by Boss, with part numbers [1] |
| Second source | IvIark's layout for strip board [2]. All values agree |
| Looks | Drawn after Boss's photo of the current one [3] |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Controls | Level, Tone, Drive | the pedal itself |
| Clipping | asymmetrical, as in the OD-1 of 1977 | Boss [3] |
| Input | 1 MΩ, of the current one | Boss [3]. The drawing has 470 kΩ, and so has ours |
| Output | 1 kΩ | Boss [3], the same as R16 |
| Supply | 9 V | drawing [1] |

## 3. Circuit

Signal path: transistor as input buffer, amplifier with three diodes in its feedback, tone, Level, transistor as output buffer.

### Parts (numbers as in the drawing, all values: schematic)

| Part | Value | Function | In our model |
|---|---|---|---|
| R1, C1, R2 | 10 kΩ, 47 nF, 470 kΩ | Input | yes |
| Q5, R3 | NPN transistor, 10 kΩ | Input buffer | yes |
| C2, R4 | 18 nF, 100 kΩ | First bass cut, 88 Hz | yes |
| IC, first half | uPC4558C | Amplifier | yes |
| R6, C3 | 4.7 kΩ, 47 nF | Gain leg, second bass cut, 720 Hz | yes |
| R5, VR1 | 33 kΩ, 1 MΩ linear | Feedback, Drive | yes |
| D4 | 1S2473 | Clips one half of the wave | yes |
| D5, D6 | 1S2473, in a row | Clip the other half at twice the voltage | yes |
| R7, C4 | 10 kΩ, 18 nF | Treble cut, 880 Hz | yes |
| IC, second half | uPC4558C | Tone amplifier | yes |
| VR3 | 20 kΩ "W" | Tone: moves the leg below from the input to the feedback of the amplifier | yes |
| C5, R8 | 27 nF, 470 Ω | Leg of the tone control | yes |
| R9, C6 | 10 kΩ, 10 nF | Feedback, second treble cut, 1.6 kHz | yes |
| C7, R10 | 1 µF, 4.7 kΩ | Coupling | yes |
| VR2 | 10 kΩ linear | Level | yes |
| Q1, R11 | FET, 22 kΩ | Switches the effect | as 300 Ω |
| C8, R12 | 47 nF, 1 MΩ | Into the output buffer | yes |
| Q6, R15 | NPN transistor, 10 kΩ | Output buffer | yes |
| R16, C10, R17 | 1 kΩ, 1 µF, 100 kΩ | Output | yes |
| Other FETs and transistors, D1 to D3 | | Bypass, foot switch, lamp | no |

### What the stages compute to (derived)

Gain of the first amplifier for small signals, in dB:

| Drive | 100 Hz | 500 Hz | 720 Hz | 1 kHz | 3 kHz | 10 kHz |
|---|---|---|---|---|---|---|
| 0 % | 3.4 | 13.3 | 15.1 | 16.3 | 17.8 | 18.1 |
| 25 % | 18.6 | 30.9 | 32.7 | 33.9 | 35.5 | 35.7 |
| 50 % | 24.0 | 36.3 | 38.2 | 39.4 | 40.9 | 41.1 |
| 75 % | 27.3 | 39.6 | 41.5 | 42.7 | 44.2 | 44.5 |
| 100 % | 29.6 | 42.0 | 43.9 | 45.1 | 46.6 | 46.9 |

Drive is linear, so most of the gain comes in the first quarter of the way. Grito ends at 41 dB. No capacitor lies across the diodes here, so the highs get the full gain as well.

The tone stage after it, in dB:

| Tone | 100 Hz | 500 Hz | 720 Hz | 1 kHz | 3 kHz | 10 kHz |
|---|---|---|---|---|---|---|
| 0 % | -0.3 | -4.9 | -7.2 | -9.6 | -18.6 | -27.4 |
| 50 % | -0.1 | -1.3 | -2.0 | -3.0 | -9.8 | -20.9 |
| 100 % | 0.2 | 2.2 | 2.9 | 3.2 | -0.6 | -11.6 |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Drive | 1 MΩ linear | 40 % | 33 kΩ + 1 MΩ × knob | schematic |
| Tone | 20 kΩ "W" | 50 % | `sTaper()`, right is brighter | schematic, ours for the exact curve |
| Level | 10 kΩ linear | 42 % | divider after 4.7 kΩ | schematic |

Defaults are ours. Measured with a real guitar recording, Level 42 % is about as loud as the guitar alone. At 70 % it is 5 dB louder.

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/faisca/FaiscaCircuit.h` | The circuit, part by part |
| `pedals/faisca/Faisca.cpp` | Knobs, defaults, layout |
| `render/pedals/faisca.json` | The looks, measured on the photo |

- Four sections, split where nothing flows back: input buffer, amplifier with diodes, tone, Level with output buffer.
- 8× oversampling at 44.1 and 48 kHz. Knobs glide over 30 ms.

| Constant | Value | Origin |
|---|---|---|
| Bandwidth of the uPC4558C | 3 MHz | its data sheet, typical |
| Its output | up to about 1.2 V from ground and supply | ours, a common value at 9 V |
| Transistors | gain 300, 2e-14 A | ours, an ordinary small type |
| Diodes | shared silicon model, one one way and two the other way | see the index. The 1S2473 is an ordinary small silicon diode |

Left out: the speed limit of the op amp, the load of the next pedal, supply sag, noise. Switched off, the real one still sends the guitar through both buffers. Ours is gone when it is off.

### Differences in the looks

- Another maker, in similar letters, and "FAÍSCA" instead of the type, without a number.
- The camera looks from above, so the jacks at the sides can be seen.
- A little wear at the edges.
- INPUT and OUTPUT are small and run up the sides, without arrows. So the lid is 1 cm shorter, with the jacks further down, and the knobs have more room.

## 6. Checks

`tests/ClassicPedalTests.cpp`, groups "Faisca", "Faisca circuit" and "Faisca cost". References from `tests/spice/faisca.py`. All inputs are plucked notes.

| Case | Note, peak voltage | Drive / Tone / Level | Output peak | Difference to SPICE | Test limit | What finer device models change |
|---|---|---|---|---|---|---|
| guitar | 196 Hz, 0.25 V | 50 / 50 / 50 | 0.360 V | -65.6 dB | -62 | -44.3 dB |
| full | 82.4 Hz, 0.5 V | 100 / 100 / 80 | 0.745 V | -63.3 dB | -60 | -40.3 dB |
| boost | 329.6 Hz, 0.15 V | 0 / 60 / 100 | 0.693 V | -73.4 dB | -69 | -59.7 dB |
| quiet | 110 Hz, 3 mV | 80 / 20 / 50 | 0.057 V | -73.0 dB | -69 | -41.6 dB |
| bass | 41.2 Hz, 0.4 V | 60 / 0 / 60 | 0.322 V | -67.7 dB | -64 | -52.0 dB |

| Check | Limit | Measured |
|---|---|---|
| Aliasing at full gain, -12 dBFS tone at 440 / 1318.5 / 2637 Hz | -110 / -80 / -66 dB | -126 / -84 to -87 / -69 dB |
| Second harmonic at full Drive, against Grito | above -35 dB, and 15 dB more than Grito | -31.7 dB, Grito -67.7 dB |
| Mids over lows: 720 Hz over 82 Hz | 14 to 19 dB | 16 to 17 dB |
| Processing cost, stereo 48 kHz | 9 % of a core | 3.9 % |

It folds back more than Grito, because nothing takes highs away in front of the diodes. These numbers are for the highest gain and a steady tone.

## 7. Caveats and open questions

- **Never compared with a real SD-1.**
- **Newer ones** have an input of 1 MΩ instead of 470 kΩ, so at least that changed. We have no drawing of them.
- **Which transistors:** the drawing names several common types for the buffers. All of them only pass the signal on.
- **Taper of "W".** The letter describes a family. The exact shape is ours.

## 8. Sources

1. [Boss, SD-1 Super OverDrive](https://electricdruid.net/images/overdrive/BossSD-1SuperOverdrive.gif): drawing by Boss, all part values. From the article [Designing Overdrives](https://electricdruid.net/?p=66938) of Electric Druid.
2. [IvIark, Boss SD-1](https://tagboardeffects.blogspot.com/2013/01/boss-sd1-super-distortion.html): layout for strip board, same values.
3. [Boss, SD-1 Super Overdrive](https://www.boss.info/us/products/sd-1/): history, inputs and outputs, and the [photo](https://static.roland.com/assets/images/products/gallery/sd1_gal.jpg) for the artwork.
