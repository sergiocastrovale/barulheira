# Supremo 6424

<img src="images/supremo_6424.webp" alt="Supremo 6424" width="720">

Small combo with two channels and tremolo after the Supro S6424 "Dual-Tone" of the 1960s, about 17 watts. Origins are explained in the [index](../README.md).

## How to use it

A small amp that is meant to be turned up. Past the middle it compresses and roars, and the treble stays soft.

- **Place:** after all pedals. There is no reverb, so put one behind it.
- **Channel 1:** Volume and Tone. **Channel 2:** the same, and the tremolo.
- **Volume:** clean up to about 40 %, then rough soon.
- **Tone:** only takes treble away. 100 % is the open one.
- **Jacks:** each channel has a Bass jack, the usual one, and a Treble jack, which is thin on purpose: a small capacitor cuts everything low. Click a jack to move the cable.
- **Speed** and **Intensity:** the tremolo. It moves the first tube of channel 2.

| To get | Input | Volume | Tone | Speed / Intensity | Factory preset |
|---|---|---|---|---|---|
| Blues at the edge | Channel 2 Bass | 55 % | 70 % | 50 / 0 % | |
| Roaring, cranked | Channel 1 Bass | 100 % | 80 % | none | |
| Tremolo | Channel 2 Bass | 40 % | 60 % | 40 / 70 % | |
| Thin and cutting | Channel 1 Treble | 80 % | 60 % | none | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Valco, Chicago: Supro S6424 "Dual-Tone Tremolo" [1] |
| Years | 1964 to 1968 [4] |
| Tubes | three 12AX7 (ECC83), two 6973, a 5Y3GT as rectifier |
| Looks | Drawn after photos of a "Model 24" of 1964 [3] |
| Cabinet it is meant for | Its own, open, with one 12 inch Jensen P12 [3]. Here the [1x12 P12R](../cabs/p12r_1x12.md) |

**Not the 1624T.** That better known model has the same circuit with one Tone knob for both channels. The only drawing of it that we found is a redraw with an obvious error, so we follow the maker's drawing of the S6424.

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 17 W | [4] |
| Voltages at the three supplies | 352, 350, 290 V | [1] |
| The same, measured by the builder of one | 350, 340, 288 V | [2] |
| Cathodes of the power tubes | 23 V | [1] |
| Tremolo, measured by that builder in an amp with parts of his own | 2.83 to 8.53 waves per second | [2] |
| Output transformer | 6487, no data. The builder used one of 7.1 kΩ | [1] [2] |

## 3. Circuit

All values: schematic [1], compared with a redraw [2].

| Part | Values | In our model |
|---|---|---|
| Bass jacks | 100 kΩ, 470 kΩ to ground, 2.2 kΩ | yes |
| Treble jacks | 5 nF, and 100 with 470 kΩ to ground | yes |
| First tubes | 370 kΩ, of which 100 kΩ behind 50 nF; 2.2 kΩ without, and 1.5 kΩ with 35 µF | yes |
| Volume and Tone, each channel | 500 kΩ with 500 pF to the wiper; 500 kΩ with 3.3 nF | yes |
| Channel 2 besides | 5 nF and 270 kΩ, which take out lows | yes |
| Mixer | 270 kΩ each, 500 pF to ground | yes |
| Phase inverter | two tubes, one behind the other: 270 kΩ each, 270 with 12 kΩ in between | yes |
| Power tubes | 10 nF, 250 Ω with 35 µF at the cathodes for both | yes |
| Tremolo | an oscillator, and a tube that shares the cathode of channel 2 | yes |
| Supply | 5Y3GT, 20 µF, 1 kΩ, 10 µF, 15 kΩ, 10 µF | yes |
| Feedback from the speaker | none | yes |
| Standby switch | | no |

- **The phase inverter is not balanced.** Its second tube gets the signal of the first, divided, and has other resistors. So both halves clip at different moments.
- **Everything hangs on a soft supply:** a small tube rectifier, and power tubes that set their own bias. That is the compression.

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Volume, for each channel | 500 kΩ audio | 60 % | 15 % at half | redraw; the taper is ours |
| Tone, for each channel | 500 kΩ linear | 70 % | linear | redraw |
| Speed, Intensity | linear | 50, 0 % | linear | redraw |
| Input | four jacks | Channel 2 Bass | one at a time | schematic |
| Power | the switch and the light | on | takes the amp and its cabinet out | ours |

Defaults are ours.

The front follows the photos [3]: blue covering and a panel with ribbed knobs. The names are our own, in free fonts.

Level in dB for very quiet notes, through the 1x12 P12R with its microphone as preset, without tremolo. Channel 2 Bass, every knob at 50 %:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| As above | -48.8 | -18.3 | -20.9 | -23.6 | -15.1 | -7.0 | -7.1 | -23.4 |
| Volume 25 / 100 % | -58.9 / -34.9 | -28.3 / -4.2 | -30.7 / -5.8 | -33.2 / -8.2 | -24.4 / -1.2 | -15.7 / 3.7 | -15.1 / 0.4 | -30.8 / -17.9 |
| Tone 0 / 100 % | -50.4 / -46.1 | -20.1 / -14.6 | -23.8 / -15.5 | -29.9 / -17.1 | -26.1 / -8.1 | -23.0 / 0.5 | -28.4 / 0.8 | -50.4 / -15.2 |
| Treble jack | -64.9 | -28.7 | -26.0 | -24.9 | -14.5 | -5.6 | -5.2 | -21.1 |

