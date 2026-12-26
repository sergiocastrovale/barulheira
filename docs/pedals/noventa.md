# Noventa

<img src="images/noventa.webp" alt="Noventa" height="360">

Phaser after the MXR Phase 90. Origins are explained in the [index](../README.md).

## How to use it

Two notches wander through the sound, up and down. One knob sets how fast. The name is Portuguese for ninety.

- **Place:** in front of the amp, as on the records. There the notches change what the amp distorts. Behind the amp the effect is wider and cleaner.
- **Slow** for solos and for chords that should swirl. **Fast** for a wobble like that of a rotating speaker.
- **A little louder:** between the notches the pedal adds up to 6 dB, like the real one.

One choice is in the menu of the pedal, which a right click opens. The real pedal does not have it on its front either.

| Choice | Options | What it does |
|---|---|---|
| **Circuit** | Script logo, 1974 (default) | Soft and even |
| | Block logo, with feedback | A hump in the mids between the notches, and more distortion |

| To get | Speed | Circuit | Factory preset |
|---|---|---|---|
| Hard rock solos of 1978 | 25 % | Script | Eruptive Youth |
| Slow clean chords of 1975 | 35 % | Script | Slow Diamonds |
| Rotating speaker | 85 % | Script | |

## 1. Exact model

| | |
|---|---|
| Maker and model | MXR Innovations, Phase 90 |
| Version | With the script logo, 1974: six 741 amplifiers, no feedback. Second circuit: the one of the block logo pedals from the late 1970s on |
| Circuit we follow | General Guitar Gadgets, P90 [1], which keeps to the original board |
| Second and third source | ElectroSmash [2], and Mad Bean Pedals with measured voltages [3] |
| Measured on a real circuit | Eichas, Fink, Holters and Zölzer, DAFx-14 [4]: sweep, harmonics, and curves of a transistor |
| Looks | Drawn after photos of one from 1974 [5] |

MXR never published a drawing that we could find. The logo does not tell the circuit for sure: some early pedals with the block logo still have the first one [6].

### Where the sources disagree

| Part | Sources | We use |
|---|---|---|
| Resistor beside each FET | 22 kΩ [1, 3], 24 kΩ [2] | 22 kΩ |
| Feedback resistor of the block logo circuit | 22 kΩ [1], 24 kΩ [2] | 22 kΩ |
| Speed pot | 500 kΩ [1, 3], 470 kΩ [2] | 500 kΩ |
| Resistor in series with it | 4.7 kΩ [1, 3], none drawn [2] | 4.7 kΩ |
| Amplifiers | 741 in old ones [2], TL072 and TL074 in copies [3] | 741 |
| The pedal's own 5.1 V | 5.0 V measured [1], 4.3 V measured [3] | 5.0 V |

## 2. Published specs

Dunlop lists 1 MΩ and 10 kΩ for the input and output of the version sold today, and no speeds. Measured by others:

| | Theirs | Ours |
|---|---|---|
| Upper notch at the top of the slowest sweep, with feedback | 3.4 kHz [4] | 3.2 kHz |
| Upper notch three seconds later | 0.65 kHz [4] | 0.6 kHz |
| Twelve points of that sweep | read from their figure 8 [4] | 0.19 octaves away on average |
| Voltage at the gates | 2.5 V, moving [1] | 2.18 to 2.55 V |
| 2nd to 7th harmonic of 1 V at 1 kHz, with feedback, compared to the 1st | 0, -3, -12.5, -23, -30, -36 dB [4] | within 4 dB, see section 6 |

## 3. Circuit

Four stages in a row turn the phase of the signal, each by up to half a turn. How far depends on the frequency and on a resistance. Where the four together make half a turn, or one and a half, the sum with the clean signal is zero: two notches, the upper one at 5.8 times the frequency of the lower one. The resistances are the channels of four FETs, whose gates follow one slow oscillator.

### Parts

Numbers as in the drawing of General Guitar Gadgets [1].

