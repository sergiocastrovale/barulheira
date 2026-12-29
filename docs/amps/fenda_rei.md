# Fenda Rei

<img src="images/fenda_rei.webp" alt="Fenda Rei" width="720">

Guitar amp after the Fender Vibro-King, 60 watts. Origins are explained in the [index](../README.md).

## How to use it

A loud clean amp of the nineties that growls when you open it. Its springs sit in front of everything else, like the separate reverb units of the sixties. So the reverb gets dirty together with the guitar, instead of floating on top.

- **Place:** after overdrive and fuzz, before delay. It has its own reverb. All amps and cabinets are one block in the row.
- **Dwell:** how hard the springs are hit. Low is a short splash, high is long, dense and dripping.
- **Mix:** from the guitar alone at 0 to the springs alone at 100 %.
- **Tone** (left): the brightness of the springs only.
- **Volume:** clean to about 35 %, rough from 50 %. It also makes the reverb a little drier, as in the real amp.
- **Fat:** click the small switch. More gain and more of everything, about 7 dB.
- **Intensity and Speed:** the tremolo. Intensity does most of its work near the end of the knob.
- **Inputs:** click a jack to move the cable there. Jack 2 takes half, for a cleaner sound.
- **Power:** click the red jewel.
- **Level** (below the amp): loudness only. The sound stays the same.

| To get | Volume | Treble | Bass | Mid | Fat | Dwell | Mix | Tone |
|---|---|---|---|---|---|---|---|---|
| Surf | 30 % | 65 % | 30 % | 40 % | off | 75 % | 45 % | 65 % |
| Clean with a little room | 30 % | 55 % | 35 % | 50 % | off | 35 % | 20 % | 50 % |
| Blues lead that bites | 60 % | 60 % | 25 % | 55 % | on | 40 % | 20 % | 30 % |

## 1. Exact model

| | |
|---|---|
| Maker and model | Fender Custom Shop, Vibro-King, one 6L6GC pair and three 10-inch speakers, introduced in 1993 |
| Circuit we follow | Fender's service manual with the drawing 041253 in revision F, its parts list and its explanation of the circuit [1] |
| Tubes | Five 12AX7, one 6V6GT for the springs, two 6L6GC |
| Looks | Drawn after photos of a blonde amp of 1993 [2] |
| Speakers it was built with | [3x10 Open P10R](../cabs/p10r_3x10.md) here |

The manual holds several revisions. What changed between the first and ours:

| | Revision A, 1993 | Revision F, ours |
|---|---|---|
| Tube for the springs | EL84 (6BQ5) with 680 Ω | 6V6GT with 330 Ω |
| Intensity | 250 kΩ | 5 MΩ |
| Fat, when off | 100 kΩ | 22 kΩ |
| Capacitor in front of Volume | 10 nF | 6.8 nF |

So the amp in the photos is older than the circuit. Its front is the same.

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 60 W | manual [1] |
| Speakers | three of 8 Ω and 30 W, at an output for 2 Ω | parts list [1] |
| Voltages | 465 V at the anodes, 464 V at the screens, 392 V for the 12AX7, 232 V in the middle of the big capacitors | drawing [1] |

## 3. Circuit

All values: drawing in revision F [1].

### Preamp

| Part | Value | Function | In our model |
|---|---|---|---|
| Jacks | 10 kΩ twice, 1 MΩ to ground | Jack 1: both side by side. Jack 2: a divider by two | yes |
| V1, first half | Cathode follower, 47 nF, 2.2 MΩ twice, 100 kΩ | Carries the guitar past the springs | yes |
| Mix, Tone | 250 kΩ, 50 kΩ, 250 pF, 10 nF, 220 kΩ | | yes |
| V4, first half | 100 kΩ, 1.5 kΩ, 22 µF | Gain | yes |
| Fat | 22 kΩ in series with that capacitor, or nothing | Less gain when off | yes |
| Volume | 220 nF, 6.8 nF, 500 kΩ, two pots on one shaft | The second one lowers the springs, when the first one makes everything louder | yes |
| V4, second half | 100 kΩ, 1.5 kΩ, 0.47 µF | Drives the tone controls | yes |
| Tone controls | 150 pF, 100 kΩ, 47 nF, 22 nF, 250 kΩ, 250 kΩ, 25 kΩ | | yes |
| Send and Return | two jacks behind the springs | For effects | no |

### Reverb

| Part | Value | Function | In our model |
|---|---|---|---|
| V1, second half | 100 kΩ, 1.5 kΩ, 2.2 µF, 2.2 nF | Gain, without the lows | yes |
| Dwell | 500 kΩ | How hard the springs are hit | yes |
| V3 | 6V6GT, 330 Ω, 100 µF, its screen at half the voltage of the anodes | Pushes the springs, much harder than the 12AT7 of older amps | yes |
| Transformer, springs | | | the transformer from the data sheet of its replacement, the springs as in the [index](README.md) |
| V2 | 100 kΩ, 1.5 kΩ, 22 µF | Lifts what comes back | yes |

