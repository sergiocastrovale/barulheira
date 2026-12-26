# Helena 5150-3

<img src="images/helena_5150_3.webp" alt="Helena 5150-3" width="720">

Guitar amp after the EVH 5150 III, 100 watts. Origins are explained in the [index](../README.md).

## How to use it

Three complete channels: clean, crunch and very high gain. It is brighter and more open than [Ervilha 5150](ervilha_5150.md), and its power amp stays firm.

- **Place:** after overdrives and fuzz, before delay and reverb.
- **Channel:** the three Select buttons, with a green, an amber and a red light. Each has all six knobs for itself.
- **1:** clean, and a soft crunch near the end of Gain. **2:** from crunch to classic 1980s hard rock. **3:** modern high gain. 35 to 55 % is enough.
- **Volume:** how loud a channel is. Match the three, then switch by automation.
- **Presence:** treble of the power amp, for each channel.
- Low Cut of the cabinet at 70 to 90 Hz keeps low tunings clear.

| To get | Channel | Gain | Tone | Volume | Factory preset |
|---|---|---|---|---|---|
| Modern rhythm | 3 | 50 % | Low 50, Mid 60, High 55 % | 30 % | Riot Act |
| Hard rock | 2 | 60 % | Low 50, Mid 60, High 55 % | 35 % | |
| Lead | 3 | 60 % | Low 45, Mid 70, High 50 % | 35 % | |
| Clean | 1 | 45 % | Low 50, Mid 55, High 55 % | 55 % | |

## 1. Exact model

| | |
|---|---|
| Maker and model | EVH, made by Fender, 5150 III, the first 100 watt head, out in 2007 [4]. Not a Peavey 5150, and not the later 5150 III S |
| Circuit we follow | Fender service drawings 0070922000 and 0070916000, revision B, 2006 [1] |
| Tubes | Eight ECC83, half of one for the effects loop; four 6L6GC |
| Looks | Drawn after a photo of a smaller one, the 50 watt head with 6L6 tubes in ivory [3], but with the knobs of the 100 watt head |
| Cabinet it is meant for | 16 ohms, [4x12 EVH](../cabs/evh_4x12.md) here |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 100 W | manual |
| Voltages at rest | 485, 476, 402, 341 and 297 V | schematic [1] |
| Bias | 20 mA in each power tube | schematic [1] |
| Test points | 66, with the settings they are measured at | schematic [1] |

## 3. Circuit

All values: schematic [1], unless noted.

### Channels 1 and 2

| Part | Value | Function | In our model |
|---|---|---|---|
| R50, V1a, R34, R51, C29 | 10 kΩ, ECC83, 100 kΩ, 1.5 kΩ, 1 µF | First tube | yes |
| C6, C11, R22, R24, R23, R1 | 4.7 nF, 220 pF, 220 kΩ, 330 kΩ, 33 kΩ, 250 kΩ | Gain 1 | yes |
| C13, R25, R26, R6 | 750 pF, 180 kΩ, 150 kΩ, 250 kΩ | Gain 2 | yes |
| R52, C23, R53 | 1 MΩ, 0.1 µF, 1 MΩ | To the second tube | yes |
| V2a, R83, R36, C18 | ECC83, 100 kΩ, 1.5 kΩ, 22 µF | Second tube | yes |
| C35, R35, R80, R55, R56 | 10 nF, 330 kΩ, 390 kΩ, 68 kΩ, 180 kΩ | Channel 1 gets less level here | yes |
| V2b, R77, R54, C24, C25 | ECC83, 100 kΩ, 1.5 kΩ, 270 pF, 3.3 nF | Third tube | yes |
| R84, R57, V3a, R85, R37 | 390 kΩ, 180 kΩ, ECC83, 100 kΩ, 1.5 kΩ | Fourth tube | yes |
| R58, R59, R60, C30, V3b, R45 | 150 kΩ, 430 kΩ twice, 0.22 µF, ECC83, 100 kΩ | Cathode follower | yes |
| R16, C7, C12, C1, R2 to R5 | 100 kΩ, 250 pF, 0.1 µF, 22 nF, 250 kΩ, 25 kΩ, 250 kΩ, 1 MΩ | Tone controls and Volume 1 | yes |
| R38, R17, C10, R18, C8, C14, C2, R7 to R10 | 43 kΩ twice, 10 nF, 47 kΩ, 470 pF, 0.1 µF, 22 nF, pots as in channel 1 | Tone controls and Volume 2 | yes |

### Channel 3

