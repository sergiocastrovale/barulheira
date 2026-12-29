# Marechal JVM410

<img src="images/marechal_jvm.webp" alt="Marechal JVM410" width="720">

Guitar amp after the Marshall JVM410H, 100 watts. Origins are explained in the [index](../README.md).

## How to use it

Four channels with five knobs each, and three modes in each channel. Twelve sounds, from a clean one to more distortion than any older Marshall has.

- **Place:** after overdrives and fuzz, before delay and reverb.
- **The buttons next to the knobs:** the first click chooses the channel, each click after that its next mode: green, orange, red. Every channel keeps its mode.
- **Clean:** green is the clearest, with the volume straight behind the first tube. Orange adds a tube. Red has as much gain as a crunch.
- **Crunch:** green like an old Plexi, orange like a JCM800, red like a hot-rodded one.
- **OD1 and OD2:** the two for high gain. OD2 has its middle lower and less bass in front of the tubes, so it stays tighter.
- **Volume** makes channels equally loud. **Master 1 and 2** are two levels for the whole amp, the button between them takes one or the other.
- **Resonance** is bass and **Presence** treble of the power amp, for all channels.
- Low Cut of the cabinet at 70 to 90 Hz keeps low tunings clear.

| To get | Channel, mode | Gain | Tone | Volume |
|---|---|---|---|---|
| Clean | Clean, green | 50 % | Treble 50, Middle 50, Bass 50 % | 50 % |
| Classic rock | Crunch, orange | 55 % | Treble 50, Middle 60, Bass 45 % | 50 % |
| Heavy rhythm | OD1, orange | 50 % | Treble 50, Middle 50, Bass 55 % | 50 % |
| Lead | OD2, orange | 55 % | Treble 50, Middle 65, Bass 50 % | 55 % |

## 1. Exact model

| | |
|---|---|
| Maker and model | Marshall, UK, JVM410H, 100 watt head with four EL34 |
| Year | Sold from 2007 on. The drawings are of November 2006 |
| Circuit we follow | Marshall's drawings JVM410-60-02 issue 2 and JVM410-61-02 issue 1, two sheets each [1] [2] |
| Tubes | Five ECC83, four EL34 |
| Looks | Drawn after photos of a new JVM410H [5]: black head with white piping, a gold front with 24 of its 28 knobs. The four of the reverb are left out |
| Cabinet it is meant for | 16 ohms, [4x12 V30](../cabs/v30_4x12.md) here |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 100 W | manual [3] |
| Crunch, green / orange / red | Like a JTM45 or 1959 / like a JCM800 2203 / like a hot-rodded one | manual [3] |
| OD2 | Similar to OD1, with more gain, and its middle at 500 Hz | manual [3] |
| Which tube works in which mode | A chart of the JVM210, the sister with two of the channels | Marshall [4] |
| Voltages, bias | Not on the drawings | |

## 3. Circuit

All values: drawings [1] [2], unless noted.

### In front of the tone controls

| Part | Value | Function | In our model |
|---|---|---|---|
| R142, C99, C98, R91, R92 | 1 kΩ, 47 nF, 100 pF, 1 MΩ, 1 kΩ | Input | yes |
| V6b, R71, C41, R70, C52 | ECC83, 150 kΩ, 220 pF, 1.5 kΩ, 1 µF | First tube, for all channels | yes |
| C76, R127 | 100 nF, 2.2 MΩ | The way to the channels | yes |
| Clean: C209, R207, C207, C208, C219 | 220 pF, 56 kΩ, 100 nF, 47 nF, 220 pF | Tone controls in front of Gain, like a Fender | yes |
| Crunch: C229, R240, C230, C231 | 10 nF, 470 kΩ, 470 pF, 1 nF | In front of Gain | yes |
| OD1: C204, R203, C205 | 3.3 nF, 470 kΩ, 1 nF | The same | yes |
| OD2: C224, R234, C225 | 1 nF, 470 kΩ, 1.5 nF | The same | yes |
| R117, R93, V6a, R72, R116, C83 | 4.7 MΩ, 220 kΩ, ECC83, 220 kΩ, 2.7 kΩ, 680 nF | Extra tube of the hottest modes | yes |
| C43, R94, R128, R95 | 22 nF, 220 kΩ, 10 MΩ, 470 kΩ | The way out | yes |
| V7b, R96, R73, R74, C44 | ECC83, 10 kΩ, 82 kΩ, 22 kΩ, 1 nF | Cold tube that cuts one side | yes |
| C45, R76, and a relay | 1 µF, 1 MΩ | Less gain, when the relay takes the point between R73 and R74 to ground | yes |
| C77, R129, R130, R98 | 22 nF, 100 kΩ, 10 MΩ, 470 kΩ | The way out | yes |
| V7a, R97, R75 | ECC83, 820 Ω, 220 kΩ | Last tube, in all modes | yes |
| V8b, R118, C78 | ECC83, 47 kΩ, 330 nF | Cathode follower | yes |
| Relays | | Channels and modes | yes, under a silence of 25 ms |