### Tremolo

| Part | Value | Function | In our model |
|---|---|---|---|
| Oscillator | 12AX7, 220 kΩ, 2.7 kΩ, 22 nF, 10 nF twice, Speed 5 MΩ | | yes, see the [index](README.md) |
| Lamp and light resistors | 100 kΩ, 10 MΩ, one neon lamp with two light resistors side by side | | yes, with estimates |
| Intensity | 5 MΩ | How much of the signal they can take away | yes |

### Power amp and supply

| Part | Value | Function | In our model |
|---|---|---|---|
| Phase inverter | 12AX7, 91 kΩ, 100 kΩ, 820 Ω, 39 kΩ, no feedback from the speaker | Without feedback the tone is looser, and the amp slides into distortion | yes |
| To the power tubes | 47 nF, 220 kΩ, 1.5 kΩ each | | yes |
| Power tubes | two 6L6GC, 470 Ω at each screen, fixed bias | | yes |
| Two diodes at the transformer | | Stop its voltage from swinging below ground | yes |
| Supply | silicon diodes, 220 µF twice in a row, choke, 1.2 kΩ, 10 kΩ, 47 µF each | | yes |
| Hum of the mains | | | no |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Dwell | 500 kΩ | 40 % | straight | drawing, parts list |
| Mix | 250 kΩ | 30 % | straight | the same |
| Tone | 50 kΩ | 50 % | straight | the same |
| Volume | 500 kΩ, double | 35 % | straight | the same |
| Treble | 250 kΩ | 60 % | straight | the same |
| Bass | 250 kΩ | 30 % | straight | the same |
| Middle | 25 kΩ | 50 % | straight | the same |
| Speed | 5 MΩ | 60 % | 3.2 to 7.9 Hz | the same |
| Intensity | 5 MΩ | 0 % | straight | the same |
| Fat | switch | off | | drawing |
| Input | two jacks | 1 | | drawing |
| Power | the red jewel | on | takes the amp and its cabinet out. The real switch is on the back | ours |

The parts list calls the pots linear. Defaults are ours.

The front follows photos of a blonde amp of 1993 [2]: rough blond covering, metal corners, the dark brown panel with a white frame and two lines that divide it into reverb, amp and tremolo, tall cream knobs, the sliding switch for Fat between two screws, the name in script above the jewel, dark plum cloth, and the name plate with its long tail. The names are our own, in free fonts. We show it as a head without its speakers. There the panel sits above the cloth in the same way.

Level in dB for very quiet notes, through the 3x10 Open P10R with its microphone as preset. Mix, Dwell and Intensity at 0 %, the rest at the defaults:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| Defaults | -14.0 | 12.5 | 9.6 | 8.6 | 7.3 | 17.9 | 23.4 | 12.1 |
| Treble 0 / 100 % | -13.3 / -14.5 | 13.3 / 12.0 | 10.7 / 8.9 | 10.3 / 7.7 | 8.0 / 8.5 | 13.4 / 20.5 | 14.9 / 26.1 | 1.9 / 14.9 |
| Bass 0 / 100 % | -25.8 / -9.5 | 1.8 / 15.1 | 1.6 / 10.1 | 5.4 / 7.8 | 8.3 / 6.8 | 18.7 / 17.8 | 23.7 / 23.4 | 12.2 / 12.1 |
| Middle 0 / 100 % | -15.4 / -12.9 | 11.0 / 13.7 | 7.7 / 11.3 | 4.4 / 11.6 | -2.8 / 11.4 | 14.7 / 20.2 | 21.8 / 24.7 | 11.0 / 13.0 |
| Fat on | -7.5 | 19.4 | 16.9 | 15.9 | 14.7 | 25.3 | 30.8 | 19.6 |
| Volume 70 % | -8.0 | 18.5 | 15.6 | 14.6 | 13.3 | 23.9 | 29.4 | 18.0 |
| Jack 2 | -20.0 | 6.5 | 3.6 | 2.6 | 1.3 | 11.9 | 17.4 | 6.1 |

## 5. How our code models it