Channel 1 Bass, every knob at 50 %:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| As above | -41.6 | -15.2 | -20.2 | -24.0 | -16.0 | -8.5 | -9.6 | -26.6 |
| Volume 25 / 100 % | -51.7 / -27.6 | -25.1 / -0.6 | -30.0 / -5.1 | -33.6 / -9.1 | -25.2 / -2.8 | -17.2 / 1.9 | -17.8 / -1.6 | -34.5 / -19.8 |
| Tone 0 / 100 % | -43.3 / -38.9 | -16.9 / -11.4 | -23.2 / -14.8 | -30.3 / -17.5 | -27.0 / -8.9 | -24.5 / -1.0 | -30.8 / -1.7 | -53.5 / -18.5 |
| Treble jack | -57.7 | -25.5 | -25.3 | -25.3 | -15.3 | -7.0 | -7.7 | -24.4 |

## 5. How our code models it

| File | Role |
|---|---|
| `amps/supremo_6424/Supremo6424Circuit.*` | The circuit |
| `amps/supremo_6424/Supremo6424.cpp` | Knobs, jacks, layout |
| `render/amps/supremo_6424.json` | The front |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h` | As for [Marechal 800-2203](marechal_800_2203.md) |

- The amp is cut in front of the phase inverter and the power tubes. The oscillator is a part of its own.
- 192 kHz inside, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| 6973 | fitted to its curves | data sheet |
| ECC83 | As in [Marechal 800-2203](marechal_800_2203.md) | data sheet |
| Output transformer | 7100 Ω | that of the redraw's builder [2] |
| Its inductances and wire | 20 H, leakage 14.5 mH, 250 and 0.45 Ω | ours, estimates |
| Mains transformer | 340 V, 100 Ω | ours, for the printed 352 V |

At rest the model has 352.7, 342.7 and 289.8 V at the three supplies, 22.7 V at the cathodes and 42.2 mA in each power tube. The drawing has 352, 350 and 290 V, and 23 V. Its 350 V at the screens cannot be right: they get their current through 1 kΩ. The builder measured 340 V.

| Tube, V at the anode and cathode | Measured by the builder [2] | SPICE |
|---|---|---|
| V1, channel 1 | 110, 1.0 | 120, 1.01 |
| V1, channel 2 | 209, 2.3 | 215, 2.19 |
| V2, first | 135, 1.2 | 145, 1.18 |
| V2, second | 168, 1.7 | 178, 1.61 |

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "Supremo6424", "Supremo6424 circuit" and "Supremo6424 cost". References from `tests/spice/supremo_6424.py`, where ngspice solves the whole amp at once with both channels and real windings, without tremolo, plucked notes.

| Case | Note, peak voltage | Input | Volume / Tone | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| high | 196 Hz, 0.1 V | Channel 1 Treble | 60 / 70 | -57.7 dB | -56 |
| low | 146.8 Hz, 0.1 V | Channel 1 Bass | 70 / 40 | -66.3 dB | -64 |
| second | 110 Hz, 0.2 V | Channel 2 Bass | 80 / 80, channel 1 at 30 / 50 | -66.5 dB | -64 |
| full | 82.4 Hz, 0.3 V | Channel 1 Bass | everything at 100 | -58.3 dB | -56 |

| Check | Limit | Measured |
|---|---|---|
| Power into a resistor at 1 kHz, below 12 % distortion | 13 to 25 W | 22 W |
| Power at most | below 30 W | 26 W |
| At rest | the three supplies within 3 %, 42.2 mA per tube | passes |
| Slowest and fastest tremolo | 3.84 and 6.98 waves per second, as in SPICE, within 10 % | passes |
| Calm without a signal | with every cabinet, four settings | passes |
| Unwanted sound, channel 2, everything at 100 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz | -90 / -70 / -50 dB | -117 / -100 / -79 dB |
| Every switch is quiet itself | -60 dB | passes |
| Every knob does what its name says | 2 dB | passes |
| CPU, stereo at 48 kHz, one amp with its cabinet | 25 % of one core | 7.7 % on Linux with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- Nobody has compared it with a real Supro, and nobody has judged it by ear yet.
- The output transformer is that of a builder of today, and its inductances are estimates.
- The tapers of the pots are those of the redraw. The maker's drawing gives none.
- The amp hums a little in reality, and this one does not.
- **The tremolo has a smaller range than a builder measured:** 3.84 to 6.98 waves per second, his does 2.83 to 8.53. Ours follows the parts on the drawing, his amp has some parts of his own.
- **It gives 22 W, the published power is 17 W.** Ours is measured with up to 12 % distortion. The drawing names no power, so nothing decides which is right.
- The 350 V printed at the screens cannot be right, see section 5.

## 8. Sources

1. Valco, schematic of the Supro S6424: https://el34world.com/charts/Schematics/files/Supro/Supro_s6424.pdf
2. Sluckey Amps, a redraw with the voltages of an amp built after it: https://sluckeyamps.com/supro/supro.htm
3. Vintage and Rare, photos of a Supro Model 24 of 1964: https://www.vintageandrare.com/product/Supro-Model-24-1964-65609
4. Blue Book of Guitar Values, Dual-Tone Tremolo S6424 and S6524: https://bluebookofguitarvalues.com/products/supro-dual-tone-tremolo-s6424s6524
5. The Amp Garage, about its output transformer: https://ampgarage.com/forum/viewtopic.php?t=35643
