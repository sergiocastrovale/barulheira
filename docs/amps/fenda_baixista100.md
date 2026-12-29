# Fenda Baixista 100

<img src="images/fenda_baixista100.webp" alt="Fenda Baixista 100" width="720">

Bass and guitar amp after the Fender Bassman 100 with silver panel of the 1970s, 100 watts. Origins are explained in the [index](../README.md).

## How to use it

A loud, firm and clean head. It has nothing in common with the tweed [Fenda Baixista](fenda_baixista.md) but the name. Bass players use the Bass channel, and guitarists the Normal channel, as a clean base for pedals.

- **Place:** after all pedals, or before delay and reverb if you want them behind the amp.
- **Volume and Master Volume:** all of the distortion comes from the power tubes. So Master down with Volume up stays nearly clean, and Master up is what makes it growl.
- **Bass Instrument:** Volume, Treble and Bass at the left. It has fewer lows below 100 Hz and more middle than the other channel. **Deep** takes out more of the middle and treble.
- **Normal:** has a Middle knob and **Bright**, which adds treble at low Volume.
- **Middle:** turn it up. Without it the sound is hollow.
- **Inputs:** click a jack to move the cable there. Jack 1 is the loud one. Jack 2 takes half, for a cleaner sound.

| To get | Input | Volume | Treble / Middle / Bass | Switch | Master | Factory preset |
|---|---|---|---|---|---|---|
| Clean base for fuzz and overdrive | Normal 1 | 45 % | 60 / 70 / 40 % | Bright off | 80 % | |
| Guitar at the edge | Normal 1 | 70 % | 55 / 100 / 30 % | Bright on | 100 % | |
| Round bass | Bass 1 | 50 % | 45 / none / 50 % | Deep off | 70 % | |
| Growling bass with a pick | Bass 1 | 75 % | 70 / none / 40 % | Deep off | 100 % | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Fender, Bassman 100, drawing 010303 revision F of CBS Musical Instruments [1] |
| Years | 1970s. The amp on our photos is from 1972 [4] |
| Tubes | two 7025 (ECC83), one 12AT7 (ECC81), four 6L6GC. Silicon diodes as rectifier |
| Looks | Drawn after photos of an amp of 1972 [4] and of two others [5] [6] |
| Cabinet it is meant for | One with four speakers, together 4 Ω [1]. Here it gets the [4x12 G12M](../cabs/g12m_4x12.md), which has other speakers. For bass try the [closed 1x15](../cabs/b15_1x15.md) |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 100 W "R.M.S." into 4 Ω | [1] |
| Voltages at the power tubes, phase inverter, preamp | 447, 430, 375 V | [1] |
| Bias | -57 V | [1] |
| Preamp | 240 V at the anodes, 1.9 V at the cathodes | [1] |
| Phase inverter | 315 V at both anodes, 170 V at the cathodes | [1] |
| Signal with 16 mV at 100 Hz, every knob at its highest | 0.85 V after the first tube, 0.12 V behind Volume, 6.0 V after the second tube, 2.8 V in front of Master, 8.3 V at 4 Ω | [1] |
| Output transformer | 021667, no data | [1] |

## 3. Circuit

All values: schematic [1]. The drawing numbers only the tubes.

| Part | Bass channel | Normal channel | In our model |
|---|---|---|---|
| Jacks | 68 kΩ each, 1 MΩ to ground. Jack 1: 34 kΩ. Jack 2: a divider by two | the same | yes |
| First tube | 100 kΩ, 1.5 kΩ with 5 µF | 100 kΩ, 1.5 kΩ with 25 µF | yes |
| Tone controls | 500 pF, 0.1 µF, 47 nF, 100 kΩ | 250 pF, 0.1 µF, 47 nF, 100 kΩ | yes |
| Middle | 8.2 kΩ, no knob | pot | yes |
| To Volume | 4.7 nF | 47 nF | yes |
| Switch | Deep: 47 nF to ground from the 100 kΩ | Bright: 120 pF across Volume | yes |
| Second tube | 100 kΩ, and 820 Ω with 5 µF for both together | | yes |

