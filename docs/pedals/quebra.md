# Quebra-Mágoas

<img src="images/quebra.webp" alt="Quebra-Mágoas" height="360">

Soft overdrive after the first Marshall Bluesbreaker pedal. Origins are explained in the [index](../README.md).

## How to use it

It distorts late and little. Playing softer cleans it up, and the guitar still sounds like itself. Many later pedals are based on it.

- **Place:** in front of a clean amp or one that begins to break up, after wah and compressor.
- **Gain:** up to the middle it is nearly clean. Fully up it is a soft overdrive, never a distortion.
- **Tone:** cuts highs only. At 100 % there is still less treble than without the pedal.
- **Volume:** there is little to spare. With Gain below 30 % it needs to be near the top.
- **Off** is off: nothing stays in the way.

One choice is in the menu of the pedal, which a right click opens:

| Choice | Options | What it does |
|---|---|---|
| **Version** | First (default) | The usual one |
| | Second | Up to 6 dB more gain, but only above 1 kHz, so it is brighter and has more bite |

| To get | Gain | Tone | Volume | Version |
|---|---|---|---|---|
| As loud as the guitar alone | 50 % | 60 % | 75 % | First |
| A clean sound with a little more weight | 0 % | 100 % | 100 % | First |
| Blues solo | 80 % | 65 % | 80 % | First |
| Edge for a dark amp | 60 % | 80 % | 80 % | Second |

## 1. Exact model

| | |
|---|---|
| Maker and model | Marshall, Bluesbreaker, the pedal in the large black box |
| Version | 1991. The second version has two other resistors |
| Circuit we follow | General Guitar Gadgets, "original in black enclosure", drawing of 2019 [1] |
| Second source | Aion FX, "Cerulean" [2]: the same circuit, with the parts of both versions |
| Looks | Drawn after photos of an old one [4] and of the reissue in the same box [5] |

### Where the sources disagree

| Part | Sources | We use |
|---|---|---|
| Capacitor in the feedback of the first amplifier | 10 pF for the first version [1], 47 pF for both [2] | 47 pF. The difference cannot be heard: both act far above 20 kHz unless Gain is at the top |
| Output capacitor | 0.1 µF [1, 3], 1 µF [2] | 0.1 µF. Into the next pedal both leave the lows alone |
| 10 pF across the second amplifier | only in [2], as an addition of its author | left out |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Controls | Gain, Tone, Volume | the pedal itself |
| Supply | 9 V | [1] |

We know of no other numbers by the maker for the old one.

## 3. Circuit

Signal path: first amplifier, Gain, second amplifier with four diodes in its feedback, Tone, Volume.

### Parts (numbers as in the drawing, all values: schematic)

| Part | Value | Function | In our model |
|---|---|---|---|
| C1, R4 | 10 nF, 1 MΩ | Input, bass cut at 16 Hz | yes |
| IC1a, IC1b | TL072 | Two amplifiers | yes, with bandwidth and limits |
| C3, R2, C2, R3 | 10 nF, 27 kΩ, 10 nF, 33 kΩ | Leg of the first amplifier: more gain for the highs | yes |
| the same in the second version | 4.7 kΩ and 3.3 kΩ for R2 and R3 | | yes, as a choice |
| C4 | 47 pF | Treble cut of the first amplifier | yes |
| GAIN | 100 kΩ linear | One side is the feedback of the first amplifier, the other the input of the second | yes |
| C6, R8, C7, R7 | 0.22 µF, 4.7 kΩ, 0.22 µF, 4.7 kΩ | Into the second amplifier | yes |
| R10 | 220 kΩ | Its feedback | yes |
| R11, D1 to D4 | 6.8 kΩ, four 1N4148, two and two | Clip softly: the resistor lets some of the peaks through | yes |
| R9, TONE, C8 | 1 kΩ, 25 kΩ linear, 10 nF | Treble cut | yes |
| R12, C9 | 6.8 kΩ, 10 nF | Second treble cut | yes |
| VOLUME | 100 kΩ audio | Output | yes |
| C10, R13 | 0.1 µF, 1.5 MΩ | Output | yes |
| 1N4001 | | In the supply | as 8.4 V instead of 9 V |

### What it computes to (derived)

Gain for very quiet notes with Tone and Volume at 100 %, in dB:

| Gain | 82 Hz | 250 Hz | 720 Hz | 3 kHz | 10 kHz |
|---|---|---|---|---|---|
| 0 % | 4.9 | 5.1 | 4.6 | 0.4 | -8.4 |
| 25 % | 7.3 | 8.5 | 10.9 | 10.6 | 2.3 |
| 50 % | 10.5 | 13.1 | 17.2 | 17.8 | 9.5 |
| 75 % | 15.0 | 19.3 | 24.4 | 25.4 | 16.9 |
| 100 % | 21.2 | 30.7 | 37.5 | 38.7 | 30.1 |
| 100 %, second version | 20.9 | 30.7 | 38.9 | 45.0 | 43.5 |

