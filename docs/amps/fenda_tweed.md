# Fenda Tweed

<img src="images/fenda_tweed.webp" alt="Fenda Tweed" width="720">

Guitar amp after the Fender Deluxe 5E3 of 1955, 15 watts. Origins are explained in the [index](../README.md).

## How to use it

A small amp that is hardly ever clean, and very loud for its size. Warm and round when low, rough by the middle of the knob, and a sagging roar at the end. It has no bass, middle or presence knob. All its sounds come from three knobs that change each other.

- **Place:** after overdrive and fuzz, before delay and reverb. All amps and cabinets are one block in the row.
- **Inst. Vol:** volume of the bright channel. Most of its travel changes the distortion, not the loudness.
- **Mic. Vol.:** volume of the dark channel. **It also changes the bright one, even with nothing in its jacks:** up to about 60 % it hardly matters, near the end it takes nearly everything away. That is the wiring of the real amp, and players use it as a second tone knob.
- **Tone:** down, it takes treble away. Up, it lets middle and treble go around the volume knob, so the amp gets louder and dirtier as well.
- **Inputs:** click a jack to move the cable there. The lower jacks, 1, are the loud ones. The upper ones, 2, take half, for a cleaner sound.
- **Both channels at once:** click between the upper Inst. and the lower Mic. jack. A short cable then joins them. The click on it, or on another jack, takes it out.
- **Level** (below the amp): loudness only. The sound stays the same.

| To get | Input | Inst. / Mic. | Tone | Factory preset |
|---|---|---|---|---|
| Everything open, as loud as it gets | both | 100 / 75 % | 80 % | Barn In A Gale |
| Rhythm guitar at the edge | Inst. 1 | 62 / 30 % | 60 % | Three Knobs Is Plenty |
| Nearly clean, for picking | Inst. 2 | 42 / 0 % | 65 % | Kitchen Session |

## 1. Exact model

| | |
|---|---|
| Maker and model | Fender, Deluxe, model 5E3, built from 1955 [2] to 1960 |
| Circuit we follow | Fender's schematic and Fender's layout drawing, both "Model 5E3" with the mark "F-EE" [1]. We compared every value on both: they agree. The schematic leaves out the capacitor between the halves of V2, the layout has it: 20 nF |
| Tubes | One 12AY7 and one 12AX7 in the preamp and phase inverter, two 6V6GT, one 5Y3GT as rectifier. The label inside both amps in the photos says the same |
| Looks | Drawn after photos of amps of 1956 [4] and 1957 [3] |
| Speaker it was built with | One Jensen P12R, 8 ohms: [1x12 Open P12R](../cabs/p12r_1x12.md) here |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 15 W | what the seller of both amps in our photos writes [3] [4]. Others say about 12 W [5]. The drawings have none |
| Mains | 110 V, 85 W | label inside the amps in the photos [3] [4] |
| Voltages | none. The layout says "values shown + or - 20 %", but shows none | [1] |
| Voltages, by others | 370 V at the anodes of the power tubes, 295 V at their screens, 250 V for the rest, 19 V at the cathodes of the power tubes | a well known description of the circuit [5] |
| First supply | about 395 V with a winding of 2 x 355 V, about 365 V with 2 x 330 V | drawing of a replacement transformer [6] |

## 3. Circuit

All values: the two drawings [1]. They give the parts no numbers, so the names here are ours.

### Preamp

| Part | Value | Function | In our model |
|---|---|---|---|
| Jacks | 68 kΩ each, 1 MΩ to ground | Jack 1: two side by side, 34 kΩ. Jack 2: a divider by two | yes |
| V1, anodes and cathodes | 12AY7, 100 kΩ each, 820 Ω and 25 µF for both | One half for each channel. Less gain than a 12AX7 | yes, with the resistor that both share |
| Into the volume knobs | 0.1 µF each | Five times that of the Bassman, so all the bass comes through and the amp gets soft with it | yes |
| Inst. Vol, Mic. Vol. | 1 MΩ each, wired the wrong way round: the signal enters at the wiper, and the end of the track goes to V2 | So each knob loads the other channel, and turned to the end it connects its own V1 straight to the next grid | yes |
| Tone | 1 MΩ, wiper at the grid of V2, 500 pF at one end from the Inst. wiper, 5 nF at the other to ground | One end lets treble around the volume knob, the other takes it away | yes |
| V2, first half | 12AX7, 100 kΩ, 1.5 kΩ with 25 µF | Second gain stage | yes |

### Power amp

| Part | Value | Function | In our model |
|---|---|---|---|
| Into the phase inverter | 20 nF, 1 MΩ | | yes |
| V2, second half | 12AX7, 56 kΩ above, 1.5 kΩ and 56 kΩ below | Phase inverter: the same signal at its anode and, the other way round, at its cathode | yes |
| To the power tubes | 0.1 µF, 220 kΩ, 1.5 kΩ each | Loud notes charge the capacitors, and the amp chokes for a moment | yes |
| Power tubes | two 6V6GT, screens straight at their supply | | yes |
| Their cathodes | 250 Ω and 25 µF for both | Loud notes raise the voltage there, and the amp gets softer | yes |
| Feedback | none | | |
| Output transformer | no name on the drawings | | from the data sheet of a replacement, see below |