| Part | Value | Function | In our model |
|---|---|---|---|
| R47, C22, R48, V4a, R82, R33, C17 | 10 kΩ, 39 pF, 68 kΩ, ECC83, 220 kΩ, 1.8 kΩ, 1 µF | First tube | yes |
| C33, C34, R81 | 830 pF together, 68 kΩ | Takes away treble | yes |
| C16, R28, R11, C15, R29 | 470 pF, 1 MΩ, 1 MΩ, 1 nF, 1 MΩ | Gain 3. Little bass gets through | yes |
| R61, Z1, Z2, Q1, R62 | 470 kΩ, zener diodes, 10 kΩ | Hold the grid between two voltages | yes |
| V4b, R87, R39, C19, C32 | ECC83, 100 kΩ, 1.8 kΩ, 1 µF, 1 nF | Second tube | yes |
| R64, R63, V5a, R78, R65, C26 | 470 kΩ, 820 kΩ, ECC83, 100 kΩ, 18 kΩ, 1 nF | Third tube. It cuts off one half of the wave early | yes |
| C27, R66, R67, V5b, R86, R41, C20 | 22 nF, 330 kΩ, 220 kΩ, ECC83, 220 kΩ, 1.8 kΩ, 1 µF | Fourth tube | yes |
| C38, R69, R68, V6b, R79, R70 | 22 nF, 1 MΩ, 100 kΩ, ECC83, 220 kΩ, 2.2 kΩ | Fifth tube | yes |
| C28, R71 to R73, C37, V6a, R89, R42 | 22 nF, 1 MΩ three times, 22 nF, ECC83, 100 kΩ, 2.2 kΩ | Sixth tube, with feedback around it | yes |
| R74 to R76, C31, V7b, R44, R43 | 560 kΩ, 220 kΩ, 330 kΩ, 0.22 µF, ECC83, 100 kΩ, 43 kΩ | Cathode follower | yes |
| R19, C5, R20, C9, C3, C4, R12 to R15 | 33 kΩ, 10 nF, 47 kΩ, 470 pF, 22 nF twice, 250 kΩ, 25 kΩ, 1 MΩ, 1 MΩ | Tone controls and Volume 3 | yes |

### Behind all channels

| Part | Value | Function | In our model |
|---|---|---|---|
| R157, R156, C61, R154, R155, V7a | 680 kΩ, 330 kΩ, 10 nF, 1 MΩ, ECC83 | Cathode follower for the effects loop, straight through here | yes |
| R139, C54, R140, C53, R160, R153 | 1.5 kΩ, 22 µF, 100 kΩ, 0.68 µF, 220 kΩ, 100 kΩ | Its resistors and the way out | yes |
| V8 lift: R158, R185, R152, C60 | 10 kΩ, 68 kΩ, 3.3 kΩ, 3.3 nF | Last tube of the preamp | yes |
| K2, K3, optical switches |  | Switch the channels | yes, fading within 10 ms |
| C64, R151, R150, V8 | 22 nF, 1 MΩ, 100 kΩ, ECC83 | Phase inverter | yes |
| its resistors | 82 kΩ, 100 kΩ, 470 Ω, 10 kΩ, 4.7 kΩ |  | yes |
| R4 to R6, C2 to C4, C8, R8 | 150 kΩ for channel 1, 120 kΩ for 2 and 3, 6.8 nF, 220 µF, 39 kΩ | Feedback from the 8 ohm winding | yes |
| C1, C5, R1 to R3 | 0.136 µF together, 10 kΩ each | Presence of each channel | yes |
| To the power tubes | 47 nF, 220 kΩ, 1.5 kΩ each | Coupling, bias, grid resistors | yes |
| four 6L6GC, R134 to R137 | 100 Ω at each screen | Power tubes | yes |
| D26, D27 | diodes from the anodes to ground | Catch voltage peaks | yes |
| C17, C18, R19, C15, C16 | 75 µF, 390 Ω, 75 µF | Anodes, then screens. There is no choke | yes |
| R14, R17, C39, R96, R109, C40, R95, C36 | 5 kΩ, 47 µF, 5 kΩ, 47 µF, 10 kΩ, 22 µF | Inverter and preamp | yes |
| Mains transformer, diodes |  | Voltage falls while the amp plays loud | as 100 Ω |
| Hum of the mains |  |  | no |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Gain 1, Gain 2 | 250 kΩ each | 50 % | 30 % at half | schematic, taper too |
| Gain 3 | 1 MΩ | 50 % | 5 % at half | schematic, taper too |
| Low 1, Low 2 | 250 kΩ each | 50 % | 15 % of the resistance at half | schematic, taper too |
| Low 3 | 1 MΩ | 50 % | 5 % of the resistance at half | schematic, taper too |
| Mid | 25 kΩ linear each | 60, 60, 55 % | divider | schematic |
| High | 250 kΩ linear each | 55 % | divider | schematic |
| Volume | 1 MΩ each | 50, 35, 30 % | 30 % at half | schematic, taper too |
| Presence | 10 kΩ each | 50 % | 20 % at half | schematic, taper too |
| Channel | three buttons with lights | 2 |  | schematic |
| Power | the large red light, click it | on | takes the amp and its cabinet out | ours: the real switch is elsewhere |

