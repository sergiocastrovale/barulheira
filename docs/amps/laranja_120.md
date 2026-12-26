# Laranja 120

<img src="images/laranja_120.webp" alt="Laranja 120" width="720">

Guitar amp after the Orange OR120 Graphic Mk II of 1974, the head with the little pictures. Origins are explained in the [index](../README.md).

## How to use it

Thick, woolly and loud, with one gain knob and no master. Peter Green, Paul Kossoff and Jimmy Page were photographed in front of one [11]. With a fuzz before it, it does stoner and doom.

- **Place:** after fuzz and overdrive, before echo and reverb. All amps and cabinets are one block in the row.
- **Gain:** the volume knob of the real amp. There is no master, so the power tubes always join in: clean below 30 %, crunch around 50 %, thick fuzz above 70 %.
- **H.F. Drive:** treble and bite of the power amp, like Presence on others. It does more than on other amps.
- **F.A.C.:** a switch with six positions. 1 has all the bass, and each further one takes more of it away. 1 and 2 for thick single guitars, 3 and 4 for a band, 5 and 6 for a thin, cutting sound.
- **Hz:** bass. **Khz:** treble. Both reach far, and Khz above 70 % is very bright.
- **Input:** click a jack to move the cable there. Hi is the loud one, Lo takes half.
- **Echo:** the two jacks are only painted. Put an echo behind the amp in the row instead.
- **Level** (below the amp): loudness only. The sound stays the same.

| To get | Input | F.A.C. | Hz / Khz | H.F. Drive / Gain | Factory preset |
|---|---|---|---|---|---|
| Slow riffs with a Big Muff, tuned down | Hi | 2 | 52 / 58 % | 46 / 52 % | Sweet Leaf Tea |
| Wall of open chords | Hi | 3 | 48 / 64 % | 58 / 66 % | Be There Then |
| Blues lead with a tail of echo | Hi | 3 | 46 / 56 % | 64 / 74 % | Green Mandarin |

## 1. Exact model

| | |
|---|---|
| Maker and model | Orange, 120 Watt Graphic Mk II (OR120), January 1974 |
| Circuit we follow | The maker's drawing of 10 January 1974, with its voltages [1] |
| Tubes | Two ECC83, four EL34 |
| Looks | Drawn after photos of a head of 1974 with the number 12557 [8] |
| Cabinet it is meant for | 15 ohms, a 4x12 with Celestions, [4x12 Greenback](../cabs/g12m_4x12.md) here |

We compared three drawings of the maker:

| Part | Here, January 1974 [1] | 1972 [2] | Later parts list [3] |
|---|---|---|---|
| V2A to V2B | connected directly | through a capacitor, with 1 MΩ and 1.5 kΩ at V2B | directly |
| Anode resistor of V2A | 340 kΩ, with 390 kΩ written beside it. We use 390 kΩ | 100 kΩ | 390 kΩ |
| Grid resistor of V2A | 1 MΩ | 220 kΩ | 220 kΩ |
| H.F. Drive | 0.47 µF | a coil of 2 mH | 0.47 µF |
| Treble capacitors | 1.5 nF, 10 nF | | 330 pF, 2.2 nF |
| Lower bass capacitor | 22 nF | | 10 nF |

The drawing calls Gain "Volume" and H.F. Drive "Boost".

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 120 W | the maker, also as its name [1] |
| Supply | 480 V at the anodes, 470 V at the screens, 370 V for V2, 330 V for V1 | drawing [1] |
| Bias | -37 V | drawing [1] |
| Output transformer | 1800 Ω from anode to anode | two makers of replacements [4] [5] |
| F.A.C. | "Frequency analysing control", with "tones ranging from a thick chunky sound to a breath taking presence" | the manual of the 1970s, quoted by an owner [6] |

The maker says today that F.A.C. "subtracts increasing amounts of low end from the tone", and that nobody there knows the meaning of its name any more [7].

## 3. Circuit

All values: drawing [1], unless noted.

### Preamp

