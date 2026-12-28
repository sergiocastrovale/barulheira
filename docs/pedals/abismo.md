# Abismo

<img src="images/abismo.webp" alt="Abismo" height="360">

One and two octaves down after the Boss OC-2. Origins are explained in the [index](../README.md).

## How to use it

Use it to add one or two octaves below what you play: a bass line under a guitar riff, or a synth-like bass.

- **Place:** early, before distortion and echo. It has to recognise the note, and a clean signal makes that easier. A compressor in front helps long notes hold.
- **Play:** one note at a time, and mute the other strings. Chords make it stumble.
- **Direct:** turn it to 0% to hear only the octaves.

| To get | Oct 1 | Oct 2 | Direct | Factory preset |
|---|---|---|---|---|
| Guitar with a bass below | 75% | 45% | 60% | Two Below |
| Heavy riffs, with Ferrugem behind it | 60% | 0% | 80% | Deep Rust |
| Only the octave | 75% | 0% | 0% | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Boss OC-2 Octaver, later called Octave |
| Version | First edition, May 1982, circuit board ET5220-510. The OC-2 was sold until 2005 [8] |
| Circuit we follow | Boss's own service notes of 10 May 1982 [1]: schematic, parts list and a table of measured levels |
| Second sources | Three redraws by others [2, 3, 4]. One of them was built and measured with an oscilloscope [3] |
| Looks | Drawn after Boss's own photo of an OC-2 [8]. Its label says Octave, so it is a later one than the circuit. The flakes in the paint are after a shop's photo [9] |

It plays one note at a time. Chords make the octaves stumble, on the original and here.

## 2. Published specs

All from the service notes [1]. 0 dBm is 0.775 V.

| Item | Value |
|---|---|
| Residual noise | -100 dBm (IHF-A) |
| Maximum input / output | -5 dBm / 0 dBm |
| Input impedance | 1 MΩ |
| Lowest input that works | -60 dBm at 250 Hz |
| Supply | 9 V, 4 mA |

Levels at the output for a sine of 600 Hz, with one knob at maximum and the others at minimum:

| Input | Direct | OCT 1 (300 Hz) | OCT 2 (150 Hz) |
|---|---|---|---|
| -20 dBm | -18 dBm | -21 dBm | -24.5 dBm |
| -50 dBm | -48 dBm | -54.5 dBm | -61 dBm |

## 3. Circuit

The octaves are the guitar itself, not a synthesised tone. An amplifier turns the signal upside down for one wave and leaves the next one upright, so the pattern repeats half as often. A germanium diode has moved the signal to one side of zero before that, so the switch happens where the signal is near zero. The second octave does the same to the first.

### Parts (all values: schematic [1])

| Part | Value | Function | In our model |
|---|---|---|---|
| R1, C1, R3 | 10 kΩ, 22 nF, 1 MΩ | Input, bias | yes |
| Q1, R2 | 2SK30ATM-Y, 10 kΩ | Follower | yes |
| C2, R4 | 1 µF, 1 MΩ | Coupling | yes |
| IC1, R6, R7, C3 | TL022, 2.7 kΩ, 10 kΩ, 10 µF | Amplifier, 4.7 times above 5.9 Hz | yes |
| C24, D10 | 1 µF, 1S-188FM germanium | Moves the signal above zero | yes |
| IC5, R43, R44, R45, R49 | TL022, 27 kΩ, 47 kΩ, 47 kΩ, 100 kΩ | The amplifier that turns the signal | yes |
| Q8, R47, R48 | 2SK30ATM-Y, 1 MΩ, 1 MΩ | Switch for it | as 500 Ω or open |
| R42, C28, R41, R40, C26, C27, IC4 | 22 kΩ, 22 nF, 330 kΩ, 330 kΩ, 4.7 nF, 470 pF | Low-pass of OCT 1 | yes |
| C29, D11, IC5, R52 to R55, Q7 | as above | The same for OCT 2 | yes |
| R56, C32, R57, R58, C31, C30, IC4 | 22 kΩ, 47 nF, 330 kΩ, 330 kΩ, 10 nF, 1 nF | Low-pass of OCT 2 | yes |
| R8, C21, R9, R5, C5, C4, IC1 | 22 kΩ, 10 nF, 330 kΩ, 330 kΩ, 2.2 nF, 220 pF | Low-pass of the pitch detector | yes |
| R10, C20, R32, C18, R31 | 33 kΩ, 330 pF, 33 kΩ, 10 nF, 68 kΩ | Splits it for comparators and peak detectors | yes |
| IC2, IC3, D6 to D9, R33, R38, R34, R37, C22, C23 | TL022, 1SS133, 10 kΩ, 1 kΩ, 1 µF | Two peak detectors | yes, with ideal diodes |
| IC2, IC3, R35, R36 | TL022, 22 kΩ | Comparators | yes, with 1 mV of offset |
| IC7 | µPD4013C | Latch and first divider | yes |
| IC6 | BA634 | Second divider | yes |
| R59, R60, R61 and the pots | 100 kΩ each | Mixer | yes |
| C6, R12, R13, C8, R20 | 1 µF, 1 MΩ, 1 MΩ, 47 nF, 1 MΩ | Coupling to the output | yes |
| Q2, R15, C11, R14 | 2SC732TM-GR, 10 kΩ, 1 µF, 100 kΩ | Follower | yes, as a gain of 0.994 |
| R16 | 1 kΩ | Output resistance | no, our output has no load |
| Q3 to Q6, D4, D5 and parts around | | Boss's electronic bypass | no, the plugin has its own |

