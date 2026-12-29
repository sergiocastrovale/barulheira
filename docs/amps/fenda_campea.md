# Fenda Campeã

<img src="images/fenda_campea.webp" alt="Fenda Campeã" width="720">

Guitar amp after the Fender Champ-Amp 5F1 of 1957, 5 watts. Origins are explained in the [index](../README.md).

## How to use it

The smallest amp here, made for beginners, and on many famous records: in front of a microphone nobody hears how small it is. Sweet and round when low, a singing bark when open. One knob, one power tube.

- **Place:** after overdrive and fuzz, before delay and reverb. All amps and cabinets are one block in the row.
- **Volume:** clean up to about 40 %, rough from 60 %, fully open above 85 %. The tone hardly changes with it.
- **Inputs:** click a jack to move the cable there. Jack 1 is the loud one. Jack 2 takes half, for a cleaner sound.
- **Power:** click the red lamp.
- **There is no tone knob.** Use the tone knob of the guitar, the position of the microphone, or a treble booster like [Couteiro](../pedals/couteiro.md) in front.
- **Level** (below the amp): loudness only. The sound stays the same.

| To get | Input | Volume | Microphone |
|---|---|---|---|
| Clean with a round attack | 2 | 45 % | Condenser, 40 %, 20 cm |
| Rhythm at the edge | 1 | 55 % | Dynamic, 40 %, 2.5 cm |
| Lead of the seventies | 1 | 85 % | Dynamic, 40 %, 2.5 cm |

## 1. Exact model

| | |
|---|---|
| Maker and model | Fender, Champ-Amp, model 5F1, built from 1956 to 1964 [6] |
| Circuit we follow | Fender's schematic and Fender's layout drawing, both "Model 5F1" with the mark "K-EE" [1]. We compared every value on both: they agree. The layout also has the voltages |
| Tubes | One 12AX7, one 6V6GT, one 5Y3GT as rectifier. The label inside both amps in the photos says the same |
| Looks | Drawn after photos of amps of 1957 [2] and 1960 [3] |
| Speaker it was built with | One with 8 inches: [1x8 Open P8R](../cabs/p8r_1x8.md) here. The first ones had 6 inches, like the amp of 1957 in the photos |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 5 W | a dealer's page for the model [6]. The drawings have none |
| Mains | 110 V, 40 W | label inside the amp in the photos [3] |
| Voltages | 340, 295 and 250 V at the three supplies, 150 V at both anodes and 1.5 V at both cathodes of the 12AX7, 18 V at the cathode of the 6V6GT, all "+ or - 20 %" | layout [1] |

## 3. Circuit

All values: the two drawings [1]. They give the parts no numbers, so the names here are ours.

### Preamp

| Part | Value | Function | In our model |
|---|---|---|---|
| Jacks | 68 kΩ each, 1 MΩ to ground | Jack 1: both side by side, 34 kΩ. Jack 2: a divider by two | yes, without the 1 MΩ, which only loads the guitar |
| V1, first half | 12AX7, 100 kΩ, 1.5 kΩ without a capacitor | Gain | yes |
| Volume | 20 nF, 1 MΩ | | yes |
| V1, second half | 100 kΩ, 1.5 kΩ without a capacitor | Drives the power tube, and gets the feedback at its cathode | yes |

### Power amp

| Part | Value | Function | In our model |
|---|---|---|---|
| Into the power tube | 20 nF, 220 kΩ | Loud notes charge the capacitor, and the amp chokes for a moment | yes |
| Power tube | One 6V6GT, its screen straight at the second supply | One tube does both halves of the wave, so it draws its full current all the time, and one half bends earlier than the other | yes |
| Its cathode | 470 Ω, 25 µF | Loud notes raise the voltage there | yes |
| Feedback | 22 kΩ from the speaker to the cathode of the second half | Less distortion and a firmer cone until the tube is at its end | yes, inside the same equations |
| Output transformer | no name on the drawings | | from the data sheet of a replacement, see below |

### Supply

| Part | Value | Function | In our model |
|---|---|---|---|
| Rectifier | 5Y3GT | | yes, from its data sheet |
| 16 µF, 10 kΩ, 8 µF, 22 kΩ, 8 µF | | Anode, screen, then V1 | yes |
| Hum of the mains | | An amp with a single power tube hums more than others | no |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Volume | 1 MΩ | 60 % | position of the wiper, 15 % of the resistance at half | drawings; the curve is ours |
| Input | two jacks | 1 | | drawings |
| Power | lamp | on | takes the amp and its cabinet out | ours. On the real amp the Volume knob switches it off at its lower end |

Defaults are ours.

The front follows photos of an amp of 1957 [2] and one of 1960 [3]: light tweed with its stripes falling to the right, the chrome panel with round upper corners between two shoulders of the box, the same order from the fuse to jack 2, numbers from 1 to 12, one chicken head knob, the small name plate with a screw on each side and a town under the name, brown cloth with pale lines. The name is our own, in a free font, and the town is Covilhã, where Portugal weaves its wool. On the real amp the panel is on top, and is read from behind. Here it lies above the name plate, as if the box was folded open. It is larger than the real one, and only a strip of the cloth is shown. The handle is left out. Chrome mirrors the room, so its brown is that of the photos. The fuse is only painted.

