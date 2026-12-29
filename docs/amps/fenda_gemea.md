# Fenda Gêmea

<img src="images/fenda_gemea.webp" alt="Fenda Gêmea" width="720">

Guitar amp after the Fender Twin-Amp 5F8-A of 1959, 80 watts, the loudest amp of the tweed years. Origins are explained in the [index](../README.md).

## How to use it

The [Fenda Baixista](fenda_baixista.md) with twice the power tubes. It stays clean much longer, with a hard and wide attack, and then turns thick and biting at once. Blues and roots players use it for solos that cut through everything. An overdrive or a booster in front makes it break up earlier.

- **Place:** after overdrive and fuzz, before delay and reverb. All amps and cabinets are one block in the row.
- **Vol. Bright:** volume of the bright channel. At low settings treble goes around the knob, so it stays clear.
- **Vol. Normal:** volume of the dark channel. It is the usual one with a booster in front.
- **Inputs:** click a jack to move the cable there. The lower jacks, 1, are the loud ones. The upper ones, 2, take half.
- **Both channels at once:** click between the upper Bright and the lower Normal jack. A short cable then joins them, and both volume knobs mix. The click on it, or on another jack, takes it out.
- **Treble, Bass, Middle:** in front of the power amp. With a loud amp they change the distortion as much as the sound.
- **Presence:** treble of the power amp.
- **Level** (below the amp): loudness only. The sound stays the same.

| To get | Input | Bright / Normal | Bass / Middle / Treble | Presence | Factory preset |
|---|---|---|---|---|---|
| Clean with a hard attack | Bright 1 | 45 / 0 % | 40 / 60 / 60 % | 40 % | |
| Loud blues lead | Bright 1 | 75 / 0 % | 30 / 70 / 60 % | 40 % | Blues of Exasperation |
| Rock with a booster in front | Normal 1 | 0 / 60 % | 30 / 65 / 65 % | 45 % | Crib Rock |
| Everything up, both channels joined | both | 85 / 70 % | 20 / 70 / 60 % | 30 % | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Fender, Twin-Amp, model 5F8-A, built from 1958 to 1960 [3]. The one with four power tubes, not the earlier Twins with two |
| Circuit we follow | Fender's schematic and Fender's layout drawing, both "Model 5F8-A" [1]. We compared every value: they agree |
| Tubes | One 12AY7 and two 12AX7 in the preamp and phase inverter, four 5881, one GZ34 as rectifier |
| Looks | Drawn after photos of one of 1959 [2] |
| Speakers it was built with | Two Jensen P12N of 8 ohms side by side, 4 ohms [2]: [2x12 Open P12N](../cabs/p12n_2x12.md) here |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 80 to 100 W | a maker of kits [3]. The drawings have none |
| Supplies | 397 V at the anodes of the power tubes, 395 V at their screens, 355 V for V3, 295 V for V1 and V2 | [1] |
| Grids of the power tubes | -41 V | [1] |
| V1 | 145 V at the anodes, 2.2 V at the cathodes | [1] |
| V2 | 165 V at the anode, 1 V at the cathode, 165 V at the cathode of the follower | [1] |
| V3 | 230 and 225 V at the anodes, 28.5 V at the cathodes, 27 V at the tail | [1] |
| Tolerance | All voltages "+ or - 20 %" | [1] |
| Mains transformer | 2 x 300 V AC, under load | [1] |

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
| Feedback, Presence | 56 kΩ, 5 kΩ with 0.1 µF from its wiper to ground | From the speakers. Presence takes treble out of it | yes |
| To the power tubes | 0.1 µF, 0.1 µF, 47 pF between the anodes of V3 | | yes |
| Grids of the power tubes | 220 kΩ a side. Of the two tubes there, one has 1.5 kΩ in front and one has nothing | | as if both had nothing |
| Power tubes, screens | four 5881, 470 Ω each | | yes |
| Output transformer | Fender 45268 | | from the data sheet of one with the same ohms, see below |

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

The front follows the photos [2]: tweed with its stripes falling to the right, the chrome panel with round upper corners, the same order from Ground to Normal, numbers from 1 to 12, chicken head knobs, the red-brown name plate with its four screws, brown cloth with pale lines. Its name is our own, in a free font. On the real amp the panel is on top, and is read from behind. Here it lies above the name plate, as if the box was folded open. It is higher than the real one, so that the knobs are large enough for a mouse, and only a strip of the cloth is shown. The handle is left out. The Ground and Standby switches and the fuse are only painted.

