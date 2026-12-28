# Alicerce

<img src="images/alicerce.webp" alt="Alicerce" height="360">

Bass preamp after the Tech 21 SansAmp Bass Driver DI. Origins are explained in the [index](../README.md).

## How to use it

It makes a bass that goes straight into the desk sound like one with an amp and a cabinet: deep lows, hardly any mids, a bright attack, and nothing above 7 kHz. The name is Portuguese for a foundation.

- **Place:** last pedal. It replaces amp and cabinet, so it needs neither. In front of an amp turn Blend down to half.
- **Blend** goes from the clean bass to the sound of the amp. At 0 % Presence and Drive do next to nothing, but Bass, Treble and Level still work.
- **Presence** is a second gain knob for the highs. With much of it every string noise comes out.
- **Drive** clips the whole range. A bass that hits it hard starts to growl at 40 %.
- **Bass and Treble** do not have to stand in the middle. The mids are missing by design, so turn both down and Level up to get them back.
- **The switch** chooses what feeds the pedal: 9 V, or phantom power from the desk. That gives the amplifiers a fifth more room, so they clip a little later and louder.

| To get | Presence | Drive | Blend | Bass | Treble | Level | Factory preset |
|---|---|---|---|---|---|---|---|
| Fingers, clean and full | 25% | 20% | 100% | 55% | 45% | 55% | Straight To The Desk |
| Pick and growl | 60% | 65% | 100% | 55% | 55% | 45% | Grudge On Four Strings |
| More body, less amp | 40% | 40% | 55% | 50% | 50% | 55% | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Tech 21, SansAmp Bass Driver DI |
| Version | The first one, with one slide switch, from about 1997 on, when it got its rail-to-rail amplifiers |
| Circuit we follow | A trace of two opened units by kanengomibako, 2022 [1] |
| Second and third source | Mad Bean Pedals, SludgeHammer [2], and PCB Guitar Mania, Sinner Bass Drive [3], both copies made from other units |
| Looks | Drawn after photos of two first versions [6, 7], straightened to a view from above. The lettering has our own name |

The maker covers the parts with black resin and has never published a drawing.

### Where the sources disagree

| Part | [1] | [2, 3] | We use |
|---|---|---|---|
| C4, input | 47 nF, measured | 22 nF | 47 nF |
| C32, C28, in the feedback of the two gain stages | 100 pF | 220 pF | 100 pF, which leaves more highs |
| C34, in the second filter | 1 nF, measured | 1.2 nF | 1 nF |
| C1, clean side of Blend | 2.2 µF | none [2] | 2.2 µF |
| R50, foot of Level | 1 kΩ | none [2] | 1 kΩ |
| R51, in front of Treble | 10 kΩ | none [2] | 10 kΩ. That is why Treble lifts less than it cuts |
| C25, into Bass and Treble | 2.2 µF | 100 nF [2] | 2.2 µF |
| C22 and C29, against oscillation | 22 pF | 33 pF | 22 pF |
| R33, C9, R1, at the output | 1 kΩ, 47 µF, 100 kΩ | 1.2 kΩ, 10 µF, 10 kΩ [2] | [1]. Nobody hears the difference |
| Order of Blend and Level | Level before the amplifier with 22 kΩ | after it [2] | [1] |
| Amplifiers | TLC2262 and TLC2264, type ground off | TL074, TL072 | TLC2264, as the writing on the back of the chip suggests |

The other values of the signal path are the same in [1] and [2]. Of [3] we only used the parts list.

## 2. Published specs

From the maker's manual [4]:

| | Theirs | Ours |
|---|---|---|
| Bass and Treble | "±12 dB from unity gain" | Bass +11.7 and -11.6 dB at 100 Hz. Treble +8.8 and -18 dB at 10 kHz |
| Mids left after boosting or cutting both | "at 750 Hz" | the curves of both meet between 200 and 700 Hz |
| Input | 1 MΩ | 1.01 MΩ |
| Current | about 6 mA | 6 mA assumed, for the drop in the supply |

## 3. Circuit

Input buffer, then two ways: the clean one goes to Blend. The other one goes through a notch, two amplifiers with much gain, and three filters. After Blend come Level, an amplifier, Bass and Treble, and the output buffer.

### Parts (numbers of [1])

