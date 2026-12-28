# Marechal 1959

<img src="images/marechal_1959.webp" alt="Marechal 1959" width="720">

Guitar amp after the Marshall 1959 Super Lead, the "Plexi", 100 watts. Origins are explained in the [index](../README.md).

## How to use it

The sound of loud rock from 1967 on. It has no master volume: Loudness drives the preamp and the four power tubes together, so its distortion starts late and is mostly that of the whole amp at full power.

- **Place:** after wah, fuzz and phaser, before delay and reverb. All amps and cabinets are one block in the row.
- **Loudness 1 (High Treble):** volume of the bright channel. Low settings are thin and cutting, because treble goes around the knob.
- **Loudness 2 (Normal):** volume of the dark channel, with full bass.
- **Inputs:** click a jack to move the cable there. Left is channel 1, right is channel 2. The upper jacks are the loud ones, the lower ones take half.
- **Both channels at once:** click between the lower left and the upper right jack. A short cable then joins them, as players did it, and both Loudness knobs mix. The click on it, or on another jack, takes it out.
- **Bass, Middle, Treble:** after the distortion of the preamp and before that of the power tubes. With both Loudness knobs high they do less.
- **Presence:** treble of the power amp, strong in this amp.
- **Level** (below the amp): loudness only. The sound stays the same.

| To get | Input | Loudness 1 / 2 | Bass / Middle / Treble | Presence | Factory preset |
|---|---|---|---|---|---|
| Hard rock rhythm of the 1970s | 1 and 2 | 58 / 38 % | 35 / 65 / 58 % | 30 % | Schoolboy Shorts |
| Everything on ten, with a phaser in front | 1 High | 100 / 0 % | 70 / 80 / 70 % | 60 % | Brown Stripes |
| Blues rock, both channels joined | 1 and 2 | 45 / 50 % | 40 / 60 / 55 % | 25 % | Jumper Cable |
| Clean, for a fuzz in front | 2 High | 0 / 25 % | 50 / 60 / 70 % | 50 % | Band of Travellers |

## 1. Exact model

| | |
|---|---|
| Maker and model | Marshall, 1959SLP Super Lead Plexi, the reissue |
| Circuit we follow | Factory drawing 1959-01-60-02, issue 2, 2002 [1], without its effects loop. That leaves the circuit of the late 1960s |
| Tubes | Three ECC83 in the preamp and phase inverter, four EL34 |
| Looks | Drawn after photos of two reissues, one of 1998 [5] and one of 2000 [6] |
| Cabinet it is meant for | 16 ohms, [4x12 Greenback](../cabs/g12m_4x12.md) here |

There is no single Super Lead. The drawings we compared differ in these parts:

| Part | Here [1] | Reissue of 1992 [1] | United States, July 1970 [2] | 1981 [8] | 1988 [3] |
|---|---|---|---|---|---|
| Cathode of the bright tube | 820 Ω, 0.68 µF | 820 Ω, 0.68 µF | 2.7 kΩ, 0.68 µF | 2.7 kΩ, 0.68 µF | |
| Around Loudness 1 | 4.7 nF | 470 pF and 120 pF | 5 nF | 5 nF | |
| Feedback | 47 kΩ | | 47 kΩ, 100 kΩ on some | 100 kΩ from 4 Ω | 100 kΩ from 4 Ω |
| Presence | 5 kΩ | | 5 kΩ | 22 kΩ | 22 kΩ |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 100 W | name of the drawing [1] |
| Feedback | From the 8 ohm winding, through R21, 47 kΩ | [1] |
| Voltages | Not on the drawing. An owner measured 276 V at the supply of V2, 156 V at its anode, 139 and 145 V at the anodes of V1 | others [4] |
| The same on Marshall's drawing of 1981 | 468 V at the power tubes, 320 V for the phase inverter, 275 V at the supply of V2, 160 V at its anode | [8] |

## 3. Circuit

All values: schematic [1], unless noted.

### Preamp