| Part | Values | In our model |
|---|---|---|
| Mixer and Master | 220 kΩ from each channel, 22 nF, pot, 10 nF | yes |
| Phase inverter | 47 kΩ each, 470 Ω, 33 kΩ, 100 Ω, 330 kΩ to each grid | yes |
| Feedback | 820 Ω from the speaker to the 100 Ω | yes |
| Power tubes | 0.1 µF, 68 kΩ with a balance pot of 10 kΩ, 2 nF to ground, 1.5 kΩ and 470 Ω for each tube | yes, the pot in the middle |
| From the foot of the phase inverter to the upper power tubes | 10 nF and 220 kΩ | yes |
| Supply | 50 µF, choke, 20 µF, 2.2 kΩ, 20 µF, 10 kΩ, 20 µF | yes |
| Standby, ground switch, voltage selector | | no |

- **The Bass channel cuts the lowest notes.** Its 4.7 nF in front of Volume are ten times smaller than the 47 nF of the Normal channel. That keeps the power tubes from choking on them.
- **Both second tubes share a cathode resistor,** so what one does moves the other a little.

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Volume, for each channel | 1 MΩ audio | 45 % | 15 % at half | schematic; the taper is ours |
| Treble, for each channel | 250 kΩ audio | 60 % | 15 % at half | schematic; the taper is ours |
| Middle | 10 kΩ audio | 50 % | 15 % at half | schematic; the taper is ours |
| Bass, for each channel | 250 kΩ audio | 40 % | 15 % at half | schematic; the taper is ours |
| Master Volume | 1 MΩ audio | 80 % | 15 % at half | schematic; the taper is ours |
| Deep, Bright | switches | off | | schematic |
| Input | four jacks | Normal 1 | one at a time | schematic |
| Power | the red jewel | on | takes the amp and its cabinet out. The real switch is on the back | ours |

Defaults are ours.

The front follows the photos [4] [5] [6]: silver panel with blue frames, the Bass channel at the left, black knobs with numbers around the skirt, silver cloth and metal corners. The names are our own, in free fonts. The panel is higher than on the real amp, so that the knobs are large enough for a mouse, and only a strip of the cloth is shown.

Level in dB for very quiet notes, through the 4x12 G12M with its microphone as preset. Jack 1, every knob at 50 %, both switches off. Normal channel:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| As above | -63.2 | -32.6 | -28.7 | -41.5 | -49.1 | -43.2 | -34.1 | -51.1 |
| Volume 25 / 100 % | -73.8 / -46.8 | -43.2 / -16.2 | -39.3 / -12.3 | -52.1 / -25.1 | -59.6 / -32.7 | -53.7 / -26.7 | -44.1 / -17.2 | -59.8 / -32.8 |
| Treble 0 / 100 % | -62.9 / -64.8 | -32.2 / -34.7 | -28.0 / -32.4 | -39.5 / -39.8 | -47.4 / -34.5 | -50.9 / -28.1 | -48.1 / -19.0 | -67.8 / -35.8 |
| Middle 0 / 100 % | -63.6 / -61.3 | -33.0 / -30.5 | -29.2 / -25.9 | -42.5 / -36.1 | -52.9 / -40.0 | -44.9 / -37.3 | -35.3 / -29.7 | -52.2 / -47.1 |
| Bass 0 / 100 % | -85.7 / -56.0 | -53.6 / -28.6 | -45.1 / -27.4 | -48.8 / -41.9 | -47.1 / -50.3 | -42.1 / -43.4 | -33.8 / -34.1 | -51.0 / -51.1 |
| Bright | -63.2 | -32.6 | -28.7 | -41.3 | -48.2 | -40.5 | -28.2 | -41.3 |
| Jack 2 | -69.2 | -38.6 | -34.7 | -47.5 | -55.1 | -49.3 | -40.1 | -57.1 |

Bass channel:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| As above | -65.8 | -32.5 | -27.0 | -36.5 | -38.6 | -35.8 | -29.3 | -47.4 |
| Treble 0 / 100 % | -65.6 / -66.9 | -32.1 / -34.1 | -26.4 / -28.1 | -36.2 / -31.2 | -41.1 / -28.5 | -41.1 / -24.1 | -35.8 / -17.0 | -54.3 / -34.9 |
| Bass 0 / 100 % | -76.2 / -60.4 | -41.5 / -30.2 | -33.0 / -27.3 | -38.2 / -37.6 | -38.5 / -39.0 | -35.6 / -35.8 | -29.2 / -29.3 | -47.4 / -47.4 |
| Deep | -68.2 | -36.2 | -33.0 | -44.9 | -44.8 | -40.5 | -33.6 | -51.6 |

## 5. How our code models it