Defaults are ours.

The front follows a photo of the 50 watt version of the 5150 III [3]: ivory vinyl, a perforated grille with black stripes, an oval name plate, cream knobs, a large red light. Its name is our own, in a free font. The 100 watt amp we model has six knobs for each of its three channels, so there are 18 in one row, and they are smaller than on our other amps.

Level in dB for very quiet notes, through the usual cabinet with its microphone as preset. Every other knob at 50 %, Presence at 0 %.

Channel 1:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | -24.2 | 8.4 | 10.5 | 3.8 | 3.0 | 8.7 | 13.5 | -2.1 |
| Low 0 / 100 % | -29.5 / -19.2 | 3.7 / 11.5 | 7.4 / 11.4 | 3.8 / 2.7 | 4.2 / 2.4 | 8.9 / 8.6 | 13.5 / 13.4 | -2.1 / -2.1 |
| Mid 0 / 100 % | -24.5 / -23.9 | 7.8 / 8.9 | 9.1 / 11.9 | -1.0 / 6.7 | -3.7 / 6.2 | 6.2 / 10.4 | 11.9 / 14.5 | -3.4 / -1.2 |
| High 0 / 100 % | -23.2 / -25.1 | 9.5 / 7.4 | 11.9 / 9.3 | 5.6 / 3.0 | 2.4 / 5.6 | 2.5 / 12.7 | 3.9 / 18.2 | -12.7 / 3.0 |
| Presence 100 % | -24.3 | 7.3 | 10.5 | 4.7 | 5.5 | 14.2 | 23.3 | 11.3 |
| Gain 100 % | -13.2 | 19.3 | 21.4 | 14.7 | 13.9 | 19.6 | 24.4 | 9.1 |

Channel 2:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | -23.0 | 12.7 | 19.0 | 16.2 | 17.4 | 21.0 | 21.9 | 3.7 |
| Low 0 / 100 % | -28.1 / -18.3 | 8.3 / 15.6 | 16.1 / 19.8 | 16.1 / 15.3 | 18.4 / 16.8 | 21.3 / 21.0 | 21.9 / 21.8 | 3.7 / 3.7 |
| Mid 0 / 100 % | -23.3 / -22.7 | 12.2 / 13.3 | 17.7 / 20.3 | 12.3 / 18.8 | 10.6 / 20.3 | 17.3 / 23.1 | 19.0 / 23.5 | 1.0 / 5.2 |
| High 0 / 100 % | -22.0 / -23.8 | 13.8 / 11.8 | 20.3 / 17.9 | 17.6 / 15.6 | 16.6 / 19.5 | 16.2 / 24.8 | 15.0 / 26.2 | -3.7 / 8.3 |
| Presence 100 % | -23.0 | 11.7 | 19.1 | 17.2 | 20.0 | 26.6 | 31.6 | 17.1 |
| Gain 100 % | -12.7 | 22.8 | 29.0 | 26.2 | 27.5 | 31.2 | 32.1 | 13.9 |

Channel 3:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | -17.1 | 22.7 | 33.7 | 34.1 | 35.9 | 37.7 | 33.3 | 8.2 |
| Low 0 / 100 % | -23.0 / -9.8 | 17.6 / 26.7 | 30.1 / 34.5 | 33.3 / 32.7 | 36.8 / 35.0 | 38.2 / 37.6 | 33.4 / 33.3 | 8.2 / 8.2 |
| Mid 0 / 100 % | -18.1 / -16.4 | 21.6 / 23.6 | 31.9 / 35.1 | 30.1 / 36.5 | 29.7 / 38.6 | 34.0 / 39.7 | 30.5 / 34.9 | 5.6 / 9.6 |
| High 0 / 100 % | -16.3 / -17.8 | 23.5 / 22.0 | 34.7 / 32.9 | 35.2 / 33.7 | 35.1 / 37.8 | 33.1 / 41.4 | 26.6 / 37.6 | 0.8 / 12.7 |
| Presence 100 % | -17.2 | 21.7 | 33.8 | 35.1 | 38.5 | 43.3 | 43.0 | 21.5 |
| Gain 100 % | 5.2 | 44.9 | 55.1 | 53.8 | 53.0 | 51.3 | 43.5 | 15.5 |

A note of 0.2 V at the default settings peaks at -17.9 dBFS.

## 5. How our code models it

