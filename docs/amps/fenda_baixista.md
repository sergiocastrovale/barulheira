# Fenda Baixista

<img src="images/fenda_baixista.webp" alt="Fenda Baixista" width="720">

Guitar and bass amp after the Fender Bassman 5F6-A of 1958, 40 watts. Origins are explained in the [index](../README.md).

## How to use it

Built for bass, and made famous by guitarists. Clean and full up to about a third of the volume, then a fat growl that follows the pick. Marshall's first amps were copies of it, see [Marechal 1959](marechal_1959.md).

- **Place:** after overdrive and fuzz, before delay and reverb. All amps and cabinets are one block in the row.
- **Vol. Bright:** volume of the bright channel. At low settings treble goes around the knob, so it stays clear.
- **Vol. Normal:** volume of the dark channel. It is the usual one for bass.
- **Inputs:** click a jack to move the cable there. The lower jacks, 1, are the loud ones. The upper ones, 2, take half.
- **Both channels at once:** click between the upper Bright and the lower Normal jack. A short cable then joins them, and both volume knobs mix. The click on it, or on another jack, takes it out.
- **Treble, Bass, Middle:** in front of the power amp. With a loud amp they change the distortion as much as the sound.
- **Presence:** treble of the power amp.
- **Level** (below the amp): loudness only. The sound stays the same.

| To get | Input | Bright / Normal | Bass / Middle / Treble | Presence | Factory preset |
|---|---|---|---|---|---|
| Chicago blues, just breaking up | Bright 1 | 60 / 0 % | 45 / 70 / 60 % | 35 % | Chicago After Hours |
| Loud rhythm guitar, both channels joined | both | 72 / 60 % | 25 / 75 / 65 % | 30 % | Tweed On Ten |
| Rockabilly with a tape echo | Bright 1 | 44 / 0 % | 40 / 50 / 70 % | 55 % | Quiff And Slapback |
| Bass, round and warm | Normal 1 | 0 / 38 % | 60 / 60 / 45 % | 10 % | Fat Tweed Bass |

## 1. Exact model

| | |
|---|---|
| Maker and model | Fender, Bassman, model 5F6-A, built from 1958 to 1960 [10] |
| Circuit we follow | Fender's schematic and Fender's layout drawing, both "Model 5F6-A" [1]. We compared every value we can read on both: they agree |
| Tubes | One 12AY7 and two 12AX7 in the preamp and phase inverter, two 5881, one GZ34 as rectifier |
| Looks | Drawn after photos of an amp of 1959 [2] and of a second one [3] |
| Speakers it was built with | Four Jensen P10R of 8 ohms side by side, 2 ohms: [4x10 Open P10R](../cabs/p10r_4x10.md) here |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 40 W | what the seller of the amp in our photos writes [3]. The drawings have none |
| Supplies | 432 V at the anodes of the power tubes, 430 V at their screens, 385 V for V3, 325 V for V1 and V2 | [1] |
| Grids of the power tubes | -48 V | [1] |
| V1 | 150 V at the anodes, 2.5 V at the cathodes | [1] |
| V2 | 180 V at the anode, 1.2 V at the cathode, 180 V at the cathode of the follower | [1] |
| V3 | 230 V at the lower anode, about 235 V at the upper one (hard to read), 34 V at the cathodes, 32.5 V at the tail | [1] |
| Tolerance | All voltages "+ or - 20 %" | [1] |
| Mains transformer | 2 x 325 V AC, under load | [1] |

## 3. Circuit

All values: the two drawings [1], unless noted. They give the parts no numbers, so the names here are ours.

### Preamp