### From the tone controls on

| Part | Value | Function | In our model |
|---|---|---|---|
| Crunch and OD1 | 33 kΩ, 470 pF, 22 nF twice, 200 kΩ, 1 MΩ, 20 kΩ | Treble, Bass, Middle | yes |
| OD2 | the same with 47 kΩ | Its middle is lower | yes |
| Clean: R224, C216, R223, R225 | 10 kΩ, 4.7 nF, 220 kΩ, 47 kΩ | Volume, or past it in green | yes |
| 39 kΩ, 1 MΩ, 330 kΩ | | Volume of each channel, and the way to the mixer | yes |
| V8a, C84, C60 | ECC83, 1.5 kΩ, 100 kΩ, 22 nF, 330 nF | Follower in front of the effects loop | yes |
| Effects loop | | Its processor and its level switch | no, as if bypassed |
| V9b, R80, R133, C85, C48, R100 | ECC83, 150 kΩ, 2.2 kΩ, 22 µF, 47 nF, 4.7 MΩ | Brings the signal back up, with feedback | yes |
| Reverb | digital | | no, its program is not published. Its resistors stay as a load |
| V9a, C86, C61 | ECC83, 1.5 kΩ, 100 kΩ, 22 nF, 330 nF | Follower in front of the masters | yes |
| Master 1 and 2 | 200 kΩ | One of them by relay | yes |
| V5, R23, R22, C13, R59, R53, R57 | ECC83, 82 kΩ, 100 kΩ, 47 pF, 470 Ω, 10 kΩ, 4.7 kΩ | Phase inverter | yes |
| R58, C24 | 82 kΩ, 120 pF, from the 16 ohm winding | Feedback | yes |
| Presence | 100 nF, 1.5 kΩ, 10 kΩ | Takes treble out of the feedback | yes |
| Resonance: TR1, R320, C10, C11, R9, R11 | 270 Ω, 10 µF, 10 nF, 150 Ω, 500 kΩ | Takes bass out of the feedback. The transistor acts as a coil | yes, as a coil of 0.9 H with 180 Ω |
| C12, C14, R37, R49, C7, C8 | 47 nF, 220 kΩ, 120 pF | Coupling, bias | yes |
| Power tubes | four EL34, 5.6 kΩ at each grid, 1 kΩ at each screen | | yes |
| Supply | 110 µF, 470 Ω, 110 µF, 22 kΩ, 47 µF, 15 kΩ, 22 µF, 10 kΩ, 22 µF, 10 kΩ, 10 µF, 10 kΩ, 10 µF | Seven stages | yes |
| Mains transformer, diodes | | Voltage falls while the amp plays loud | as 110 Ω, like in [Marechal 800-2203](marechal_800_2203.md) |
| Line output, footswitch, MIDI, standby | | | no |
| Hum of the mains | | | no |

### Which tubes work in which mode

| Mode | V6a | V7b | V7a |
|---|---|---|---|
| Clean and Crunch, green | | | yes |
| Clean and Crunch, orange | | with less gain | yes |
| Crunch, red | | yes | yes |
| Clean, red | yes | with less gain | yes |
| OD1 and OD2, green | | yes | yes |
| OD1 and OD2, orange | yes | with less gain | yes |
| OD1 and OD2, red | yes | yes | yes |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Gain, four times | 1 MΩ | 50, 55, 50, 45 % | 15 % at half | drawing |
| Volume, four times | 1 MΩ linear | 50 % | divider | drawing |
| Treble, four times | 200 kΩ linear | 50 % | divider | drawing |
| Middle, four times | 20 kΩ linear | 50, 50, 50, 55 % | divider, Clean: resistance | drawing |
| Bass, four times | 1 MΩ, Clean 200 kΩ | 50 % | 15 % of the resistance at half | drawing |
| Master 1, Master 2 | 200 kΩ linear | 45, 60 % | divider | drawing |
| Presence, Resonance | 10 kΩ | 50 % | 15 % of the resistance at half, backwards | drawing |
| Mode, four times | button with three lights | green, orange, orange, orange | | drawing, manual |
| Channel | the same buttons | OD1 | | manual |
| Master 2 | button with a light | off | | manual |
| Power | switch | on | takes the amp and its cabinet out | ours |