| File | Role |
|---|---|
| `amps/fenda_baixista100/FendaBaixista100Circuit.*` | The circuit |
| `amps/fenda_baixista100/FendaBaixista100.cpp` | Knobs, jacks, layout |
| `render/amps/fenda_baixista100.json` | The front |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h` | As for [Marechal 800-2203](marechal_800_2203.md) |

- The amp is cut in front of the second tubes, the phase inverter and the power tubes. Every part includes the grid of the next tube.
- 192 kHz inside, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| ECC83, ECC81, 6L6GC | As in [Fenda Dupla](fenda_dupla.md) | others, manuals |
| Output transformer | 2000 Ω, 2.5 H, leakage 1.31 mH, wire 22.8 Ω and 0.410 Ω | manual: Hammond 1750W, sold as a replacement for this amp [2] [3]. The original may differ |
| Its capacitance | 2 nF | ours, an estimate |
| Mains transformer and diodes | 100 Ω | ours, an estimate |
| Choke | 4 H, 100 Ω | ours, usual for this part |

At rest the model has 447, 446, 425 and 378 V at the four supplies and 12 mA in each power tube. The drawing has 447, 430 and 375 V.

The signal levels of the drawing are a second test, with 16 mV at 100 Hz and every knob at its highest, in SPICE:

| Place | Drawing | Our circuit |
|---|---|---|
| After the first tube | 0.85 V | 0.88 V |
| Behind Volume | 0.12 V | 0.144 V |
| After the second tube | 6.0 V | 8.1 V |
| In front of Master | 2.8 V | 3.15 V |
| At 4 Ω | 8.3 V | 8.78 V |

The largest difference, 2.6 dB, is after the second tube. In front of Master and at the speaker it is 1.0 and 0.5 dB.

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "FendaBaixista100", "FendaBaixista100 circuit" and "FendaBaixista100 cost". References from `tests/spice/fenda_baixista100.py`, where ngspice solves the whole amp at once with both channels, the shared cathode resistor and real windings, plucked notes.

| Case | Note, peak voltage | Input | Volume / Treble / Middle / Bass, Master | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| bass | 41.2 Hz, 0.2 V | Bass 1 | 50 / 50 / none / 50, 60 | -53.4 dB | -52 |
| deep | 82.4 Hz, 0.1 V | Bass 1 | 60 / 70 / none / 30, 80, Deep on | -52.8 dB | -51.5 |
| normal | 146.8 Hz, 0.1 V | Normal 1 | 50 / 60 / 50 / 40, 60 | -52.9 dB | -51.5 |
| bright | 440 Hz, 20 mV | Normal 1 | 40 / 100 / 0 / 0, 100, Bright on | -41.0 dB | -40 |
| full | 82.4 Hz, 0.3 V | Normal 1 | everything at 100, Bright on | -35.0 dB | -34 |

| Check | Limit | Measured |
|---|---|---|
| Power into a resistor at 1 kHz, below 12 % distortion | 80 to 115 W | 91 W |
| Power at most | below 150 W | 102 W |
| At rest | the four supplies within 3 %, 12 mA per tube | passes |
| Calm without a signal | with every cabinet, six settings | passes |
| Unwanted sound, Volume 90 %, Master 100 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz | -115 / -83 / -53 dB | -132 / -99 / -64 dB |
| Moving the cable, Bright, Deep | -60 dB | passes |
| Every knob does what its name says | 2 dB | passes |
| CPU, stereo at 48 kHz, one amp with its cabinet | 25 % of one core | 8.3 % on Linux with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- Nobody has compared it with a real Bassman 100, and nobody has judged it by ear yet.
- **The speaker is not the right one.** We have no recordings of Fender's cabinet for this amp.
- The output transformer has the values of its replacement, not of the original.
- The current in the power tubes follows from the printed bias and our model of the tube. The drawing does not give it.
- The drawing has no date, and we did not find out which years used revision F.
- The amp hums a little in reality, and this one does not.

## 8. Sources

1. CBS Musical Instruments, schematic "Bassman 100 Watts R.M.S. Amp", 010303 F: https://schematicheaven.net/fenderamps/bassman_100_schem.pdf
2. Hammond, replacement transformers for the Bassman 100: https://www.hammfg.com/electronics/transformers/guitar/bassman-100
3. Hammond 1750W, data sheet: https://www.hammfg.com/files/parts/pdf/1750W.pdf
4. Watchtower Guitars, photos of a Bassman 100 of 1972: https://watchtowerguitars.com/products/bassman-100-head
5. Found Sound, photos of a Bassman 100: https://foundsound.com.au/products/41938
6. Elderly Instruments, photos of a Bassman 100: https://www.elderly.com/products/fender-bassman-100-130u-223732
