# Sem Igual 30

<img src="images/sem_igual_30.webp" alt="Sem Igual 30" width="720">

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
| Maker and model | Matchless, DC-30, without reverb. Matchless still sells it with the same tubes: three 12AX7, one EF86, four EL84 [5]. We do not know the year of the amp that was drawn |
| Circuit we follow | A drawing by hand, "Matchless DC30", with measured voltages [1] |
| Channels | Both |
| Tubes | 12AX7 (ECC83), EF86 in the second channel, four EL84 |
| Looks | Drawn after a photo of a "C-30 Reverb" with two speakers. That is the DC-30 with the reverb that Matchless offers as an option [5] |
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

The front follows a photo of a C-30 Reverb, whose reverb knob is left out: a black panel in wrinkled vinyl, cream pointer knobs in the same order, a name plate with four screws, and grey cloth. Its name is our own, in a free font. We only show the upper part, as a head. The panel is higher than on the real amp, so that the knobs are large enough for a mouse. The Half Power switch sits on the front here. The Standby switch is only painted.

Level in dB for very quiet notes, through the 2x12 with its microphone as preset. Every other knob at 50 %, Cut at 0 %, Master at 100 %:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | -25.6 | 3.8 | 14.1 | 6.5 | 4.3 | 8.7 | 17.1 | 6.0 |
| Bass 0 / 100 % | -39.7 / -21.6 | -8.8 / 6.2 | 4.1 / 15.0 | 1.1 / 5.4 | 3.2 / -2.1 | 9.3 / -0.7 | 17.3 / 12.0 | 6.1 / 1.9 |
| Treble 0 / 100 % | -23.0 / -33.7 | 6.6 / -4.6 | 17.3 / 4.8 | 10.2 / -4.0 | 8.1 / 0.9 | 9.9 / 11.9 | 14.8 / 23.5 | 2.2 / 15.6 |
| Cut 100 % | -25.6 | 4.0 | 14.5 | 7.1 | 4.0 | 5.5 | 9.1 | -6.6 |
| Volume 100 % | -9.2 | 20.2 | 30.5 | 22.9 | 20.3 | 23.4 | 28.9 | 14.6 |
| Master 50 % | -29.2 | 1.0 | 11.7 | 4.3 | 2.1 | 6.5 | 14.9 | 3.9 |
| Channel 2, Tone 1 | -28.4 | 1.1 | 13.2 | 8.9 | 10.0 | 14.8 | 20.8 | 7.7 |
| Channel 2, Tone 3 | -18.9 | 8.8 | 18.3 | 11.7 | 11.7 | 16.0 | 21.6 | 8.2 |
| Channel 2, Tone 6 | -11.9 | 12.1 | 19.8 | 12.5 | 12.3 | 16.5 | 21.9 | 8.3 |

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
| clean | 196 Hz, 10 mV | Volume 35, Bass 50, Treble 50, Cut 30, Master 100 | -45.1 dB |
| loud | 110 Hz, 0.15 V | Volume 60, Bass 30, Treble 60, Cut 0, Master 60 | -57.9 dB |
| pentode | 196 Hz, 10 mV | Channel 2, Volume 2 40, Tone 4, Cut 30, Master 100 | -41.8 dB |
| drive | 110 Hz, 0.2 V | Channel 2, Volume 2 80, Tone 6, Cut 0, Master 100, Half Power | -32.9 dB |

| Check | Limit | Measured |
|---|---|---|
| Power at 1 kHz, below 12 % distortion | 28 to 46 W, with Half Power 13 to 24 W | 36.3 W, with Half Power 13.5 W |
| Power at most | below 75 W, with Half Power 40 W | 39.8 W, with Half Power 21.9 W |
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
5. Matchless, the C-30 series, with the tubes and controls of the DC-30: https://www.matchlessamplifiers.com/amplifiers-and-cabinets/c-30