| Part | Value | Function | In our model |
|---|---|---|---|
| R3 to R6 | 68 kΩ each | At the jacks. Upper jack: two side by side, 34 kΩ. Lower jack: a divider by two | yes |
| V1, R8, R1, C1 | ECC83, 100 kΩ, 820 Ω, 0.68 µF | Bright channel. Less gain for bass | yes |
| V1, R7, R2, C2 | ECC83, 100 kΩ, 820 Ω, 330 µF | Normal channel. Full gain down to the lowest string | yes |
| C4, C3 | 3.3 nF, 22 nF | Into the two knobs. The bright channel loses bass again | yes |
| Loudness 1, C5 | 1 MΩ audio, 4.7 nF | Treble goes around the knob | yes |
| Loudness 2 | 1 MΩ audio | | yes |
| R9, R10, C6 | 470 kΩ, 470 kΩ, 470 pF across R9 | Mix the channels. Each knob loads the other a little | yes |
| V2, R11, C7 | ECC83, 100 kΩ, 820 Ω, 0.68 µF | Second gain stage | yes |
| V2, R12 | ECC83, 100 kΩ | Follower, drives the tone controls | yes |
| C8, R13, C9, C10 | 470 pF, 33 kΩ, 22 nF, 22 nF | Tone controls | yes |
| Treble, Bass, Middle | 250 kΩ, 1 MΩ audio, 25 kΩ | | yes |

### Power amp

| Part | Value | Function | In our model |
|---|---|---|---|
| V3, R22, R25 | ECC83, 82 kΩ, 100 kΩ | Phase inverter | yes |
| R17, R20, R16, R19, C13 | 470 Ω, 10 kΩ, 1 MΩ, 1 MΩ, 0.1 µF | Its bias | yes |
| R21, Presence, C12 | 47 kΩ, 5 kΩ, 0.1 µF | Feedback. Presence takes treble out of it | yes |
| C11, C14, C16, C15 | 22 nF, 22 nF, 22 nF, 47 pF | To the power tubes | yes |
| R23, R24, stoppers | 220 kΩ, 1.5 kΩ each | Grids of the power tubes | yes |
| V4 to V7, screens | EL34, 1 kΩ each | Power tubes and their screens | yes, two and two as one |
| Output transformer | not specified | | from a data sheet, see below |

### Supply

| Part | Value | Function | In our model |
|---|---|---|---|
| Capacitors, choke | 50 µF, choke, 50 µF | Anodes, then screens | yes, choke 5 H and 115 Ω |
| R26 and R27, R15, R14 | 20 kΩ, 10 kΩ, 10 kΩ | V3, then V2, then V1 | yes, with 100, 50 and 50 µF |
| Mains transformer, diodes | | Voltage falls while the amp plays loud | as 110 Ω in front of the first capacitor |
| Hum of the mains | | | no |
| Effects loop of the reissue | | | no, the 1960s did not have it |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Presence | 5 kΩ linear | 40 % | how much of the pot C12 bridges | schematic |
| Bass | 1 MΩ audio | 40 % | 15 % of the resistance at half | schematic; the taper is ours |
| Middle | 25 kΩ linear | 60 % | divider | schematic |
| Treble | 250 kΩ linear | 60 % | divider | schematic |
| Loudness 1 | 1 MΩ audio | 60 % | 15 % at half | schematic; the taper is ours |
| Loudness 2 | 1 MΩ audio | 40 % | 15 % at half | schematic; the taper is ours |
| Input | four jacks | 1 High | one jack, or both channels with a cable from the lower jack of 1 to the upper jack of 2 | schematic; the cable is a habit of players |
| Power | switch and lamp | on | takes the amp and its cabinet out | ours |

Defaults are ours.

The front follows photos of two reissues [5] [6]: black vinyl with gold piping, a gold panel of plexiglass with "MK II", the same order from Mains to Inputs, knobs with gold caps, jacks with six-sided nuts. Its name is our own, in a free font. The panel is higher and wider than on the real amp, so that the knobs are large enough for a mouse, its corners are round instead of cut, and handle and feet are left out. The Standby switch is only painted.