### Supply

| Part | Value | Function | In our model |
|---|---|---|---|
| Rectifier | 5Y3GT | Loses about four times as much voltage as the GZ34 of the Bassman, so it sags more | yes, from its data sheet |
| 16 µF, 5 kΩ, 16 µF, 22 kΩ, 16 µF | | Anodes, screens, then V1 and V2 | yes |
| Hum of the mains | | | no |
| Ground switch | | | no |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Tone | 1 MΩ | 60 % | position of the wiper, 15 % of the resistance at half | drawings; the curve is ours |
| Inst. Volume | 1 MΩ | 60 % | 15 % at half | drawings; the curve is ours |
| Mic. Volume | 1 MΩ | 30 % | 15 % at half | drawings; the curve is ours |
| Input | four jacks | Inst. 1 | one jack, or both channels with a cable from Inst. 2 to Mic. 1 | drawings; the cable is a habit of players |
| Power | switch and lamp | on | takes the amp and its cabinet out | ours |

Defaults are ours.

The front follows photos of an amp of 1956 [4] and one of 1957 [3]: light tweed with its stripes falling to the right, the chrome panel with round upper corners, the same order from Ground to the Mic. jacks, numbers from 1 to 12, chicken head knobs, the jacks with 2 above and 1 below, the name plate with its four screws and a town under the name, brown cloth with pale lines. The name is our own, in a free font, and the town is Covilhã, where Portugal weaves its wool. On the real amp the panel is on top, and is read from behind. Here it lies above the name plate, as if the box was folded open. It is larger than the real one, so that the knobs are large enough for a mouse, and only a strip of the cloth is shown. The handle is left out. Chrome mirrors the room, so its brown is that of the photos. The Ground switch and the fuse are only painted.

Level in dB for very quiet notes, through the 1x12 Open P12R with its microphone as preset. Inst. channel, jack 1, Inst. Vol and Tone at 50 %, Mic. Vol. at 0 %:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| As above | -13.9 | 7.2 | 9.6 | 2.1 | 1.3 | 3.2 | 5.7 | -9.8 |
| Tone 0 / 100 % | -13.2 / -13.7 | 7.9 / 10.2 | 9.0 / 14.9 | -2.0 / 9.1 | -7.7 / 10.0 | -11.6 / 13.1 | -14.8 / 16.5 | -34.7 / 2.0 |
| Inst. Vol 25 / 100 % | -17.8 / -5.0 | 3.9 / 18.9 | 6.5 / 22.9 | -0.8 / 15.5 | -1.5 / 14.3 | 0.4 / 16.0 | 3.0 / 18.9 | -12.6 / 4.2 |
| Mic. Vol. 50 / 100 %, nothing in its jacks | -14.4 / -33.4 | 7.0 / -10.6 | 9.4 / -6.2 | 2.0 / -12.5 | 1.2 / -13.0 | 3.0 / -10.9 | 5.6 / -8.0 | -9.9 / -22.7 |
| Jack 2 | -20.0 | 1.2 | 3.6 | -3.9 | -4.7 | -2.9 | -0.3 | -15.8 |
| Mic. channel instead, at 50 % | -14.2 | 6.4 | 7.4 | -2.0 | -4.0 | -2.6 | -0.1 | -15.7 |
| Both, each at 50 % | -9.4 | 11.7 | 13.5 | 5.3 | 4.2 | 5.9 | 8.3 | -7.6 |

## 5. How our code models it

