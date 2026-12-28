# Marechal Major

<img src="images/marechal_major.webp" alt="Marechal Major" width="720">

Guitar amp after the Marshall 1967 "Major", 200 watts. The 1967 is its model number. Origins are explained in the [index](../README.md).

## How to use it

Twice the power of the [Marechal 1959](marechal_1959.md), and a circuit that has little in common with it. Strong feedback keeps it clean and even up to the end, so it is good for pedals and for players who want a loud clean amp.

- **Place:** after wah, fuzz and distortion, before delay and reverb. All amps and cabinets are one block in the row.
- **Loudness 1:** volume of the bright channel, with little bass.
- **Loudness 2:** volume of the dark channel, with full bass.
- **Inputs:** click a jack to move the cable there. The upper jacks are the loud ones, the lower ones take half.
- **Both channels at once:** click between the jacks of the two channels. A short cable then joins them, and both Loudness knobs mix.
- **Bass, Middle, Treble:** they do far less than in other amps, 2 to 6 dB, because the feedback works against them. Choose the channel first: that changes more.
- **Presence:** the strongest tone control here, and mostly in its upper half: up to 12 dB at 3 kHz.
- **Level** (below the amp): loudness only. The sound stays the same.

| To get | Input | Loudness 1 / 2 | Bass / Middle / Treble | Presence | Factory preset |
|---|---|---|---|---|---|
| Nearly clean, beside a distorted amp | 1 and 2 | 62 / 45 % | 45 / 60 / 55 % | 40 % | Dana Nevada |

## 1. Exact model

| | |
|---|---|
| Maker and model | Marshall, 1967 "Major" Lead, head with 200 watts |
| Circuit we follow | Drawing 70-02-12 of July 1970 by Unicord, who sold Marshall in the United States [1] |
| Made | from 1967 as "Marshall 200" with other tone controls, as Major from 1968 to 1974 [1] |
| Tubes | Two ECC83, one ECC82, four KT88 |
| Looks | Drawn after photos of a head of 1969 [2] and one of 1968 [3] |
| Cabinet it is meant for | 16 ohms, [4x12 Greenback](../cabs/g12m_4x12.md) here |

## 2. Published specs

| Item | Published | Our model |
|---|---|---|
| Power | 200 W, the name of the amp [1] | 222 W at 2 % distortion |
| Two KT88 at 560 V, screens at 40 % of the output transformer | 100 W at 2 %, GEC [4] | so four of them give 200 W |

## 3. Circuit

All values: Unicord's drawing [1]. It has no part numbers.

### Preamp

| Part | Value | Function | In our model |
|---|---|---|---|
| Four resistors, two more | 68 kΩ each, 1 MΩ each | At the jacks | yes |
| V1, bright half | ECC83, 100 kΩ, 2.7 kΩ, 0.68 µF | Channel 1, less gain for bass | yes |
| Coupling, Loudness 1 | 2.2 nF, 1 MΩ log | Takes more bass away | yes |
| V1, dark half | ECC83, 100 kΩ, 820 Ω, 250 µF | Channel 2 | yes |
| Coupling, Loudness 2 | 22 nF, 1 MΩ log | | yes |
| Mixing | two of 470 kΩ, 500 pF across that of channel 1 | | yes |
| V2, first half | ECC83, 100 kΩ, 470 Ω with 25 µF, 470 Ω below | Amplifies the difference to the feedback | yes |
| Tone controls | 500 pF, 33 kΩ, two of 22 nF | Right behind it, without a follower | yes |
| Treble, Bass, Middle | 250 kΩ, 1 MΩ log, 25 kΩ | | yes |

### Power amp

| Part | Value | Function | In our model |
|---|---|---|---|
| V2, second half | ECC83, 22 nF, 1 MΩ, 2.7 kΩ, two of 100 kΩ | Splits the signal in two | yes |
| V3 | ECC82, two of 47 nF, 270 kΩ, 1.5 kΩ, 47 kΩ | Driver of both sides | yes |
| V4 to V7 | KT88, 47 nF, 68 kΩ, 5.6 kΩ at each grid, 250 Ω at each screen | Power tubes | two and two as one |
| Screens | | On taps of the output transformer | yes, at 40 %, see below |
| Feedback | 47 kΩ from the 16 ohm winding | To the cathode of V2, in front of the tone controls | yes |
| Presence | 5 kΩ, 0.68 µF | Less feedback for treble | yes |

