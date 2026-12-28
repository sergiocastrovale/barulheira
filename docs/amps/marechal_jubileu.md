# Marechal Jubileu

<img src="images/marechal_jubileu.webp" alt="Marechal Jubileu" width="720">

Guitar amp after the Marshall 2555 "Silver Jubilee", 100 watts, 1987. Origins are explained in the [index](../README.md).

## How to use it

The silver amp for the 25 years of Marshall. Its Lead is cut by diodes and LEDs in front of the power tubes, so it distorts smoothly at any volume, with more mids than other Marshalls.

- **Place:** after wah, overdrive and chorus, before delay. All amps and cabinets are one block in the row.
- **Lead:** click the red light between Output Master and Lead Master. On: the diodes and Lead Master are in the way. Off: Rhythm, about 20 dB quieter.
- **Input Gain:** distortion of both. Low settings also take away bass.
- **Lead Master:** volume of Lead only. Together with Output Master it sets how much louder Lead is than Rhythm.
- **Rhythm Clip:** pull Input Gain, here with a click on its own light beside it. Two more diodes then cut Rhythm a little, and it gets louder and brighter. Without effect on Lead.
- **Output Master:** in front of the phase inverter. Turned up, the power tubes distort as well.
- **Output:** the rocker makes triodes of the power tubes. Half the power, softer and with less treble.
- **Bass:** both halves of a double pot, so it reaches further than in other Marshalls: 22 dB at 50 Hz.
- **Level** (below the amp): loudness only. The sound stays the same.

| To get | Channel | Input Gain | Lead / Output Master | Bass / Middle / Treble | Presence | Factory preset |
|---|---|---|---|---|---|---|
| Crunch, beside a clean amp | Rhythm with Clip | 58 % | 50 / 74 % | 45 / 60 / 60 % | 45 % | Dana Nevada |

## 1. Exact model

| | |
|---|---|
| Maker and model | Marshall, 2555 "Silver Jubilee", head with 100 watts. The 2550 is the same with 50 |
| Circuit we follow | Marshall's drawing 2555 STD, issue 3 of 6 June 1988, and the one of its supply, issue 2 of the same day [1] |
| Made | 1987 [1], and as a limited edition from 1996 on [2] |
| Tubes | Three ECC83 in preamp and phase inverter, four EL34 |
| Looks | Drawn after photos of a head of 1987 [3] |
| Cabinet it is meant for | 16 ohms, [4x12 V30](../cabs/v30_4x12.md) here |

## 2. Published specs

| Item | Marshall [2] | Our model |
|---|---|---|
| Power, High | 100 W | 124 W at 6 % distortion |
| Power, Low | 50 W | 57 W at 8 % |

## 3. Circuit

All values: Marshall's drawings [1].

### Preamp

| Part | Value | Function | In our model |
|---|---|---|---|
| C2, R2, R25 | 47 nF, 1 MΩ, 68 kΩ | At the jack | yes |
| V1a, R26, R1, C1, C33 | ECC83, 100 kΩ, 2.7 kΩ, 0.68 µF, 47 pF | First tube, less gain for bass | yes |
| C3, Input Gain, C5 | 22 nF, 1 MΩ log, 1 nF | Treble goes around the knob | yes |
| R27, V1b, R28, R3, C4, C19 | 100 kΩ, ECC83, 100 kΩ, 1.5 kΩ, 10 µF, 470 pF | Second tube | yes |
| C20, R7, R6 | 22 nF, 220 kΩ, 220 kΩ | Rhythm, and feedback to the grid of V1b | yes |
| R29, C21 | 47 kΩ, 1 nF | Into Lead | yes |
| LED2, LED3, D1, D2, D3 | red LEDs, 1N4007 | Cut Lead: one LED with two diodes on one side, one LED with one diode on the other | yes |
| Lead Master, R11 | 220 kΩ linear, 47 kΩ | | yes |
| Relay | | Grounds the way that is not in use | two resistances |
| R8, R10 | 10 kΩ, 100 kΩ | Rhythm to V2a | yes |
| R9, C6, D4, D5 | 47 kΩ, 2.2 nF, 1N4007 | Rhythm Clip joins them to Rhythm | yes |
| V2a, R35, R32, C24, R12 | ECC83, 100 kΩ, 1.5 kΩ, 0.1 µF, 1 MΩ | Third tube, with feedback through R12 | yes |
| R34, R33, C25, R36 | 100 kΩ, 10 kΩ, 0.1 µF, 1 MΩ | Take most of it away again, for the effects loop | yes, without the loop |
| V2b, R38, R37 | ECC83, 220 kΩ, 470 Ω | Drives the tone controls | yes |
| C27, C26, C8, C11, C9, C10, C7, R13, R14, R15, R16 | 0.1 µF, 4.7 nF, 220 pF, 470 pF, 0.1 µF, 10 nF, 2.2 nF, 100 kΩ, 10 kΩ, 100 kΩ, 100 kΩ | Tone controls | yes |
| Treble, Middle, Bass | 220 kΩ linear, 100 kΩ log, two of 1 MΩ log on one shaft | | yes |
| Output Master, C28 | 1 MΩ log, 22 nF | | yes |