| Part | Value | Function | In our model |
|---|---|---|---|
| C4, R10, R2, IC1B | 47 nF, 10 kΩ, 1 MΩ | Input buffer | yes |
| R16, C19, R3, C18, C17, R11, C26, R22 | 100 kΩ, 22 nF, 2.2 kΩ, 22 nF, 22 nF, 22 kΩ, 22 nF, 100 kΩ | Notch at 790 Hz, less lows | yes |
| IC3B, R26, C32, C31, R24, VR5 | 330 kΩ, 100 pF, 10 nF, 3.3 kΩ, 100 kΩ linear | Gain of the highs, **Presence** | yes |
| IC3A, R25, C28, R23, VR1 | 330 kΩ, 100 pF, 3.3 kΩ, 100 kΩ linear | Gain of everything, **Drive** | yes |
| R17, R12, R48, R18, C23, C14, R49, C13, IC3C | 10, 22, 22, 10 kΩ, 47 nF, 10 nF, 22 kΩ, 470 pF | Filter 1: less mids, no highs | yes |
| R35, C33, R34, C34, IC3D | 33 kΩ, 2.2 nF, 33 kΩ, 1 nF | Filter 2: no highs | yes |
| R36, C27, C30, R9, IC1A | 22 kΩ, 22 nF, 47 nF, 6.2 kΩ | Filter 3: less mids | yes |
| C1, C12, VR6 | 2.2 µF, 47 nF, 100 kΩ linear | **Blend** | yes |
| VR4, R50, IC4A | 100 kΩ linear, 1 kΩ | **Level** | yes |
| R4, R30, C22, IC4B | 10 kΩ, 22 kΩ, 22 pF | 6.8 dB more | yes |
| C25, C21, R51, VR2, C20, R14, R52, VR3, C16, C15, R54, R53, R28, C29, IC4C | 2.2 µF, 10 nF, 10 kΩ, 100 kΩ linear, 10 nF, 3.3 kΩ, 10 kΩ, 100 kΩ linear, 22 nF, 22 nF, 10 kΩ, 10 kΩ, 1 MΩ, 22 pF | **Bass** and **Treble** | yes |
| R33, C7, R55, T1, R56, C10, R29, IC4D, C9, R1, R13 | 1 kΩ, 2.2 µF, 1 MΩ, SST4393, 1 MΩ, 2.2 µF, 10 kΩ, 47 µF, 100 kΩ, 1 kΩ | Output | yes, T1 as 100 Ω |
| R20, R21, IC2 and what follows | 22 kΩ, 3.3 kΩ | XLR output, the same sound at another level | only as a load |
| T2, IC5, SW2 | | Clean way and logic of the foot switch | no, ours |
| D5, R59, D1 | 1N4148, 33 Ω, 10 V | Supply | as 8.1 or 10 V |

### What it computes to (derived)

Gain in dB with Blend and Level at 100 %, Bass and Treble in the middle:

| | 40 Hz | 100 Hz | 200 Hz | 400 Hz | 800 Hz | 1 kHz | 2 kHz | 3 kHz | 5 kHz | 7 kHz | 10 kHz |
|---|---|---|---|---|---|---|---|---|---|---|---|
| Presence 0, Drive 0 | -1.1 | 5.8 | 1.7 | -7.2 | -29.1 | -11.4 | 3.8 | 6.3 | 3.5 | -7.9 | -26.0 |
| Presence 50 %, Drive 0 | -1.7 | 5.6 | 2.9 | -5.0 | -21.7 | -6.4 | 8.3 | 10.8 | 8.0 | -3.6 | -22.0 |
| Presence 100 %, Drive 0 | -2.4 | 4.6 | 2.7 | -3.3 | -9.5 | 4.1 | 23.7 | 28.9 | 27.6 | 15.9 | -3.1 |
| Blend 0 | 4.1 | 4.9 | 5.0 | 4.9 | 4.8 | 4.8 | 4.8 | 4.8 | 4.8 | 4.7 | 4.6 |

The first row has the shape that [1] calculated for the same drawing: two humps at 100 Hz and 3 kHz, a notch at 790 Hz, and 30 dB less at 10 kHz.

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Presence | 100 kΩ, linear | 40 % | gain of the highs, 12 to 34 dB before the filters | [1] |
| Drive | 100 kΩ, linear | 40 % | gain 12.4 to 40 dB | [1] |
| Blend | 100 kΩ, linear | 100 % | clean to amp | [1], the default is what [4] recommends |
| Bass, Treble | 100 kΩ, linear | 50 % | see above | [1] |
| Level | 100 kΩ, linear | 50 % | output | [1] |
| Power | slide switch | 9 V | 8.1 V or 10 V for the amplifiers | [1] |

The switch also connects the ground on the real one, which does nothing here.

