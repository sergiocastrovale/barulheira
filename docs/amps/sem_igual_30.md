# Sem Igual 30

Guitar amp after the Matchless DC-30, 30 watts. Origins are explained in the [index](../README.md).

## How to use it

A modern relative of [Voz 30](voz_30.md), with two channels that have little in common, and a master volume.

- **Place:** after boosts and overdrives, before delay and reverb.
- **Input 1:** click the jack to move the cable there. The first channel, with Volume, Bass and Treble. Close to a Top Boost, tighter in the bass.
- **Input 2:** the second channel, with Volume 2 and Tone 2. One tube with a lot of gain, a thicker and simpler sound. Tone 2 is a switch with six positions, from thin to full.
- **Cut:** takes treble away in the power amp, for both channels. More Cut is darker.
- **Master:** lets the preamp distort at a lower level. At 100 % it is out of the way.
- **Half Power:** two of the four power tubes. A little quieter, and it compresses earlier.

| To get | Channel | Volume | Tone | Cut / Master | Factory preset |
|---|---|---|---|---|---|
| Crunch with bite | 1 | 62 % | Bass 40 %, Treble 55 % | 30 / 60 % | Struck Match |
| Clean with chime | 1 | 35 % | Bass 50 %, Treble 55 % | 30 / 90 % | |
| Thick lead | 2 | 70 % | position 5 | 20 / 80 % | |
| Slim rhythm next to another amp | 2 | 50 % | position 1 or 2 | 30 / 80 % | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Matchless, DC-30 |
| Circuit we follow | A drawing by hand, "Matchless DC30", with measured voltages [1] |
| Channels | Both |
| Tubes | 12AX7 (ECC83), EF86 in the second channel, four EL84 |
| Cabinet it is meant for | Its own, open at the back: [2x12 Open G12H](../cabs/g12h_2x12.md) here |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Voltages at the six points of the supply, measured | 350, 338, 308, 317, 319 and 320 V | [1] |
| Power | 30 W, 15 W with two tubes | others |

## 3. Circuit

All values: schematic [1], unless noted. The drawing has no part numbers.

### Channel 1

| Part | Value | Function | In our model |
|---|---|---|---|
| Inputs | 1 MΩ, two 68 kΩ side by side | In front of the first grid | yes |
| First tube | 12AX7 with both halves side by side, 220 kΩ, 1.5 kΩ, 25 µF | | yes |
| Volume | 560 pF, 500 kΩ audio, 180 pF | | yes |
| Second tube | 12AX7, 100 kΩ, 1.5 kΩ, 25 µF, then a follower with 56 kΩ | | yes |
| Tone controls | 56 pF, 100 kΩ, 22 nF twice, Treble 1 MΩ audio, Bass 1 MΩ audio | | yes |
| From the wiper of Bass to ground | **10 kΩ, not on the drawing** | See the caveats | **added by us** |
| To the phase inverter | 220 kΩ, 100 kΩ to ground, 10 nF | | yes |
| Effects loop | | | no |

### Channel 2

| Part | Value | Function | In our model |
|---|---|---|---|
| Tube | EF86, 330 kΩ, screen 2.2 MΩ and 0.1 µF, 2.2 kΩ, 25 µF | | yes |
| Tone 2 | 360 pF, 560 pF, 1.2 nF, 2.2 nF, 4.7 nF, 10 nF | Switch | yes |
| Volume 2 | 1 MΩ audio, 180 pF, 470 kΩ to ground | | yes |
| To the other grid of the phase inverter | 10 nF | | yes |

### Power amp and supply

