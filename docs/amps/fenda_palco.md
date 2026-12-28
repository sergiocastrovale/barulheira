# Fenda Palco

<img src="images/fenda_palco.webp" alt="Fenda Palco" width="720">

Guitar amp after the Fender Dual Showman of the 1960s, 85 watts. Origins are explained in the [index](../README.md).

## How to use it

The power of [Fenda Dupla](fenda_dupla.md) without its springs, as a head for a large closed cabinet. One tube less between guitar and speaker makes it drier, firmer and quieter at the same Volume. It stays clean for longer.

- **Place:** after all pedals, or before delay and reverb if you want them behind the amp.
- **Volume:** clean up to about 60 %. Above that hard notes begin to growl, and at 100 % soft ones do too. There is no master. Use the Level below the amp for loudness.
- **Middle:** turn it up. With this cabinet the typical Fender dip in the middle sounds hollow.
- **Bright:** more treble at low Volume. At 100 % it does nothing.
- **Speed, Intensity:** the tremolo, for the Vibrato channel only. Intensity at 0 % turns it off.
- **Inputs:** click a jack to move the cable there. **Vibrato** has Middle and the tremolo. **Normal** has its own three knobs and Bright, more middle, and is louder. Jack 1 is the loud one of each. Jack 2 takes half, for a cleaner sound.
- **Two of them:** a stereo track goes left into the first amp and right into the second one.

| To get | Input | Volume | Treble / Middle / Bass | Bright | Speed / Intensity | Factory preset |
|---|---|---|---|---|---|---|
| Biting clean, left amp of a pair | Vibrato 1 | 75 % | 55 / 90 / 45 % | on | off | Arctic Mantra |
| Fuller, right amp of the pair | Vibrato 1 | 75 % | 50 / 100 / 50 % | off | off | Arctic Mantra |
| Slow tremolo | Vibrato 1 | 60 % | 55 / 80 / 50 % | off | 35 / 50 % | |
| Round and warm | Normal 1 | 55 % | 45 / none / 45 % | off | none | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Fender, Dual Showman-Amp |
| Circuit we follow | Factory schematic "Showman-Amp AA763" with the mark "A-FD" [1]. It is for the Showman and the Dual Showman. Where they differ we use the values of the Dual |
| Years | 1963 to 1967 [2] |
| Tubes | two 7025 and one 12AX7 (all ECC83), one 12AT7 (ECC81), four 6L6GC. Silicon diodes as rectifier |
| Looks | Drawn after photos of an amp of 1967 [2] and of one of 1966 [3] |
| Cabinet it is meant for | A closed one with two 15-inch JBL D130F [2]. We found no data sheet of that speaker, so here it gets the [closed 1x15](../cabs/b15_1x15.md) with one Jensen. The sound of the real one will differ |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 85 W | [2] [3] |
| Voltages at the power tubes, screens, phase inverter, preamp | 450, 445, 440, 400 V, ±20 % | [1] |
| Bias | -52 V | [1] |
| Preamp | 280 V at the anodes, 2.0 V at the cathodes | [1] |
| Phase inverter | 240 and 220 V, 95 V at the cathodes, 93 V below | [1] |
| Output transformer | 125A29A for the Dual Showman, 125A30A for the Showman | [1] |

## 3. Circuit

All values: schematic [1], unless noted. The drawing has no part numbers. Only what differs from [Fenda Dupla](fenda_dupla.md) is listed.

| Part | Fenda Dupla | Fenda Palco | In our model |
|---|---|---|---|
| Channels | only Vibrato | both, with all their knobs, switches and jacks | yes |
| Jacks | first one | 68 kΩ each, 1 MΩ to ground. Jack 1: 34 kΩ. Jack 2: a divider by two | yes |
| Middle of the Normal channel | left out | 6.8 kΩ, no knob | yes |
| Reverb and the tube behind it | yes | none | yes |
| From the second tubes to the phase inverter | 20 nF, 3.3 MΩ, a third tube | 0.1 µF (Vibrato) or 47 nF (Normal), 220 kΩ each, 500 pF | yes |
| Tube that lights the lamp of the tremolo | 100 kΩ under it | 56 kΩ | yes |
| Intensity | behind the third tube | right behind the second tube of the Vibrato channel | yes |
| Feedback, phase inverter, power tubes, output transformer, supply | | the same | yes |