### Power amp

| Part | Value | Function | In our model |
|---|---|---|---|
| V3, R45, R46 | ECC83, 82 kΩ, 100 kΩ | Phase inverter | yes |
| R39, R41, R40, R17, C29 | 1 MΩ, 1 MΩ, 470 Ω, 10 kΩ, 0.1 µF | Its bias | yes |
| R44, R20, R19 | 100 kΩ, 4.7 kΩ, 10 Ω | Feedback from the 4 ohm winding | yes |
| Presence, C14 | 22 kΩ, 0.1 µF | Less feedback for treble | yes |
| C30, C31, R21, R22, C15 | 22 nF, 22 nF, 220 kΩ, 220 kΩ, 47 pF | To the grids | yes |
| V4 to V7 | EL34, 5.6 kΩ at each grid, 1 kΩ at each screen | Power tubes | two and two as one |
| Output switch | | Screens at their supply, or at the anodes | yes |
| Output transformer | | | assumed, see below |

### Supply

| Part | Value | Function | In our model |
|---|---|---|---|
| T4145 | | Mains transformer, the one of [Marechal 800-4140](marechal_800_4140.md) | yes, without the hum |
| Four 1N4007, C36 | two of 50 µF side by side | Anodes | yes |
| Choke, C41 | 50 µF | Screens | yes, its values are ours |
| R51, R50, R49 | 10 kΩ each, 50 µF each | V3, V2, V1 | yes |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Presence | 22 kΩ | 50 % | resistance | drawing |
| Bass | two of 1 MΩ log | 50 % | 15 % of the resistance at half | drawing; the exact taper is ours |
| Middle | 100 kΩ log | 50 % | 15 % at half | drawing; the exact taper is ours |
| Treble | 220 kΩ linear | 60 % | divider | drawing |
| Output Master | 1 MΩ log | 50 % | 15 % at half | drawing; the exact taper is ours |
| Lead Master | 220 kΩ linear | 50 % | divider | drawing |
| Input Gain | 1 MΩ log | 60 % | 15 % at half | drawing; the exact taper is ours |
| Lead | foot switch, or pulling Lead Master | on | | drawing; the light as a button is ours |
| Rhythm Clip | pull Input Gain | off | | drawing; the light as a button is ours |
| Output | rocker | High | | drawing |
| Power | toggle | on | takes the amp and its cabinet out | ours |

Defaults are ours.

The front follows the photos [3]: silver vinyl, black cloth, white piping and script, a badge, black corners, a panel like a mirror along the bottom, silver knobs, a square red lamp. We leave out handle and serial number. Its name is our own, in a free font. The Standby switch is only painted, and the jack of the foot switch is on the back of the real one.

Level in dB for very quiet notes, through 4x12 V30 with its microphone as preset. Every knob at 50 %:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| Lead, every knob at 50 % | -30.6 | -2.2 | 5.7 | 2.9 | 2.3 | 10.1 | 8.8 | -15.2 |
| Bass 0 / 100 % | -38.9 / -16.3 | -8.6 / 8.4 | 1.3 / 12.2 | -0.1 / 6.4 | 0.4 / 4.0 | 8.5 / 11.3 | 7.3 / 9.8 | -16.6 / -14.3 |
| Middle 0 / 100 % | -30.4 / -31.1 | -1.9 / -2.7 | 6.1 / 7.1 | 2.9 / 8.6 | -3.5 / 11.0 | 4.4 / 15.8 | 6.0 / 11.4 | -16.1 / -15.2 |
| Treble 0 / 100 % | -29.7 / -31.3 | -1.2 / -3.1 | 7.1 / 4.3 | 5.6 / -0.2 | 4.8 / 3.6 | 7.7 / 14.3 | 2.9 / 13.9 | -24.8 / -9.5 |
| Presence 0 / 100 % | -30.4 / -30.7 | -2.0 / -3.0 | 5.2 / 5.7 | 2.4 / 4.0 | 1.7 / 4.9 | 9.4 / 14.3 | 8.0 / 15.5 | -16.1 / -6.3 |
| Input Gain 25 / 100 % | -39.2 / -13.8 | -10.7 / 14.5 | -2.4 / 20.8 | -4.8 / 14.6 | -4.7 / 9.8 | 4.3 / 14.3 | 4.4 / 11.3 | -18.7 / -13.5 |
| Output at Low | -32.9 | -6.1 | 2.6 | 0.5 | -0.2 | 7.1 | 5.0 | -20.1 |
| Rhythm | -48.7 | -23.1 | -16.1 | -19.0 | -19.0 | -9.5 | -7.4 | -25.9 |
| Rhythm with Clip | -43.2 | -17.2 | -10.1 | -12.7 | -11.9 | -1.0 | 1.9 | -18.1 |

## 5. How our code models it