| Part | Value | Function | In our model |
|---|---|---|---|
| Phase inverter | 12AX7, 100 kΩ twice, 1.2 kΩ, 47 kΩ, two 1 MΩ | | yes |
| Cut | 250 kΩ and 2.2 nF between both sides | | yes |
| Master | 1 MΩ between both sides | Lets them cancel each other | yes |
| To the power tubes | 47 nF, 220 kΩ, 1.5 kΩ each | | yes |
| Power tubes | four EL84, 100 Ω at each screen, 62 Ω and 250 µF for all cathodes | They make their own bias | yes, two and two as one |
| Half power | 68 Ω more, two tubes less | | yes |
| Feedback from the speaker | none | | |
| Supply | 33 µF, choke, 33 µF; 22 kΩ, 4.7 kΩ, 22 kΩ, 22 kΩ with 22, 33, 22 and 22 µF | | yes, choke 10 H and 450 Ω |
| Mains transformer, rectifier | | Voltage falls while the amp plays loud | as 200 Ω |
| Hum of the mains | | | no |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Volume | 500 kΩ audio | 45 % | 15 % at half | schematic; the taper is ours |
| Bass | 1 MΩ audio | 50 % | 15 % at half. Turned up, the wiper moves towards ground | schematic; the taper is ours |
| Treble | 1 MΩ audio | 55 % | 15 % at half | schematic; the taper is ours |
| Volume 2 | 1 MΩ audio | 45 % | 15 % at half | schematic; the taper is ours |
| Tone 2 | six positions | 3 | the six capacitors | schematic |
| Cut | 250 kΩ | 30 % | 15 % of the resistance at half, less resistance when turned up | schematic; the taper is ours |
| Master | 1 MΩ | 70 % | 15 % at half | schematic; the taper is ours |
| Input 1 or 2 | input jacks | 1 | the first or the second channel | schematic |
| Half Power | switch | off | | schematic |
| Power | switch with a red light | on | takes the amp and its cabinet out | ours |

Defaults are ours.

The front follows a photo of a C-30: a black panel in wrinkled vinyl, cream pointer knobs in the same order, a name plate with four screws, and grey cloth. Its name is our own, in a free font. We only show the upper part, as a head. The panel is higher than on the real amp, so that the knobs are large enough for a mouse. The Half Power switch sits on the front here. The Standby switch is only painted.

Level in dB for very quiet notes, through the 2x12 with its microphone as preset. Every other knob at 50 %, Cut at 0 %, Master at 100 %:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | -22.2 | 1.4 | 13.2 | 6.8 | 2.5 | 10.1 | 20.2 | -5.3 |
| Bass 0 / 100 % | -36.3 / -18.1 | -11.3 / 4.0 | 3.2 / 14.0 | 1.3 / 5.6 | 1.6 / -4.2 | 10.6 / 0.6 | 20.5 / 15.2 | -5.2 / -9.4 |
| Treble 0 / 100 % | -19.6 / -30.2 | 4.2 / -7.0 | 16.4 / 3.8 | 10.5 / -3.8 | 6.4 / -0.5 | 11.3 / 13.2 | 18.1 / 26.6 | -9.2 / 4.6 |
| Cut 100 % | -22.2 | 1.6 | 13.6 | 7.4 | 2.2 | 6.9 | 12.4 | -18.4 |
| Volume 100 % | -5.8 | 17.8 | 29.6 | 23.2 | 18.6 | 24.8 | 32.2 | 3.0 |
| Master 50 % | -25.9 | -1.4 | 10.7 | 4.5 | 0.3 | 7.9 | 18.1 | -7.4 |
| Channel 2, Tone 1 | -25.0 | -1.2 | 12.4 | 9.3 | 8.3 | 16.2 | 24.1 | -3.7 |
| Channel 2, Tone 3 | -15.4 | 6.7 | 17.6 | 12.1 | 10.1 | 17.4 | 24.9 | -3.4 |
| Channel 2, Tone 6 | -8.3 | 10.1 | 19.0 | 12.9 | 10.6 | 17.9 | 25.2 | -3.2 |

A note of 0.2 V at the default settings peaks at -17.2 dBFS.

## 5. How our code models it

