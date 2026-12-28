# Rasga

<img src="images/rasga.webp" alt="Rasga" height="360">

Overdrive with a tube, after the Tube Driver that B. K. Butler designed and Chandler sold. Origins are explained in the [index](../README.md).

## How to use it

An op amp with a lot of gain drives both halves of a 12AX7. The tube has only some 24 V instead of the 250 V of an amp, so it distorts early and softly. Smooth and full, with more bass than [Grito](grito.md), and much louder than the guitar if you let it.

- **Place:** in front of the amp, after wah and compressor.
- **For leads:** into an amp that already distorts, Out Level above the middle, Hi up, Lo down.
- **As a clean boost:** Tube Drive at 1 or 2, Out Level high.
- **Hi and Lo** only take away. Both at 0 leave the mids, both at 10 hollow them out.
- **Loudness:** 42 % at the default Tube Drive is as loud as the guitar alone. Every further 10 % adds some 3.5 dB.

| To get | Out Level | Hi | Lo | Tube Drive | Factory preset |
|---|---|---|---|---|---|
| A bit of grit | 60 % | 60 % | 50 % | 20 % | |
| Singing leads into a loud Marshall, 1987 | 70 % | 80 % | 40 % | 60 % | Skating With the Martian |
| Thick, on a clean amp | 40 % | 50 % | 60 % | 80 % | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Chandler Industries, San Francisco, Tube Driver, designed by B. K. Butler. The one with four knobs, sold from 1987 to 1989 [4] |
| Circuit we follow | A drawing "BK Butler Tube Driver Rev 2" that was traced and published by a builder [1] |
| Second source | Madbean's Archibald, a kit after the same circuit, with a list of all parts and measured voltages [2] |
| Looks | Drawn after photos of three units with cream paint, black sides and black knobs with yellow caps [3] |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Controls | Out Level, Hi, Lo, Tube Drive | the pedal itself |
| Tube | 12AX7 | the drawing [1] |
| Supply | 12 V AC from its own power pack | the drawing [1] |

We found no manual or data sheet with levels or distortion.

## 3. Circuit

Signal path: buffer, inverting amplifier with Tube Drive in its feedback, first half of the tube, second half, tone controls, Out Level. Both cathodes sit directly on the negative supply, so the grids have no bias of their own.

### Parts

| Part | Value | Function | In our model |
|---|---|---|---|
| Input | 10 kΩ, 33 nF, 1 MΩ, 47 pF | Couples the guitar | yes |
| First half of the op amp | 4558 | Buffer | as an ideal one |
| Coupling | 22 µF, 680 Ω, 22 µF, 680 Ω | Into the amplifier. The two resistors set its gain | yes |
| Second half of the op amp, Tube Drive | 4558, 500 kΩ audio, 120 pF | Gain | yes |
| To the first grid | 10 nF, 10 kΩ, 10 kΩ | | yes |
| First half of the tube | 12AX7, 47 kΩ at the plate | Distorts | yes |
| To the second grid | 10 kΩ, 47 nF, 22 kΩ | | yes |
| Second half of the tube | 12AX7, 47 kΩ at the plate | Distorts the other half of the wave | yes |
| Hi | 330 pF, 500 kΩ audio, 220 kΩ | Lets highs pass | yes |
| Mids | 22 kΩ, 100 nF, 47 nF, 47 nF | Between both controls | yes |
| Lo | 100 kΩ audio, 2.2 kΩ | Lets lows pass | yes |
| Out Level | 100 kΩ audio | | yes |
| Supply of the tube | 10 kΩ and 22 µF on both sides | Sags a little | yes |
| Bias control | 10 kΩ | A later change to many units | no, it is at its original end |
| Heater, lamps, bypass, input diodes | | | no |

The two sources disagree in two places. The drawing [1] has 22 kΩ under Lo, the kit [2] has 2.2 kΩ. We use 2.2 kΩ: with it Lo changes 50 Hz by 21 dB, with 22 kΩ only by 6 dB. The kit has 1.5 kΩ and one capacitor of 1 µF where the drawing has the two pairs. We use the drawing.

### What the stages compute to (derived)

Gain from input to output for small signals, Out Level at 100 %, in dB. At 1 kHz, Hi and Lo in the middle:

| Tube Drive | 0 % | 10 % | 20 % | 30 % | 40 % | 50 % | 60 % | 70 % | 80 % | 90 % | 100 % |
|---|---|---|---|---|---|---|---|---|---|---|---|
| dB | -25.0 | 17.5 | 25.1 | 30.4 | 34.7 | 38.5 | 42.1 | 45.4 | 48.4 | 50.8 | 52.6 |

Tube Drive at 50 %:

| Hi / Lo | 50 Hz | 100 Hz | 200 Hz | 500 Hz | 1 kHz | 2 kHz | 5 kHz | 10 kHz |
|---|---|---|---|---|---|---|---|---|
| 50 / 50 | 16.7 | 25.8 | 32.3 | 37.2 | 38.5 | 38.5 | 36.8 | 34.8 |
| 0 / 50 | 20.1 | 29.2 | 35.8 | 41.1 | 42.1 | 40.3 | 34.0 | 26.8 |
| 100 / 50 | 13.0 | 22.0 | 28.2 | 32.0 | 35.3 | 44.3 | 52.0 | 53.6 |
| 50 / 0 | 3.8 | 13.2 | 20.5 | 29.1 | 34.3 | 36.5 | 36.2 | 34.6 |
| 50 / 100 | 25.0 | 32.6 | 36.4 | 37.6 | 37.9 | 38.1 | 36.7 | 34.8 |

