# Marechal 800-4140

<img src="images/marechal_800_4140.webp" alt="Marechal 800-4140" width="720">

Guitar amp after the Marshall 4140 "Club and Country", 100 watts, 1981. Origins are explained in the [index](../README.md).

## How to use it

A clean amp from a maker known for the opposite. Both channels have their tone controls right behind the volume knob, and there is no Presence. Channel 1 has a Boost switch and spring reverb, channel 2 is the simpler and quieter one.

- **Place:** after overdrive, distortion and chorus, before delay. All amps and cabinets are one block in the row.
- **Inputs:** click a jack to move the cable there. The two on the left are channel 1, the two on the right channel 2. LOW takes half of the signal.
- **Volume:** clean up to about half with quiet pickups. Above that the tubes of the preamp distort.
- **Bright** (channel 1): treble that passes Volume. Strongest at low volume, without effect at full.
- **Boost** (channel 1): 11 dB more at 1 kHz, less for lows.
- **Treble, Middle, Bass:** each channel has its own. At 0 they all take away nearly everything, as in every Marshall.
- **Reverb** (channel 1): above half the springs are louder than the guitar.
- **Master:** in front of the power tubes. Turned up it is clean and loud. Turned down it lets the phase inverter distort.
- **Level** (below the amp): loudness only. The sound stays the same.

| To get | Input | Volume | Bass / Middle / Treble | Master | Factory preset |
|---|---|---|---|---|---|
| Clean and wide, with chorus in front | High 2 | 50 % | 30 / 65 / 60 % | 75 % | Crimson Roadster |

## 1. Exact model

| | |
|---|---|
| Maker and model | Marshall, 4140 "Club and Country", combo with two speakers. The 4145 is the same amp with four |
| Circuit we follow | Marshall's drawing of 30 April 1981 and specifications of November 1981, both in the service manual [1] |
| Made | from April 1978 to 1982 [2] |
| Tubes | Five ECC83 in the preamp, reverb and phase inverter, four KT77. We calculate EL34, see below |
| Looks | Drawn after photos of a brown combo of 1979 [3] |
| Cabinet it is meant for | Its own two 12" speakers, 80 W, "specially selected Celestion" [1]. [2x12 Open Classic Lead](../cabs/lead80_2x12.md) here |

## 2. Published specs

All from Marshall's service manual [1]. Ours are measured in the model.

| Item | Marshall | Our model |
|---|---|---|
| Power at 1 kHz | 120 W at clipping, "average distortion 4 %" | 108 W at 4 %, 122 W at 10 % |
| Boost | +11 dB | +11.4 dB |
| Low input | -6 dB | -6.0 dB |
| Reverb | +17 dB insertion gain | +18 dB |
| Middle, channel 1 and 2 | 15 dB at 400 Hz, 17 dB at 450 Hz | 16 and 19 dB |
| Bright | +16 dB at 10 kHz, less at higher volume | +19 dB with Volume at 30 % |
| Treble and Bass | 34 to 40 dB | 9 to 14 dB with the other tone knobs at half. The manual does not say how it set them, and the result depends on that |
| Input sensitivity, channel 1, everything full | 3.5 mV | 15 mV for 103 W, and 4 mV with Boost. See caveats |
| Input sensitivity, channel 2, everything full | 30 mV | 31 mV for 106 W |

## 3. Circuit

All values: Marshall's drawing [1].

### Channel 1

| Part | Value | Function | In our model |
|---|---|---|---|
| R1, R2, R3 | 68 kΩ each, 1 MΩ | At the jacks | yes |
| V1a, R4, R5 | ECC83, 100 kΩ, 4.7 kΩ | First tube, with little gain | yes |
| C2, R6 | 0.47 µF, 100 kΩ | Boost shorts R6. The foot switch for it is left out | yes |
| C3 | 22 nF | Into Volume | yes |
| Volume, C4 | 1 MΩ log, 250 pF | C4 is Bright | yes |
| V1b, R7, R8, C5 | ECC83, 100 kΩ, 1.5 kΩ, 25 µF | Second tube, with full gain | yes |
| C6, R48, C7, C8 | 250 pF, 82 kΩ, 47 nF, 47 nF | Tone controls | yes |
| Treble, Bass, Middle | 250 kΩ linear, 1 MΩ log, 25 kΩ linear | | yes |
| R9, C9, R10 | 680 kΩ, 100 pF, 120 kΩ | Take away most of the signal, less of the treble | yes |
| V3a, R11, R12, C10 | ECC83, 100 kΩ, 2.7 kΩ, 47 nF | Third tube, for the springs and the dry sound | yes |
| R19 | 6.8 MΩ | The dry sound passes only this | yes |