- **Only 500 pF lead into the phase inverter,** half as much as in the Twin Reverb. That takes away the lowest notes before the power tubes.
- **The second tubes of both channels share a cathode resistor** of 820 Ω with 25 µF, so what one does moves the other a little. How we calculate it is in [Fenda Luxo](fenda_luxo.md).
- **The Showman with one speaker** has 47 instead of 100 Ω at the feedback, and another output transformer. It is not in the model.

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Volume, for each channel | 1 MΩ audio | 45 % | 15 % at half | schematic; the taper is ours |
| Treble, for each channel | 250 kΩ audio | 60 % | 15 % at half | schematic; the taper is ours |
| Middle | 10 kΩ audio | 50 % | 15 % at half | schematic; the taper is ours |
| Bass, for each channel | 250 kΩ audio | 40 % | 15 % at half | schematic; the taper is ours |
| Speed | 3 MΩ reverse audio | 45 % | 3.7 to 11.1 Hz | schematic; the taper is ours |
| Intensity | 50 kΩ reverse audio | 0 % | how much of the signal the light dependent resistor can take away | schematic; the taper is ours |
| Bright, for each channel | switch, 120 pF | off | | schematic |
| Input | four jacks | Vibrato 1 | one at a time | schematic |
| Power | the red jewel | on | takes the amp and its cabinet out. The real switch is on the back | ours |

Defaults are ours.

The front follows the photos [2] [3]: black panel with white frames around both channels, their order of jacks, switches and knobs, the white marks above the knobs, silver cloth and the name on it. The names are our own, in free fonts. The numbers from 1 to 10 are on the knobs and turn with them: the one at the white mark counts. The panel is higher than on the real amp, so that the knobs are large enough for a mouse, and only a strip of the cloth is shown. Handle and metal corners are left out.

Level in dB for very quiet notes, through the closed 1x15 with its microphone as preset. Vibrato channel, jack 1, every knob at 50 %, Intensity at 0 %, Bright off:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| As above | -43.2 | -11.1 | -13.8 | -25.7 | -24.6 | -13.7 | -18.0 | -30.1 |
| Volume 25 / 100 % | -53.8 / -26.8 | -21.6 / 5.4 | -24.4 / 2.6 | -36.3 / -9.2 | -35.2 / -8.2 | -24.2 / 2.8 | -28.4 / -1.4 | -39.9 / -12.9 |
| Treble 0 / 100 % | -42.9 / -44.8 | -10.7 / -13.1 | -13.1 / -17.5 | -23.7 / -24.0 | -23.0 / -10.1 | -21.4 / 1.4 | -32.0 / -2.9 | -46.9 / -14.8 |
| Middle 0 / 100 % | -43.6 / -41.3 | -11.5 / -9.0 | -14.3 / -11.1 | -26.8 / -20.3 | -28.4 / -15.5 | -15.3 / -7.8 | -19.2 / -13.6 | -31.2 / -26.2 |
| Bass 0 / 100 % | -65.9 / -36.0 | -32.1 / -7.0 | -30.2 / -12.6 | -33.0 / -26.1 | -22.7 / -25.9 | -12.6 / -13.9 | -17.7 / -18.0 | -30.1 / -30.2 |
| Bright | -43.2 | -11.1 | -13.8 | -25.5 | -23.7 | -10.9 | -11.9 | -20.5 |
| Jack 2 | -49.2 | -17.1 | -19.9 | -31.7 | -30.6 | -19.7 | -24.0 | -36.2 |
| Normal channel instead | -37.3 | -5.7 | -8.2 | -18.3 | -14.1 | -5.8 | -11.6 | -24.9 |

## 5. How our code models it