Gain is one pot for both amplifiers: what it adds to the feedback of the first, it takes from the input of the second. At 0 % the first one only follows, and the versions sound the same.

Tone with Gain at 0 %:

| Tone | 82 Hz | 720 Hz | 3 kHz | 10 kHz |
|---|---|---|---|---|
| 0 % | 2.7 | -3.4 | -16.0 | -32.1 |
| 50 % | 3.7 | -0.2 | -9.1 | -19.0 |
| 100 % | 4.9 | 4.6 | 0.4 | -8.4 |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Gain | 100 kΩ linear | 50 % | linear | schematic |
| Tone | 25 kΩ linear | 60 % | linear | schematic |
| Volume | 100 kΩ audio | 75 % | `audioTaper()` | schematic, ours for the exact curve |
| Version | in the menu | First | changes R2 and R3 | schematic |

The defaults are ours. Volume 75 % is as loud as the guitar alone, measured with plucked notes.

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/quebra/QuebraCircuit.h` | The circuit, part by part |
| `pedals/quebra/Quebra.cpp` | Knobs, choice, defaults, layout |
| `render/pedals/quebra.json` | The looks, measured on the photos |

- Two sections: both amplifiers with Gain between them, then Tone and Volume.
- 8× oversampling at 44.1 and 48 kHz. Knobs glide over 30 ms.

| Constant | Value | Origin |
|---|---|---|
| Bandwidth of the TL072 | 3 MHz | data sheet, typical |
| Its output | up to 1.66 V from ground and supply | the TL072 of our other pedals |
| Diodes | the shared model of a 1N4148 | see the index |

Left out: the capacitance of the diodes, which only delays the sound by 0.8 µs, the speed limit of the op amp, supply sag, noise.

### Differences in the looks

- The two blue lines run through, without gaps around the large letters. The large name below is white, not black.
- The recess with the knobs is longer, so that they have room below.
- Another name, in letters of the same kind. The large name pressed into the box is another one too.
- The camera looks from above, so the front edge is narrow.

## 6. Checks

`tests/RigPedalTests.cpp`, groups "Quebra", "Quebra circuit" and "Quebra cost". References from `tests/spice/quebra.py`. All inputs are plucked notes.

| Case | Note, peak voltage | Gain / Tone / Volume, version | Output peak | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| guitar | 196 Hz, 0.25 V | 60 / 50 / 70, first | 0.190 V | -55.5 dB | -53 |
| full | 82.4 Hz, 0.5 V | 100 / 100 / 100, first | 1.557 V | -57.1 dB | -54 |
| clean | 329.6 Hz, 0.15 V | 0 / 30 / 100, first | 0.230 V | -52.9 dB | -50 |
| quiet | 110 Hz, 4 mV | 80 / 80 / 60, second | 0.016 V | -56.7 dB | -54 |
| second | 146.8 Hz, 0.3 V | 90 / 60 / 80, second | 0.448 V | -56.0 dB | -53 |

What is left of the difference is that delay of 0.8 µs.

| Check | Limit | Measured |
|---|---|---|
| Aliasing at full gain, second version, -12 dBFS tone at 440 / 1318.5 / 2637 Hz | -110 / -78 / -52 dB | -122 to -135 / -82 / -56 to -57 dB |
| Both versions with Gain at 0 % | equal within 0.5 dB | inside |
| Travel of Gain at 1 kHz | 28 to 38 dB | inside |
| Processing cost, stereo 48 kHz | 9 % of a core | 2.7 % |

## 7. Caveats and open questions

- **Never compared with a real Bluesbreaker.**
- **When the second version came** is not documented. Both sources only say that it exists.
- **The limits of the op amp** are typical values. They only matter with loud pickups and Gain near the top.

## 8. Sources

1. [General Guitar Gadgets, Bluesbreaker](https://generalguitargadgets.com/effects-projects/distortion/bluesbreaker/): drawing of the original, all part values.
2. [Aion FX, Cerulean Amp Overdrive](https://aionfx.com/app/files/docs/cerulean_documentation.pdf): second drawing, parts of both versions.
3. [madbean pedals, 8Ball](https://madbeanpedals.com/projects/_folders/StandardSeries/pdf/8Ball.pdf): third drawing, for the output capacitor.
4. [Pedaltown, the story of the Marshall Blues Breaker pedal](https://pedaltown.nl/en/the-story-of-the-marshall-blues-breaker-pedal): photo of an old one.
5. [Marshall, Bluesbreaker reissue](https://www.marshall.com/gb/en/product/bluesbreaker-vintage-reissue-pedal): photo from the front, for the artwork.