| Part | Value | Function | In our model |
|---|---|---|---|
| Resistors at the jacks | 68 kΩ each | Hi: both side by side. Lo: a divider by two | yes |
| V1A | ECC83, 220 kΩ, 2.2 kΩ, 47 µF, grid resistor 220 kΩ | First gain stage | yes |
| Hz | 100 kΩ, pot 1 MΩ logarithmic with 2.2 nF and 22 nF, 22 kΩ | Bass | yes |
| Khz | 1.5 nF, pot 1 MΩ logarithmic, 10 nF | Treble. 100 kΩ join it with the bass | yes |
| Gain | 1 MΩ logarithmic, 330 pF | Volume, brighter when low | yes |
| V1B | ECC83, 220 kΩ, 2.2 kΩ, 47 µF | Second gain stage | yes |
| F.A.C. | 68 nF, then none to five of 4.7 nF, 4.7 nF, 2.2 nF, 1 nF, 330 pF in a row | Fewer farads, less bass | yes |
| Echo, slave jacks | 100 kΩ each | For other devices | left out, open like without a plug |

### Power amp

| Part | Value | Function | In our model |
|---|---|---|---|
| V2A | ECC83, 390 kΩ with 1 nF, 1.5 kΩ, grid resistor 1 MΩ | Amplifies a lot, and gets the feedback at its cathode | yes |
| Feedback | 15 kΩ from the 15 Ω winding | Makes the amp firmer | yes |
| H.F. Drive | 1 kΩ linear, 0.47 µF | Takes treble out of the feedback | yes |
| V2B | ECC83, 100 kΩ above and below | Phase inverter without gain | yes |
| Couplings, grid resistors | 68 nF, 220 kΩ, 2.2 kΩ each | To the power tubes. They are weak drivers, so loud notes shift the bias and the sound gets fuzzy | yes |
| V3 to V6 | EL34, 1 kΩ at each screen | Power tubes | yes, two and two as one |
| Output transformer | 1800 Ω | | partly estimated, see below |

### Supply

| Part | Value | Function | In our model |
|---|---|---|---|
| Capacitors | two of 100 µF in a row | Anodes | yes |
| Choke | two of 32 µF in a row behind it, with 100 kΩ each | Screens | yes, 5 H and 360 Ω |
| 33 kΩ, 33 kΩ | 16 µF each | V2, then V1 | yes |
| Mains transformer, bridge | two windings of 180 V | Voltage falls while the amp plays loud | as 370 V, 28 Ω and eight diodes |
| Bias supply | | | as -37 V that never move |
| Hum of the mains | | | no |

## 4. Controls

| Control | Part | Default | Mapping | Origin |
|---|---|---|---|---|
| F.A.C. | switch with six positions | 2 | one capacitor more in the row with each | drawing. The picture shows no numbers, ours count from full bass at the left |
| Hz, Khz | 1 MΩ logarithmic each | 50 %, 60 % | 15 % at half | drawing; the taper is ours |
| H.F. Drive | 1 kΩ linear | 50 % | divider | drawing |
| Gain | 1 MΩ logarithmic | 60 % | 15 % at half | drawing; the taper is ours |
| Input | two jacks | Hi | | drawing |
| Power | switch and lamp | on | takes the amp and its cabinet out | ours |

Defaults are ours. That F.A.C. is thick at the left comes from an owner who leaves it "in the furthest left position" for a full sound [6].

The front follows photos of a head of 1974 with the number 12557 [8]: orange cloth with black corners, two chrome bars before a white panel, the frames, the strip with the little pictures over the black one, two jacks, the wide knobs with a dot on the skirt and their scales, the two small ones, the echo jacks, the lamp and the switch in its black nut, all in the same order. The name is ours, in letters that we drew after the style of the real ones. So is the coat of arms: sardines hold a shield with a caravel, an orange tree and a rooster. The box is lower than the real one so that the controls are large enough for a mouse, and the handle on top is left out.

