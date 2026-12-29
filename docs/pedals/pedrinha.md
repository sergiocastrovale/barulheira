# Pedrinha

<img src="images/pedrinha.webp" alt="Pedrinha" height="360">

Phaser after the Electro-Harmonix Small Stone of the 1970s. Origins are explained in the [index](../README.md).

## How to use it

The other classic phaser next to [Noventa](noventa.md). It bends the signal less, so it sounds rounder and sinks deeper, best with a slow Rate.

- **Place:** in front of the amp for a soft swirl, behind a distortion for a stronger one.
- **Rate:** from 13 seconds for one sweep to 10 sweeps in a second. Below 50 % it is slow. The knob does most in its last quarter.
- **Color:** up, the end of the chain goes back to the beginning. It gets hollow and sings like a voice, sweeps further and half as slow again. It also gets quieter, like the real one.
- **Loudness:** 3 dB below the guitar alone, with Color 6 to 8 dB. Turn up behind it.

| To get | Rate | Color |
|---|---|---|
| Slow swirl on clean arpeggios | 35 % | Off |
| Wide sweep on held chords | 25 % | On |
| Rotating speaker | 88 % | Off |
| Underwater | 95 % | On |

## 1. Exact model

| | |
|---|---|
| Maker and model | Electro-Harmonix, New York, Small Stone EH4800, circuit board "issue J" |
| Year | About 1977 to 1979 |
| Circuit we follow | Drawing by R.G. Keen, in the version with part numbers [1], with the corrections that JD Sleep found on his own issue J [2] |
| Second source | Two repaired units of 1977 and 1979 [3]. The chips are what the drawing says, and one of them whistles with Color on and nothing plugged in. Ours has the same loop: 0.87 with a guitar, more than 1 with an open input |
| Looks | Drawn after the photos of the later one with a light [4]. The one of the 1970s has the same print without the light, often in red [5] |

### Where the sources disagree

| Part | Sources | We use |
|---|---|---|
| R7, R11, R12, R15, R23, R42 | hard to read on [1]: 47, 33, 47, 47, 75 and 47 kΩ, or a tenth of it | a tenth of it [2] |
| 470 Ω from the battery | not on [1], found by [2] | yes |
| R35, 10 kΩ behind the last stage | on [1], missing in [2] | left out |
| Pins 2 and 3 of the chips | the signs on [1] are swapped, the numbers are right [2] | the numbers |

## 2. Published specs

We know of no numbers by the maker for the old one. The supply is one 9 V battery.

## 3. Circuit

Signal path: input amplifier with two transistors, four stages, sum of the first and the last. A fifth chip is the oscillator.

### Parts (numbers as in [1], all values: schematic)

| Part | Value | Function | In our model |
|---|---|---|---|
| R4, C2, R5 | 100 kΩ, 6.8 nF, 470 kΩ | Input, bass cut at 41 Hz | yes |
| Q1, Q2, R6, R7, R42 | 2N5088, 2N5087, 10 kΩ, 4.7 kΩ twice | Input amplifier, twice as loud | yes |
| C3 | 10 µF | Into the first stage | yes |
| IC1 to IC4 | EH1048, like a CA3094 | Four stages: an amplifier whose strength follows a current, and a follower | yes |
| R25, R28, R41, R37 | 30 kΩ, 27 kΩ | Into each stage | yes |
| R27, R29, R40, R36 | 1 kΩ | Make the signal small, so that the stage bends it little | yes |
| R30, R32, R38, R34 | 27 kΩ | Feedback of each stage | yes |
| C4, C5, C9, C8 | 6.8 nF | Turn the phase | yes |
| R31, R33, R39 | 10 kΩ | Load of the followers | as their loss of 2.8 % |
| R8, R13, C7, R14 | 30 kΩ, 27 kΩ, 100 nF, 470 kΩ | Sum of clean and turned, output | yes |
| R11, R12, R10, C6, R9 | 3.3 kΩ, 4.7 kΩ, 27 kΩ, 100 nF, 270 kΩ | Way back, switched by Color | yes |
| IC5, C12, R19 | EH1048, 33 µF, 27 kΩ | Oscillator | as a formula |
| Q3, Q4, R15, R17, R18, R20, R16, C10 | 2N5087 twice, 4.7, 15, 1, 1.8, 22 kΩ, 100 nF | Decide where the sweep turns around. Color changes them too | as two limits |
| R21, R22, R23 | 1 MΩ, 27 kΩ, 7.5 kΩ | Rate | yes |
| R24 | 100 Ω | From the oscillator to all four stages | yes |
| R1, R3, C1, 470 Ω | 10 kΩ, 15 kΩ, 33 µF | Supply | as 7.45 V and 2.98 V. For the oscillator it moves |