| File | Role |
|---|---|
| `amps/helena_5150_3/Helena5150Circuit.*` | The circuit |
| `amps/helena_5150_3/Helena5150.cpp` | Knobs, layout |
| `render/amps/helena_5150_3.json`, `render/parts.py` | The front |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h` | As for [Marechal 800-2203](marechal_800_2203.md) |

- The amp is cut in front of every grid. Every part includes the grid of the next tube.
- Channels 1 and 2 share their tubes. Of these and those of channel 3 only one group is calculated. The other one rests, and still draws its current.
- 192 kHz inside, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| ECC83 | As in Marechal 800-2203, with 2.3 pF from grid to anode and 1.6 pF from grid to cathode | see [Marechal 800-2203](marechal_800_2203.md); the capacitances are manual, with our estimate for the wiring |
| 6L6GC | As in [Fenda Dupla](fenda_dupla.md) | see there |
| Output transformer | 2520 Ω from anode to anode | derived from the power and the voltages |
| Its coils and wire | Hammond 1750U, scaled to that | ours. No data for the original found |
| Its capacitance | 2 nF | ours, an estimate |
| Idle voltage at the anodes | 485 V | schematic |
| Bias | -56.4 V, which gives 20.1 mA per tube | derived from the 20 mA on the drawing |
| Mains transformer and diodes | 100 Ω | ours, an estimate |
| Capacitance of Z1, Z2 and Q1 | 30 pF | ours, an estimate |

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "Helena5150", "Helena5150 circuit" and "Helena5150 cost". References from `tests/spice/helena_5150_3.py`, where ngspice solves the whole amp at once, with real windings, plucked notes.

| Case | Note, peak voltage | Settings | Difference to SPICE | Below 6 kHz |
|---|---|---|---|---|
| clean | 196 Hz, 50 mV | Channel 1: Gain 70, Volume 60 | -37.8 dB | -40 dB |
| crunch | 110 Hz, 0.4 V | Channel 2: Gain 70, Low 40, Mid 70, High 60, Volume 80, Presence 80 | -34.4 dB | -41 dB |
| lead | 196 Hz, 50 mV | Channel 3: Volume 40 | -23.3 dB | -34 dB |
| full | 110 Hz, 0.2 V | Channel 3: Gain 100, Low 60, Mid 80, High 70, Volume 100, Presence 90 | -18.8 dB | -23 dB |

Knobs that are not named are at 50 %. In a nearly square wave a shift of one microsecond already makes a difference of -20 dB, so the loud cases look worse than they are.

Against the voltages on Fender's drawing: the supplies are within 2 V, and the cathodes within a few percent. The signal at the test points of channel 1 is within 0.2 dB of the drawing, after an offset of 2 dB for all of them. In channels 2 and 3 our signals are about 7 dB higher at Gain 20 %, where a small error in the taper of a pot has a large effect.

| Check | Limit | Measured |
|---|---|---|
| Power at 1 kHz, below 12 % distortion | 90 to 150 W | 133 W |
| Power at most | below 230 W | 174 W |
| Unwanted sound, channel 3: Gain 60 %, Volume 40 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz, without a cabinet | -39.5 / -32.5 / -30.5 dB | -44 / -35 / -39 dB |
| Click of Channel | -55 dB | -58 dB. A real one makes a noise too |
| Added latency at 48 kHz | below 0.5 ms | 4 samples, 0.08 ms |
| CPU, stereo at 48 kHz, without a cabinet | 25 % of one core | 12 % on Linux, 13 % on Windows, both with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation, every knob does what its name says | passes |

## 7. Caveats

- Nobody has compared it with a real one, and nobody has judged it by ear yet.
- Very high gain leaves tones that do not belong to the note, because the inside rate is limited. Behind the usual cabinet they are 61 dB below a loud 440 Hz tone and 37 dB below 1318.5 Hz.
- After a large change of level or knobs it takes some seconds until the last trace of the change is gone. C8 in the feedback, 220 µF, is that slow in the real amp as well.
- Later versions, such as the 5150 III S and the EL34 one, have other values.
- The effects loop is left out, but its tube is there.

## 8. Sources

1. Fender, service drawings of the EVH 5150 III, 2006: https://el34world.com/charts/Schematics/files/Fender/Fender_evh_5150iii_amphead_schematics.pdf
2. Tubes: see [Marechal 800-2203](marechal_800_2203.md) and [Fenda Dupla](fenda_dupla.md)
3. Guitar World about the 50 watt heads and how they differ from the 100 watt one: https://www.guitarworld.com/gear/review-evhs-5150iii-50-watt-6l6-head-is-the-perfect-gigging-and-studio-amp-for-discriminating-players
4. Wikipedia, history of the 5150: https://en.wikipedia.org/wiki/Peavey_5150