### Supply

| Part | Value | Function | In our model |
|---|---|---|---|
| Mains transformer, four diodes | | | yes, without the hum |
| Two of 375 µF in a row | 188 µF | Anodes | yes |
| 1.8 kΩ, two of 200 µF in a row, two of 56 kΩ | | V3 | yes |
| 25 kΩ, 50 µF, 100 kΩ | | V2 | yes |
| 10 kΩ, 50 µF | | V1 | yes |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Input | four jacks | High 1 | one jack at a time, or joined | drawing |
| Loudness 1 and 2 | 1 MΩ log | 60, 50 % | 15 % of the resistance at half | drawing; the exact taper is ours |
| Treble | 250 kΩ linear | 60 % | divider | drawing |
| Middle | 25 kΩ linear | 60 % | resistance | drawing |
| Bass | 1 MΩ log | 40 % | 15 % at half | drawing; the exact taper is ours |
| Presence | 5 kΩ linear | 50 % | divider | drawing |
| Power | switch | on | takes the amp and its cabinet out | ours |

Defaults are ours.

The front follows the photos [2] [3]: black vinyl all over, gold piping, a script with a golden edge, a bronze panel with rounded corners, toggle switches, a square red lamp, knobs with gold caps, four jacks at the right. We leave out handle and serial number. Its name is our own, in a free font. The Standby switch is only painted.

Level in dB for very quiet notes, through 4x12 Greenback with its microphone as preset. Tone knobs and the Loudness of the channel in use at 50 %:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| High 1 | -42.5 | -17.0 | -10.5 | -14.4 | -16.2 | -14.3 | -8.7 | -26.0 |
| Bass 0 / 100 % | -43.5 / -43.1 | -17.8 / -16.9 | -12.4 / -10.2 | -14.7 / -14.6 | -15.5 / -16.4 | -14.1 / -14.3 | -8.7 / -8.7 | -26.0 / -26.0 |
| Middle 0 / 100 % | -42.7 / -42.4 | -17.1 / -16.9 | -10.3 / -10.3 | -14.9 / -13.5 | -20.6 / -14.9 | -16.6 / -13.5 | -10.2 / -8.2 | -27.3 / -25.5 |
| Treble 0 / 100 % | -42.6 / -42.5 | -17.0 / -17.0 | -10.3 / -10.6 | -13.9 / -14.6 | -16.6 / -15.2 | -16.2 / -13.1 | -11.0 / -7.8 | -28.3 / -25.1 |
| Presence 0 / 100 % | -42.5 / -42.7 | -17.1 / -17.1 | -10.8 / -10.1 | -14.8 / -12.8 | -16.7 / -12.7 | -14.9 / -7.5 | -9.3 / 2.2 | -26.6 / -12.3 |
| Loudness 1 at 25 / 100 % | -52.4 / -29.5 | -26.9 / -2.6 | -20.4 / 5.3 | -24.2 / 2.1 | -26.0 / 0.7 | -24.0 / 2.9 | -18.3 / 8.7 | -35.8 / -8.8 |
| Low 1 | -48.6 | -23.0 | -16.5 | -20.4 | -22.2 | -20.3 | -14.8 | -32.0 |
| High 2 | -28.5 | -7.8 | -5.6 | -12.9 | -18.0 | -19.8 | -17.1 | -35.7 |
| Both channels joined | -29.2 | -7.6 | -3.9 | -9.6 | -13.1 | -12.8 | -8.6 | -27.8 |

## 5. How our code models it

| File | Role |
|---|---|
| `amps/marechal_major/MarechalMajorCircuit.*` | The circuit |
| `amps/shared/FourJacks.h` | The inputs |
| `core/dsp/PowerAmp.h` | Power tubes with screens on taps, supply |
| `core/dsp/Tube.h` | The KT88 |
| `amps/marechal_major/MarechalMajor.cpp` | Knobs, jacks, layout |
| `render/amps/marechal_major.json` | The front |