Level in dB for very quiet notes, through the 1x8 Open P8R with its microphone as preset, jack 1:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| Volume 50 % | -39.4 | -10.0 | -7.2 | -14.8 | -11.8 | -9.4 | -4.6 | -9.6 |
| Volume 25 % | -50.0 | -20.6 | -17.8 | -25.3 | -22.3 | -19.9 | -15.1 | -20.1 |
| Volume 75 % | -30.9 | -1.5 | 1.3 | -6.2 | -3.2 | -0.9 | 3.8 | -1.3 |
| Volume 100 % | -23.0 | 6.5 | 9.2 | 1.7 | 4.7 | 7.1 | 11.9 | 6.9 |
| Jack 2, volume 50 % | -45.4 | -16.0 | -13.2 | -20.8 | -17.8 | -15.4 | -10.6 | -15.6 |

## 5. How our code models it

| File | Role |
|---|---|
| `amps/fenda_campea/FendaCampeaCircuit.*` | The circuit |
| `amps/fenda_campea/FendaCampea.cpp` | Knob, jacks, layout |
| `render/amps/fenda_campea.json`, `render/tweed.py` | The front, and its tweed, cloth and chrome |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h` | As for [Marechal 800-2203](marechal_800_2203.md) and [Fenda Baixista](fenda_baixista.md) |

- The amp is cut once, at the grid of the second half of V1. Everything from there to the speaker is solved together, with the feedback. The other amps have to predict a part of theirs.
- The transformer disappears from the equations as in the other amps, but here with its whole primary behind one tube.
- The supply of V1 is loaded by the currents through its resistors, not by those of the tubes. They differ, because the resistors also charge the coupling capacitors. With the currents of the tubes, the case "full" below was 27 dB further from SPICE.
- The rectifier is calculated without its hum, as in [Fenda Baixista](fenda_baixista.md).
- 192 kHz inside, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| 12AX7, 6V6GT | As in [Marechal 800-2203](marechal_800_2203.md) and [Fenda Príncipe](fenda_principe.md) | others, manual |
| 5Y3GT | As in [Fenda Tweed](fenda_tweed.md) | manual |
| Winding in front of it | 2 x 297 V without load, 141 Ω: 117 of its own and 24 from the primary | manual: Hammond 290AX [5], made to replace the one of small Fender amps, at its taps for 275 V. Those at 325 V would give far more than the 340 V of the drawing |
| Output transformer | 8000 Ω to 3.2 Ω, 20.4 H, wire 330 Ω and 0.295 Ω, leakage 74.5 mH | manual: Hammond 1750C [4], a replacement for the amps of this size. The original may differ |
| Its capacitance | 0.3 nF | ours, an estimate |
| Capacitance from grid to plate | 2.3 pF in V1, 0.7 pF in the power tube | manual; the wiring is ours |

At rest the model has 339, 290 and 253 V at the three supplies and 17.8 V at the cathode of the power tube, which draws 38 mA with its screen. All of it is within 2 % of the drawing. The anodes of V1 have 170 V instead of 150, which is within the 20 % that Fender allows.

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "FendaCampea", "FendaCampea circuit" and "FendaCampea cost". References from `tests/spice/fenda_campea.py`, where ngspice solves the whole amp at once, with real windings and the rectifier, plucked notes.

| Case | Note, peak voltage | Jack | Volume | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| clean | 196 Hz, 50 mV | 2 | 40 % | -70.3 dB | -68 |
| record | 146.8 Hz, 0.15 V | 1 | 60 % | -75.9 dB | -73 |
| quiet | 440 Hz, 10 mV | 1 | 50 % | -60.7 dB | -58 |
| full | 82.4 Hz, 0.5 V | 1 | 100 % | -62.8 dB | -60 |

| Check | Limit | Measured |
|---|---|---|
| Power into a resistor at 1 kHz, below 12 % distortion | 3.5 to 6 W | about 4.5 W |
| Power at most | below 10 W | about 7 W |
| At rest | the three supplies within 3 %, 37.8 mA in the power tube with its screen, 17.8 V at its cathode | passes |
| Unwanted sound, volume at 70 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz | -73 / -55 / -43 dB | passes |
| After a loud note with every cabinet at four settings, movement from step to step | below 50 mV | passes |
| Moving the cable between the jacks | -60 dB | passes |
| Every knob does what its name says | 2 dB | passes |
| CPU, stereo at 48 kHz, one amp with its cabinet | 15 % of one core | 4 % on Linux with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- Nobody has compared it with a real Champ, and nobody has judged it by ear yet.
- The iron of a small transformer with a constant current through it fills up with loud deep notes, which makes them softer and dirtier. Ours never does.
- Earlier and later Champs have other circuits.
- The drawings do not say which curve the pot has. With another one, the same sounds sit elsewhere on the knob.
- The real amp hums, and this one does not.

## 8. Sources

1. Fender, schematic and layout of the Champ-Amp 5F1: https://schematicheaven.net/fenderamps/champ_5f1_schem.pdf
2. True Vintage Guitar, photos of an amp of 1957: https://truevintageguitar.com/products/1957-fender-champ-amp-5f1
3. Retrofret, photos of an amp of 1960: https://retrofret.com/products/fender-champ-amp-5f1-tube-amplifier-1960-8063
4. Hammond 1750C, data sheet: https://www.hammfg.com/files/parts/pdf/1750C.pdf
5. Hammond 290AX, drawing: https://www.hammfg.com/files/parts/pdf/290AX.pdf
6. Reverb, Champ 5F1 with 6 inches, 1956 to 1958, and with 8, 1958 to 1964: https://reverb.com/uk/p/fender-champ-5f1-narrow-panel-5-watt-1x6-guitar-combo-1956-1958 and https://reverb.com/p/fender-champ-5f1-1961
