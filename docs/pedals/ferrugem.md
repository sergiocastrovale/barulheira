# Ferrugem

<img src="images/ferrugem.webp" alt="Ferrugem" height="360">

Distortion after the ProCo RAT. Origins are explained in the [index](../README.md).

## How to use it

Use it for anything from a rough edge to near fuzz, for rhythm as well as solos.

- **Place:** after compressor and octave, before modulation and echo.
- **Filter:** works the other way round from a tone knob: more is darker. Turn it up if the sound is harsh.
- **Distortion:** past the middle it adds mostly lows and low mids, so the sound gets thicker, not brighter.
- **On bass, or after Abismo:** keep Distortion below the middle and Filter above it.

| To get | Distortion | Filter | Volume | Factory preset |
|---|---|---|---|---|
| Middle of the road | 50% | 40% | 47% | |
| Gritty lead | 62% | 45% | 42% | Rusty Nail |
| Thick riffs behind Abismo | 45% | 60% | 44% | Deep Rust |

## 1. Exact model

| | |
|---|---|
| Maker and model | Pro Co Sound, RAT |
| Version | The original circuit of the 1980s with an LM308 op amp ("white face" and "black face" boxes, early RAT2). Later RATs use an OP07, which is not modelled |
| Circuit we follow | Tonepad "La Rata" (revision 8 January 2005), described there as "the original RAT circuit" |
| Second source | Nash Reilly's LTspice file of the RAT. It has the same parts with the same values |
| Why the LM308 version | It is the one people look for, and the chip's slowness is a large part of the sound |
| Looks | Drawn after photos of a "white face" RAT without a light [8]. "White face" means black letters on a white field in the logo, as on one from 1985 [4] |

Turbo RAT (LEDs) and You Dirty RAT (germanium) are the same circuit with other diodes. Ferrugem has the 1N914 of the original only.

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Controls | Distortion, Filter, Volume | drawings [1, 2] |
| Highest gain | 67 dB on paper, never reached because of the op amp | MusicRadar [6], and our calculation |
| LM308 slew rate | 0.3 V/µs, "forty times slower than a TL071"; largest full swing at 5.3 kHz | ElectroSmash, as quoted by a search result [5]. The page itself was offline |
| Gain of an LM308 with 30 pF | about 52 dB at 1 kHz | forum post on the PedalPCB forum, seen in a search result [7] |

## 3. Circuit

Signal path: input filter, one amplifier, two diodes to ground, Filter, FET follower, Volume.

### Parts (all values: schematic, both sources agree)

| Part | Value | Function | In our model |
|---|---|---|---|
| R | 1 MΩ | Input to ground | no, our source has no impedance |
| C | 22 nF | Input coupling | yes |
| R | 1 MΩ | Bias to 4.5 V | yes |
| R, C | 1 kΩ, 1 nF | Cuts radio signals (159 kHz) | yes |
| IC1 | LM308 | Amplifier | yes, see below |
| C | 30 pF, pins 1 and 8 | Compensation: sets bandwidth and slew rate | through the values of the op amp model |
| DISTORTION | 100 kΩ log | Feedback rheostat | yes |
| C | 100 pF | Across the feedback | yes |
| R, C | 47 Ω, 2.2 µF | First gain leg | yes |
| R, C | 560 Ω, 4.7 µF | Second gain leg | yes |
| C, R | 4.7 µF, 1 kΩ | Into the diodes | yes |
| D1, D2 | 1N914, one each way | Clipping | yes |
| FILTER | 100 kΩ log | Series resistance | yes |
| R, C | 1.5 kΩ, 3.3 nF | Treble cut with FILTER | yes |
| C, R | 22 nF, 1 MΩ | Coupling | yes |
| Q2 | 2N5458 (LTspice file: "nominally 2N5458", simulated as 2N5485) | Follower | yes |
| R | 10 kΩ | Source of the follower | yes |
| C | 1 µF | Output coupling | yes |
| VOLUME | 100 kΩ log | Volume | yes |
| R, C, D | 47 Ω, 100 µF, 10 nF, 1N4002 | Supply filter and protection | no, only as 9 V |
| R, R, C | 100 kΩ, 100 kΩ, 1 µF | Bias of 4.5 V | only as a voltage |

### What the stages compute to (derived)