- The amp is cut in front of V2, V3 and the power tubes. Every part includes the grid of the next tube.
- The feedback arrives one step late, 5.2 µs, and `fromSpeaker` predicts most of it. Its value is between the closest one to SPICE and the first one at which a cabinet whistles.
- 192 kHz inside, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| ECC83 | As in [Marechal 800-2203](marechal_800_2203.md) | others |
| ECC82 | As in our other amps | derived from the data sheet |
| KT88 | Fitted to the curves of GEC [4], also those with the screens on taps | derived. Its grid current is that of a 6L6GC |
| Output transformer | 2250 Ω, 185 H, leakage 4.33 mH, wire 38.9 Ω and 0.54 Ω, 1 nF | derived: GEC asks for 4.5 kΩ for two tubes [4], the rest is a Hammond 1650WA [5], scaled; the capacitance is an estimate |
| Taps | 40 % | manual: GEC's own share [4]. No source tells that of the real transformer |
| Mains transformer and diodes | 60 Ω | estimate |
| Voltage at rest | 600 V | handwritten on a copy of the drawing [1] |
| Bias | -83.2 V | ours, for 40 mA per tube with its screen. The same hand wrote about 40 mA and -70 V. Our KT88 needs more volts for that current |
| Capacitance from grid to plate | 2.3 pF for the ECC83, 1.5 pF for the ECC82 | manual; the wiring is ours |

At rest the model has 600 V at the power tubes, and 559, 360 and 337 V at the supplies of V3, V2 and V1.

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "MarechalMajor", "MarechalMajor circuit" and "MarechalMajor cost". References from `tests/spice/marechal_major.py`, where ngspice solves the whole amp at once, plucked notes.

| Case | Note, peak voltage | Input | Loudness / Treble / Middle / Bass / Presence | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| bright | 196 Hz, 0.1 V | High 1 | 50 / 60 / 50 / 50 / 30 | -49.0 dB | -45 |
| normal | 110 Hz, 0.1 V | High 2 | 40 / 70 / 60 / 40 / 80 | -54.0 dB | -49 |
| middle | 196 Hz, 0.2 V | High 2 | 70 / 50 / 100 / 20 / 50 | -46.0 dB | -42 |
| high | 82.4 Hz, 0.3 V | High 1 | 100 / 100 / 70 / 60 / 100 | -34.1 dB | -31 |
| loud | 82.4 Hz, 0.6 V | High 2 | 100 / 100 / 100 / 100 / 0 | -39.2 dB | -36 |

| Check | Limit | Measured |
|---|---|---|
| Power into a 16 Ω resistor at 1 kHz, below 12 % distortion | 190 to 290 W | 261 W |
| Power at most | below 420 W | 344 W |
| At rest | the voltages above within 3 %, 39.9 mA per tube | passes |
| Unwanted sound with Loudness 1 at 100 %, at 440 / 1318.5 / 2637 Hz, 48 kHz | -65 / -48 / -33 dB | -78 / -54 / -36 dB |
| After a loud note with every cabinet at eight settings | below 50 mV | passes |
| Moving the cable between the jacks | -60 dB, with the second cable -45 dB | -168 dB, with the second cable -48 dB |
| Every knob does what its name says | 2 dB | passes |
| CPU, stereo at 48 kHz, one amp with its cabinet | 25 % of one core | 11 % on Linux with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- Nobody has compared it with a real Major, and nobody has judged it by ear yet.
- The output transformer is the weakest part: no data of the original were found, so its ohms, taps and losses follow the makers of the tubes and of a similar transformer.
- 344 W at most is more than anybody measured. Real supplies sag more, or real transformers lose more, than our estimates.
- Joining the channels thumps a little, as in Marechal 1959.
- The amp does not know the volume in a room. This one is far too loud for most of them.

## 8. Sources

1. Unicord, drawing 70-02-12 of July 1970, with a page of the output stage that has notes by hand, and the years: https://www.drtube.com/marshall-major/
2. Photos of a head of 1969: https://cartervintage.com/shop/marshall-major-plexi-panel-1967-circuit-200w-head-1969-black/2zC6elVjLFgYP06t5cv5FxkSh6M
3. Photos of a head of 1968: https://vintageandrare.com/product/Marshall-Plexi-Major-200-Watt-Plexi-1968-44963
4. GEC, KT88 data sheet, December 1974: https://frank.pocnet.net/sheets/086/k/KT88.pdf
5. Hammond 1650WA, data sheet: https://www.hammfg.com/files/parts/pdf/1650WA.pdf
