# Prateado 1484

<img src="images/prateado_1484.webp" alt="Prateado 1484" width="720">

Head with two channels after the Silvertone 1484 "Twin Twelve" of the 1960s, which Sears sold by mail. Springs, tremolo, two 6L6GC. Origins are explained in the [index](../README.md).

## How to use it

A cheap amp whose faults became its sound: it is clean only when it is quiet, and gets rough and woolly early.

- **Place:** after all pedals. Fuzz in front of it works well.
- **Channel 1:** has a feedback resistor around its first tube, so it is quieter and tighter.
- **Channel 2:** louder, and the only one with **Reverb** and tremolo.
- **Reverb:** one long spring between two ceramic discs. It rattles more than it blooms. Little is enough.
- **Strength** and **Speed:** the tremolo. Slow is deep, fast is shallow, as on the real one.
- **Input:** click a jack to move the cable to that channel.

| To get | Channel | Volume | Bass / Treble | Reverb | Strength / Speed | Factory preset |
|---|---|---|---|---|---|---|
| Garage rhythm | 2 | 60 % | 35 / 65 % | 0 % | 0 / 50 % | |
| Surf with tremolo | 2 | 30 % | 45 / 60 % | 30 % | 60 / 50 % | |
| Clean | 1 | 25 % | 50 / 60 % | none | none | |
| Rough lead | 1 | 90 % | 25 / 75 % | none | none | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Silvertone 1484 "Twin Twelve", chassis 185.11040, made for Sears, Roebuck and Co. [1] [2] |
| Years | The amps on our photos are from 1965 and 1966 [3] [4] |
| Tubes | four 12AX7 (ECC83), two 6CG7, two 6L6GC. Silicon diodes as rectifier |
| Looks | Drawn after photos of three amps [3] [4] [5] |
| Cabinet it is meant for | Its own, with two 12 inch Jensen [3] [4]. We have no recording of it, so it gets the [2x12 Oxford](../cabs/oxford_2x12.md) |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | sold as 60 W peak. Measured by a repairer: 29 W just before it clips | [5] [7] |
| Voltages at the power tubes' anodes and screens | 480, 340 V | [1] |
| Voltages behind the filters, measured on one amp | 308, 200, 159 V | [8] |
| Bias, measured on another amp | -34.5 V, 30 to 37 mA | [7] |
| Output transformer | 45:1, measured between the whole primary and the tap in use | [6] |
| Springs, tremolo cell 306-2H | no data | |

## 3. Circuit

All values: schematic [1], compared with the parts list [2].

| Part | Values | In our model |
|---|---|---|
| First tubes | 68 kΩ, 1 MΩ to ground, 220 kΩ, and 1.5 kΩ with 25 µF for both channels together | yes |
| Feedback of channel 1 | 1 MΩ from behind its first tube back to the grid | yes |
| Tone controls | 100 kΩ, 1.5 and 20 nF at Bass, 680 pF and 10 nF at Treble | yes |
| Second tubes | 4.7 kΩ without a capacitor, 68 kΩ each to a common point with 220 kΩ | yes |
| Springs | Reverb, a tube, a 6CG7 with both halves in parallel, the spring, a tube, 560 kΩ to the common point | yes |
| Tremolo | a slow oscillator, a lamp and a cell from the signal of channel 2 to ground | yes |
| Third tube and phase inverter | 6CG7: 100 kΩ, 1.5 kΩ; 68 kΩ above and below | yes |
| Power tubes | 20 nF, 330 kΩ, no resistors at the grids | yes |
| Supply | two capacitors one on the other, choke, 20 µF, 68 kΩ, 10 µF, 68 kΩ, 5 µF | yes |
| Feedback from the speaker | none | yes |
| Footswitch, standby, ground switch | | no |

- **No feedback around the power tubes,** so the speaker is free to ring, and distortion comes in gradually.
- **Screens at 340 V, anodes at 480 V.** That keeps the power low for two 6L6GC.
- **The drawing and the parts list differ** in three parts of the tremolo and mixer. We follow the drawing, because an owner who opened his amp found its values: 330 kΩ, 68 kΩ and no R57 [8].

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Volume, Bass, for each channel | 1 MΩ linear | 40 % | linear | parts list |
| Treble, for each channel | 1 MΩ audio | 60 % | 15 % at half | parts list; the taper is ours |
| Reverb | 1 MΩ linear | 20 % | linear | parts list |
| Strength, Speed | linear | 0, 50 % | linear | parts list |
| Input | jacks | Channel 2 | one channel at a time | schematic |
| Power | the switch and the lamp | on | takes the amp and its cabinet out | ours |