| Stage | Value |
|---|---|
| Input high-pass | 7.2 Hz |
| Leg 47 Ω, 2.2 µF | 1.54 kHz |
| Leg 560 Ω, 4.7 µF | 60 Hz |
| Largest gain the resistors ask for | 1 + 100 kΩ / (47 Ω ‖ 560 Ω) = 2307, or 67.3 dB |
| Filter, fully left to fully right | 32 kHz to 475 Hz |

Because the op amp runs out of speed, the real gain is much lower. For small signals, in dB:

| Distortion | 100 Hz | 400 Hz | 1 kHz | 3 kHz | 10 kHz |
|---|---|---|---|---|---|
| 0 % | 0.0 | 0.0 | 0.1 | 0.2 | 0.2 |
| 25 % | 21.6 | 29.2 | 36.0 | 39.8 | 32.1 |
| 50 % | 31.9 | 40.2 | 48.6 | 43.6 | 32.4 |
| 75 % | 40.5 | 49.9 | 56.1 | 43.3 | 32.4 |
| 100 % | 48.7 | 60.7 | 54.5 | 43.1 | 32.4 |

So beyond half a turn the knob only adds lows and low mids. With an ideal op amp the last row would be 48.2 / 55.9 / 62.1 / 66.1 / 65.7.

### The LM308

Read from the curves of National's data sheet for a compensation of 30 pF [3]:

| Value | Reading | What we use |
|---|---|---|
| Bandwidth | "Open Loop Frequency Response": 72 dB at 100 Hz, 52 dB at 1 kHz, 33 dB at 10 kHz, so 400 to 450 kHz | 420 kHz |
| Slew rate, falling | "Voltage Follower Pulse Response": 10 V in about 36 µs | 0.28 V/µs |
| Slew rate, rising | same curve: 9 V in about 45 µs | 0.20 V/µs |
| Gain at low frequencies | "Voltage Gain": 110 dB | 110 dB (316,000) |
| Output resistance | "Closed Loop Output Impedance" levels off near 400 Ω | 400 Ω |
| Output swing | "Output Swing": about 0.5 V from the supply without load, more with load | 0.7 V from either supply (ours) |

The "Large Signal Frequency Response" curve (2.5 V at 10 kHz) would mean 0.16 V/µs. It probably counts distortion as the limit, so we followed the pulse curve.

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Distortion | 100 kΩ log | 50 % | 100 kΩ × `audioTaper()` | schematic, ours for the exact curve |
| Filter | 100 kΩ log | 40 % | 1.5 kΩ + 100 kΩ × `audioTaper()` | the same. More is darker, as on the original |
| Volume | 100 kΩ log | 47 % | divider with `audioTaper()` | the same |

Defaults are ours. Volume 47 % is about as loud as the clean signal.

