# Sol 200S

<img src="images/sol_200s.webp" alt="Sol 200S" width="720">

Bass and guitar head after the Sunn 200S of 1967, 60 watts: a small tube preamp in front of a hifi power amp. Origins are explained in the [index](../README.md).

## How to use it

Clean, tight and very loud. It stays clean for long, and then growls all at once.

- **Place:** after all pedals. It is a famous base for fuzz.
- **Volume:** clean up to about 50 %, with Low Boost on. Above that the power tubes clip, and the strong feedback makes that hard and sudden.
- **Low Boost:** off, only treble reaches the second tube at low Volume. Leave it on for bass, and for full chords.
- **High Boost:** cuts nothing, but lets more treble and middle through.
- **Bass** and **Treble:** there is no Middle. Both at 50 % is slightly hollow.

| To get | Volume | Treble / Bass | Boosts | Factory preset |
|---|---|---|---|---|
| Round, clean bass | 40 % | 45 / 50 % | Low | |
| Growling bass | 75 % | 55 / 60 % | Low | |
| Base for fuzz, guitar | 45 % | 50 / 45 % | Low | |
| Cutting guitar | 60 % | 70 / 30 % | High | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Sunn, 200S, drawing of 1 November 1967 [1] |
| Years | The amp on our photos is from 1968 [3] |
| Tubes | a 12AX7 (ECC83), a 6AN8, two KT88, a GZ34 as rectifier. The label inside the amp on the photos names the same [3] |
| Looks | Drawn after photos of an amp of 1968 [3] and a second one [4] |
| Cabinet it is meant for | Sunn's own, closed, with two 15 inch JBL. We have no recording of it, so it gets the [closed 1x15](../cabs/b15_1x15.md) |

**The power amp is a hifi one.** Every part of it is that of the Dynaco Mark III, whose drawing Dynaco printed in its catalogue of transformers [2]: the same 6AN8, the same resistors and capacitors, the same feedback, and leads of the same colors at the output transformer. Later amps of this name have a 7199 in place of the 6AN8.

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 60 W, for the Mark III | [2] |
| Voltages at the supplies | 500, 480, 425, 320 V | [1] |
| Bias | -55 V | [1] |
| Current of both power tubes | 1.56 V at 11.2 Ω, which is 140 mA, for the Mark III | [2] |
| Preamp | 195 V at the anodes, 1.5 V at the cathodes | [1] |
| 6AN8, pentode | 75 V at the anode, 35 V at the screen, 0.75 V at the cathode | [1] |
| 6AN8, triode | 340 V at the anode, 90 V at the cathode | [1] |
| Output transformer, Dynaco A-431 | 4300 Ω to 4, 8 and 16 Ω, 6 Hz to 60 kHz within 1 dB | [2] |

## 3. Circuit

All values: schematic [1].

| Part | Values | In our model |
|---|---|---|
| Jacks | 68 kΩ each, 1 MΩ to ground | yes, one of them |
| First tube | 100 kΩ, 1.5 kΩ with 250 µF | yes |
| Volume | 500 kΩ. 2 nF straight to its wiper, 7.5 nF through Low Boost to its top | yes |
| Second tube | 100 kΩ, 1.5 kΩ alone | yes |
| Treble | 470 pF, 250 kΩ, then 47 kΩ and 7.5 nF to ground | yes |
| Bass | 56 kΩ, 22 nF to the wiper, 1 MΩ, 22 kΩ to ground | yes |
| High Boost | shorts 22 kΩ that 22 nF from the 56 kΩ go to | yes |
| 6AN8, pentode | 270 kΩ with 12 pF across it, 1.5 MΩ and 0.1 µF at the screen, 680 and 47 Ω | yes |
| 6AN8, triode | 47 kΩ above and below, its grid straight at the anode of the pentode | yes |
| Power tubes | 0.25 µF, 100 kΩ, 1 kΩ. Screens on taps of the output transformer | yes |
| Feedback | 1 kΩ with 750 pF from the 16 Ω tap, and 390 pF from one screen, to the 47 Ω | yes |
| Supply | GZ34, 30 µF, choke, 20 µF, 15 kΩ, 20 µF, 33 kΩ, 20 µF | yes |
| Standby and polarity switches | | no |

- **Two ways around Volume.** The small capacitor goes to the wiper and passes the knob by. So at low Volume the treble stays while everything else gets quieter.
- **Screens on taps** ("ultralinear"): the power tubes behave half like triodes. Less power, less distortion, and a firm hold on the speaker.

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Volume | 500 kΩ | 45 % | 15 % at half | schematic; the taper is ours |
| Treble | 250 kΩ | 50 % | linear | schematic; the taper is ours |
| Bass | 1 MΩ | 50 % | linear | schematic; the taper is ours |
| Low Boost | switch | on | 10 MΩ or a wire | schematic |
| High Boost | switch | off | 22 kΩ or a wire | schematic |
| Power | the switch with the red window | on | takes the amp and its cabinet out | ours |

Defaults are ours.

The front follows the photos [3] [4]: grey cloth, a bright panel below, one red and one white switch, three black ones at the right. The names and the sun are our own, in free fonts, as on [Sol Beta](sol_beta.md).