Harmonics of a tone of 220 Hz and 0.1 V, against the tone itself:

| Tube Drive | 2nd | 3rd | 4th | 5th |
|---|---|---|---|---|
| 10 % | -25 dB | -41 dB | -47 dB | -67 dB |
| 30 % | -21 dB | -21 dB | -38 dB | -32 dB |
| 50 % | -17 dB | -19 dB | -27 dB | -29 dB |
| 100 % | -16 dB | -16 dB | -26 dB | -28 dB |

Little gain gives almost only the second harmonic. At 50 % a note of 1 mV already has 1 % of distortion, so the pedal is never quite clean.

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Out Level | 100 kΩ audio | 42 % | divider at the output | drawing |
| Hi | 500 kΩ audio | 50 % | from the mids to the highs | drawing |
| Lo | 100 kΩ audio | 50 % | resistor between mids and 2.2 kΩ | drawing |
| Tube Drive | 500 kΩ audio | 50 % | feedback of the op amp | drawing |

Defaults are ours. "Audio" is the curve `audioTaper()`, which has 15 % at half a turn. At 0 the pot keeps 50 Ω, so the pedal is almost silent there, as the drawing demands.

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/rasga/RasgaCircuit.h` | The circuit, part by part |
| `pedals/rasga/Rasga.cpp` | Knobs, defaults, layout |
| `render/pedals/rasga.json` | The looks, measured on the photos |

- Two sections, split at the output of the op amp. The first one also carries the load of the grid.
- 8× oversampling at 44.1 and 48 kHz, and six times smaller steps wherever the op amp or the tube bends hard. Knobs glide over 30 ms.

| Constant | Value | Origin |
|---|---|---|
| Supply of the op amp | +14.5 and -14 V | calculated: 12 V AC, rectified, less the drop across 470 and 680 Ω |
| Supply of the tube | about ±12 V | follows from the 10 kΩ resistors. The kit has +11.65 and -11.4 V [2] |
| 4558 | 3 MHz, 1 V/µs | data sheet, typical |
| Its output | up to about 1 V from its supply | ours, a common value |
| 12AX7 | shared model of the ECC83 | see the index |
| Plate to grid | 2.3 pF each | ours, an ECC83 with its socket |

The triode model was measured at normal plate voltages. In the kit the plates sit at 5.5 and 6.0 V [2], which makes 0.127 and 0.12 mA. With the same voltages our tube takes 0.113 and 0.076 mA. So the second half may be up to a third too weak at rest.

Left out: hum of the heater, noise, the load of the next pedal, the drop of the supply under load.

### Differences in the looks

- Another name, in similar letters. The small words around the footswitch and the maker are left out, and the footswitch is lower.
- The green lamp always burns, as on the real one while it has power. The red one shows that the pedal is on.
- The camera looks from above, so the walls cannot be seen.

## 6. Checks

`tests/ClassicPedalTests.cpp`, groups "Rasga", "Rasga circuit" and "Rasga cost". References from `tests/spice/rasga.py`. All inputs are plucked notes.

| Case | Note, peak voltage | Drive / Hi / Lo / Level | Output peak | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| guitar | 196 Hz, 0.25 V | 50 / 50 / 50 / 70 | 0.515 V | -67.1 dB | -62 |
| full | 82.4 Hz, 0.5 V | 100 / 100 / 100 / 100 | 3.03 V | -50.7 dB | -48 |
| clean | 329.6 Hz, 0.1 V | 5 / 70 / 30 / 100 | 0.314 V | -68.0 dB | -64 |
| quiet | 110 Hz, 3 mV | 80 / 30 / 80 / 70 | 0.320 V | -61.7 dB | -58 |
| bass | 41.2 Hz, 0.4 V | 60 / 0 / 100 / 80 | 2.21 V | -68.4 dB | -65 |

Both use the same tube model, so this proves the calculation and not the tube.

| Check | Limit | Measured |
|---|---|---|
| Aliasing with everything at 100 %, -12 dBFS tone at 440 / 1318.5 / 2637 Hz | -74 / -72 / -72 dB | -77 / -74 / -75 dB |
| Stereo against mono | -49 dB | -53 to -59 dB |
| Processing cost, stereo 48 kHz | 15 % of a core | 10.9 % |

## 7. Caveats and open questions

- **Never compared with a real one.**
- **Chandler's own version.** Chandler is said to have changed the circuit a little after 1987. The author of the kit saw a drawing of "some version" of it without the 47 nF from Lo to ground, and doubts it himself [2]. We kept the capacitor, because the drawing that we have shows it. Without it there is up to 16 dB more at 10 kHz when Hi is at 0, and 2 dB more when it is in the middle.
- **The resistor under Lo.** If 22 kΩ is right after all, there is 5 dB more at 50 Hz with both controls in the middle, and Lo does much less.
- **Knob curves.** The real pots may bend elsewhere, so settings that were written down for a real one can be a little off.

## 8. Sources

1. [BK Butler Tube Driver](https://effectslayouts.blogspot.com/2019/09/bk-butler-tube-driver.html), Effects Layouts: drawing "Rev 2" with all values.
2. [Archibald 2022](https://www.madbeanpedals.com/projects/_folders/Tube/pdf/Archibald2022.pdf), Madbean Pedals: schematic, parts, measured voltages, and the note about the capacitor.
3. [Chandler Tube Driver](https://en.audiofanzine.com/overdrive-pedal/chandler/Tube-Driver), Audiofanzine: photos of several units by their owners.
4. [Chandler Tube Driver (4-Knob) 1987 - 1989](https://reverb.com/p/chandler-tube-driver), Reverb: years of production.
