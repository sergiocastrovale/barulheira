# Galego 800

<img src="images/galego_800.webp" alt="Galego 800" width="720">

Bass head after the Gallien-Krueger 800RB with the boards of 1991, 300 watts and another 100: no tubes, a preamp of op amps, and one transistor that growls. Origins are explained in the [index](../README.md).

## How to use it

Fast, clear and punchy. It hardly squashes the note, and Boost adds the growl.

- **Place:** after all pedals.
- **Volume and Boost:** together they decide how hard the last stage of the preamp works. High Volume, high Boost and a low master growl. Low Boost is clean.
- **Low Cut, Mid Contour, High Boost:** fixed filters. Contour scoops the middle, for slapping.
- **Treble, High Mid, Low Mid, Bass:** each lifts and cuts. At 50 % they do nothing.
- **300 W Master:** the loudness.
- **Bi-amp:** sends the lows to the 300 W amplifier and the highs to the 100 W one, split at Crossover. Only then do **Crossover** and **100 W Master** do something: without it, ours plays the 300 W amplifier alone.

| To get | Volume / Boost | Tone | Filters | Factory preset |
|---|---|---|---|---|
| Clean and even | 40 / 30 % | all at 50 % | none | |
| Growl for rock | 80 / 90 %, master at 25 % | High Mid 60 % | none | |
| Slap | 45 / 40 % | Treble 60, Bass 60 % | Mid Contour, High Boost | |
| Grit above, firm lows below | 70 / 70 % | all at 50 % | Bi-amp, Crossover 40 % | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Gallien-Krueger, 800RB, preamp 406-0045-C of 13 August 1991, power amps 406-0044-B of 3 September 1991 [1] |
| Years | The drawings of the manual reach from 1987 to 1991 |
| Transistors | 353 op amps, one J113 field effect transistor, MJ15022 and MJ15024 types at the outputs |
| Looks | Drawn after photos of one with a grey strip across the front [2] |
| Cabinet it is meant for | Any of 4 Ω. It gets the [closed 1x15](../cabs/b15_1x15.md) |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 300 W into 4 Ω and 100 W into 8 Ω | [1] |
| Slight clipping | at 36 V rms from the 300 W amplifier, at 28 V from the 100 W one | [1] |
| Supplies of the op amps | 14.5 V up and down | [1] |
| 2 mV at 200 Hz with all knobs at 10 | 19, 107, 115, 115, 150, 93 mV, then 1.1 V at the line | [1] |
| Drain of the J113 | 6 V | [1] |
| A square wave at sixteen settings | scope pictures | [1] |
| Crossover | 100 Hz to 1 kHz | [1] [2] |

## 3. Circuit

All values: service manual [1].

| Part | Values | In our model |
|---|---|---|
| Input | 12 kΩ, 0.1 µF, 100 pF, 1 MΩ. Two zener diodes against static | yes, without the diodes |
| First op amp | 33 kΩ with 560 pF, 3.3 kΩ. -10 dB puts 4.7 kΩ across the 33 kΩ | yes |
| Low Cut | puts 0.22 µF in line with the 10 µF below that op amp | yes |
| Volume | 50 kΩ. High Boost puts 10 nF and 5.6 kΩ across it | yes |
| Mid Contour | an op amp with 12, 33, 120 and 220 kΩ, twice 4.7 nF, 560 pF | yes |
| Second op amp | 22 kΩ with 100 pF, 4.7 kΩ | yes |
| High Mid, Low Mid | 47 and 50 kΩ, twice 2.2 nF, or twice 10 nF, around an op amp each | yes |
| Bass, Treble | 22 and 50 kΩ with 0.1 µF, 50 kΩ with 2.2 nF, around one op amp | yes |
| Boost | two 12 V zener diodes, 50 kΩ, 5.6 kΩ | yes |
| Field effect transistor | J113, 4.7 kΩ and 1 kΩ above, 12 kΩ below with 10 µF and 100 Ω | yes |
| Crossover | three op amps, twice 4.7 nF with 33 kΩ, a double 50 kΩ knob | yes |
| Masters | 50 kΩ each | yes |
| Power amps | an op amp, then ten transistors and more | in SPICE each one. In the plugin a second op amp with the same gain, limits and supply |
| Send, return, balanced output, protection, fan | | no |