| Part | Value | Function | In our model |
|---|---|---|---|
| Jacks | 68 kΩ each | Jack 1: two side by side, 34 kΩ. Jack 2: a divider by two | yes |
| V1, anodes and cathodes | 12AY7, 100 kΩ each, 820 Ω and 250 µF for both | One half for each channel. Less gain than a 12AX7 | yes, with the resistor that both share |
| Into the volume knobs | 20 nF each | | yes |
| Vol. Bright | 1 MΩ audio, 100 pF from its top to its wiper | Treble goes around the knob | yes |
| Vol. Normal | 1 MΩ audio | | yes |
| Mixer | 270 kΩ each | Each knob loads the other a little | yes |
| V2, first half | 12AX7, 100 kΩ, 820 Ω without a capacitor | Second gain stage | yes |
| V2, second half | 12AX7, 100 kΩ | Follower, drives the tone controls | yes |
| Tone controls | 250 pF, 56 kΩ, 20 nF, 20 nF | | yes |
| Treble, Bass, Middle | 250 kΩ, 1 MΩ audio, 25 kΩ | | yes |

### Power amp

| Part | Value | Function | In our model |
|---|---|---|---|
| V3, anodes | 12AX7, 82 kΩ, 100 kΩ | Phase inverter | yes |
| Its bias | 470 Ω, 10 kΩ, 1 MΩ, 1 MΩ, 20 nF, 0.1 µF | | yes |
| Feedback, Presence | 27 kΩ, 5 kΩ with 0.1 µF from its wiper to ground | From the speakers. Presence takes treble out of it | yes |
| To the power tubes | 0.1 µF, 0.1 µF, 47 pF between the anodes of V3 | | yes |
| Grids of the power tubes | 220 kΩ each, no other resistor | | yes |
| Power tubes, screens | two 5881, 470 Ω each | | yes |
| Output transformer | Fender 45249 | | from the data sheet of a replacement, see below |

### Supply

| Part | Value | Function | In our model |
|---|---|---|---|
| Rectifier | GZ34 | Its voltage falls more, the more current the amp takes | yes, from its curve |
| Capacitors, choke | 2 x 20 µF, choke, 20 µF | Anodes, then screens | yes, choke 3.5 H and 100 Ω |
| 4.7 kΩ, 10 kΩ | with 20 µF and 8 µF | V3, then V1 and V2 | yes |
| Hum of the mains | | | no |
| Ground switch, Standby | | | no |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Presence | 5 kΩ linear | 40 % | how much of the pot the 0.1 µF bridges | drawings |
| Middle | 25 kΩ linear | 60 % | divider | drawings |
| Bass | 1 MΩ audio | 40 % | 15 % of the resistance at half | drawings; the curve of "audio" is ours |
| Treble | 250 kΩ linear | 60 % | divider | drawings |
| Vol. Bright | 1 MΩ audio | 50 % | 15 % at half | drawings; the curve is ours |
| Vol. Normal | 1 MΩ audio | 40 % | 15 % at half | drawings; the curve is ours |
| Input | four jacks | Bright 1 | one jack, or both channels with a cable from Bright 2 to Normal 1 | drawings; the cable is a habit of players |
| Power | switch and lamp | on | takes the amp and its cabinet out | ours |

Defaults are ours.

The front follows photos of two amps of 1959 and later [2] [3]: tweed with its stripes falling to the right, the chrome panel with round upper corners, the same order from Ground to Normal, numbers from 1 to 12, chicken head knobs, the name plate with its four screws, brown cloth with pale lines. Its name is our own, in a free font. On the real amp the panel is on top, and is read from behind. Here it lies above the name plate, as if the box was folded open. It is higher than the real one, so that the knobs are large enough for a mouse, and only a strip of the cloth is shown. The handle is left out. Chrome mirrors the room, so its brown is that of the photos. The Ground and Standby switches and the fuse are only painted.