Level in dB for very quiet notes, through the 4x12 Greenback with its microphone as preset. Hi jack, every other knob at 50 %:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| Every knob at 50 %, F.A.C. at 1 | -12.7 | 4.5 | 8.6 | 6.4 | 8.2 | 12.2 | 14.8 | -1.0 |
| F.A.C. at 2 | -14.0 | 4.2 | 8.5 | 6.4 | 8.1 | 12.2 | 14.8 | -1.0 |
| F.A.C. at 3 | -16.3 | 3.4 | 8.3 | 6.4 | 8.1 | 12.1 | 14.7 | -1.1 |
| F.A.C. at 4 | -20.3 | 1.1 | 7.4 | 6.1 | 8.0 | 12.0 | 14.7 | -1.1 |
| F.A.C. at 5 | -24.8 | -3.1 | 4.8 | 5.0 | 7.5 | 11.8 | 14.5 | -1.3 |
| F.A.C. at 6 | -30.4 | -9.7 | -1.2 | 0.9 | 5.3 | 10.7 | 13.9 | -1.7 |
| Hz 0 / 100 % | -18.7 / -2.1 | 1.1 / 11.0 | 6.4 / 11.6 | 5.2 / 7.4 | 7.6 / 8.5 | 12.0 / 12.3 | 14.8 / 14.8 | -1.0 / -1.0 |
| Khz 0 / 100 % | -11.9 / -12.0 | 4.7 / 6.7 | 7.0 / 13.9 | 1.1 / 15.4 | -2.0 / 19.7 | -3.6 / 25.3 | -6.6 / 28.8 | -27.4 / 13.5 |
| H.F. Drive 0 / 100 % | -12.8 / -12.2 | 4.4 / 5.1 | 8.4 / 9.6 | 5.9 / 8.1 | 7.0 / 11.5 | 9.9 / 18.8 | 11.7 / 26.4 | -4.3 / 13.6 |
| Gain 25 / 100 % | -23.4 / 3.8 | -6.1 / 20.9 | -1.9 / 24.7 | -3.7 / 21.3 | -1.3 / 20.6 | 3.9 / 21.0 | 8.6 / 20.9 | -5.4 / 3.8 |
| Lo jack | -18.7 | -1.5 | 2.6 | 0.5 | 2.2 | 6.2 | 8.8 | -7.0 |

## 5. How our code models it