| File | Role |
|---|---|
| `amps/fenda_palco/FendaPalcoCircuit.*` | The circuit |
| `amps/shared/FenderPreamp.*` | Its first tubes and tone controls, which the other Fendas have too |
| `amps/shared/Tremolo.*` | The tremolo, see the [index](README.md) |
| `amps/fenda_palco/FendaPalco.cpp` | Knobs, jacks, layout |
| `render/amps/fenda_palco.json` | The front |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h` | As for [Marechal 800-2203](marechal_800_2203.md) |

- The amp is cut in front of every tube but the first. Every part includes the grid of the next tube.
- 192 kHz inside, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| ECC83, ECC81, 6L6GC | As in [Fenda Dupla](fenda_dupla.md) | others, manuals |
| Output transformer | 2000 Ω, 2.5 H, leakage 1.31 mH, wire 22.8 Ω and 0.410 Ω | manual: Hammond 1750W, sold as a replacement for the 125A29A [4]. The original may differ |
| Its capacitance | 2 nF | ours, an estimate |
| Mains transformer and diodes | 100 Ω | ours, an estimate |
| Choke | 4 H, 100 Ω | ours, usual for this part |

At rest the model has 450, 448, 439 and 414 V at the four supplies and 22 mA in each power tube. In SPICE the same circuit has 278 and 285 V at the anodes of the preamp with 2.0 and 2.1 V at the cathodes, and 241 and 231 V at those of the phase inverter with 101 V at the cathodes. All of it is within 7 % of the drawing, which allows 20 %.

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "FendaPalco", "FendaPalco circuit", "FendaPalco cost" and "Tremolos". References from `tests/spice/fenda_palco.py`, where ngspice solves the whole amp at once with both channels, the shared cathode resistor and real windings, without tremolo, plucked notes.

| Case | Note, peak voltage | Input | Volume / Treble / Middle / Bass | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| clean | 196 Hz, 50 mV | Vibrato 1 | 40 / 60 / 50 / 40 | -38.1 dB | -37 |
| loud | 110 Hz, 0.2 V | Vibrato 1 | 60 / 50 / 70 / 30 | -34.1 dB | -33 |
| bright | 440 Hz, 20 mV | Vibrato 2 | 50 / 100 / 0 / 0, Bright on | -35.0 dB | -34 |
| normal | 146.8 Hz, 0.2 V | Normal 1 | 55 / 70 / none / 40, Bright on | -41.7 dB | -40.5 |
| full | 82.4 Hz, 0.5 V | Vibrato 1 | everything at 100 in both channels, Bright on | -32.0 dB | -31 |

| Check | Limit | Measured |
|---|---|---|
| Power into a resistor at 1 kHz, below 12 % distortion | 85 to 120 W | 96 W |
| Power at most | below 150 W | 104 W |
| At rest | the four supplies within 3 %, 22 mA per tube | passes |
| Calm without a signal | with every cabinet, six settings | passes |
| Unwanted sound, Volume 70 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz | -98 / -78 / -60 dB | -108 / -88 / -69 dB |
| Speed of the tremolo | 3.7 and 11.1 Hz within 15 % | 3.7 and 11.1 Hz |
| Moving the cable, Bright | -60 dB | passes |
| Every knob does what its name says | 2 dB | passes |
| CPU, stereo at 48 kHz, one amp with its cabinet | 25 % of one core | 8 % on Linux with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- Nobody has compared it with a real Dual Showman, and nobody has judged it by ear yet.
- **The speaker is the weakest part.** We found no data sheet of the JBL D130F, so it is another one, and there is only one of it. [2x12 Open Oxford](../cabs/oxford_2x12.md) has more treble.
- The output transformer has the values of its replacement, not of the original.
- The tremolo's lamp and light dependent resistor have no data sheet. Their values are estimates, so the shape of the tremolo may differ.
- The amp of 1966 in the photos has replaced transformers and capacitors, and Fender changed the circuit over the years. We follow the drawing.
- The amp hums a little in reality, and this one does not.

## 8. Sources

1. Fender, schematic of the Showman AA763: https://schematicheaven.net/fenderamps/showman_aa763_schem.pdf
2. Hendrix Guitars, photos and data of a Dual Showman of 1967 with two JBL D130F: https://hendrixguitars.com/Am241.htm
3. Carter Vintage Guitars, photos of a Dual Showman of 1966: https://cartervintage.com/shop/fender-dual-showman-head-ab763-1966-black/2y9LWGlWKtiTxispv2PloF5FeN9
4. Hammond 1750W, data sheet: https://www.hammfg.com/files/parts/pdf/1750W.pdf