### What it computes to (derived)

| | Color off | Color on |
|---|---|---|
| Current for each stage | 16 to 141 µA | 10 to 207 µA |
| Lower notch | 100 to 910 Hz | 65 to 1340 Hz |
| Upper notch | 600 to 5300 Hz | 375 to 7800 Hz |
| One sweep at Rate 0 / 60 / 100 % | 13.0 / 1.4 / 0.09 s | 18.8 / 2.0 / 0.13 s |

The four stages look like diodes to the oscillator. So the sweep moves evenly in octaves, not in Hz, which makes it sound smooth.

## 4. Controls

| Control | Real part | Default | Mapping | Origin |
|---|---|---|---|---|
| Rate | 1 MΩ, reversed logarithmic | 45 % | `audioTaper()`, reversed | value: schematic. Taper: [3] |
| Color | slide switch | off | off / on | schematic |

The defaults are ours.

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/pedrinha/PedrinhaCircuit.h` | The circuit, part by part |
| `pedals/pedrinha/Pedrinha.cpp` | Knob, switch, layout |
| `render/pedals/pedrinha.json` | The looks, measured on the photos |

- One section for the whole signal path, because Color goes from its end to its beginning.
- The oscillator is a capacitor that is charged and discharged, and the current that its voltage makes. It is calculated at every eighth step.
- 4× oversampling at 44.1 and 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| Limits of the current | see section 3 | the whole pedal in ngspice, with common models for its transistors |
| Loss at the output of the oscillator chip | as 8.6 to 10 Ω more | fitted to the same |

Left out: noise, the limits of the followers, and the slow movement of the supply in the signal.

### Differences in the looks

- The knob has fine ribs at its side, the real one is smooth.
- The names are parodies, and the emblem between the two words of the maker is missing.

## 6. Checks

`tests/RigPedalTests.cpp`, groups "Pedrinha", "Pedrinha circuit" and "Pedrinha cost". References from `tests/spice/pedrinha.py`. There the oscillator runs too, with all of its transistors. All inputs are plucked notes.

| Case | Note, peak voltage | Rate, Color | Output peak | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| slow | 196 Hz, 0.25 V | 30 %, off | 0.210 V | -37.2 dB | -36 |
| middle | 110 Hz, 0.2 V | 60 %, off | 0.216 V | -44.6 dB | -43 |
| fast | 329.6 Hz, 0.25 V | 90 %, off | 0.284 V | -29.7 dB | -28 |
| loud | 146.8 Hz, 1 V | 80 %, off | 1.023 V | -35.4 dB | -34 |
| color | 196 Hz, 0.25 V | 70 %, on | 0.133 V | -34.7 dB | -33 |
| quiet | 110 Hz, 2 mV | 80 %, on | 0.0018 V | -39.9 dB | -38 |

What is left are fractions of a millisecond in the sweep. In a real pedal it is off by far more, because the 33 µF capacitor alone may be 20 % off.

| Check | Limit | Measured |
|---|---|---|
| Lowest and highest current, seconds of a sweep, at five settings, against ngspice | 3 % | 2.1 % at worst |
| Aliasing with the oscillator held, 2.6 kHz, 0.25 V | -75 dB | -116 dB, with Color -126 dB |
| Processing cost, stereo 48 kHz | 9 % of a core | 3.7 % |

## 7. Caveats and open questions

- **Never compared with a real Small Stone**, and nobody has judged it by ear yet. We found no measurement of one.
- **Other issues** have other parts. Those with LM13600 chips sweep differently.
- **How far it sweeps** depends on the transistors of the oscillator. With other common models for them it changes by 6 %.

## 8. Sources

1. General Guitar Gadgets, Small Stone, drawing by R.G. Keen with part numbers by JD Sleep: https://generalguitargadgets.com/diagrams/smallstj_sc.pdf
2. JD Sleep, project notes: https://generalguitargadgets.com/wp-content/uploads/smallstj.txt
3. [False Electronics, two old Small Stones](https://falseelectronics.blogspot.com/2019/02/2-70s-electro-harmonic-small-stone.html): repair, chips, dates, taper.
4. [Bonedo, test of the Small Stone](https://www.bonedo.de/?p=482424): photos, for the artwork.
5. [Soundgas, Small Stone](https://soundgas.com/products/electro-harmonix-small-stone): photo of an old one.