| File | Role |
|---|---|
| `amps/fenda_rei/FendaReiCircuit.*` | The amp, from the jacks to the speaker |
| `amps/fenda_rei/FendaReiSprings.*` | The tubes around the springs |
| `amps/fenda_rei/FendaRei.cpp` | Knobs, jacks, layout |
| `amps/shared/Tremolo.*`, `core/dsp/Springs.*` | Tremolo and springs |
| `render/amps/fenda_rei.json` | The front |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h` | As for [Marechal 800-2203](marechal_800_2203.md) |

- The amp is cut in front of every tube but the first. Every part includes the grid of the next tube.
- A cut makes the capacitance between grid and plate of the next tube act like a negative resistance while that tube is cut off. With Volume at 100 % that was enough for the model to ring by itself near 15 kHz, which SPICE does not do. A resistor in series with that capacitance (`NextGrid::calmingOhms`) cancels it, at the second half of V4 by a half and at the phase inverter by a fifth, which is as much as it needs.
- 192 kHz inside, at 48 kHz. The springs and their tubes run at a quarter of that, because the springs carry nothing above 4.5 kHz.

| Constant | Value | Origin |
|---|---|---|
| 12AX7, 6L6GC, 6V6GT | As in [Fenda Dupla](fenda_dupla.md) and [Fenda Príncipe](fenda_principe.md) | others, manual |
| Output transformer | 4150 Ω to 2 Ω, 11.3 H, wire 94.6 Ω and 0.14 Ω, leakage 5.16 mH | manual: Hammond 1750KA [3], sold as the replacement for Fender's part [6]. The original may differ |
| Its capacitance | 1 nF | ours, an estimate |
| Transformer of the springs | 5482 Ω to 8 Ω, 6.54 H, wire 254.6 Ω and 0.42 Ω, leakage 174 mH | manual: Hammond 1750B [4], as above |
| Mains transformer | 348.7 V without load, 15.2 Ω | manual: Hammond 290SX [5], as above |
| Choke | 4 H, 100 Ω | ours, usual for this part |
| Lamp | lights at 65 V, as in Fenda Dupla | ours, an estimate |

At rest the model has 472, 467 and 371 V, against 465, 464 and 392 V on the drawing, and 48 mA in each power tube. The middle of the big capacitors feeds the screen of V3 with 235 V, against 232 V.

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "FendaRei", "FendaRei circuit", "FendaRei cost" and "Tremolos". References from `tests/spice/fenda_rei.py`, where ngspice solves the whole amp at once, with real windings and the rectifier, plucked notes, without the springs.

| Case | Note, peak voltage | Volume | Other knobs | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| clean | 196 Hz, 50 mV | 30 % | Mix 0 | -49.6 dB | -46 |
| record | 146.8 Hz, 0.15 V | 60 % | Mix 20 %, Fat on | -39.7 dB | -38 |
| mixed | 440 Hz, 20 mV | 50 % | Mix 70 %, Tone 100 % | -43.9 dB | -42.5 |
| full | 82.4 Hz, 0.5 V | 100 % | all tone controls at 100 %, Fat on | -30.9 dB | -28.5 |

| Check | Limit | Measured |
|---|---|---|
| Power into a resistor at 1 kHz, below 12 % distortion | 50 to 85 W | 70 W. 41 W below 1 % |
| Power at most | below 110 W | 101 W |
| At rest | the four supplies within 3 %, 48.3 mA in each power tube | passes |
| Unwanted sound, volume at 70 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz | -60 / -44 / -34 dB | -64 / -47 / -36 dB |
| After a loud note with every cabinet at three settings, movement from step to step | below 50 mV | passes |
| Tremolo, slowest and fastest | 3.2 and 7.9 Hz, from SPICE | passes |
| Fat and moving the cable | clicks below -60 dB | passes |
| Every knob does what its name says | 2 dB | passes |
| CPU, stereo at 48 kHz, one amp with its cabinet | 25 % of one core | 10 % on Linux with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- Nobody has compared it with a real Vibro-King, and nobody has judged it by ear yet.
- With everything at 100 % it is 31 dB away from SPICE, more than our smaller amps. The parts that are cut from each other know what the next tube does one step late, and that counts most when all of them clip.
- The 12AX7 get 5 % less voltage than on the drawing.
- The lamp of the tremolo and its light resistors have no data sheet. So Speed is right by calculation, but how deep and how soft the tremolo sounds is an estimate.
- Send and Return are left out, and so is the pedal that switches the tremolo.
- Kicking the amp to make the springs crash is not possible.

## 8. Sources

1. Fender, service manual of the Vibro-King, with its drawings in several revisions: https://el34world.com/charts/Schematics/files/Fender/Fender_vibro_king_manual.pdf
2. Eastside Music Supply, photos of an amp of 1993: https://eastsidemusicsupply.com/products/fender-vibro-king-3x10-combo-amp-blonde-1993
3. Hammond 1750KA, data sheet: https://www.hammfg.com/files/parts/pdf/1750KA.pdf
4. Hammond 1750B, data sheet: https://www.hammfg.com/files/parts/pdf/1750B.pdf
5. Hammond 290SX, drawing: https://www.hammfg.com/files/parts/pdf/290SX.pdf
6. DigiKey, which Hammond transformers replace those of the Vibro-King: https://forum.digikey.com/t/fender-vibro-king-guitar-amp-replacement-transformers/26417