Defaults are ours. Painted, but without a function: Standby.

Level in dB for very quiet notes, through the usual cabinet with its microphone as preset. Every other knob at 50 %, Presence and Resonance at 0 %.

OD1, orange:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | -7.0 | 20.1 | 29.7 | 28.8 | 29.7 | 37.7 | 36.2 | 9.2 |
| Bass 0 / 100 % | -17.8 / -4.1 | 11.8 / 21.4 | 24.3 / 29.9 | 27.4 / 28.3 | 31.2 / 29.4 | 38.5 / 37.6 | 36.4 / 36.2 | 9.2 / 9.2 |
| Middle 0 / 100 % | -7.3 / -6.6 | 19.9 / 20.4 | 29.5 / 30.0 | 27.7 / 30.2 | 23.5 / 32.4 | 33.4 / 39.6 | 33.6 / 37.5 | 7.0 / 10.2 |
| Treble 0 / 100 % | -6.1 / -7.7 | 21.1 / 19.3 | 30.8 / 28.6 | 30.4 / 27.4 | 30.4 / 30.6 | 34.5 / 40.9 | 30.4 / 40.3 | 2.3 / 13.6 |
| Gain 100 % | 9.1 | 35.4 | 42.2 | 37.6 | 34.9 | 40.5 | 38.1 | 10.7 |
| Presence 100 % | -7.1 | 19.6 | 29.6 | 29.6 | 31.6 | 40.9 | 41.3 | 15.6 |
| Resonance 100 % | -2.5 | 29.3 | 34.1 | 31.1 | 30.4 | 37.5 | 35.9 | 9.0 |

The other modes:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| Clean, green | -37.3 | -15.5 | -11.6 | -16.7 | -17.3 | -7.9 | -3.9 | -22.0 |
| Clean, orange | -45.3 | -22.1 | -17.8 | -22.8 | -23.4 | -14.2 | -10.9 | -31.3 |
| Clean, red | -15.7 | 9.3 | 15.8 | 12.1 | 11.8 | 20.4 | 21.8 | -2.0 |
| Crunch, green | -39.2 | -15.8 | -10.5 | -14.9 | -15.5 | -6.0 | -3.3 | -23.3 |
| Crunch, orange | -34.2 | -10.6 | -5.4 | -9.8 | -10.5 | -1.2 | 0.7 | -21.6 |
| Crunch, red | -23.0 | 0.7 | 6.0 | 1.4 | 0.2 | 8.0 | 7.0 | -18.4 |
| OD1, green | -25.5 | 0.0 | 7.3 | 5.1 | 5.6 | 13.0 | 10.4 | -16.6 |
| OD1, red | 3.6 | 31.0 | 40.3 | 39.7 | 40.0 | 46.4 | 42.0 | 11.6 |
| OD2, green | -32.3 | -5.1 | 3.2 | 1.1 | 2.7 | 11.4 | 9.4 | -17.2 |
| OD2, orange | -13.7 | 15.2 | 25.6 | 24.9 | 27.0 | 36.3 | 35.4 | 8.5 |
| OD2, red | -2.9 | 26.1 | 36.4 | 35.9 | 37.4 | 45.2 | 41.2 | 11.1 |

## 5. How our code models it