Level in dB for very quiet notes, through the 2x12 Open P12N with its microphone as preset. Bright channel, jack 1, with every other knob at 50 % and Presence at 0 %:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| Every knob at 50 % | -26.7 | -1.9 | 0.4 | -7.5 | -7.0 | -12.9 | 8.6 | -6.8 |
| Bass 0 / 100 % | -37.0 / -23.4 | -10.2 / -0.3 | -5.0 / 0.6 | -8.8 / -8.1 | -5.5 / -7.5 | -12.1 / -13.0 | 8.7 / 8.5 | -6.8 / -6.8 |
| Middle 0 / 100 % | -27.1 / -26.4 | -2.2 / -1.6 | 0.0 / 1.0 | -9.4 / -5.6 | -15.8 / -3.8 | -17.5 / -10.6 | 6.1 / 9.9 | -8.7 / -5.8 |
| Treble 0 / 100 % | -26.4 / -27.1 | -1.7 / -2.2 | 0.8 / -0.1 | -6.6 / -8.4 | -6.8 / -5.7 | -16.6 / -9.4 | 1.6 / 12.5 | -15.3 / -3.0 |
| Presence 100 % | -27.0 | -2.6 | 1.0 | -5.5 | -2.6 | -5.2 | 19.4 | 8.3 |
| Vol. Bright at 25 / 100 % | -36.3 / -9.4 | -11.5 / 15.7 | -9.2 / 18.0 | -17.1 / 10.0 | -16.4 / 10.0 | -21.9 / 2.6 | 0.2 / 20.9 | -14.2 / 1.6 |
| Jack 2 | -32.7 | -7.9 | -5.7 | -13.6 | -13.1 | -19.0 | 2.5 | -12.9 |
| Normal channel instead, at 50 % | -26.7 | -1.9 | 0.3 | -7.7 | -7.7 | -15.2 | 2.9 | -17.1 |
| Both, each at 50 % | -21.5 | 3.3 | 5.5 | -2.5 | -2.4 | -9.3 | 10.2 | -7.2 |

## 5. How our code models it