| Part | Value | Function | In our model |
|---|---|---|---|
| R1, C1, R2 | 10 kΩ, 10 nF, 470 kΩ | Input, cuts below 34 Hz | yes |
| IC1 | 741 | Keeps the rest away from the guitar | yes |
| R7 to R14 | 10 kΩ each | Gain of the four stages | yes |
| C2 to C5 | 47 nF each | Turn the phase | yes |
| Q1 to Q4 | 2N5952, matched | Resistances that the oscillator moves | yes |
| R3 to R6 | 22 kΩ each | Beside them, the most that the resistance can be | yes |
| IC2 to IC5 | 741 | The four stages | yes |
| R15 | 22 kΩ | Feedback from the last stage to the second. Only in the block logo circuit | yes |
| R24, R27, R26 | 150 kΩ each | Mix clean and turned signal | yes |
| Q5, R28 | 2N4125, 56 kΩ | The mixer | yes |
| C9, R29, R30 | 47 nF, 150 kΩ, 10 kΩ | Output | yes |
| IC6, R19, R23, R25, C8 | 741, 150 kΩ, 150 kΩ, 470 kΩ, 10 nF | Oscillator | yes |
| C7, R20, R21 | 15 µF, 4.7 kΩ, 500 kΩ pot | Set its speed | yes |
| R17, R18, C10 | 1 MΩ, 3.9 MΩ, 47 nF | Bring a fifth of its triangle to the gates | yes |
| R22 | 250 kΩ trimmer | Sets the middle of the sweep | yes |
| R16, D2, C6 | 10 kΩ, 5.1 V Zener, 10 µF | Half of the supply | as a perfect 5 V |

**The FETs decide.** A textbook FET closes at one certain voltage. With that formula the sweep is 0.6 octaves away from the measured one on average, because it stands still at the bottom and rushes at the top. Real ones close gradually. Our curve does the same, and all other parts can stay as drawn:

    I = 0.91 mA/V² × (F(gate - source)² - F(gate - drain)²)
    F(x) = 0.155 V × ln(1 + exp((x + 2.7 V) / 0.155 V))

2.7 V and 0.91 mA/V² are from the measured curves of a transistor [4], 0.155 V from the measured sweep [4]. The same formula makes the distortion: a loud signal moves the resistance by itself, and most of it is the second harmonic.

### What the stages compute to (derived)

| Speed | Seconds per sweep | Sweeps per second | Lower notch | Upper notch |
|---|---|---|---|---|
| 0 % | 7.6 | 0.13 | 111 to 657 Hz | 0.65 to 3.8 kHz |
| 20 % | 3.7 | 0.27 | 112 to 655 Hz | 0.65 to 3.8 kHz |
| 40 % | 1.8 | 0.56 | 113 to 651 Hz | 0.66 to 3.8 kHz |
| 60 % | 0.83 | 1.2 | 116 to 637 Hz | 0.68 to 3.7 kHz |
| 80 % | 0.35 | 2.9 | 130 to 586 Hz | 0.76 to 3.4 kHz |
| 100 % | 0.10 | 10 | 187 to 428 Hz | 1.1 to 2.5 kHz |

Fast sweeps are narrower, because C10 slows the gates down. With feedback the upper notch lies 16 % lower and is only 8 dB deep, the lower one lies 10 % higher, and the hump between them reaches 10 dB instead of 6 dB.

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Speed | 500 kΩ, reverse log | 40 % | 504.7 kΩ to 4.7 kΩ, 80 kΩ in the middle | Taper as drawn [1, 3], its curve as that of a usual log pot |
| Circuit | in the menu | Script logo | R15 out or in | [1] |