Level in dB for very quiet notes, through the 4x10 Open P10R with its microphone as preset. Bright channel, jack 1, with every other knob at 50 % and Presence at 0 %:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| Every knob at 50 % | -20.6 | 0.6 | 0.7 | -8.1 | -11.0 | -6.2 | 0.5 | -11.9 |
| Bass 0 / 100 % | -30.8 / -17.3 | -7.6 / 2.1 | -4.6 / 1.0 | -9.4 / -8.7 | -9.4 / -11.4 | -5.3 / -6.2 | 0.7 / 0.5 | -11.8 / -11.9 |
| Middle 0 / 100 % | -21.0 / -20.3 | 0.3 / 0.9 | 0.4 / 1.4 | -10.0 / -6.2 | -19.3 / -7.7 | -10.7 / -3.9 | -1.9 / 1.9 | -13.8 / -10.8 |
| Treble 0 / 100 % | -20.3 / -20.9 | 0.8 / 0.4 | 1.2 / 0.3 | -7.1 / -8.9 | -10.6 / -9.8 | -9.8 / -2.8 | -6.4 / 4.4 | -20.1 / -8.0 |
| Presence 100 % | -20.9 | 0.1 | 1.9 | -5.8 | -7.1 | -0.2 | 9.6 | 0.4 |
| Vol. Bright at 25 / 100 % | -30.0 / -3.1 | -8.8 / 18.4 | -8.6 / 18.7 | -17.4 / 9.7 | -20.2 / 6.3 | -15.0 / 9.5 | -7.7 / 12.9 | -19.4 / -3.2 |
| Jack 2 | -26.6 | -5.4 | -5.3 | -14.1 | -17.0 | -12.2 | -5.5 | -17.9 |
| Normal channel instead, at 50 % | -20.6 | 0.6 | 0.7 | -8.3 | -11.6 | -8.4 | -5.1 | -21.4 |
| Both, each at 50 % | -13.5 | 7.6 | 7.8 | -1.2 | -4.4 | -0.8 | 3.8 | -10.7 |

## 5. How our code models it