Level in dB for very quiet notes, through the 4x12 Greenback with its microphone as preset. Channel 1, High, with every other knob at 50 % and Presence at 0 %:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| Every knob at 50 % | -18.9 | 4.8 | 11.8 | 11.8 | 15.2 | 20.6 | 22.9 | 6.3 |
| Bass 0 / 100 % | -28.6 / -16.5 | -2.1 / 5.8 | 7.8 / 11.8 | 11.4 / 11.2 | 16.6 / 14.9 | 21.2 / 20.6 | 23.0 / 22.9 | 6.4 / 6.3 |
| Middle 0 / 100 % | -19.3 / -18.6 | 4.6 / 5.1 | 11.7 / 12.3 | 10.1 / 13.5 | 8.7 / 17.7 | 16.4 / 22.3 | 20.1 / 24.1 | 3.9 / 7.4 |
| Treble 0 / 100 % | -18.8 / -19.0 | 4.9 / 4.8 | 12.2 / 11.5 | 12.5 / 11.4 | 14.6 / 16.9 | 16.6 / 23.8 | 17.1 / 26.4 | -0.3 / 9.7 |
| Presence 100 % | -20.4 | 4.5 | 13.2 | 15.0 | 21.0 | 29.7 | 36.5 | 24.2 |
| Loudness 1 at 25 / 100 % | -28.6 / -5.0 | -4.6 / 17.2 | 2.8 / 21.0 | 3.9 / 17.4 | 9.0 / 18.5 | 16.2 / 22.6 | 19.6 / 24.5 | 3.4 / 7.7 |
| Low jack of channel 1 | -24.9 | -1.2 | 5.8 | 5.8 | 9.2 | 14.6 | 16.9 | 0.3 |
| Channel 2 instead, Loudness 2 at 50 % | -12.0 | 6.4 | 7.7 | 1.3 | -1.4 | -2.5 | -6.5 | -28.4 |
| Both, Loudness 1 and 2 at 50 % | -9.9 | 9.7 | 13.9 | 12.6 | 15.5 | 20.2 | 21.7 | 3.8 |

## 5. How our code models it

