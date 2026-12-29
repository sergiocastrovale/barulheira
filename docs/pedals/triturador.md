# Triturador

<img src="images/triturador.webp" alt="Triturador" height="360">

High gain distortion after the Marshall Shredmaster of 1991. Origins are explained in the [index](../README.md).

## How to use it

The one with the most gain of three pedals that Marshall made at that time. Contour takes the middle out, for metal, or leaves it in. British rock of the nineties used it the second way.

- **Place:** in front of a clean amp, after wah and octave.
- **Gain:** at 0 % it still clips a little when you play hard. From 50 % on it is dense, at 100 % there is noise and it needs the gate of the plugin.
- **Contour:** fully down it is all middle and cuts through a band. Fully up it takes 24 dB out at 720 Hz, which is great alone and gets lost with others.
- **Bass** does the most below 150 Hz, **Treble** above 3 kHz. Even fully up it is not a bright pedal.
- **Volume:** 60 % is about as loud as the guitar alone.

| To get | Gain | Bass | Contour | Treble | Volume |
|---|---|---|---|---|---|
| Rock with all the middle | 90 % | 80 % | 0 % | 80 % | 60 % |
| Scooped metal | 80 % | 70 % | 75 % | 70 % | 75 % |
| Lead | 70 % | 50 % | 20 % | 70 % | 60 % |
| Crunch | 20 % | 40 % | 25 % | 60 % | 60 % |

## 1. Exact model

| | |
|---|---|
| Maker and model | Marshall, UK, Shredmaster, the first one in the black box |
| Year | About 1991 to the mid nineties |
| Circuit we follow | A drawing of 19 December 1994 without an author [1]. A reader compared it with photos of a real board: all parts and tracks match, except for two misread values, which are corrected here [2] |
| Second source | madbean pedals, "Ripjaw" [3] |
| Looks | Drawn after the photos of the reissue in the same box [4] |

### Where the sources disagree

| Part | Sources | We use |
|---|---|---|
| R1, R2, R7, R8 | 41 kΩ and 4.1 kΩ [1], 47 kΩ and 4.7 kΩ on the board [2] | those of the board |
| R15 | 40 kΩ [1], 47 kΩ [2, 3] | 47 kΩ |
| Between the amplifiers | 220 nF, 9.4 kΩ, 100 nF in a row [1], 68 nF and 10 kΩ, "stock" [3] | the first, which makes 68.75 nF |
| 3.3 kΩ in front of Gain | only in [3] | left out |
| Treble | 22 kΩ [1], 25 kΩ [3] | 22 kΩ |
| Taper of Gain | "A" [1], linear [3] | linear, like in its sister [Chefia](chefia.md) |
| C18 | 1 nF, also "stock" in [3], which uses 150 pF for more treble | 1 nF |

## 2. Published specs

We know of no numbers by the maker for the old one. The drawings say 9 V.

## 3. Circuit

Signal path: first amplifier, Gain, second amplifier, two diodes, Bass and Treble, third amplifier, Contour, fourth amplifier, Volume.

### Parts (numbers as in the drawing, all values: schematic)

| Part | Value | Function | In our model |
|---|---|---|---|
| R3 | 2.2 MΩ | Keeps the input quiet while switching | no, one cannot hear it |
| C2, R4 | 10 nF, 1 MΩ | Input, bass cut at 16 Hz | yes |
| U1, U2 | two TL072 | Four amplifiers | yes, with bandwidth and limits |
| R6, C4 | 3.3 kΩ, 47 nF | Leg of the first amplifier: less gain below 1 kHz | yes |
| C3 | 100 pF | Treble cut of the first amplifier | yes |
| R5, Gain | 100 kΩ | One side is the feedback of the first amplifier, the other the input of the second | yes |
| C5, R7, R8, C6 | 220 nF, 4.7 kΩ twice, 100 nF | Into the second amplifier | yes, with one capacitor |
| R9, C7 | 680 kΩ, 47 pF | Its feedback, treble cut at 5 kHz | yes |
| C8, R10 | 100 nF, 10 kΩ | Into the diodes | yes |
| D2, D3 | 1N4148 | Clip at about 0.6 V | yes |
| C11, R13, Treble | 22 nF, 22 kΩ linear | Treble | yes |
| R11, C10, C9, R12, R14 | 6.8 kΩ, 220 nF, 22 nF, 100 kΩ audio, 1 kΩ | Bass | yes |
| R16, C13, R15, C12 | 220 kΩ, 2.2 nF, 47 kΩ, 220 nF | Third amplifier: 15 dB, less above 330 Hz | yes |
| R17, R18, R19, C14, C15, C16, R23 | 100 Ω, 33 kΩ twice, 1 nF, 100 nF, 47 nF, 100 kΩ linear | Contour | yes |
| C17, R20, R21, C18 | 220 nF, 100 kΩ twice, 1 nF | Fourth amplifier, treble cut at 1.6 kHz | yes |
| R24, Volume, C19, R22 | 100 kΩ audio, 220 nF, 1 MΩ | Output | yes |
| 1N4007 | | In the supply | as 8.4 V instead of 9 V |

### What it computes to (derived)

Gain for very quiet notes with Volume at 100 % and the other knobs at 50 %, in dB:

| Setting | 82 Hz | 250 Hz | 720 Hz | 3 kHz | 6 kHz |
|---|---|---|---|---|---|
| Gain 0 % | 14.7 | 14.5 | 8.2 | -6.1 | -13.8 |
| Gain 25 % | 18.4 | 23.8 | 24.5 | 14.4 | 7.0 |
| Gain 50 % | 23.6 | 31.7 | 32.9 | 22.9 | 15.4 |
| Gain 75 % | 29.4 | 39.4 | 41.0 | 30.9 | 23.2 |
| Gain 100 % | 34.9 | 50.4 | 54.2 | 44.3 | 36.1 |
| Bass 0 / 100 % | 8.5 / 29.2 | 21.6 / 34.5 | 26.4 / 33.7 | 21.2 / 22.5 | 14.9 / 15.2 |
| Contour 0 / 100 % | 24.4 / 24.5 | 33.2 / 27.2 | 34.5 / 10.5 | 23.5 / 18.8 | 15.1 / 13.5 |
| Treble 0 / 100 % | 23.1 / 24.1 | 31.0 / 32.3 | 31.9 / 34.1 | 18.7 / 26.4 | 8.0 / 19.7 |

The last three rows are with Gain at 50 %.

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Gain | 100 kΩ | 50 % | linear | see section 1 |
| Bass | 100 kΩ audio | 50 % | `audioTaper()` | schematic, ours for the exact curve |
| Contour | 100 kΩ linear | 40 % | linear | schematic |
| Treble | 22 kΩ linear | 60 % | linear | schematic |
| Volume | 100 kΩ audio | 62 % | `audioTaper()` | schematic, ours for the exact curve |

The defaults are ours.

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/triturador/TrituradorCircuit.h` | The circuit, part by part |
| `pedals/triturador/Triturador.cpp` | Knobs, defaults, layout |
| `render/pedals/triturador.json` | The looks, measured on the photos |

- Three sections: up to Treble, Contour with the amplifiers around it, Volume.
- 8× oversampling at 44.1 and 48 kHz. Knobs glide over 30 ms.

| Constant | Value | Origin |
|---|---|---|
| Bandwidth of the TL072 | 3 MHz | data sheet, typical |
| Its output | up to 1.66 V from ground and supply | the TL072 of our other pedals |
| Diodes | the shared model of a 1N4148 | see the index |

Left out: the speed limit of the op amps, the capacitance of the diodes, supply sag, noise.

### Differences in the looks

- The gold lines run through, without gaps around the large letters.
- The name at the bottom is pressed into the box. Ours is printed in dark grey.
- The camera looks from above, so the front edge is narrow.

## 6. Checks

`tests/RigPedalTests.cpp`, groups "Triturador", "Triturador circuit" and "Triturador cost". References from `tests/spice/triturador.py`. All inputs are plucked notes.

| Case | Note, peak voltage | Gain / Bass / Contour / Treble / Volume | Output peak | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| guitar | 196 Hz, 0.25 V | all at 50 | 0.128 V | -53.7 dB | -51 |
| iron | 146.8 Hz, 0.2 V | 90 / 80 / 0 / 80 / 60 | 0.275 V | -57.3 dB | -55 |
| full | 82.4 Hz, 0.5 V | all at 100 | 1.221 V | -50.5 dB | -48 |
| clean | 329.6 Hz, 20 mV | 0 / 30 / 20 / 80 / 100 | 0.110 V | -84.3 dB | -82 |
| quiet | 110 Hz, 0.5 mV | 60 / 0 / 100 / 0 / 80 | 0.001 V | -79.3 dB | -76 |

| Check | Limit | Measured |
|---|---|---|
| Aliasing with Contour at 0 % and the other knobs at 100 %, -12 dBFS tone at 440 / 1318.5 / 2637 Hz | -60 / -60 / -50 dB | -92 / -62 / -53 dB at worst, at 44.1 kHz |
| What Contour takes from 600 Hz | 12 to 40 dB | inside |
| Processing cost, stereo 48 kHz | 9 % of a core | 4.2 %, at its loudest 5.4 % |

## 7. Caveats and open questions

- **Never compared with a real Shredmaster**, and nobody has judged it by ear yet.
- **The drawing has no author.** What makes it trustworthy is the reader's comparison with a real board, which we did not see ourselves, and that the second drawing agrees.
- **Whistling:** [3] says that a small copy of it can whistle with Gain at 100 % and Contour at 0 %, because the wires are close to each other. Ours has no such paths and stays quiet.

## 8. Sources

1. Drawing of 19 December 1994, in this collection: https://github.com/yuvadm/guitar-effects-schematics/blob/master/Distortion%20Boost%20and%20Overdrive/Marshall%20Shredmaster.pdf
2. [Effects Layouts, Marshall Shredmaster](https://effectslayouts.blogspot.com/2024/10/marshall-shredmaster.html): the comment of 2 November 2024 compares [1] with a real board.
3. [madbean pedals, Ripjaw](https://madbeanpedals.com/projects/_folders/DistBoostOD/pdf/Ripjaw.pdf): second drawing, part values, changes to the original.
4. [Marshall, Shredmaster reissue](https://www.marshall.com/gb/en/product/shredmaster-vintage-reissue-pedal): photo, for the artwork.
