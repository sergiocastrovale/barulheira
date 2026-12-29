# Fenda 85

<img src="images/fenda_85.webp" alt="Fenda 85" width="720">

Transistor combo with red knobs after the Fender Eighty-Five, 65 watts into 8 ohms: a firm, bright clean, and a hard overdrive with a limiter. Origins are explained in the [index](../README.md).

## How to use it

It has no tubes. The clean stays clean up to high volumes, and the overdrive buzzes where a tube amp growls. Records of the nineties use both.

- **Select:** the red button changes between the clean channel and Over Drive. The light beside it shows Over Drive.
- **Volume on the left:** only for the clean channel. The one on the right is for Over Drive.
- **Treble, Mid, Bass, Reverb:** for both.
- **Mid Boost:** a lump around 400 Hz before the overdrive, for thicker leads.
- **Limiter:** at 0 the wave is cut hard. Higher up a light turns the stage down before it cuts, so it gets softer and more even, but only after some tenths of a second.

| To get | Channel | Treble / Mid / Bass | More | Factory preset |
|---|---|---|---|---|
| Clean for pedals | Clean, Volume 60 % | 70 / 50 / 40 % | | |
| Loud chorus | Over Drive, Volume 60 % | 70 / 80 / 70 % | Gain 100, Limiter 30 %, Mid Boost | |
| Singing lead | Over Drive, Volume 40 % | 50 / 70 / 50 % | Gain 80, Limiter 80 %, Reverb 20 % | |
| Bright strumming | Clean, Volume 45 % | 80 / 30 / 50 % | Reverb 25 % | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Fender Eighty-Five, 1x12 combo with red knobs, made in the USA |
| Drawing | that of its sister Studio 85, 028051 revision B of October 1987 [1]. An owner who opened an Eighty-Five found the same circuit with two other capacitors: C21 with 2.2 nF and C23 with 560 pF [2]. Ours has these two |
| Transistors | TL072 op amps, an MC1436 and a pair of TIP142 and TIP147 at the output |
| Looks | Drawn after photos of two Eighty-Fives from about 1989 [3] [4] |
| Cabinet it is meant for | An open one with a single 12 inch speaker made for Fender. No curve of it is known, so it gets the open [2x12 Oxford](../cabs/oxford_2x12.md) |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 63 W into 8 Ω at 1 kHz with 5 % distortion | [1] |
| Supplies | 40 V up and down for the output, 16 V for the op amps | [1] |
| Voltages along the way, 1 kHz, 10 mV in, all knobs in the middle | 38.7 mV after the first op amp, 163 mV after Gain, 1.19 V after the limiter, 288 mV after the filter, 851 mV before the tone controls, 68 mV before the power amp, 1.44 V at the speaker | [1] |

## 3. Circuit

All values: factory drawing [1], and [2] for the two capacitors.

| Part | Values | In our model |
|---|---|---|
| Inputs | 68 kΩ each, side by side in input 1. In input 2 they halve the signal | both |
| First op amp | gain 4, and a high-pass at 60 Hz from two times 4.7 nF and 510 kΩ | yes |
| Clean | Volume 50 kΩ with 2.2 nF across it, 56 kΩ | yes |
| Before the overdrive | 2.7 kΩ and 33 nF, twice 220 kΩ with 3.3 nF, 100 kΩ, 1 nF. Mid Boost adds 3.3 nF and takes a short off 180 kΩ | yes |
| Gain | 100 kΩ between two op amps: it raises the first and the second one at the same time | yes |
| Limiter | four diodes and a light across an op amp, 1 MΩ, a photocell with a knob of 1 MΩ | yes |
| Filter behind it | an op amp with two T filters, which cuts around 800 Hz and above 6 kHz | yes |
| Presence | 50 kΩ with twice 15 nF | yes |
| Volume of Over Drive | 50 kΩ, 75 kΩ | yes |
| Both | an op amp with two diodes that round off its loudest voltages | yes |
| Treble, Mid, Bass | 50, 2 and 50 kΩ, 560 pF, 0.47 µF, 0.22 µF, 22 kΩ | yes |
| Reverb | an op amp sends a current through the springs, another one brings them back | yes |
| Power amp | MC1436 and two power transistors, twice 220 kΩ, 680 Ω, and 0.47 Ω below the speaker | in SPICE each transistor. In the plugin one op amp with the same gain, limits and supply |
| Two diodes at the input of the power amp | they conduct when the output cannot follow | yes. Without them loud notes differ by a tenth |
| Effects loop, headphones, foot switch | | no |