| File | Role |
|---|---|
| `amps/shared/FourInputCircuit.*` | The circuit. It is shared with [Marechal 1987](marechal_1987.md) and [Lenha Supergrupo](lenha_supergrupo.md): each amp is a list of parts |
| `amps/marechal_1959/Marechal1959Circuit.*` | The parts of this one |
| `amps/marechal_1959/Marechal1959.cpp` | Knobs, jacks, layout |
| `render/amps/marechal_1959.json` | The front |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h` | As for [Marechal 800-2203](marechal_800_2203.md) |

- The amp is cut in four: both halves of V1 with the inputs and the Loudness knobs, V2 with the tone controls, V3, and the power tubes with transformer and speaker. Every part includes the grid of the next tube.
- The feedback is about twice as strong as in Marechal 800-2203. It arrives one step late, 5.2 µs, and `fromSpeaker` predicts part of it. It predicts a little more than would be closest to SPICE: with less, the amp whistled at 44.1 kHz with both Loudness knobs and Treble full, Presence at 0 and the 4x12 F70. This step is nearly all of the difference to SPICE below: at four times the rate it falls by 4 to 9 dB in every case but "full".
- The jacks are six resistances that change over a few milliseconds.
- 192 kHz inside, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| ECC83, EL34 | As in [Marechal 800-2203](marechal_800_2203.md) | others, and derived from the data sheet |
| Output transformer | 1700 Ω, 8.85 H, leakage 7.97 mH, wire 31.9 Ω and 0.320 Ω | manual: Hammond 1750U, sold as a replacement [7]. The original may differ |
| Its capacitance | 2 nF | ours, an estimate |
| Idle voltage at the anodes | 480 V | derived: it gives the 276 V that an owner measured at V2 [4]. Marshall printed 275 V there in 1981 [8] |
| Bias | -41 V, which gives 41 mA per tube with its screen | ours. The same owner had -39 V |
| Mains transformer and diodes | 110 Ω | ours, an estimate |
| Choke | 5 H, 115 Ω | manual: Hammond 194F, a usual replacement |
| Capacitance from grid to plate | 2.3 pF: 1.6 pF in the tube, the rest wiring | manual; the wiring is ours |

At rest the model has 480 V at the anodes of the power tubes, 475 V at their screens, and 320, 276 and 250 V at the supplies of V3, V2 and V1.

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "Marechal1959", "Marechal1959 circuit" and "Marechal1959 cost". References from `tests/spice/marechal_1959.py`, where ngspice solves the whole amp at once, with real windings, plucked notes.

| Case | Note, peak voltage | Input | Loudness 1 / 2 / Bass / Middle / Treble / Presence | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| clean | 196 Hz, 30 mV | 2 High | 0 / 30 / 50 / 50 / 50 / 50 | -47.8 dB | -46 |
| crunch | 110 Hz, 0.2 V | 1 High | 50 / 0 / 30 / 70 / 60 / 40 | -32.1 dB | -31 |
| both | 146.8 Hz, 0.2 V | 1 and 2 | 60 / 40 / 40 / 60 / 60 / 30 | -30.0 dB | -29 |
| quiet | 440 Hz, 10 mV | 1 Low | 60 / 0 / 20 / 0 / 100 / 0 | -32.7 dB | -32 |
| full | 82.4 Hz, 0.6 V | 1 and 2 | 100 / 100 / 100 / 100 / 100 / 100 | -35.5 dB | -33 |

| Check | Limit | Measured |
|---|---|---|
| Power into a 16 Ω resistor at 1 kHz, below 12 % distortion | 90 to 150 W | 137 W |
| Power at most | below 220 W | 167 W |
| At rest | the voltages above, 41.4 mA per tube | passes |
| Unwanted sound, Loudness 1 at 70 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz | -51 / -37 / -29 dB | -54 / -42 / -31 dB |
| After a loud note with every cabinet at eight settings, movement from step to step | below 50 mV | 0.08 mV |
| Moving the cable between the jacks | -60 dB, with the second cable -27 dB | -139 dB, with the second cable -30 dB |
| Every knob does what its name says | 2 dB | passes |
| CPU, stereo at 48 kHz, one amp with its cabinet | 25 % of one core | 14 % on Linux with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- Nobody has compared it with a real Super Lead, and nobody has judged it by ear yet.
- High notes at full Loudness contain sound that is not harmonic, a side effect of calculating in steps: around -30 dB at 2.6 kHz.
- 137 W before 12 % distortion is more than the name says. Real supplies sag more, or real transformers lose more, than our estimates.
- Joining the channels thumps a little. The first grid then sees another resistance and rests at another voltage, so a real amp does the same.
- Amps of the 1960s had other transformers and carbon resistors, and hardly two of them the same values. This is the reissue without its loop, not one certain old amp.
- The amp does not know the volume in a room. This one was famous for being played far too loud.

## 8. Sources

1. Marshall, factory drawings of the 1959SLP, 1959-01-60-02 on page 2 and the older 59X-60-02 on page 1: https://schematicheaven.net/marshallamps/slp_reissue_100w_1959.pdf
2. Unicord, drawing 70-6-11 of July 1970: https://schematicheaven.net/marshallamps/jmp_superlead_100w_1959.pdf
3. Marshall, output stage of 1988, page 2: https://schematicheaven.net/marshallamps/jcm800_superlead_100w_1959.pdf
4. Voltages an owner measured in a reissue of 1997: https://music-electronics-forum.com, thread 802
5. Photos of a reissue of 1998: https://www.chicagomusicexchange.com/products/marshall-1959-super-lead-plexi-reissue-1998-1258003
6. Photos of a reissue of 2000: https://www.chicagomusicexchange.com/products/marshall-1959slp-mk-ii-reissue-2-channel-100-watt-guitar-2750882
7. Hammond 1750U, data sheet: https://www.farnell.com/datasheets/4011642.pdf
8. Marshall, drawings of 24 April 1981 with voltages, here the "Standard Lead" with 100 W. Preamps: https://drtube.com/schematics/marshall/jcm800pr.gif, output stages: https://drtube.com/schematics/marshall/jcm800pw.gif