### What the stages compute to (derived)

| Stage | Value |
|---|---|
| Bias | 9 V × 5.6 / (4.7 + 5.6) = 4.89 V |
| Gain of the turning amplifier | -0.574 with the FET on, +0.497 without |
| Low-pass of OCT 1 | 329 Hz, then 324 Hz with a Q of 1.58 |
| Low-pass of OCT 2 | 154 Hz, then 152 Hz with a Q of 1.58 |
| Low-pass of the detector | 723 Hz, then 693 Hz with a Q of 1.58 |
| Peak detectors | charge in 1 ms, discharge in 11 ms |
| One knob at maximum, the others at zero | a third of the signal, because the pots load each other |

### How it finds the pitch

A capacitor remembers the lowest and another the highest point of the filtered signal. When the signal passes below the lowest, the latch is set. It is released when the signal passes above the highest. Each time it is set, the first divider switches. So overtones that do not reach either extreme are ignored.

Two details are not obvious from the drawing:

| Question | Answer | How we know |
|---|---|---|
| Which peak clocks the divider? | The negative one | Follows from the pins in the service notes, and seen in the oscilloscope pictures of a rebuilt unit [3] |
| Which edge switches the BA634? | The falling one | Ours. We found no data sheet, and a parts catalogue even lists the related BA634F as rising [7]. But the levels only fit one way. With the falling edge, OCT 2 comes out at -25.1 dBm where Boss measured -24.5. With the rising edge it stays 3 to 21 dB too low, whatever diode we assume |

One of the redraws [2] has the polarity of a comparator wrong. As drawn, it could not work.

## 4. Controls

| Control | Pot | Default | Origin |
|---|---|---|---|
| Octave 2 | 100 kΩ linear | 0 % | schematic |
| Direct | 100 kΩ linear | 65 % | schematic |
| Octave 1 | 100 kΩ linear | 75 % | schematic |