- **The growl** comes from the J113. It has no feedback for loud notes, so it bends them on one side first, long before the power amp clips.
- **Two power amps.** The real one has a jack for each and forbids connecting both to one speaker. Ours adds both in front of the same cabinet when Bi-amp is on. The two halves of the crossover are upside down to each other, so they would cancel where they meet. That is why ours has the speaker leads of the 100 W amplifier swapped.
- **R2 and R29 of the power amps** are 5.6 kΩ in one drawing and 47 kΩ in two others. With 5.6 kΩ the printed 0.65 V in give the printed 41 V out, so we took that.
- **The words below the masters.** On the photos [2] LOW stands below the 100 W knob and HIGH below the 300 W one. The text, the scope pictures and the drawing of the manual [1] all say the opposite, and so do we.

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Volume | 50 kΩ "A" | 50 % | 15 % at half | schematic; the exact curve is ours |
| -10 dB, Low Cut, Mid Contour, High Boost | switches | off | | schematic |
| Treble, High Mid, Low Mid, Bass | 50 kΩ "B" | 50 % | linear | schematic |
| Boost | 50 kΩ "B" | 50 % | linear | schematic |
| Crossover | twice 50 kΩ "B" | 50 % | linear | schematic |
| Bi-amp | switch | off | the lows to one amplifier, the highs to the other | schematic; one cabinet for both is ours |
| 100 W Master, 300 W Master | 50 kΩ "B" | 50 % | linear | schematic |
| Power | switch | on | takes the amp and its cabinet out | ours |

Defaults are ours. The jack for a footswitch, which turns Boost off, does nothing.

The front follows the photos [2]: black between two rack ears, a grey strip with white frames, small grey caps on black knobs, black push buttons, two green lights. The name is our own, in a free font.

Level in dB for very quiet notes, through the closed 1x15 with its microphone as preset. Every knob at 50 %, no filter:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| As above | -32.7 | -8.8 | -9.1 | -16.4 | -11.0 | -4.5 | -11.6 | -25.6 |
| Volume 25 / 100 % | -41.9 / -14.8 | -17.9 / 9.1 | -18.2 / 8.8 | -25.5 / 1.5 | -20.0 / 7.1 | -13.3 / 13.9 | -19.9 / 7.6 | -33.6 / -5.9 |
| Boost 25 / 100 % | -37.0 / -27.7 | -13.1 / -3.5 | -13.5 / -3.7 | -20.8 / -11.1 | -15.4 / -5.6 | -8.9 / 0.8 | -16.0 / -6.2 | -30.0 / -20.2 |
| Bass 0 / 100 % | -42.8 / -23.1 | -14.7 / -1.7 | -11.8 / -6.0 | -17.0 / -16.2 | -10.6 / -11.5 | -4.2 / -4.8 | -11.4 / -11.7 | -25.5 / -25.6 |
| Low Mid 0 / 100 % | -34.4 / -30.8 | -13.6 / -4.3 | -18.1 / -3.2 | -23.5 / -11.0 | -14.5 / -7.5 | -6.1 / -3.1 | -12.1 / -11.1 | -25.7 / -25.5 |
| High Mid 0 / 100 % | -32.9 / -32.5 | -9.4 / -8.0 | -11.0 / -6.8 | -20.9 / -11.8 | -19.7 / -4.9 | -12.6 / 1.3 | -15.7 / -7.6 | -27.4 / -23.8 |
| Treble 0 / 100 % | -32.7 / -32.6 | -8.9 / -8.6 | -9.6 / -8.5 | -18.1 / -14.8 | -15.6 / -6.6 | -13.4 / 4.2 | -24.6 / 1.5 | -41.3 / -9.8 |
| Low Cut | -45.2 | -16.3 | -12.5 | -17.6 | -11.3 | -4.6 | -11.5 | -25.6 |
| Mid Contour | -28.7 | -6.2 | -10.6 | -23.7 | -17.5 | -5.4 | -8.7 | -21.6 |
| High Boost | -33.1 | -9.0 | -8.5 | -13.5 | -4.5 | 5.3 | 0.4 | -12.7 |
| Bi-amp | -29.3 | -6.0 | -4.6 | -8.9 | -6.7 | -2.2 | -9.8 | -24.0 |

## 5. How our code models it

| File | Role |
|---|---|
| `amps/galego_800/Galego800Circuit.*` | The circuit |
| `amps/galego_800/Galego800.cpp` | Knobs, switches, layout |
| `render/amps/galego_800.json` | The front |
| `core/dsp/Section.h` | Field effect transistors, zener diodes, limits of the op amps |