### Reverb

| Part | Value | Function | In our model |
|---|---|---|---|
| R13, C11, R15 | 1 MΩ, 500 pF, 1 MΩ | Take the bass away from the springs | yes |
| V2a, R16, C12 | ECC83, 820 Ω, 25 µF | Drives the springs | yes |
| C2659 | | Its transformer | assumed: the one of the [springs](README.md) |
| Springs | Hammond 4FB2A1C | | a model, 1.9 s |
| V2b, R18, R17, C14 | ECC83, 100 kΩ, 820 Ω, 2 nF | Amplifies what comes back | yes |
| Reverb, R20 | 250 kΩ linear, 470 kΩ | | yes |

### Channel 2

| Part | Value | Function | In our model |
|---|---|---|---|
| R24, R25, R26 | 68 kΩ each, 1 MΩ | At the jacks | yes |
| V7b, R27, R28, C16 | ECC83, 100 kΩ, 4.7 kΩ, 22 nF | First tube | yes |
| Volume | 1 MΩ log | | yes |
| V7a, R29, R30 | ECC83, 100 kΩ, 2.7 kΩ | Second tube, with less gain than in channel 1 | yes |
| C17, R31, C18, C19 | as in channel 1 | Tone controls with pots of their own | yes |
| R32 | 1 MΩ | To V3b | yes |

### Power amp

| Part | Value | Function | In our model |
|---|---|---|---|
| R21, V3b, R22, R23, C20 | 470 kΩ, ECC83, 100 kΩ, 4.7 kΩ, 10 nF | Both channels and the springs meet here | yes |
| V6, R39, R40 | ECC83, 82 kΩ, 100 kΩ | Phase inverter | yes |
| R33 to R36, C21 | 270 kΩ, 1 MΩ, 470 Ω, 10 kΩ, 0.1 µF | Its bias | yes |
| R38, R37 | 100 kΩ, 22 kΩ | Feedback from the 4 ohm winding, with no Presence | yes |
| C22, C23, Master, C24, C25 | 22 nF, two of 1 MΩ log on one shaft, 22 nF | Volume of both halves | yes |
| R41, R42 | 220 kΩ each | Grids of the power tubes | yes |
| V4, V5, V8, V9 | KT77, 1.5 kΩ at each grid and screen | Power tubes | as EL34, two and two as one |
| C2668 | | Output transformer | assumed, see below |

### Supply

| Part | Value | Function | In our model |
|---|---|---|---|
| T4145 | | Mains transformer | yes, without the hum |
| Two and two of 100 µF in series, two of 56 kΩ | 50 µF each | Anodes and screens | yes |
| Choke 1411-263 | | Between them | yes, its ohms are ours |
| Three of 10 kΩ, 50 µF each | | V3 and V6, V1, V7 | yes |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Input | four jacks | High 2 | one jack at a time | drawing |
| Volume 1 and 2 | 1 MΩ log | 50 % | 15 % of the resistance at half | drawing; the exact taper is ours |
| Bright, Boost | switches | off | | drawing |
| Treble 1 and 2 | 250 kΩ linear | 50, 60 % | divider | drawing |
| Middle 1 and 2 | 25 kΩ linear | 50, 60 % | resistance | drawing |
| Bass 1 and 2 | 1 MΩ log | 50, 40 % | 15 % at half | drawing; the exact taper is ours |
| Reverb | 250 kΩ linear | 15 % | divider | drawing |
| Master | two of 1 MΩ log | 70 % | 15 % at half | drawing; the exact taper is ours |
| Power | rocker | on | takes the amp and its cabinet out | ours |