- **The power amp is nearly a current source.** What comes back to its input is mostly the current through the speaker. So it plays louder where the speaker resists: at the resonance of the cone and in the treble. The voltages on the drawing show it: the last stage lifts 1 kHz by 21, which fits a speaker with 11.5 Ω at that note, not a resistor of 8 Ω.
- **The limiter keeps the loudness, not the sound.** Its light only shines when the diodes conduct, so at the start of a note the stage always cuts, and opens up slowly.

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Volume, both | 50 kΩ | 50 % | linear | drawing |
| Treble, Bass | 50 kΩ | 50 % | 15 % at half | drawing |
| Mid | 2 kΩ | 50 % | 15 % at half | drawing |
| Reverb | 50 kΩ | 0 % | linear | drawing |
| Gain | 100 kΩ | 50 % | 30 % from the far end at half | drawing |
| Limiter | 1 MΩ | 50 % | 5 % from the far end at half, so most happens below 50 % | drawing |
| Presence | 50 kΩ | 50 % | linear. The panel counts from -5 to +5 | drawing |
| Mid Boost, Select | buttons | off, Over Drive | | drawing |
| Input | right click | 1 | | drawing |
| Power | switch | on | takes the amp and its cabinet out | ours |

Defaults are ours.

The front follows the photos [3] [4]: black panel with a white frame, red knobs with a cream line, grey cloth. Ours is as flat as our other heads, so one sees only the upper part of the cloth. The names are our own, in a free font.

Level in dB for very quiet notes, through the open 2x12 Oxford with its microphone as preset, every knob at 50 %, Reverb at 0. Clean channel:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| As above | -20.8 | -5.8 | -11.3 | -15.3 | -22.5 | -16.2 | -10.5 | -10.6 |
| Volume 25 / 100 % | -26.4 / -13.1 | -11.4 / 1.9 | -16.9 / -3.6 | -20.8 / -7.7 | -27.7 / -15.1 | -20.6 / -9.4 | -13.6 / -5.4 | -12.3 / -7.9 |
| Bass 0 / 100 % | -43.8 / -13.6 | -27.6 / -1.5 | -30.0 / -9.8 | -27.4 / -15.2 | -24.0 / -23.5 | -13.7 / -16.6 | -9.8 / -10.5 | -10.4 / -10.6 |
| Mid 0 / 100 % | -21.2 / -19.0 | -6.2 / -3.9 | -11.8 / -8.9 | -16.0 / -10.9 | -25.3 / -13.0 | -19.5 / -7.0 | -11.8 / -5.2 | -11.6 / -6.6 |
| Treble 0 / 100 % | -20.6 / -22.1 | -5.5 / -7.5 | -10.8 / -14.0 | -14.1 / -20.7 | -19.3 / -13.6 | -18.3 / -0.5 | -21.7 / 4.4 | -26.6 / 4.5 |
| Input 2 | -26.9 | -11.8 | -17.4 | -21.3 | -28.5 | -22.2 | -16.5 | -16.6 |

Over Drive:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| As above | -13.6 | 6.2 | 2.2 | 0.5 | -8.1 | -3.6 | 0.6 | -6.7 |
| Gain 0 / 100 % | -43.1 / 2.4 | -27.4 / 26.2 | -33.6 / 24.2 | -36.0 / 23.3 | -44.6 / 14.8 | -39.9 / 19.0 | -34.5 / 22.3 | -38.9 / 13.7 |
| Mid Boost | -16.4 | 5.4 | 5.9 | 9.3 | -1.8 | -1.8 | -0.9 | -9.9 |
| Limiter 0 | -10.5 | 9.3 | 5.3 | 3.6 | -5.0 | -0.5 | 3.7 | -3.6 |
| Presence 0 / 100 % | -13.6 / -13.7 | 6.3 / 6.1 | 2.4 / 1.9 | 0.8 / 0.2 | -7.9 / -7.8 | -4.1 / -1.7 | -1.9 / 4.8 | -13.1 / -1.0 |
| Volume of Over Drive 25 / 100 % | -19.3 / -6.6 | 0.6 / 13.3 | -3.5 / 9.2 | -5.2 / 7.6 | -13.7 / -1.0 | -9.3 / 3.5 | -5.1 / 7.7 | -12.4 / 0.4 |

## 5. How our code models it

| File | Role |
|---|---|
| `amps/fenda_85/Fenda85Circuit.*` | The circuit |
| `amps/fenda_85/Fenda85.cpp` | Knobs, switches, layout |
| `render/amps/fenda_85.json` | The front |
| `core/dsp/Section.h` | Diodes and limits of the op amps |
| `core/dsp/Photocell.h` | The light and the photocell of the limiter, shared with [Miau](../pedals/miau.md) |
| `core/dsp/Springs.*` | The springs |