| File | Role |
|---|---|
| `amps/shared/FourInputCircuit.*` | The circuit. It is shared with [Marechal 1959](marechal_1959.md), [Marechal 45](marechal_45.md) and others: each amp is a list of parts |
| `amps/fenda_gemea/FendaGemeaCircuit.*` | The parts of this one |
| `amps/fenda_gemea/FendaGemea.cpp` | Knobs, jacks, layout |
| `render/amps/fenda_gemea.json`, `render/tweed.py` | The front, and its tweed, cloth and chrome |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h` | As for [Marechal 800-2203](marechal_800_2203.md) |

- The amp is cut in four: both halves of V1 with the inputs and the volume knobs, V2 with the tone controls, V3, and the power tubes with transformer and speaker. Every part includes the grid of the next tube.
- The three small supplies are loaded by the currents through the resistors at the anodes, not by those of the tubes. They differ, because the resistors also charge the coupling capacitors.
- The feedback arrives one step late, 5.2 µs, and `fromSpeaker` predicts part of it. The value is a compromise: closer to SPICE is possible, but then some cabinets make the model whistle.
- The rectifier is calculated without its hum: how much current it gives on average for each voltage at the first capacitor. That is why the amp gets softer while a loud chord rings, and recovers after it.
- 192 kHz inside, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| 12AX7 | As in [Marechal 800-2203](marechal_800_2203.md) | others |
| 12AY7 | 3.0 mA, 1.75 mA/V, factor 43 at -4 V and 250 V | manual: General Electric, July 1963 [4]. Our fit of its curves |
| 5881 | 73 mA, 3.6 mA and 6.0 mA/V at -14, 250 and 250 V. The sheet has 75, 4.3 and 6.1 | manual: Tung-Sol, June 1962 [5]. Our fit of its curves |
| GZ34 | 46 V at one ampere, growing with the power of two thirds | manual: General Electric 5AR4 [6] |
| Winding in front of it | 333 V without load, 75 Ω | ours: a larger transformer than that of Fenda Baixista has less resistance, and the voltage follows from the 397 V of the drawing |
| Output transformer | 2000 Ω to 4 Ω, 2.5 H, leakage 1.31 mH, wire 22.8 Ω and 0.410 Ω | manual: Hammond 1750W, 100 W [7]. It is made for the later Twin Reverb. The seller of a copy of the original 45268 gives 2.1 kΩ to 4 Ω and 100 W [8] |
| Its capacitance | 1.5 nF | ours, an estimate |
| Choke | 3.5 H, 100 Ω | others: a maker of replacements for the 14684 [9]. The resistance is an estimate |
| Capacitance from grid to plate | 2.0 pF in V1, 2.3 pF in V2 and V3, a part of it wiring | manual; the wiring is ours |

At rest the model has 395, 393, 353 and 294 V at the four supplies. V1 has 145 V at its anodes and 2.4 V at its cathodes, V2 169 and 1.0 V, and the follower 170 V. All this is within 3 % of the drawings, but for the cathodes of V1, which have 2.2 V there. V3 is further off: 240 and 232 V at its anodes and 39 V at its cathodes. The drawings do not agree with themselves there. Their anodes mean that 2.8 mA flow through V3, their tail means 1.8 mA. The model has 2.5 mA.

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "FendaGemea", "FendaGemea circuit" and "FendaGemea cost". References from `tests/spice/fenda_gemea.py`, where ngspice solves the whole amp at once, with real windings and the rectifier, plucked notes.

| Case | Note, peak voltage | Input | Bright / Normal / Treble / Bass / Middle / Presence | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| clean | 196 Hz, 30 mV | Normal 1 | 0 / 30 / 50 / 50 / 50 / 50 | -52.1 dB | -50 |
| crunch | 110 Hz, 0.2 V | Bright 1 | 50 / 0 / 60 / 30 / 70 / 40 | -46.7 dB | -44 |
| both | 146.8 Hz, 0.2 V | both | 60 / 40 / 60 / 40 / 60 / 30 | -44.4 dB | -42 |
| record | 196 Hz, 0.2 V | Bright 1 | 80 / 0 / 60 / 40 / 70 / 50 | -40.7 dB | -38 |
| full | 82.4 Hz, 0.6 V | both | 100 / 100 / 100 / 100 / 100 / 100 | -32.1 dB | -30 |

With every knob at 100 % the difference is about 10 %. [Marechal 45](marechal_45.md), which has nearly the same circuit, shows the same. Smaller steps do not help there. It probably comes from cutting the amp in four.

| Check | Limit | Measured |
|---|---|---|
| Power into a resistor at 1 kHz, below 12 % distortion | 65 to 95 W | 68 W |
| Power at most | below 130 W | 85 W |
| At rest | the four supplies within 3 %, 31.9 mA per tube with its screen | passes |
| Unwanted sound, both volumes at 70 and 50 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz | -72 / -56 / -37 dB | -78 / -58 / -39 dB |
| After a loud note with every cabinet at eight settings, movement from step to step | below 50 mV | 0.005 mV |
| Moving the cable between the jacks | -60 dB, with the second cable -27 dB | -152 dB, with the second cable -41 dB |
| Every knob does what its name says | 2 dB | passes |
| CPU, stereo at 48 kHz, one amp with its cabinet | 15 % of one core | 10 % on Linux with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- Nobody has compared it with a real Twin, and nobody has judged it by ear yet.
- **With both channels joined, both volumes near 100 % and Bass above about 85 %, it swings by itself at 20 Hz.** You hardly hear it, but the notes get rough. SPICE does the same, with the same 11 V at the speaker, so it comes from the values of the circuit and not from our way to calculate. The low inductance that Hammond publishes for the transformer may have a part in it, so a real one may stay calm. Bass at 80 % ends it.
- High notes at full volume contain sound that is not harmonic, a side effect of calculating in steps: around -39 dB at 2.6 kHz.
- We found no idle current published. Ours, 32 mA per tube, follows from the -41 V of the drawings and the curves of the 5881.
- Fender allows 20 % for every voltage, and no two of these amps sound the same after sixty years.
- The amp hums a little in reality, and this one does not.

## 8. Sources

1. Fender, schematic and layout of the Twin-Amp 5F8-A: https://el34world.com/charts/Schematics/files/Fender/Fender_twin_5f8a_schem.pdf
2. Photos of an amp of 1959: https://mmguitarbar.com/products/1959-fender-tweed-twin-5f8-a-high-power-vintage-2x12-tube-amp-100-original-circuit-jensen-p12n
3. Mojotone, on the Twin with a narrow panel and high power: https://mojotone.com/blogs/fender-field-guide/fender-narrow-panel-high-power-tweed-twin
4. General Electric, 12AY7: https://frank.pocnet.net/sheets/135/1/12AY7.pdf
5. Tung-Sol, 5881: https://frank.pocnet.net/sheets/127/5/5881.pdf
6. General Electric, 5AR4: https://frank.pocnet.net/sheets/093/5/5AR4.pdf
7. Hammond 1750W, data sheet: https://www.hammfg.com/files/parts/pdf/1750W.pdf
8. Tube Amp Doctor, output transformer 45268: https://www.tubeampdoctor.com/en/output-transf.-for-fender-twin-amp-1958-to-1960
9. Mercury Magnetics, chokes: https://mercurymagnetics.com/product-type/choke