Measured with a real guitar recording, the pedal is 1 to 2.5 dB louder than the guitar alone.

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/noventa/NoventaCircuit.h` | The circuit, part by part, and the curve of the FETs |
| `pedals/noventa/Noventa.cpp` | Knob, choice, defaults, layout |
| `render/pedals/noventa.json` | The looks, measured on the photo |

Input, first stage, the other three stages with the feedback around them, and the mixer are one section each. Between them stands the output of an amplifier, so nothing flows back. The oscillator is a circuit like the others and is calculated for every 8th sample. The gates move in straight lines between two of its steps. 4× oversampling at 44.1 and 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| 741 | 1 MHz, ends 1 V from both ends of the supply | data sheet: ±14 V at ±15 V |
| Trimmer | 33.7 % | ours, so that the sweep reaches as high as the measured one |
| 2N4125 | gain 100, saturation 1.4 fA, Early voltage 19 V | the same family as the 2N3906 |
| Battery | 9 V | |
| What comes next | 1 MΩ | ours |

The oscillator starts in the middle of its sweep when the pedal is loaded, and goes on while the pedal is off.

Left out: differences between the four FETs, the click of the oscillator that reaches the 5 V, a battery that runs down, noise. Switched off, the real one stays connected to the guitar. Ours is gone when it is off.

### Differences in the looks

- Another maker and another name, in similar letters.
- The chips in the paint are in other places.
- The camera leans 12 degrees towards the player, so the front edge shows. The photo was taken from straight above.

## 6. Checks

`tests/ClassicPedalTests.cpp`, groups "Noventa", "Noventa circuit" and "Noventa cost". References from `tests/spice/noventa.py`, with the oscillator running. All inputs are plucked notes.

| Case | Circuit | Note, peak voltage | Speed | Output peak | Difference to SPICE | Test limit | What finer device models change |
|---|---|---|---|---|---|---|---|
| slow | Script | 196 Hz, 0.25 V | 20 % | 0.35 V | -63.5 dB | -57 dB | -46.1 dB |
| middle | Script | 110 Hz, 0.2 V | 60 % | 0.39 V | -63.4 dB | -56 dB | -44.8 dB |
| fast | Script | 329.6 Hz, 0.25 V | 100 % | 0.40 V | -51.1 dB | -48 dB | -23.3 dB |
| quiet | Script | 196 Hz, 2 mV | 80 % | 3.0 mV | -53.4 dB | -48 dB | -31.9 dB |
| loud | Script | 146.8 Hz, 1 V | 80 % | 1.32 V | -53.8 dB | -49 dB | -32.7 dB |
| block | Block | 196 Hz, 0.25 V | 70 % | 0.40 V | -51.8 dB | -46 dB | -28.2 dB |
| block_loud | Block | 110 Hz, 1 V | 90 % | 1.49 V | -55.1 dB | -50 dB | -29.7 dB |

What finer models change is mostly the speed of the sweep, by less than a percent: they let the oscillator end 0.1 V closer to its supply.

| Check | Limit | Measured |
|---|---|---|
| Upper notch at the top of the slowest sweep, with feedback | 3.05 to 3.75 kHz | 3.2 kHz |
| Upper notch at its bottom | below 650 Hz | 545 Hz |
| Seconds of the slowest sweep | 7.2 to 8.4 | 7.6 |
| Sweeps per second at the fastest | 9.3 to 10.5 | 10.0 |
| Harmonics 1 to 7 of 1 V at 1 kHz, against the measured ones [4] | 4 dB | at most 3.2 dB off |
| Clean plus turned signal at 12 kHz | 4.5 to 6.2 dB | 4.7 dB |
| Folded tones, gates held | -90 dB | below -140 dB |
| Cost of one core, stereo, 48 kHz | 9 % | 4.7 % |

## 7. Caveats and open questions

- **Never compared with a real pedal by us.** The measurements are from a circuit that the authors of [4] built from a kit, not from one that MXR built.
- **Every pedal sweeps a little differently.** It depends on its FETs and on how somebody set the trimmer.
- **The fastest speed.** The pedal in [4] reaches 4.8 sweeps per second, ours 10. Its kit may have a larger resistor beside the pot. We follow two drawings.
- **Voltages in [1]:** its list has 2.1 V at the outputs of the four stages, which does not fit its own drawing. The list in [3] does, and so do ours.

## 8. Sources

1. General Guitar Gadgets, P90: [schematic](https://generalguitargadgets.com/pdf/ggg_p90_sc.pdf) and [instructions with voltages](https://generalguitargadgets.com/pdf/ggg_p90_instruct.pdf).
2. [ElectroSmash, MXR Phase 90 Analysis](https://web.archive.org/web/2023/https://www.electrosmash.com/mxr-phase90): drawing of the script logo circuit, versions, how it works.
3. [Mad Bean Pedals, NomNom](https://www.madbeanpedals.com/projects/_folders/StandardSeries/pdf/NomNom.pdf): drawing of a copy and its voltages.
4. [F. Eichas, M. Fink, M. Holters, U. Zölzer, "Physical Modeling of the MXR Phase 90 Guitar Effect Pedal", DAFx-14](https://www.dafx14.fau.de/papers/dafx14_felix_eichas_physical_modeling_of_the_m.pdf): curves of the FETs, sweep and harmonics, measured.
5. [Soundgas, Vintage 1974 MXR Phase 90](https://soundgas.com/products/vintage-1974-mxr-phase-90-bc2107): photos from above and from four sides. The model for the artwork.
6. [Dunlop, history of the MXR phasers](https://lifestyle.jimdunlop.com/?p=9373): what changed with the block logo.