| File | Role |
|---|---|
| `amps/fenda_tweed/FendaTweedCircuit.*` | The circuit |
| `amps/fenda_tweed/FendaTweed.cpp` | Knobs, jacks, layout |
| `amps/shared/FourJacks.h` | The jacks and the cable, shared with [Marechal 1959](marechal_1959.md) and [Fenda Baixista](fenda_baixista.md) |
| `render/amps/fenda_tweed.json`, `render/tweed.py` | The front, and its tweed, cloth and chrome |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h` | As for [Marechal 800-2203](marechal_800_2203.md) and [Fenda Baixista](fenda_baixista.md) |

- The amp is cut in three: both halves of V1 with the inputs and all three knobs, V2 up to the grids of the power tubes, and the power tubes with transformer and speaker. Every part includes the grids of the next tube. All three knobs are solved together, so they change each other as they do in the real amp.
- The rectifier is calculated without its hum, as in [Fenda Baixista](fenda_baixista.md).
- 192 kHz inside, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| 12AX7, 6V6GT | As in [Marechal 800-2203](marechal_800_2203.md) and [Fenda Príncipe](fenda_principe.md) | others, manual |
| 12AY7 | As in [Fenda Baixista](fenda_baixista.md) | manual |
| 5Y3GT | 50 V at 125 mA, growing with the power of two thirds: 200 V at one ampere | manual: RCA, July 1961 [7]. RCA's example, 360 V from 2 x 350 V at 125 mA, comes out as 359 V |
| Winding in front of it | 2 x 380 V without load, 137 Ω: 102 of its own and 35 from the primary | manual: Hammond 290BBX [8], made to replace the one of the 5E3 |
| Output transformer | 8500 Ω to 8 Ω, 24 H, wire 300 Ω and 0.450 Ω | manual: Hammond 1750E [9], which Hammond lists for this amp [10]. The original may differ |
| Its leakage | 17.4 mH | derived, as in [Fenda Príncipe](fenda_principe.md), because the sheet contradicts itself |
| Its capacitance | 0.5 nF | ours, an estimate |
| Capacitance from grid to plate | 2.0 pF in V1, 2.3 pF in V2, a part of it wiring | manual; the wiring is ours |

At rest the model has 399, 344 and 252 V at the three supplies and 22.0 V at the cathodes of the power tubes, 44 mA for each with its screen. V1 has 124 V at its anodes and 2.1 V at its cathodes, V2 171 and 1.2 V, and the phase inverter 209 V above and 44.5 V below. The first supply agrees with the 395 V of [6]. The values of [5] are 7 % and 14 % lower for anodes and screens, and the same for the preamp. Fender allows 20 %.

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "FendaTweed", "FendaTweed circuit" and "FendaTweed cost". References from `tests/spice/fenda_tweed.py`, where ngspice solves the whole amp at once, with real windings and the rectifier, plucked notes.

| Case | Note, peak voltage | Input | Inst. / Mic. / Tone | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| clean | 196 Hz, 50 mV | Mic. 1 | 0 / 30 / 50 | -65.3 dB | -63.5 |
| crunch | 110 Hz, 0.2 V | Inst. 1 | 60 / 0 / 60 | -55.3 dB | -53.5 |
| both | 146.8 Hz, 0.2 V | both | 50 / 60 / 30 | -55.9 dB | -54 |
| quiet | 440 Hz, 10 mV | Inst. 2 | 50 / 0 / 0 | -59.5 dB | -58 |
| full | 82.4 Hz, 0.6 V | both | 100 / 100 / 100 | -45.7 dB | -44 |

| Check | Limit | Measured |
|---|---|---|
| Power into a resistor at 1 kHz, below 12 % distortion | 14 to 24 W | 21.2 W |
| Power at most | below 40 W | 26 W |
| At rest | the three supplies within 3 %, 44 mA per tube with its screen, 22 V at the cathodes | passes |
| Unwanted sound, both volumes at 70 and 50 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz | -73 / -55 / -43 dB | -77 / -59 / -46 dB |
| After a loud note with every cabinet at six settings, movement from step to step | below 50 mV | 0.01 mV |
| Moving the cable between the jacks | -60 dB, with the second cable -27 dB | -145 dB, with the second cable -35 dB |
| Every knob does what its name says | 2 dB | passes |
| CPU, stereo at 48 kHz, one amp with its cabinet | 15 % of one core | 7 % on Linux with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- Nobody has compared it with a real Deluxe, and nobody has judged it by ear yet.
- 21.2 W before 12 % distortion is more than the 12 to 15 W that people write. We use a mains transformer of today at 120 V. The real one was made for 110 V, and small transformers lose more than ours. Expect a real one to give up a little sooner.
- High notes at full volume contain sound that is not harmonic, a side effect of calculating in steps: around -46 dB at 2.6 kHz.
- The drawings do not say which curve the pots have. With another one, the same sounds sit elsewhere on the knobs.
- The amp hums a little in reality, and this one does not.

## 8. Sources

1. Fender, schematic and layout of the Deluxe 5E3: https://schematicheaven.net/fenderamps/deluxe_5e3_schem.pdf
2. Guitar World, history of the tweed Deluxe: https://guitarworld.com/features/classic-gear-fender-tweed-deluxe
3. Photos of an amp of 1957: https://www.chicagomusicexchange.com/products/fender-deluxe-5e3-narrow-panel-15-watt-1x12-guitar-2571766
4. Photos of an amp of 1956: https://www.chicagomusicexchange.com/products/fender-deluxe-5e3-narrow-panel-15-watt-1x12-guitar-2632805
5. Rob Robinette, How the 5E3 Deluxe works: https://robrobinette.com/How_The_5E3_Deluxe_Works.htm
6. Magnetic Components, ClassicTone 40-18078: https://www.stewmac.com/globalassets/video-and-ideas/online-resources/pickups-and-electronics/classictone-transformers-wiring-diagrams/classictone-universal-power-transformer-for-fender-tweed-deluxe
7. RCA, 5Y3GT: https://frank.pocnet.net/sheets/049/5/5Y3GT.pdf
8. Hammond 290BBX, drawing: https://www.hammfg.com/files/parts/pdf/290BBX.pdf
9. Hammond 1750E, data sheet: https://www.hammfg.com/files/parts/pdf/1750E.pdf
10. Hammond, table of the 1750 series: https://media.onlinecomponents.com/productfiles/mf-ham/1750.pdf