- The speaker is part of the power amp's section, because the current through it decides what the amp does next.
- On the clean channel the overdrive rests and costs nothing.
- 192 kHz inside, at 48 kHz. The springs run at an eighth of it.

| Constant | Value | Origin |
|---|---|---|
| Op amps | 3 MHz, stop 1.5 V below their supply | data sheet of the TL072 |
| Op amp of the output | 1 MHz | data sheet of the MC1436 |
| Diodes | 1N914 for all small ones, a red light | the drawing does not name them |
| Photocell | the curve of Hamamatsu's P873-13, 1 MΩ in the dark | the drawing does not name it. The voltage after the limiter asks for about 1 MΩ |
| Supply | 40 V, 2.2 Ω, 2200 µF for each half | drawing; the ohms are ours |
| Loudest voltage at the speaker | 0.75 V below the supply, and 0.47 Ω | our SPICE model with every transistor |
| Springs | a medium pan with a first coil of 600 Ω | the voltages on the drawing ask for such a coil |

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "Fenda85", "Fenda85 circuit" and "Fenda85 cost". References from `tests/spice/fenda_85.py`, where ngspice solves the whole amp at once with every transistor of the power amp, plucked notes.

Against the test voltages on the drawing, in SPICE with the two capacitors of the drawing:

| Step | Drawing | SPICE |
|---|---|---|
| Guitar to the first op amp | 3.87 | 3.85 |
| Limiter to the filter behind it | 0.242 | 0.243 |
| Filter to the tone controls | 2.95 | 2.76 |
| Tone controls to the power amp | 0.080 | 0.080 |
| Power amp to the speaker | 21.2 | 21.7 with 11.5 Ω |
| Power into 8 Ω | 63 W at 5 % distortion | 65 W below 1 %, 68 W where it starts to clip |

Only the step with Gain differs more: 4.2 on the drawing, 5.3 with the taper that the drawing prints. The pots of that amp may not have been exact.

| Case | Note, peak voltage | Settings | Difference to SPICE | Test limit |
|---|---|---|---|---|
| clean | 196 Hz, 0.1 V | Clean 50, Treble / Mid / Bass 60 / 40 / 50 | -50.4 dB | -48 |
| loud | 110 Hz, 0.2 V | Clean 100, 70 / 70 / 40 | -43.2 dB | -41 |
| drive | 146.8 Hz, 0.05 V | Gain 50, Limiter 0, Presence 60, Volume 30 | -47.3 dB | -45 |
| limiter | 196 Hz, 0.1 V | Gain 80, Limiter 70, Volume 40, Mid Boost | -42.4 dB | -38 |
| full | 82.4 Hz, 0.2 V | Gain 100, Limiter 30, Volume 100, 70 / 80 / 70, Mid Boost | -33.0 dB | -31 |

| Check | Limit | Measured |
|---|---|---|
| Power into 8 Ω at 1 kHz, below 12 % distortion | 56 to 84 W | 74 W |
| Power at most | below 124 W | 92 W |
| At rest | the supply within 0.1 V | passes |
| Calm without a signal | with every cabinet, four settings | passes |
| Unwanted sound, everything at 100 %, Limiter at 0, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz | -110 / -54 / -41 dB | -124 / -57 / -44 dB |
| Every switch is quiet itself | -60 dB | passes |
| Every knob does what its name says | 2 dB | passes |
| CPU, stereo at 48 kHz, one amp with its cabinet | 25 % of one core | 4.8 % on Linux with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- Nobody has compared it with a real Eighty-Five, and nobody has judged it by ear yet.
- The drawing is that of the Studio 85. That the Eighty-Five has the same circuit is the word of one owner who opened his amp and compared [2].
- **The light and photocell of the limiter are not named.** How strongly it limits depends little on them, but how fast it does is ours.
- **The speaker is not the real one.** The amp hears the current through it, so the cabinet matters more here than with other amps.
- The diodes, the pan and the ohms of the supply are not on the drawing.
- The real amp limits the current of its output at about 6 A. Ours does not.

## 8. Sources

1. Fender, schematic diagram of the amplifier Studio 85, 028051 revision B, 10-22-87, with test voltages: https://elektrotanya.com/fender_studio-85.gif/download.html
2. SSGuitar forum, an owner compares an Eighty-Five with that drawing: https://www.ssguitar.com/index.php?topic=5143.0
3. Mountain Music Exchange, photos of an Eighty-Five from the front, behind and both sides: https://www.mountainmusicexchange.com/used-fender-deluxe-red-knob-12212026.html
4. Rivington Guitars, photos of one from about 1989: https://www.gbase.com/gear/fender-eighty-five-2-channel-combo-amp-1989-black-red-knob