Defaults are ours.

The front follows the photos [3]: brown vinyl, straw cloth, white piping and script, a gold panel along the top with the same order from HIGH to POWER, black knobs with silver caps, printed lines around the channels. The real combo is about twice as high. We show it as low as a head, so that the panel is large enough for a mouse, and leave out handle, corners and serial number. Its name is our own, in a free font. The Standby switch is only painted.

Level in dB for very quiet notes, through 2x12 Open Classic Lead with its microphone as preset. Every knob at 50 %, Reverb at 0 %:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| Channel 2, every knob at 50 % | -43.0 | -19.2 | -27.4 | -34.3 | -31.4 | -31.4 | -18.3 | -37.1 |
| Bass 0 / 100 % | -54.9 / -41.2 | -27.7 / -19.2 | -31.1 / -28.0 | -34.3 / -34.8 | -30.6 / -31.5 | -31.1 / -31.4 | -18.2 / -18.3 | -37.1 / -37.1 |
| Middle 0 / 100 % | -43.9 / -42.2 | -20.5 / -17.9 | -30.5 / -24.5 | -46.5 / -29.9 | -37.7 / -27.8 | -34.5 / -29.1 | -20.7 / -16.6 | -39.3 / -35.6 |
| Treble 0 / 100 % | -42.2 / -43.8 | -18.2 / -20.2 | -25.9 / -28.7 | -33.0 / -34.2 | -33.3 / -28.5 | -37.5 / -27.4 | -27.1 / -13.8 | -47.0 / -32.3 |
| Volume 25 / 100 % | -53.6 / -26.6 | -29.8 / -2.8 | -37.9 / -10.9 | -44.9 / -17.9 | -42.0 / -14.9 | -41.9 / -14.9 | -28.8 / -1.8 | -47.5 / -20.6 |
| Master 25 / 100 % | -51.7 / -24.8 | -25.1 / -12.6 | -34.7 / -15.0 | -41.8 / -21.3 | -38.8 / -18.8 | -38.5 / -20.2 | -24.9 / -8.9 | -43.1 / -29.2 |
| Low 2 | -49.0 | -25.3 | -33.4 | -40.4 | -37.4 | -37.4 | -24.3 | -43.1 |
| Channel 1, every knob at 50 % | -37.7 | -13.5 | -21.5 | -28.3 | -25.1 | -24.1 | -8.8 | -25.1 |
| Bright | -37.8 | -13.5 | -21.3 | -27.4 | -22.2 | -17.8 | 0.8 | -13.1 |
| Boost | -36.4 | -9.6 | -14.1 | -18.2 | -13.8 | -12.5 | 3.0 | -13.5 |

## 5. How our code models it

| File | Role |
|---|---|
| `amps/marechal_800_4140/Marechal4140Circuit.*` | The circuit |
| `amps/shared/FourJacks.h` | The inputs |
| `core/dsp/PowerAmp.h` | Phase inverter with Master behind it, power tubes, supply |
| `core/dsp/Springs.*` | [Springs](README.md) |
| `amps/marechal_800_4140/Marechal4140.cpp` | Knobs, switches, jacks, layout |
| `render/amps/marechal_800_4140.json` | The front |

- The amp is cut in front of V1b and V7a, V3a, V3b, V6 and the power tubes. Every part includes the grid of the next tube. Both channels are always calculated, because they load each other.
- The feedback arrives one step late, 5.2 µs, and `fromSpeaker` predicts most of it. Its values were chosen over all cabinets, so that none of them whistles.
- 192 kHz inside, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| ECC83, EL34 | As in [Marechal 800-2203](marechal_800_2203.md) | others, and derived from the data sheet |
| EL34 instead of KT77 | | Marshall fits either in its other 100 W amps [1], and an owner found old EL34 in a 4145 [4] |
| Output transformer | 1700 Ω, 8.85 H, leakage 7.97 mH, wire 31.9 Ω and 0.320 Ω, 2 nF | manual: Hammond 1750U, sold as a replacement for 100 W Marshalls [5]; the capacitance is an estimate |
| Mains transformer and diodes | 110 Ω | estimate |
| Choke | 5 H, 115 Ω | estimate |
| Voltage at rest | 468 V | printed on Marshall's drawing of the 100 W output stage [1] |
| Bias | -40.4 V | ours: it is a trimmer. Set for 38 mA per tube with its screen |
| Capacitance from grid to plate | 2.3 pF: 1.6 pF in the tube, the rest wiring | manual; the wiring is ours |