| File | Role |
|---|---|
| `amps/marechal_jvm/MarechalJVMCircuit.*` | The circuit |
| `amps/marechal_jvm/MarechalJVM.cpp` | Knobs, layout |
| `render/amps/marechal_jvm.json` | The front |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h` | As for [Marechal 800-2203](marechal_800_2203.md) |

- The circuit is cut in front of the grids, and what a tube does to the one before it is predicted for the next step.
- V6a and V7b rest while their mode leaves them out.
- The real amp is silent for a moment when its relays move. Ours fades out in 5 ms, waits 15 and comes back in 5, so that the new path has settled.
- The feedback from the speaker is predicted for the next step, as in [Marechal 1959](marechal_1959.md).
- 192 kHz inside, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| ECC83, EL34 | See [Marechal 800-2203](marechal_800_2203.md) | see there |
| Output transformer | 1700 Ω from anode to anode, coils and wire of a Hammond 1750U, 2 nF | ours, one that is sold for Marshalls with 100 W |
| Bias | -39.5 V | ours, gives 35 mA at each cathode |
| Voltage at the anodes | 460 V at rest | owners [6] |

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "MarechalJVM", "MarechalJVM circuit" and "MarechalJVM cost". References from `tests/spice/marechal_jvm.py`, where ngspice solves the whole amp at once with all four channels and the transistor of Resonance, plucked notes.

| Case | Note, peak voltage | Settings | Difference to SPICE |
|---|---|---|---|
| clean | 196 Hz, 0.1 V | Clean, green: Treble 60, master 40 | -34.5 dB |
| pushed | 196 Hz, 0.1 V | Clean, red: Gain 40, Volume 40, Middle 70, master 40, Resonance 70 | -34.1 dB |
| crunch | 110 Hz, 0.15 V | Crunch, orange: Gain 70, Presence 70 | -36.1 dB |
| lead | 329.6 Hz, 50 mV | OD1, orange: Middle 60, master 40 | -22.2 dB |
| full | 110 Hz, 0.2 V | OD2, red: Gain 70, Treble 70, Middle 40, Bass 60, Volume, master, Presence and Resonance 80 | -19.8 dB |

Knobs that are not named are at 50 %.

| Check | Limit | Measured |
|---|---|---|
| Power at 1 kHz, below 12 % distortion | 85 to 150 W | 131 W |
| Power at most | below 230 W | 166 W |
| Unwanted sound, OD2 red with every knob at 100 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, every rate, without a cabinet | -34.5 / -28 / -25.5 dB | -39.9 / -33.7 / -29.4 dB at worst, at 44.1 kHz |
| Click when channel or mode is switched | -44 dB | passes |
| CPU, stereo at 48 kHz, without a cabinet | 25 % of one core | 13 % on Linux with AVX2 |
| Silence after a loud note, every cabinet | below -90 dB | passes |
| Also | silence, stereo against mono, block sizes, damaged input, no memory allocation, every knob does what its name says | passes |

## 7. Caveats

- Nobody has compared it with a real one, and nobody has judged it by ear yet.
- The drawings have no voltages and no bias. 460 V and 35 mA are what owners measured, and they differ among each other.
- The drawings show the relays, but not when each one is on. That comes from Marshall's chart of the JVM210, which has no OD2 and no Crunch of its own. Two things are assumed: OD2 uses the same tubes as OD1, because the manual calls the two similar, and V7b has less gain in Clean, red.
- The manual says that OD2 has more gain than OD1. With all knobs at half ours has a little less at every tone. The drawings give OD2 smaller capacitors in front of Gain, and we followed them.
- The output transformer is a replacement for older Marshalls, not the one of this amp.
- The reverb and the effects loop are left out. Put a reverb behind the amp.
- The two loud cases agree less with SPICE than the others. Every tube more makes a small difference in the time of a clipped edge larger.

## 8. Sources

1. Marshall, drawing JVM410-60-02 issue 2, main board: https://www.drtube.com/schematics/marshall/jvm410-60-02-1-iss2.pdf and https://www.drtube.com/schematics/marshall/jvm410-60-02-2-iss2.pdf
2. Marshall, drawing JVM410-61-02 issue 1, board of the front: https://www.drtube.com/schematics/marshall/jvm410-61-02-1-iss1.pdf and https://www.drtube.com/schematics/marshall/jvm410-61-02-2-iss1.pdf
3. Marshall, manual of the JVM4 series: https://www.drtube.com/schematics/marshall/jvm4-manual.pdf
4. Marshall, block diagram of the JVM210 with a chart of its tubes: https://www.drtube.com/schematics/marshall/jvm210-block-diagram.pdf
5. Photos: https://www.thomann.de/gb/marshall_jvm410h.htm
6. Voltage and bias that owners measured: threads in the Marshall Forum and the Music Electronics Forum
7. Output transformer: Hammond 1750U, see [Marechal 1959](marechal_1959.md)
8. Tubes: see [Marechal 800-2203](marechal_800_2203.md)