- The amp is cut behind each op amp of the tone controls, where nothing flows back. An overdriven power amp loads the stage before it, so that stage's resistance stands in front of the power amp once more.
- 192 kHz inside, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| 353 | 4 MHz, 13 V per µs, stops 1.5 V below its supply | data sheet |
| J113 | 4.3 mA/V², -3 V | between the limits of its data sheet, for the 6 V of the drawing |
| Zener diodes | 12.7 V together with the one that conducts forwards | data sheet |
| Supply of the 300 W amplifier | 85 V, 7.4 Ω, 3000 µF for each half | the drawing has the capacitors and 80 V; the ohms are ours, for its 300 W |
| Supply of the 100 W amplifier | 60 V, 10 Ω, 940 µF | the same |
| Highest and lowest volts of both | see `Galego800Circuit.cpp` | our SPICE model with every transistor |

At rest the J113 has 4.03 V between drain and source, and the supplies have 82.7 and 59.6 V.

| 2 mV at 200 Hz, all knobs at 10 | Manual | SPICE |
|---|---|---|
| First op amp | 19 mV | 21.7 mV |
| Second op amp | 107 mV | 123 mV |
| High Mid, Low Mid | 115, 115 mV | 125, 114 mV |
| Bass and Treble | 150 mV | 148 mV |
| Boost | 93 mV | 105 mV |
| Line | 1.1 V | 1.0 V |
| 300 W amplifier begins to clip | 36 V rms | 36.7 V rms |
| 100 W amplifier begins to clip | 28 V rms | about 28 V rms |

All sixteen scope pictures have the same shapes in SPICE. Ours are lower by the same factor of 2.3 in each, because at half its way their Volume lets more through than our curve.

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "Galego800", "Galego800 circuit" and "Galego800 cost". References from `tests/spice/galego_800.py`, where ngspice solves the whole amp transistor by transistor, plucked notes.

| Case | Note, peak voltage | Settings | Difference to SPICE | Test limit |
|---|---|---|---|---|
| clean | 82.4 Hz, 0.1 V | Volume 40, Boost 30 % | -47.0 dB | -45.5 |
| contour | 98 Hz, 0.1 V | Volume 50, Boost 40 %, all three filters | -47.4 dB | -46 |
| biamp | 110 Hz, 0.1 V | Volume and Boost 50 %, Bi-amp | -37.7 dB | -36 |
| growl | 82.4 Hz, 0.2 V | Volume 90, Boost 100 %, master 30 % | -36.0 dB | -34.5 |
| full | 61.7 Hz, 0.3 V | everything at 100, -10 dB | -21.6 dB | -20 |

| Check | Limit | Measured |
|---|---|---|
| Power into 4 Ω at 1 kHz, below 12 % distortion | 260 to 380 W | 363 W |
| Power at most | below 720 W | 460 W |
| At rest | transistor and supplies | passes |
| Calm without a signal | with every cabinet | passes |
| Unwanted sound, everything at 100 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz | -46 / -29 / -27 dB | -65 / -60 / -53 dB |
| Every switch is quiet itself | -60 dB | passes |
| Every knob does what its name says | 2 dB | passes |
| CPU, stereo at 48 kHz, one amp with its cabinet | 25 % of one core | 3.1 % on Linux with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- Nobody has compared it with a real 800RB, and nobody has judged it by ear yet.
- With everything at 100 both amplifiers are far beyond their limits. There ours differs most from SPICE, in the moments when it comes back from clipping.
- The resistance of the supplies is an estimate. It decides how much the 300 W amplifier gives in under long loud notes.
- In bi-amp mode the real one plays through two sets of speakers.
- **The printed test levels do not fit our Volume knob.** In the scope pictures the real one is 2.3 times as loud at half its way. We did not find its curve, so our knob has the usual one.
- **The drawings contradict each other** about R2 and R29, and the panel contradicts the manual about the two masters. Section 3 says what we took and why.
- In the plugin the power amps are op amps with the limits of our SPICE model, not every transistor.

## 8. Sources

1. Gallien-Krueger, 800RB service manual, with all schematics, test procedure and scope pictures: https://medias.audiofanzine.com/files/800rb-service-manual-472053.pdf
2. Audiofanzine, photos of an 800RB: https://en.audiofanzine.com/bass-guitar-amp-head/gallien-krueger/800rb/medias/pictures/