At rest the model has 470 V at the anodes of the power tubes, 466 V at their screens, and 380, 348 and 366 V at the supplies of V3 and V6, V1 and V7.

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "Marechal4140", "Marechal4140 circuit", "Marechal4140 cost" and "Springs". References from `tests/spice/marechal_800_4140.py`, where ngspice solves the whole amp at once without the reverb, plucked notes.

| Case | Note, peak voltage | Input | Volume / Treble / Middle / Bass / Master | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| one | 196 Hz, 50 mV | High 1 | 40 / 60 / 50 / 50 / 60 | -41.8 dB | -39 |
| bright | 110 Hz, 0.1 V | High 1, Bright and Boost | 40 / 70 / 70 / 30 / 70 | -48.9 dB | -45 |
| boost | 110 Hz, 0.2 V | High 1, Boost | 100 / 70 / 80 / 40 / 100 | -29.7 dB | -28 |
| two | 196 Hz, 0.1 V | High 2 | 50 / 60 / 65 / 30 / 75 | -40.9 dB | -38 |
| loud | 82.4 Hz, 0.6 V | High 2 | 100 / 100 / 100 / 100 / 100 | -36.7 dB | -35 |

| Check | Limit | Measured |
|---|---|---|
| Power into a 16 Ω resistor at 1 kHz, below 12 % distortion | 105 to 150 W | 109 W |
| Power at most | below 220 W | 141 W |
| At rest | the voltages above within 3 %, 38.1 mA per tube | passes |
| Unwanted sound with channel 2 overdriven, at 440 / 1318.5 / 2637 Hz, 48 kHz | -65 / -48 / -35 dB | -74 / -70 / -61 dB |
| After a loud note with every cabinet at eight settings | below 50 mV | passes |
| Moving the cable, Bright, Boost | -60 dB | below -170 dB |
| Turned knobs end at the same sound as fixed ones, after 9 s | -40 dB | -57 dB. The supply takes that long |
| Every knob does what its name says | 2 dB | passes |
| CPU, stereo at 48 kHz, one amp with its cabinet | 25 % of one core | about the same as Marechal 1959 and 800-2205 on the same computer |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- Nobody has compared it with a real 4140, and nobody has judged it by ear yet.
- Marshall's manual names 3.5 mV as the sensitivity of channel 1 with Boost off. The model needs 15 mV then, and 4 mV with Boost on. All other numbers fit, also the 30 mV of channel 2, so we think the manual was measured with Boost on.
- The output transformer is the one of a replacement.
- KT77 are related to EL34 but not the same. In the United States the amp came with 6550.
- The springs fade in 1.9 s, as the number of the tank says. The manual writes 3 s.
- The microphone of the cabinet is in front of one speaker. The real one is a combo, whose speakers shake the tubes and springs. This is left out.

## 8. Sources

1. Marshall, service manual of the JCM 800 series, with specifications and drawing of the 4140 and 4145: https://music-electronics-forum.com/forum/schematic-requests/932946-marshall-jcm-800-series-4140-4145-club-and-country-and-more-service-manual
2. Dr. Tube, list of Marshall amps with dates: https://www.drtube.com/marshall-jmp/
3. Photos of a combo of 1979: https://vintageandrare.com/product/Marshall-Club-Country-4140-2x12-1979-44131
4. Repair of a 4145: https://music-electronics-forum.com/forum/amplification/guitar-amps/maintenance-troubleshooting-repair/37300-marshall-4145
5. Hammond 1750U, data sheet: https://www.farnell.com/datasheets/4011642.pdf