Measured with a real recording, the other knobs at their defaults: as loud as the instrument alone at Level 55 %. All the way up it is 5.2 dB louder.

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/alicerce/AlicerceCircuit.h` | The circuit, part by part |
| `pedals/alicerce/Alicerce.cpp` | Knobs, defaults, layout |
| `render/pedals/alicerce.json` | The looks, measured on the photo |

Eight sections, one per amplifier or group of them. An amplifier hides what comes after it, except when it clips, so each one also carries a resistor for the load that follows. Everything is calculated around half the supply. 8× oversampling at 44.1 and 48 kHz.

The Drive amplifier turns the slopes it gets into slopes that are up to 101 times as steep. With the steps of the rest, tones that do not belong there came back 57 dB below a very high note (2.6 kHz, everything on full, at 44.1 kHz). So this one stage gets three steps where the others get one, and its mean goes on without delay. Now they are 92 dB below.

| Constant | Value | Origin |
|---|---|---|
| Bandwidth and speed of the amplifiers | 0.71 MHz, 0.55 V/µs | data sheet of the TLC2264 [5] |
| How far their outputs go | 40 mV before the supply | [5], for the small loads they have here |
| How far the inputs of the followers go | 0.8 V below the positive supply | [5] |
| Supply | 8.1 V | 9 V less the diode D5 and 6 mA through R59 |
| T1, switched on | 100 Ω | limit in the data sheet of the SST4393 |

The five amplifiers that clip in ordinary use have their speed limit and their output limit in the model. The others only have the output limit.

Left out: noise, the parallel output, the XLR output, and the battery getting weak.

## 6. Checks

`tests/ClassicPedalTests.cpp`, groups "Alicerce", "Alicerce circuit" and "Alicerce cost". References from `tests/spice/alicerce.py`. All inputs are plucked notes.

| Case | Note, peak voltage | Presence / Drive / Blend | Bass / Treble / Level | Output peak | Difference to SPICE | Test limit |
|---|---|---|---|---|---|---|
| bass | 41.2 Hz, 0.3 V | 50 / 50 / 100 % | 50 / 50 / 50 % | 0.61 V | -80.5 dB | -76 dB |
| full | 55 Hz, 0.6 V | 100 / 100 / 100 % | 80 / 80 / 90 % | 3.41 V | -61.6 dB | -58 dB |
| clean | 73.4 Hz, 0.4 V | 20 / 10 / 50 % | 60 / 40 / 70 % | 0.70 V | -84.1 dB | -70 dB |
| quiet | 98 Hz, 3 mV | 70 / 80 / 100 % | 30 / 70 / 60 % | 14 mV | -77.6 dB | -73 dB |
| guitar | 196 Hz, 0.25 V | 60 / 70 / 90 % | 50 / 30 / 60 % | 0.51 V | -72.2 dB | -68 dB |
| phantom | 55 Hz, 0.6 V, 10 V supply | 40 / 90 / 100 % | 70 / 60 / 80 % | 4.15 V | -65.6 dB | -62 dB |

The reference describes the amplifiers with the same figures from the data sheet as our code. So this table checks our calculation, not the figures.

| Check | Limit | Measured |
|---|---|---|
| The two humps, 3 kHz against 100 Hz | -0.7 to 1.7 dB | 0.5 dB |
| The notch, 790 against 100 Hz | 30 to 45 dB less | 35.8 dB |
| 10 against 3 kHz | 29 to 35 dB less | 32.2 dB |
| Drive from 0 to 100 %, 3 kHz | 25.3 to 26.3 dB, calculated from the parts: 25.8 dB | 25.7 dB |
| Bass, all and nothing, 100 Hz | 10.5 to 13 dB each way | +11.7 and -11.6 dB |
| Treble, all and nothing, 10 kHz | 7.6 to 9.6, -19.5 to -16.5 dB | +8.8 and -18.0 dB |
| Blend at 0: Presence and Drive from 0 to 100 %, 1 kHz | 0.3 dB | 0.1 dB |
| Folded tones at everything full, 48 kHz: 440 / 1318.5 / 2637 Hz | -95 / -90 / -80 dB | -116.9 / -100.1 / -101.4 dB |
| Cost of one core, stereo, 48 kHz | 16 % | 13.6 % |

### Differences in the looks

- Our name instead of the maker's, in similar letters. The words for the jacks and the line with the maker and the city are left out, and the yellow line goes from edge to edge.
- The camera stands above the pedal and not at its corner, so the knobs hide less of the words.

## 7. Caveats and open questions

- **Never compared with a real pedal.** No recording or measurement of one was used, only drawings.
- **The type of the amplifiers** is ground off. The author of [1] concluded it from the marks on the back. Units made before 1997 have NJM064 and TL062, which clip earlier. We do not model those.
- **It has no cabinet simulation.** The filters do that job, as in the real one. With a cabinet behind it, it gets dull.

## 8. Sources

1. [kanengomibako, "Tech 21 SansAmp Bass Driver DI V1", analysis](https://kanengomibako.github.io/pages/00283.html) (Japanese): drawing traced from two opened units, versions, calculated curves.
2. [Mad Bean Pedals, SludgeHammer](https://madbeanpedals.com/projects/_folders/BassSeries/pdf/SludgeHammer.pdf): drawing of a copy, with voltages.
3. [PCB Guitar Mania, Sinner Bass Drive](https://pcbguitarmania.com/wp-content/uploads/2021/07/Sinner-Bass-Drive-1v2-Building-Docs-1.pdf): parts list of another copy.
4. [Tech 21, owner's manual of the Bass Driver DI](https://www.tech21nyc.com/wp-content/uploads/2019/05/BassDriver-OM1.pdf): controls, input, current.
5. [Texas Instruments, TLC2262, TLC2264](https://www.ti.com/lit/ds/symlink/tlc2264.pdf): data sheet.
6. [Chicago Music Exchange, Tech 21 Sansamp Bass Driver D.I.](https://www.chicagomusicexchange.com/products/tech-21-sansamp-bass-driver-di-1658463): photo at an angle. The model for the artwork.
7. [Chicago Music Exchange, another one](https://www.chicagomusicexchange.com/products/tech-21-sansamp-bass-driver-di-1361202): the same version, the other knob positions.