Defaults are ours.

The front follows the photos [3] [4] [5]: silver panels above, a black one with the jacks below. The names are our own, in free fonts.

Level in dB for very quiet notes, through the 2x12 Oxford with its microphone as preset, without reverb and tremolo. Channel 2, every knob at 50 %:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| As above | -18.9 | -12.1 | -7.3 | -5.5 | -4.8 | 0.8 | -1.1 | -6.1 |
| Volume 25 / 100 % | -24.9 / -12.9 | -18.1 / -6.1 | -13.3 / -1.3 | -11.5 / 0.5 | -10.8 / 1.2 | -5.2 / 6.9 | -6.8 / 5.5 | -11.4 / 1.7 |
| Bass 0 / 100 % | -26.0 / -11.4 | -14.3 / -5.9 | -7.6 / -4.1 | -5.5 / -4.2 | -4.8 / -4.3 | 0.8 / 0.9 | -1.0 / -1.0 | -6.1 / -6.1 |
| Treble 0 / 100 % | -18.2 / -17.7 | -11.5 / -9.9 | -8.7 / -3.9 | -11.0 / -0.0 | -15.5 / 2.4 | -15.7 / 9.2 | -23.4 / 8.4 | -34.3 / 3.9 |

Channel 1, every knob at 50 %:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| As above | -22.3 | -15.7 | -10.6 | -8.1 | -6.3 | 0.2 | -1.1 | -5.6 |
| Volume 25 / 100 % | -28.3 / -16.3 | -21.7 / -9.7 | -16.6 / -4.6 | -14.1 / -2.0 | -12.3 / -0.2 | -5.7 / 6.4 | -6.8 / 5.5 | -10.9 / 2.1 |
| Bass 0 / 100 % | -29.8 / -12.7 | -18.4 / -6.6 | -11.2 / -4.5 | -8.1 / -4.4 | -6.1 / -4.4 | 0.4 / 0.9 | -1.1 / -0.9 | -5.6 / -5.6 |
| Treble 0 / 100 % | -21.6 / -20.8 | -15.3 / -13.3 | -12.4 / -7.1 | -14.0 / -2.2 | -17.4 / 1.7 | -16.4 / 9.7 | -23.6 / 9.5 | -34.0 / 5.6 |

## 5. How our code models it