| File | Role |
|---|---|
| `amps/fenda_baixista/FendaBaixistaCircuit.*` | The circuit |
| `amps/fenda_baixista/FendaBaixista.cpp` | Knobs, jacks, layout |
| `amps/shared/FourJacks.h` | The jacks and the cable, shared with Marechal 1959 |
| `render/amps/fenda_baixista.json`, `render/tweed.py` | The front, and its tweed, cloth and chrome |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h` | As for [Marechal 800-2203](marechal_800_2203.md), with new tubes 12AY7 and 5881 and the rectifier |

- The amp is cut in four: both halves of V1 with the inputs and the volume knobs, V2 with the tone controls, V3, and the power tubes with transformer and speaker. Every part includes the grid of the next tube.
- The feedback arrives one step late, 5.2 µs, and `fromSpeaker` predicts part of it.
- The rectifier is calculated without its hum: how much current it gives on average for each voltage at the first capacitor. That is why the amp gets softer while a loud chord rings, and recovers after it.
- 192 kHz inside, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| 12AX7 | As in [Marechal 800-2203](marechal_800_2203.md) | others |
| 12AY7 | 3.0 mA, 1.75 mA/V, factor 43 at -4 V and 250 V | manual: General Electric, July 1963 [4]. Our fit of its curves |
| 5881 | 73 mA, 3.6 mA and 6.0 mA/V at -14, 250 and 250 V. The sheet has 75, 4.3 and 6.1 | manual: Tung-Sol, June 1962 [5]. Our fit of its curves |
| GZ34 | 46 V at one ampere, growing with the power of two thirds | manual: General Electric 5AR4 [6] |
| Winding in front of it | 341 V without load, 100 Ω | ours: 100 Ω is the least that the sheet of the tube asks for, and the voltage follows from the 432 V of the drawing |
| Output transformer | 4000 Ω to 2 Ω, 12.5 H, leakage 3.34 mH, wire 89.4 Ω and 0.180 Ω | manual: Hammond 1750K [7], which Hammond lists for the tweed Bassman [8]. A later list names the 1750L for the 5F6-A, but that one is for 4 ohms. The original may differ |
| Its capacitance | 1 nF | ours, an estimate |
| Choke | 3.5 H, 100 Ω | others: a maker of replacements for the 14684 [9]. The resistance is an estimate |
| Capacitance from grid to plate | 2.0 pF in V1, 2.3 pF in V2 and V3, a part of it wiring | manual; the wiring is ours |

At rest the model has 431, 430, 386 and 321 V at the four supplies. V1 has 159 V at its anodes and 2.7 V at its cathodes, V2 185 and 1.1 V, and the follower 185 V. All this is within 7 % of the drawings. V3 is not: 262 and 253 V at its anodes and 42 V at its cathodes. The drawings do not agree with themselves there. Their anodes mean that 3.4 mA flow through V3, their tail means 2.3 mA. The model has 2.8 mA.

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "FendaBaixista", "FendaBaixista circuit" and "FendaBaixista cost". References from `tests/spice/fenda_baixista.py`, where ngspice solves the whole amp at once, with real windings and the rectifier, plucked notes.

| Case | Note, peak voltage | Input | Bright / Normal / Treble / Bass / Middle / Presence | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| clean | 196 Hz, 50 mV | Normal 1 | 0 / 30 / 50 / 50 / 50 / 50 | -57.8 dB | -56 |
| crunch | 110 Hz, 0.2 V | Bright 1 | 60 / 0 / 60 / 40 / 70 / 40 | -56.9 dB | -55 |
| both | 146.8 Hz, 0.2 V | both | 50 / 60 / 60 / 30 / 60 / 30 | -45.4 dB | -43.5 |
| quiet | 440 Hz, 10 mV | Bright 2 | 60 / 0 / 100 / 20 / 0 / 0 | -44.9 dB | -43 |
| full | 82.4 Hz, 0.6 V | both | 100 / 100 / 100 / 100 / 100 / 100 | -26.3 dB | -24.5 |

With every knob at 100 % the wave jumps from one side to the other, and once in every period it hangs near zero for a moment. There the smallest difference decides which way it goes. A higher rate does not change that. Everywhere else in the wave both agree within about 0.5 V of 40 V.

| Check | Limit | Measured |
|---|---|---|
| Power into a resistor at 1 kHz, below 12 % distortion | 35 to 55 W | 49 W |
| Power at most | below 90 W | 59 W |
| At rest | the four supplies within 3 %, 24 mA per tube with its screen | passes |
| Unwanted sound, both volumes at 70 and 50 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz | -72 / -56 / -39 dB | -82 / -62 / -45 dB |
| After a loud note with every cabinet at six settings, movement from step to step | below 50 mV | 0.03 mV |
| Moving the cable between the jacks | -60 dB, with the second cable -27 dB | -152 dB, with the second cable -41 dB |
| Every knob does what its name says | 2 dB | passes |
| CPU, stereo at 48 kHz, one amp with its cabinet | 15 % of one core | 9 % on Linux with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- Nobody has compared it with a real Bassman, and nobody has judged it by ear yet.
- High notes at full volume contain sound that is not harmonic, a side effect of calculating in steps: around -45 dB at 2.6 kHz.
- The output transformer is a replacement of today. The original may have a little more or less bass and treble.
- We found no idle current published. Ours, 24 mA per tube, follows from the -48 V of the drawings and the curves of the 5881.
- 49 W before 12 % distortion is more than the 40 W it is sold with. Real supplies sag more, or real transformers lose more, than our estimates.
- Fender allows 20 % for every voltage, and no two of these amps sound the same after sixty years.
- The amp hums a little in reality, and this one does not.

## 8. Sources

1. Fender, schematic and layout of the Bassman 5F6-A: https://schematicheaven.net/fenderamps/bassman_5f6a_schem.pdf
2. Photos of an amp of 1959: https://www.chicagomusicexchange.com/products/fender-bassman-1959-2732680
3. Photos of another one: https://www.chicagomusicexchange.com/products/fender-5f6-a-bassman-2-channel-40-watt-4x10-guitar-2663132
4. General Electric, 12AY7: https://frank.pocnet.net/sheets/135/1/12AY7.pdf
5. Tung-Sol, 5881: https://frank.pocnet.net/sheets/127/5/5881.pdf
6. General Electric, 5AR4: https://frank.pocnet.net/sheets/093/5/5AR4.pdf
7. Hammond 1750K, data sheet: https://www.hammfg.com/files/parts/pdf/1750K.pdf
8. Hammond, table of the 1750 series: https://media.onlinecomponents.com/productfiles/mf-ham/1750.pdf
9. Mercury Magnetics, chokes: https://mercurymagnetics.com/product-type/choke
10. Fender, history of the Bassman: https://www.fender.com/articles/gear/going-low-the-history-of-the-bassman