| File | Role |
|---|---|
| `amps/sem_igual_30/SemIgual30Circuit.*` | The first tubes of both channels and the values |
| `amps/shared/TopBoostPower.*` | Second tube with tone controls, phase inverter and power amp, shared with [Voz 30](voz_30.md) |
| `amps/sem_igual_30/SemIgual30.cpp` | Knobs, layout |
| `render/amps/sem_igual_30.json`, `render/parts.py` | The front |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h` | As for [Marechal 800-2203](marechal_800_2203.md) |

- Cut and bias work as in Voz 30. Half Power takes the tubes out gradually, within 20 ms, so that the switch does not click.

| Constant | Value | Origin |
|---|---|---|
| ECC83 | Model and constants of Dempwolf and Zölzer, "RSD-1" | others, see [Marechal 800-2203](marechal_800_2203.md) |
| EL84 | As in Voz 30 | derived from the data sheet [2] |
| EF86 | Fitted to the curves of Philips | derived from the data sheet [3]; errors of a few percent |
| Output transformer | 4000 Ω, 6.3 H, leakage 5.14 mH, wire 140.7 Ω and 0.720 Ω | manual: Hammond 1750V, made for the AC30 [4]. The original may differ |
| Its capacitance | 1 nF | ours, an estimate |
| Mains transformer and rectifier | 200 Ω | ours, an estimate |
| Choke | 10 H, 450 Ω | ours. The resistance fits the measured voltages |

At rest the model has 350, 339.1, 311.7 and 318.2 V, against 350, 338, 308 and 317 to 320 V on the drawing, 11.75 V at the cathodes and 43.1 mA in each power tube.

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "SemIgual30", "SemIgual30 circuit" and "SemIgual30 cost". References from `tests/spice/sem_igual_30.py`, where ngspice solves the whole amp at once, with real windings, plucked notes.

| Case | Note, peak voltage | Settings | Difference to SPICE |
|---|---|---|---|
| clean | 196 Hz, 10 mV | Volume 35, Bass 50, Treble 50, Cut 30, Master 100 | -38.0 dB |
| loud | 110 Hz, 0.15 V | Volume 60, Bass 30, Treble 60, Cut 0, Master 60 | -34.3 dB |
| pentode | 196 Hz, 10 mV | Channel 2, Volume 2 40, Tone 4, Cut 30, Master 100 | -36.9 dB |
| drive | 110 Hz, 0.2 V | Channel 2, Volume 2 80, Tone 6, Cut 0, Master 100, Half Power | -32.5 dB |

| Check | Limit | Measured |
|---|---|---|
| Power at 1 kHz, below 12 % distortion | 28 to 46 W, with Half Power 13 to 24 W | 37.5 W, with Half Power 13.6 W |
| Power at most | below 75 W, with Half Power 40 W | 41.6 W, with Half Power 22.2 W |
| Unwanted sound, Volume 80 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz | -72 / -52 / -32 dB | -79 / -58 / -36 dB |
| Every knob does what its name says | 2 dB | passes |
| Added latency at 48 kHz | below 0.5 ms | 4 samples, 0.08 ms |
| CPU, stereo at 48 kHz, without a cabinet | 25 % of one core | 8 % on Linux, 9 % on Windows, both with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- Nobody has compared it with a real DC-30, and nobody has judged it by ear yet.
- **One resistor is our guess.** The drawing shows nothing between the wiper of Bass and ground. Calculated that way, Bass would do almost nothing over the first three quarters of its travel, and Treble little. The Vox circuit that this one follows has 10 kΩ there, so we put it in. We found no second drawing that settles it.
- The drawing was made by hand from one amp, not by the maker.
- Which tube sits in the second channel changed over the years. This is the version with the EF86.
- The effects loop is missing.
- High notes at high Volume contain sound that is not harmonic, a side effect of calculating in steps.

## 8. Sources

1. Matchless DC-30, drawn by hand: https://schematicheaven.net/newamps/matchless_dc30_old.pdf
2. Philips, EL84 data sheet: https://frank.pocnet.net/sheets/010/e/EL84.pdf
3. Philips, EF86 data sheet: https://frank.pocnet.net/sheets/010/e/EF86.pdf, and https://frank.pocnet.net/sheets/030/e/EF86.pdf
4. Hammond 1750V, data sheet: https://www.hammfg.com/files/parts/pdf/1750V.pdf