Level in dB for very quiet notes, through the closed 1x15 with its microphone as preset. Every knob at 50 %, both boosts off:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| As above | -22.8 | -4.0 | -8.3 | -3.3 | 9.8 | 19.3 | 12.4 | -1.7 |
| Volume 25 / 100 % | -33.3 / -7.1 | -14.5 / 10.6 | -18.6 / 3.8 | -13.1 / 5.0 | 1.5 / 15.0 | 12.7 / 22.8 | 6.9 / 15.3 | -6.6 / 0.8 |
| Treble 0 / 100 % | -21.7 / -23.8 | -1.8 / -6.3 | -5.4 / -5.7 | -9.2 / 0.8 | 0.9 / 14.1 | 9.3 / 24.0 | 2.1 / 17.4 | -12.1 / 3.4 |
| Bass 0 / 100 % | -36.5 / -17.6 | -11.5 / 4.7 | -5.5 / 4.2 | -2.9 / 0.5 | 9.5 / 10.8 | 18.8 / 19.8 | 11.9 / 12.9 | -2.2 / -1.1 |
| Low Boost | -13.3 | 1.6 | -6.6 | -3.7 | 9.2 | 19.0 | 12.3 | -1.7 |
| High Boost | -22.3 | -3.5 | -14.7 | -5.1 | 8.4 | 17.9 | 11.0 | -3.0 |

## 5. How our code models it

| File | Role |
|---|---|
| `amps/sol_200s/Sol200SCircuit.*` | The circuit |
| `amps/sol_200s/Sol200S.cpp` | Knobs, switches, layout |
| `render/amps/sol_200s.json` | The front |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h` | As for [Marechal 800-2203](marechal_800_2203.md) |

- The amp is cut in front of the 6AN8 and at the grids of the power tubes.
- 384 kHz inside, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| 6AN8, triode | fitted to its curves | data sheet of RCA |
| 6AN8, pentode | fitted to its curves and to the voltages of the drawing | data sheet of RCA, schematic. RCA's curves hardly show the 1 mA that this amp uses |
| ECC83, KT88 | As in [Marechal Major](marechal_major.md) | data sheets |
| Output transformer | 4300 Ω, 112 H, leakage 11.6 mH | Dynaco's ohms; the rest follows from its 6 Hz and 60 kHz |
| Its wire and capacitance | 90 and 0.35 Ω, 0.5 nF | ours, estimates |
| Taps for the screens | 40 % | ours: what the maker of the KT88 recommends. Dynaco does not print it |
| Mains transformer | 419 V, 80 Ω | for the 480 V of the drawing |
| Bias | -59 V | for Dynaco's 70 mA. With the -55 V of the drawing our KT88 would draw 87 mA |

At rest the model has 500.4, 479.7, 407.0 and 306.3 V at the four supplies, and 68.9 mA in each power tube. The drawing has 500, 480, 425 and 320 V.

| Tube, V at the anode and cathode | Drawing | SPICE |
|---|---|---|
| Both of the preamp | 195, 1.5 | 206, 1.50 |
| Pentode | 75, 0.75 | 72, 0.76 |
| Its screen | 35 | 33.8 |
| Triode | 340, 90 | 323, 84 |

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "Sol200S", "Sol200S circuit" and "Sol200S cost". References from `tests/spice/sol_200s.py`, where ngspice solves the whole amp at once with real windings, plucked notes.

| Case | Note, peak voltage | Volume / Bass / Treble | Boosts | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| bass | 82.4 Hz, 0.1 V | 45 / 50 / 50 | Low | -42.2 dB | -40 |
| bright | 196 Hz, 0.1 V | 50 / 30 / 80 | High | -35.0 dB | -33.5 |
| loud | 110 Hz, 0.15 V | 75 / 70 / 50 | Low | -35.9 dB | -34 |
| full | 146.8 Hz, 0.2 V | everything at 100 | both | -34.1 dB | -32 |

| Check | Limit | Measured |
|---|---|---|
| Power into a resistor at 1 kHz, below 12 % distortion | 60 to 80 W | 71 W |
| Power at most | below 95 W | 83 W |
| At rest | the four supplies within 3 %, 68.9 mA per tube, the pentode | passes |
| Calm without a signal | with every cabinet, four settings | passes |
| Unwanted sound, everything at 100 %, High Boost, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz | -70 / -46 / -32 dB | -77 / -60 / -39 dB |
| Every switch is quiet itself | -60 dB | passes |
| Every knob does what its name says | 2 dB | passes |
| CPU, stereo at 48 kHz, one amp with its cabinet | 25 % of one core | 18.0 % on Linux with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- Nobody has compared it with a real 200S, and nobody has judged it by ear yet.
- The place of the taps on the output transformer is an estimate. It decides how soon and how hard the power tubes clip.
- That Sunn used Dynaco's transformer in this very amp follows from the colors of the leads and the equal circuit. The drawing calls it 3-60T.
- The speakers are not the right ones: the real cabinet has two 15 inch JBL.
- **The bias is -59 V, the drawing has -55.** We chose it for the current that Dynaco names for the same power amp. The model of the KT88 would draw more with -55 V than Dynaco allows.
- **The pentode of the 6AN8 is partly fitted to the drawing's own voltages,** because RCA's curves hardly show such small currents. So those voltages prove nothing about the model.
- The two lower supplies are 4 % below the printed 425 and 320 V.

## 8. Sources

1. Sunn, schematic of the 200S, 1 November 1967: https://el34world.com/charts/Schematics/files/Sunn/Sunn_200s2.pdf
2. Dynaco, "Super Fidelity Output Transformers", 1968, with the drawing of the Mark III: https://worldradiohistory.com/BOOKSHELF-ARH/Technology-General/DYNACO-Transformers-1968-Adobe.pdf
3. Cream City Music, photos of a 200S of 1968: https://www.creamcitymusic.com/vintage-sunn-200s-60w-tube-bass-amp-head-1968/
4. My Vintage Tube Amp, photos of another: https://myvintagetubeamp.com/2018/06/27/1968-vintage-sunn-200s-guitar-bass-tube-amp-amplifier-head-dynaco-great-sound/
