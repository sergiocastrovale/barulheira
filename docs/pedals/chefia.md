# Chefia

<img src="images/chefia.webp" alt="Chefia" height="360">

Distortion after the Marshall Guv'nor of 1988. Origins are explained in the [index](../README.md).

## How to use it

It was Marshall's first pedal, and was meant to put one of its amps into a box. Red LEDs clip hard, and behind them are three tone knobs that work on each other like those of an amp.

- **Place:** in front of a clean amp or one that begins to break up, after wah and compressor.
- **Gain:** at 0 % it is clean. From 25 % on loud notes clip, from 70 % on it is a full lead sound.
- **Middle:** the most important knob. Fully up it sings, below 30 % it gets thin.
- **Bass** at 0 % makes riffs tight. **Treble** does the most above 3 kHz.
- **Level:** there is a lot to spare. At 80 % it also pushes the amp.

| To get | Gain | Bass | Middle | Treble | Level |
|---|---|---|---|---|---|
| Crunch, about as loud as the guitar alone | 50 % | 50 % | 50 % | 50 % | 50 % |
| Singing blues lead | 70 % | 70 % | 100 % | 85 % | 60 % |
| Tight riffs | 65 % | 20 % | 60 % | 60 % | 60 % |
| Clean push for a loud amp | 5 % | 50 % | 100 % | 80 % | 100 % |

## 1. Exact model

| | |
|---|---|
| Maker and model | Marshall, UK, The Guv'nor, the first one in the black box |
| Year | 1988 to about 1991 |
| Circuit we follow | Drawing by Michael Burgundy, June 1999, with the values that he measured on his own [1] |
| Second and third source | madbean pedals, "Monocle" [2], and a layout that a reader compared with Marshall's own drawing and with an old one [3] |
| Looks | Drawn after the photos of the reissue in the same box [4] |

### Where the sources disagree

| Part | Sources | We use |
|---|---|---|
| Between the amplifiers | 220 nF, 10 kΩ and 100 nF in a row [1], 68 nF and 10 kΩ [2] | 68.75 nF, which is what both in a row make |
| C13 | 4 nF measured [1], 4.7 nF [2] | 4.7 nF |
| Taper of the pots | tone knobs "A", Level "B" [1], the other way round [2] | the second. In England the letters often stood for the opposite |
| Output of the effects loop | with [1], without [2] | without. It is a jack behind the last part, and changes nothing while empty |

## 2. Published specs

We know of no numbers by the maker for the old one. The drawings say 9 V.

## 3. Circuit

Signal path: first amplifier, Gain, second amplifier, two LEDs, tone controls, Level. Behind the LEDs there is no amplifier any more.

### Parts (numbers as in the drawing, all values: schematic)

| Part | Value | Function | In our model |
|---|---|---|---|
| R16 | 2.2 MΩ | Keeps the input quiet while switching | no, one cannot hear it |
| C5, R3 | 10 nF, 1 MΩ | Input, bass cut at 16 Hz | yes |
| IC1a, IC1b | TL072 | Two amplifiers | yes, with bandwidth and limits |
| R1, C1 | 2.2 kΩ, 100 nF | Leg of the first amplifier: less gain below 720 Hz | yes |
| C2 | 120 pF | Treble cut of the first amplifier | yes |
| VR1, Gain | 100 kΩ linear | One side is the feedback of the first amplifier, the other the input of the second | yes |
| C3, R2, C4 | 220 nF, 10 kΩ, 100 nF | Into the second amplifier | yes, with one capacitor |
| R6, C8 | 680 kΩ, 220 pF | Its feedback, treble cut at 1.1 kHz | yes |
| C9, R7 | 220 nF, 1 kΩ | Into the LEDs | yes |
| two LEDs | red, 3 mm | Clip at about 1.7 V | yes |
| C13, VR4, Treble | 4.7 nF, 10 kΩ linear | Treble | yes |
| C12, R11, VR3, Middle, C11 | 10 nF, 100 Ω, 10 kΩ linear, 220 nF | Middle | yes |
| R9, R10, C6 | 1.5 kΩ, 680 Ω, 68 nF | The way of the lows, treble cut | yes |
| C10, R8, VR2, Bass | 100 nF, 680 Ω, 10 kΩ linear | Bass | yes |
| VR5, Level | 100 kΩ audio | Output | yes |
| R12, C14 | 22 kΩ, 470 pF | Behind Level | yes |

### What it computes to (derived)

Gain for very quiet notes with Level at 100 % and the tone knobs at 50 %, in dB:

| Setting | 82 Hz | 250 Hz | 720 Hz | 3 kHz | 6 kHz |
|---|---|---|---|---|---|
| Gain 0 % | 3.1 | 4.7 | 2.0 | -11.9 | -17.0 |
| Gain 25 % | 9.8 | 19.2 | 23.1 | 12.0 | 7.0 |
| Gain 50 % | 16.9 | 27.7 | 31.7 | 20.6 | 15.4 |
| Gain 75 % | 23.3 | 35.6 | 39.8 | 28.6 | 23.2 |
| Gain 100 % | 29.2 | 46.5 | 52.7 | 41.6 | 35.9 |
| Bass 0 / 100 % | 3.9 / 18.1 | 18.8 / 28.4 | 28.2 / 31.7 | 24.7 / 16.4 | 17.6 / 13.0 |
| Middle 0 / 100 % | 17.2 / 17.4 | 26.1 / 29.0 | 24.5 / 32.5 | 17.2 / 22.3 | 16.4 / 15.3 |
| Treble 0 / 100 % | 17.4 / 16.3 | 28.7 / 26.8 | 32.9 / 31.0 | 20.0 / 24.8 | 9.2 / 21.5 |

The last three rows are with Gain at 50 %.

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Gain | 100 kΩ linear | 50 % | linear | schematic |
| Bass, Middle, Treble | 10 kΩ linear | 50 % | linear | schematic |
| Level | 100 kΩ audio | 55 % | `audioTaper()` | schematic, ours for the exact curve |

The defaults are ours.

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/chefia/ChefiaCircuit.h` | The circuit, part by part |
| `pedals/chefia/Chefia.cpp` | Knobs, defaults, layout |
| `render/pedals/chefia.json` | The looks, measured on the photos |

- One section for all of it. The LEDs take 3 mA from an amplifier that is at its limit, so they pull it down a little. Cut in two pieces, that was missing.
- 8× oversampling at 44.1 and 48 kHz. Knobs glide over 30 ms.

| Constant | Value | Origin |
|---|---|---|
| Bandwidth of the TL072 | 3 MHz | data sheet, typical |
| Its output | up to 1.66 V from ground and supply | the TL072 of our other pedals |
| LEDs | the shared model of a red LED | see the index |

Left out: the speed limit of the op amp, the capacitance of the LEDs, supply sag, noise.

### Differences in the looks

- The large name is in letters of another kind, and the lower one is a parody.
- The camera looks from above, so the front edge is narrow.

## 6. Checks

`tests/RigPedalTests.cpp`, groups "Chefia", "Chefia circuit" and "Chefia cost". References from `tests/spice/chefia.py`. All inputs are plucked notes.

| Case | Note, peak voltage | Gain / Bass / Middle / Treble / Level | Output peak | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| guitar | 196 Hz, 0.25 V | 50 / 50 / 50 / 50 / 60 | 0.177 V | -47.4 dB | -45 |
| blues | 146.8 Hz, 0.2 V | 70 / 70 / 100 / 85 / 60 | 0.205 V | -48.7 dB | -46 |
| full | 82.4 Hz, 0.5 V | all at 100 | 0.881 V | -46.8 dB | -45 |
| clean | 329.6 Hz, 50 mV | 0 / 30 / 20 / 80 / 100 | 0.071 V | -88.8 dB | -85 |
| quiet | 110 Hz, 2 mV | 60 / 0 / 0 / 0 / 80 | 0.017 V | -80.4 dB | -78 |

What is left of the difference are the speed of the op amp and the exact bend at its limits.

| Check | Limit | Measured |
|---|---|---|
| Aliasing with every knob at 100 %, -12 dBFS tone at 440 / 1318.5 / 2637 Hz | -60 / -60 / -50 dB | -89 / -63 / -56 dB at worst |
| Travel of Gain at 1 kHz | 40 to 60 dB | inside |
| Processing cost, stereo 48 kHz | 9 % of a core | 4.2 %, at its loudest 5.1 % |

## 7. Caveats and open questions

- **Never compared with a real Guv'nor**, and nobody has judged it by ear yet.
- **None of the drawings is by Marshall.** They agree with each other, and a reader of [3] says that the layout there matches Marshall's drawing.
- **The LEDs** are typical red ones. Which type was built in is not documented.

## 8. Sources

1. Michael Burgundy, drawing of 22 June 1999 with measured values, in this collection: https://github.com/yuvadm/guitar-effects-schematics/blob/master/Distortion%20Boost%20and%20Overdrive/Marshall%20Guvnor.gif
2. [madbean pedals, Monocle](https://madbeanpedals.com/projects/_folders/DistBoostOD/pdf/Monocle.pdf): second drawing, all part values.
3. [Effects Layouts, Marshall Guv'nor](https://effectslayouts.blogspot.com/2020/04/marshall-guvnor.html): layout, with the comments of readers who compared it.
4. [Marshall, The Guv'nor reissue](https://www.marshall.com/gb/en/product/guvnor-vintage-reissue-pedal): photo, for the artwork.