Defaults are ours. They are about as loud as the clean signal. Two redraws call the pots logarithmic. The service notes say 100kB, which is linear.

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/abismo/AbismoCircuit.h` | The circuit, part by part |
| `pedals/abismo/Abismo.cpp` | Knobs, defaults, layout |
| `core/dsp/Section.h` | `Diode` and `Load`, both made for this pedal |
| `render/pedals/abismo.json` | The looks, measured on the photo |

- The analog parts are solved as circuits. The peak detectors, the latch and the dividers are plain logic, one set for the left and one for the right side.
- 4× oversampling at 44.1 and 48 kHz (192 kHz). Nothing distorts on purpose, so it needs less than the overdrives.
- The moment of switching is calculated between two samples. Without that, the octaves of high notes would jitter: it lowers unwanted sound by 30 to 40 dB.

| Constant | Value | Origin |
|---|---|---|
| Germanium diode | 0.3 µA, n = 1.5 (0.23 V at 0.1 mA) | ours, fitted to the table of levels |
| TL022 | 0.5 MHz, 0.5 V/µs | data sheet values, from memory |
| Op amp limits | 1 V from either supply | ours |
| 2SK30A-Y | 1.2 mA/V², threshold -1.3 V | ours, the middle of the Y group |
| FET as a switch | 500 Ω | derived: its gate only reaches 4.5 V, 0.4 V below the bias |
| Offset of the comparators | 1 mV | ours. It keeps the dividers quiet in silence |

Left out: the delay of the comparators (about 10 to 20 µs), the 1 MΩ and gate capacitance that slow the FETs by a few µs, leakage of the switching signal into the audio, noise.

### Differences in the looks

- Other names, in similar letters. The big word is the one of the original.
- The box is as high as all our pedals, and the camera leans 12 degrees towards the player.
- INPUT and OUTPUT are small and run up the sides, without arrows. So the lid is 1 cm shorter, with the jacks further down, and the knobs have more room.
- The name of the type has no number.

## 6. Checks

`tests/CircuitPedalTests.cpp`, groups "Abismo", "Abismo circuit" and "Abismo cost".

Against the table in the service notes, 600 Hz:

| Input | Knob | Boss | Ours | Test limit |
|---|---|---|---|---|
| -20 dBm | Direct | -18 dBm | -17.6 dBm | ±1 dB |
| -20 dBm | OCT 1 | -21 dBm | -20.4 dBm | ±1 dB |
| -20 dBm | OCT 2 | -24.5 dBm | -25.1 dBm | ±1 dB |
| -50 dBm | Direct | -48 dBm | -47.6 dBm | ±1 dB |
| -50 dBm | OCT 1 | -54.5 dBm | -54.5 dBm | ±1 dB |
| -50 dBm | OCT 2 | -61 dBm | -63.4 dBm | ±3 dB |

The diode was fitted to this table. Direct and OCT 1 at -50 dBm hardly depend on it, so they are real confirmations.

Against SPICE (`tests/spice/abismo.py`, plucked notes):

| Case | Note, peak voltage | OCT 2 / Direct / OCT 1 | Difference | Test limit | What finer device models change |
|---|---|---|---|---|---|
| guitar | 196 Hz, 0.25 V | 0 / 50 / 80 | -70.7 dB | -65 | -50.9 dB |
| octaves | 220 Hz, 0.15 V | 100 / 0 / 50 | -61.6 dB | -56 | -46.2 dB |
| bass | 55 Hz, 0.3 V | 50 / 70 / 100 | -71.6 dB | -65 | -55.7 dB |
| loud | 110 Hz, 0.8 V | 70 / 100 / 100 | -64.1 dB | -58 | -56.8 dB |
| quiet | 329.6 Hz, 10 mV | 100 / 20 / 100 | -43.6 dB | -38 | -58.8 dB |

Behaviour:

| Check | Limit | Measured |
|---|---|---|
| Notes from 30.9 Hz to 1318.5 Hz come out one and two octaves lower, steadily | everything else below -40 dB | -48 to -105 dB |
| Lowest input that works, 250 Hz | -60 dBm, as Boss says | still works at -65 dBm, not at -70 |
| Aliasing with all knobs up, -12 dBFS tone at 110 / 440 / 880 Hz | -88 / -84 / -72 dB | passes |
| CPU, stereo at 48 kHz | 9 % of one core | 2.3 % with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input | passes |

## 7. Caveats

- Nobody has compared it with a real OC-2, and nobody has judged it by ear yet.
- OCT 2 of very quiet notes is 2.4 dB too low compared with Boss's table. We do not know why.
- Above about 800 Hz both octaves fade, OCT 2 first. That is the original's own filters.
- The later units (from Taiwan, and those with other flip-flops) are not modelled.
- Chords, bends and sloppy muting make it stumble in the way the circuit does. How close the stumbling is to a real unit depends on parts tolerances.

## 8. Sources

1. Boss, OC-2 Service Notes, first edition, 10 May 1982: https://www.synfo.nl/servicemanuals/Boss/BOSS_OC-2_SERVICE_NOTES.pdf
2. Stellan Lehrberg's redraw, at Thermionic Studios: https://thermionic-studios.com/wiki/index.php?title=OC-2
3. Toshi, self-made OC-2 with schematic and oscilloscope pictures: https://toshi.life.coocan.jp/review/en_diy_analog_octaver.html
4. B. Busser's redraw of 1999, in a document at Champion Leccy: https://championleccy.com/wp-content/uploads/2018/01/boss_octave_oc2_guitar_effect_pedal_sch.pdf
5. Dataforte Understudy, another emulation. It led us to the service notes. No code or value was taken from it: https://github.com/dataforte-audio/understudy
6. Merlin Blencowe on the principle ("inverts on the peak of the audio"): https://valvewizard.co.uk/uboat.html
7. Parts catalogue entry for the BA634F, seen in a search result: https://datasheets360.com/part/detail/ba634f/7311827557168048076/
8. Boss, history of its pitch pedals: https://articles.boss.info/shifting-with-the-times-the-history-of-boss-pitch-pedals/ (photo straight from above, for the artwork)
9. zZounds, Boss OC-2: https://www.zzounds.com/item--BOSOC2 (photo from above, for the paint)