| File | Role |
|---|---|
| `amps/prateado_1484/Prateado1484Circuit.*` | The circuit |
| `amps/prateado_1484/Prateado1484.cpp` | Knobs, jacks, layout |
| `render/amps/prateado_1484.json` | The front |
| `core/dsp/Springs.h`, `amps/shared/Tremolo.h` | Spring and lamp, with numbers of its own |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h` | As for [Marechal 800-2203](marechal_800_2203.md) |

- The amp is cut in front of the second tubes, the third one and the power tubes.
- 192 kHz inside, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| 6CG7 | fitted to its curves | data sheet |
| ECC83, 6L6GC | As in [Fenda Dupla](fenda_dupla.md) | data sheets |
| Output transformer | 8100 Ω, from the measured 45:1 [6]. Wire 170 Ω | measured, schematic |
| Its inductances | 25 H, leakage 6.8 mH | ours, scaled from a Hammond 1750K. An estimate |
| Bias | -36 V | ours, for the measured current [7] |
| Spring | 37 ms one way, 2.2 s until it is gone | ours, an estimate |
| Tremolo cell | 72 kΩ to 2.8 MΩ, 226 kΩ without tremolo | ours, an estimate |

At rest the model has 480.0, 339.9, 231.6 and 159.4 V at the four supplies, and 30.7 mA in each power tube. The drawing has 480 and 340 V.

| Tube, V at the anode and cathode | Drawing | SPICE |
|---|---|---|
| V1 | 100 | 98.6 |
| V2 | 93 | 102 |
| V3, first half | 100, 4 | 101, 3.65 |
| V3, second half | 225, 125 | 221, 123 |
| V4, behind the spring | 55, 0.8 | 64, 0.94 |
| V4, in front of it | 160 | 119 |
| V5 | 215, 8.2 | 217, 7.8 |

The largest difference, 160 to 119 V, is in the tube that drives the spring. Its resistors are the same in the drawing and in the parts list, so we follow them.

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "Prateado1484", "Prateado1484 circuit" and "Prateado1484 cost". References from `tests/spice/prateado_1484.py`, where ngspice solves the whole amp at once with both channels and real windings, without spring and tremolo, plucked notes.

| Case | Note, peak voltage | Channel | Volume / Bass / Treble | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| one | 196 Hz, 0.1 V | 1 | 40 / 50 / 50 | -41.2 dB | -39 |
| two | 146.8 Hz, 0.1 V | 2 | 50 / 40 / 70 | -52.0 dB | -50 |
| crunch | 110 Hz, 0.2 V | 1 | 80 / 30 / 80 | -47.5 dB | -45.5 |
| full | 82.4 Hz, 0.3 V | 2 | everything at 100 | -47.9 dB | -46 |

The oscillator of the tremolo makes 4.6, 5.85 and 11.7 waves per second with Speed at 0, 50 and 100 %. In SPICE it is 4.6, 5.84 and 11.66.

| Check | Limit | Measured |
|---|---|---|
| Power into a resistor at 1 kHz, below 12 % distortion | 28 to 45 W | 37 W |
| Power at most | below 65 W | 53 W |
| At rest | the four supplies within 3 %, 30.7 mA per tube | passes |
| Calm without a signal | with every cabinet, five settings | passes |
| Unwanted sound, channel 2, everything at 100 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz | -81 / -60 / -50 dB | -84 / -65 / -62 dB |
| Every switch is quiet itself | -60 dB | passes |
| Every knob does what its name says | 2 dB | passes |
| CPU, stereo at 48 kHz, one amp with its cabinet | 25 % of one core | 10.1 % on Linux with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- Nobody has compared it with a real 1484, and nobody has judged it by ear yet.
- **Spring and tremolo cell are estimates.** Nobody has published data for either. The time, tone and strength of the reverb, and how deep the tremolo goes, may differ.
- The speakers are not the right ones. The real ones are two Jensen of 12 inches.
- The drawing gives 330 kΩ where the parts list has 220 kΩ, see section 3.
- The amp hums a little in reality, and this one does not.
- The inductances of the output transformer are estimates, scaled from another one. Only its ratio was measured, by one person on a forum.
- The bias is ours, chosen for the current that a repairer measured in one amp [7]. The drawing does not give it.
- **It gives 37 W, a repairer measured 29 W** just before his clips. Ours is measured with up to 12 % distortion, so the two numbers are not quite the same thing.

## 8. Sources

1. Sears, schematic of the Silvertone 1484: https://schematicheaven.net/bargainbin/silvertone1484.pdf
2. Sears, owner's manual with schematic and parts list, chassis 185.11040, a reproduction: https://www.silvertoneworld.net/schematics/Sears_Silvertone_1484_Twin_Twelve_REPRODUCTION_Manual.pdf
3. Cream City Music, photos of an amp of 1966: https://www.creamcitymusic.com/vintage-silvertone-1484-35w-2x12-tube-piggyback-amp-1966
4. Cream City Music, photos of an amp of 1965: https://www.creamcitymusic.com/vintage-1965-silvertone-model-1484-twin-twelve-30w-2x12-piggyback-amp-serviced
5. Chicago Music Exchange, photos of a 1484: https://www.chicagomusicexchange.com/products/silvertone-model-1484-twin-twelve-60-watt-2x12-piggyback-1226495
6. Music Electronics Forum, its output transformer measured: https://music-electronics-forum.com/forum/amplification/guitar-amps/maintenance-troubleshooting-repair/43421-silvertone-1484-output-transformer-troubleshooting?p=634753
7. The Amp Garage, a repair with power, bias and the spring described: https://ampgarage.com/forum/viewtopic.php?p=474461
8. Music Electronics Forum, its tremolo with voltages and the parts found inside: https://music-electronics-forum.com/forum/amplification/guitar-amps/maintenance-troubleshooting-repair/914069-silvertone-1484-tremolo-help