| File | Role |
|---|---|
| `amps/laranja_120/Laranja120Circuit.*` | The circuit |
| `amps/laranja_120/Laranja120.cpp` | Knobs, switches, layout |
| `render/amps/laranja_120.json`, `render/parts.py` | The front |
| `render/fonts/laranja.py` | Draws the letters of the name |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h` | As for [Marechal 800-2203](marechal_800_2203.md) |

- The amp is cut in four: V1A with the tone controls and Gain, V1B with F.A.C., V2, and the power tubes with transformer and speaker. Every part includes the grid of the next tube.
- V2A amplifies much more than the first tube of other phase inverters, and all of that is inside the feedback. With the usual delay of one step it would oscillate with some cabinets when H.F. Drive is at 0. So V2 and the power tubes run twice per step, at 384 kHz, and `fromSpeaker` predicts a part of what still comes late.
- The rest runs at 192 kHz, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| ECC83, EL34 | As in Marechal 800-2203 | see [Marechal 800-2203](marechal_800_2203.md) |
| Output transformer, ohms | 1800 Ω | manual of a replacement [4]. Another maker has 1850 Ω [5] |
| Its wire | 27 Ω and 0.24 Ω | others: measured on a replacement sold by Matamp [9]. The second winding is derived with the same share |
| Its leakage | 8.44 mH | derived: Hammond 1750U [10], scaled to 1800 Ω |
| Its inductance | 30 H | ours, an estimate: a quarter of the 125 H that the replacement has at 240 V and 50 Hz [4], because small signals see less |
| Its capacitance | 2 nF | ours, an estimate |
| Mains transformer and wire | 28 Ω, 370 V | derived: they give the voltages of the drawing |
| Choke | 5 H, 360 Ω | the ohms are derived from the 480 and 470 V of the drawing, the henries are ours |
| Diodes | 5 V at one ampere | ours, usual for four in a row |
| Capacitance from grid to plate | 2.3 pF: 1.6 pF in the tube, the rest wiring | manual; the wiring is ours |

Voltages at rest:

| Place | Drawing [1] | Our model |
|---|---|---|
| Anodes, screens, V2, V1 | 480, 470, 370, 330 V | 477, 466, 369, 326 V |
| Plates of V1A and V1B | 170 V | 181 V |
| Plate of V2B | 275 V | 280 V |
| Plate of V2A | 57 V | 88 V |

The 57 V do not fit the 275 V beside them. Those mean 95 V over the 100 kΩ below V2B, and its grid, which is the plate of V2A, must be close to that. A meter that loads the 390 kΩ would explain it.

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "Laranja120", "Laranja120 circuit" and "Laranja120 cost". References from `tests/spice/laranja_120.py`, where ngspice solves the whole amp at once, plucked notes.

| Case | Note, peak voltage | Input, F.A.C. | Hz / Khz / H.F. Drive / Gain | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| clean | 196 Hz, 0.05 V | Lo, 1 | 50 / 50 / 50 / 40 | -44.4 dB | -42 |
| thin | 110 Hz, 0.1 V | Lo, 5 | 30 / 80 / 100 / 60 | -40.3 dB | -38 |
| crunch | 110 Hz, 0.2 V | Hi, 3 | 60 / 60 / 30 / 60 | -47.1 dB | -44 |
| full | 82.4 Hz, 0.5 V | Hi, 1 | 100 / 100 / 100 / 100 | -33.5 dB | -31.5 |

What is left in "full" are spikes of a few microseconds, when the coil of the transformer lets go of a power tube. Below 3 kHz every band is at -45 dB or better.

| Check | Limit | Measured |
|---|---|---|
| Power into a 16 Ω resistor at 1 kHz, below 12 % distortion | 110 to 160 W | 138 W |
| Power at most | below 200 W | 167 W |
| At rest | the voltages of the drawing within 3 %, 60.8 mA per tube | passes |
| Unwanted sound, Gain at 70 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz | -72 / -39 / -23 dB | -77 / -45 / -26 dB |
| After a loud note with every cabinet at six settings, movement from step to step | below 50 mV | 0.11 mV |
| Turning F.A.C. | -60 dB | -68 dB |
| Every knob does what its name says | 2 dB | passes |
| CPU, stereo at 48 kHz, one amp with its cabinet | 25 % of one core | 13 % on Linux with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- Nobody has compared it with a real OR120, and nobody has judged it by ear yet.
- With -37 V as drawn, each average EL34 takes 61 mA with its screen, about 26 W at the anode. That is a little more than the tube is made for, but the drawing asks for that voltage.
- The output transformer of the real amp is not published. We know its ohms from replacements, and estimate its inductance and its capacitance.
- High notes with a lot of gain contain sound that is not harmonic, a side effect of calculating in steps: around -26 dB at 2.6 kHz.
- The bias supply of a real amp gives way by a few volts when the amp is overdriven for seconds. Ours does not.
- Amps of 1972 and before have another phase inverter, see above, and break up differently.

## 8. Sources

1. Orange, drawing "120 Watt Graphic Mk II", 10 January 1974: http://www.orangefieldguide.com/OFG_SCHEM/OR120schem_74.gif, also as page 2 of https://el34world.com/charts/Schematics/files/Orange/Orange_graphic_mkii_120.pdf
2. Orange, drawing of 1972: page 1 of the same file. Drawn again by B. Hickmott, 2004: https://el34world.com/charts/Schematics/files/Orange/Orange_graphic_mkii_or120.pdf
3. Orange, drawing with list of parts, after 1974: page 3 of the same file
4. Tube-Town, output transformer TT-otOR120: https://media.tubetown.net/info/datenblaetter/transformatoren/tt-otOR120.pdf
5. Tube Amp Doctor, output transformer for Orange 120 W amps: https://www.tubeampdoctor.com/en/output-transf.-for-orange-120w-amps
6. Orange forum, two owners about F.A.C.: https://forum.orangeamps.com/viewtopic.php?p=50
7. Orange, "The OR120 from 1974", part 1: https://orangeamps.com/articles/the-or120-from-1974-history-legacy-and-maintenance-part-1/
8. Photos of a head of 1974: https://www.gbase.com/gear/orange-or120-1974-
9. The Amp Garage, resistance of a Matamp output transformer: https://ampgarage.com/forum/viewtopic.php?t=30396
10. Hammond 1750U, data sheet: https://www.farnell.com/datasheets/4011642.pdf
11. Players in front of it: https://musicradar.com/how-to/how-to-get-classic-orange-or120-tones-using-guitar-modelling