| Filter knob | Treble cut |
|---|---|
| 0 % | 32 kHz |
| 25 % | 8.1 kHz |
| 40 % | 4.3 kHz |
| 50 % | 2.9 kHz |
| 75 % | 1.2 kHz |
| 100 % | 475 Hz |

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/ferrugem/FerrugemCircuit.h` | The circuit, part by part |
| `pedals/ferrugem/Ferrugem.cpp` | Knobs, defaults, layout |
| `core/dsp/Section.h` | `SlewLimit` (input stage of the op amp) and `Rails` (its supply limits), both made for this pedal |
| `render/pedals/ferrugem.json` | The looks, measured on the photos |

- Two sections: everything up to the gate of the FET, solved together, and the follower with Volume.
- The op amp is an input stage with a limited current (tanh curve), a compensation capacitor, two diodes that hold the voltage inside the supply, and an output resistance. The current limit divided by the capacitor is the slew rate. Rising and falling have different limits.
- 8× oversampling at 44.1 and 48 kHz. Knobs glide over 30 ms.

| Constant | Value | Origin |
|---|---|---|
| Compensation capacitor in the model | 100 pF | ours. Only its ratio to the currents matters |
| 2N5458 | 0.49 mA/V², threshold -3.5 V | ours: 6 mA and -3.5 V, the middle of a wide range for this part |
| Diodes | shared silicon model | see the index |

Left out: the load of the next pedal or amplifier on Volume, supply sag, noise, the capacitance of the diodes and the FET.

### Differences in the looks

- Another name, in similar letters, which fills the whole field of the logo.
- There is no light, because this version had none. Whether the pedal is on shows in the row at the bottom of the window.
- The box is as high as all our pedals, and the camera leans 12 degrees towards the player.

## 6. Checks

`tests/CircuitPedalTests.cpp`, groups "Ferrugem", "Ferrugem circuit" and "Ferrugem cost". References from `tests/spice/ferrugem.py`. All inputs are plucked notes.

| Case | Note, peak voltage | Distortion / Filter / Volume | Output peak | Difference to SPICE | Test limit | What finer device models change |
|---|---|---|---|---|---|---|
| guitar | 196 Hz, 0.25 V | 60 / 40 / 50 | 0.086 V | -65.8 dB | -61 | -52.2 dB |
| full | 82.4 Hz, 0.5 V | 100 / 0 / 100 | 0.673 V | -65.7 dB | -61 | -52.1 dB |
| clean | 329.6 Hz, 0.1 V | 0 / 0 / 60 | 0.028 V | -115.6 dB | -80 | -66.2 dB |
| quiet | 110 Hz, 2 mV | 70 / 70 / 50 | 0.060 V | -78.1 dB | -72 | -67.2 dB |
| bass | 41.2 Hz, 0.4 V | 40 / 100 / 80 | 0.303 V | -65.8 dB | -61 | -53.5 dB |

The SPICE op amp uses the same bandwidth, slew rates and limits as ours. The comparison proves the solver, not the reading of the data sheet.

| Check | Limit | Measured |
|---|---|---|
| Aliasing at full gain, -12 dBFS tone at 440 / 1318.5 / 2637 Hz | -86 / -70 / -64 dB | -92 to -98 / -75 to -82 / -69 to -71 dB |
| Distortion knob, gain added at 100 Hz / 400 Hz / 3 kHz | 46-50 / 58-62 / 41-45 dB | passes |
| Filter darkens 5 kHz against 100 Hz | by 16 to 26 dB | passes |
| Processing cost, stereo 48 kHz | 9 % of a core | about 3 %, with AVX2 |

## 7. Caveats and open questions

- **Never compared with a real RAT.**
- **LM308 chips differ.** The data sheet gives typical curves at ±15 V. In the pedal the chip runs from 9 V, where it may be a little slower.
- **Slew rate sources disagree:** 0.3 V/µs on most pages, 0.2 and 0.28 read from the pulse curve, 0.16 implied by another curve of the same data sheet. A slower value makes full distortion smoother and darker.
- **FET.** The 2N5458 varies by a factor of four between samples. It only changes the level by about 1 dB, because it is a follower.
- **Taper curves.** "Log" describes a family. The exact shape is ours.
- **No switch for other diodes.** LEDs or germanium would be a small addition, since the solver has a device for them.

## 8. Sources

1. [Tonepad, La Rata](https://www.ultimate-guitar.com/static/storage/forum/attachment/a/f/94034__tonepad_rat-1.pdf), revision 1, 8 January 2005: drawing and parts list. All part values.
2. [Nash Reilly, Simulating the ProCo RAT in LTspice](https://cushychicken.github.io/ltspice-proco-rat) and its [circuit file](https://github.com/Cushychicken/ltspice-guitar-pedals/tree/master/proco-rat-distortion): second drawing, same values.
3. [National Semiconductor, LM108/LM208/LM308 data sheet](https://highered.mheducation.com/sites/dl/free/0073373796/443736/LM308.pdf), December 1994, page 5: the curves for 30 pF.
4. [Coda Effects, ProCo RAT White Face (1985)](https://www.coda-effects.com/2016/01/proco-rat-white-face-1985.html): the versions and what changed between them.
5. [ElectroSmash, ProCo Rat analysis](https://electrosmash.com/proco-rat): slew rate figure, seen in a search result.
6. [MusicRadar, The FX files: Pro Co Rat](https://musicradar.com/news/the-fx-files-pro-co-rat): 67 dB on paper, less in practice, seen in a search result.
7. [PedalPCB forum, LM308 and OP07](https://forum.pedalpcb.com/goto/post?id=220727): gain of an LM308 at 1 kHz, seen in a search result.
8. [Found Sound, Pro Co RAT](https://foundsound.com.au/products/37223): photos of an early unit from above, for the artwork.