| File | Role |
|---|---|
| `amps/marechal_jubileu/MarechalJubileuCircuit.*` | The circuit |
| `core/dsp/PowerAmp.h` | Phase inverter, power tubes with screens that can follow the anodes, supply |
| `amps/marechal_jubileu/MarechalJubileu.cpp` | Knobs, switches, layout |
| `render/amps/marechal_jubileu.json` | The front |

- The amp is cut in front of V2a, V2b, V3 and the power tubes. Every part includes the grid of the next tube. V1 with the relay and all diodes is one part, because the diodes load the tube.
- LEDs and diodes in a row act like one diode that needs the volts of all.
- With Output at Low the screens hang on the ends of the output transformer, and their current flows through it.
- The feedback arrives one step late, 5.2 µs, and `fromSpeaker` predicts part of it. Its values were chosen over all cabinets, so that none of them whistles.
- 192 kHz inside, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| ECC83, EL34 | As in [Marechal 800-2203](marechal_800_2203.md) | others, and derived from the data sheet |
| 1N4007 | 76.9 pA, 1.45 | manual: the maker's values for SPICE |
| Red LED | As in our pedals | derived |
| Output transformer | 1700 Ω, 8.85 H, leakage 7.97 mH, wire 31.9 Ω and 0.320 Ω, 2 nF | manual: Hammond 1750U, sold as a replacement for 100 W Marshalls [4]; the capacitance is an estimate |
| Mains transformer and diodes | 110 Ω | estimate |
| Choke | 5 H, 115 Ω | estimate |
| Voltage at rest | 470 V | from the 4140, which has the same mains transformer |
| Bias | -40.4 V | ours: it is a trimmer. Set for 39.5 mA per tube with its screen |
| Capacitance from grid to plate | 2.3 pF: 1.6 pF in the tube, the rest wiring | manual; the wiring is ours |

At rest the model has 470 V at the anodes of the power tubes, 467 V at their screens, and 397, 356 and 337 V at the supplies of V3, V2 and V1.

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "MarechalJubileu", "MarechalJubileu circuit" and "MarechalJubileu cost". References from `tests/spice/marechal_jubileu.py`, where ngspice solves the whole amp at once, plucked notes.

| Case | Note, peak voltage | Channel | Gain / Lead Master / Treble / Middle / Bass / Master / Presence | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| lead | 196 Hz, 50 mV | Lead | 60 / 50 / 60 / 50 / 50 / 50 / 40 | -36.6 dB | -34 |
| rhythm | 110 Hz, 0.1 V | Rhythm | 50 / 50 / 60 / 70 / 40 / 70 / 60 | -51.8 dB | -48 |
| clip | 196 Hz, 0.15 V | Rhythm with Clip | 70 / 50 / 70 / 50 / 30 / 60 / 50 | -36.6 dB | -34 |
| low | 110 Hz, 0.2 V | Lead, Output at Low | 70 / 70 / 70 / 80 / 40 / 90 / 70 | -40.3 dB | -37 |
| loud | 82.4 Hz, 0.6 V | Lead | 100 / 100 / 100 / 100 / 100 / 100 / 100 | -32.2 dB | -30 |

| Check | Limit | Measured |
|---|---|---|
| Power into a 16 Ω resistor at 1 kHz, below 12 % distortion, High and Low | 100 to 160 W, 45 to 75 W | 127 W, 60 W |
| Power at most, High and Low | below 220 W and 110 W | 167 W, 86 W |
| At rest | the voltages above within 3 %, 39.5 mA per tube | passes |
| Unwanted sound with Lead at Gain 80 %, both Masters 70 %, at 440 / 1318.5 / 2637 Hz, 48 kHz | -54 / -48 / -35 dB | -56 / -60 / -46 dB |
| After a loud note with every cabinet at eight settings | below 50 mV | passes |
| Lead, Rhythm Clip, Output | -60 dB | below -98 dB |
| Every knob does what its name says | 2 dB | passes |
| CPU, stereo at 48 kHz, one amp with its cabinet | 25 % of one core | 16 % on Linux with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- Nobody has compared it with a real Silver Jubilee, and nobody has judged it by ear yet.
- The voltages are not on Marshall's drawing. Ours come from another amp with the same mains transformer.
- The output transformer is the one of a replacement.
- The effects loop is left out: use the row of pedals behind the amp.
- The LEDs are not known by type. The photos show red ones [3].

## 8. Sources

1. Marshall, drawings of the 2555 and its supply, with the history of the series: https://www.drtube.com/marshall-silver-jubilee/
2. Marshall, handbook of the limited edition: https://www.slashparadise.com/equipment/marshall-jcm2555-slash-handbook.pdf
3. Photos of a head of 1987, also from inside: https://cartervintage.com/shop/marshall-silver-jubilee-2555-100w-head-1987-grey/3CaSrmTI5YPed0HDc7QSSLQL6BO
4. Hammond 1750U, data sheet: https://www.farnell.com/datasheets/4011642.pdf
