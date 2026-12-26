# Amparo B-15

<img src="images/amparo_b15.webp" alt="Amparo B-15" width="720">

Bass amp after the Ampeg B-15NC Portaflex of early 1965, the one whose top flips into its cabinet. Origins are explained in the [index](../README.md).

## How to use it

Round, warm and close, with a soft growl when pushed. James Jamerson played one in the clubs of Detroit, with bass turned full up and treble half way. Donald "Duck" Dunn recorded with one at Stax [11] [12].

- **Place:** after a compressor or fuzz. All amps and cabinets are one block in the row.
- **Input:** click a jack to move the cable there. Bass is the normal one. Guitar is 4 dB quieter and belongs to the same knobs. Inst goes straight into the second channel.
- **Volume 1, Treble 1, Bass 1:** for the jacks Guitar and Bass. With a loud bass note of 0.25 V: 3 % distortion at 45 %, 10 % at 55 % and 20 % at 65 %.
- **Volume 2, Treble 2, Bass 2:** for the jack Inst. The two channels are the same.
- **Treble** at 50 % is close to flat, and so is **Bass**. Both reach far: 15 % makes a difference.
- **Knobs of the empty channel:** its Treble and Bass hang on the same wire and change the sound by up to 1 dB, like in the real amp. Its Volume does nothing.
- **Standby, Ground Switch:** only painted.
- **Level** (below the amp): loudness only. The sound stays the same.

| To get | Input | Volume | Treble / Bass | Factory preset |
|---|---|---|---|---|
| Motown, flat strings and a thumb | Bass | 34 % | 50 / 100 % | Motown Thumb |
| Memphis soul, a little brighter | Bass | 42 % | 62 / 55 % | Dock Of The Bass |
| Rock bass with growl | Inst | 68 % | 66 / 45 % | Flip Top Growl |

## 1. Exact model

| | |
|---|---|
| Maker and model | Ampeg, Portaflex B-15NC, January 1965 |
| Circuit we follow | The maker's drawing "Model B-12NC - B-15NC" of "1 65", which is glued into the amp of our photos [1] |
| Tubes | Three 6SL7GT, two 6L6GC, a rectifier 5AR4 |
| Looks | Drawn after photos of the amp whose drawing we follow, number 004052 [1], and of a second one [10] |
| Cabinet it is meant for | The closed one below it with one 15-inch Jensen, [1x15 C15N](../cabs/b15_1x15.md) |

The B-15 changed nearly every year. We compared the drawing with two others of the maker, and with three that Joe Piazza drew from other amps:

| Part | Here, January 1965 [1] | November 1964 [2] | Rev. C, later [3] |
|---|---|---|---|
| Tone controls | behind Volume | before it | behind it |
| First and second tube | 470 kΩ and 5.6 kΩ, 220 kΩ and 2.2 kΩ | 470 kΩ and 2.2 kΩ, 470 kΩ and 5.6 kΩ | as here |
| Treble capacitors | 470 pF, 4.7 nF | the same | the same |
| Power tubes | own bias, 36 V at the cathodes | the same | fixed bias of -50 V |
| Phase inverter | 47 kΩ at each plate | the same | 120 kΩ |
| Switches for more treble and bass | none | none | Ultra High, Ultra Low |

The drawings of Joe Piazza have treble capacitors of 47 and 470 pF [4]. There a decimal point must have moved: all three of the maker say 470 pF and 4.7 nF. With those the knob reaches from +16 to -20 dB at 5 kHz, with the smaller ones only from +6 to -4 dB. Ampeg gives ±18 dB for 1964 and +18 to -30 dB for 1966, "flattest at the center position" [5].

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 25 W with this kind of bias, 30 W with fixed bias | Ampeg, about its new edition of both [5] |
| Voltages | 440 V behind the rectifier, 430 V at the plates, 425 V at the screens, 36 V at the cathodes | drawing [1] |
| Phase inverter | 300 and 280 V at the plates, 3 and 2.8 V at the cathodes | drawing [1] |
| Channels | 165 and 175 V at the plates, 2.2 and 2 V at the cathodes | drawing [1] |
| Output transformer | 6500 Ω from plate to plate, OT-208 | table of an owner [6]; a maker of replacements names the same type for the B-15 [7] |

## 3. Circuit

All values: drawing [1].

### Each of the two channels

| Part | Value | Function | In our model |
|---|---|---|---|
| Jacks | 120 kΩ at Guitar, 120 kΩ and 5.6 MΩ at Bass, 2.2 MΩ at Inst | Guitar is quieter because of the 220 kΩ of the empty jack beside it | yes |
| First tube | half a 6SL7GT, 470 kΩ, 5.6 kΩ without capacitor | First gain stage | yes |
| Volume | 22 nF, 1 MΩ logarithmic | | yes |
| Second tube | half a 6SL7GT, 220 kΩ, 2.2 kΩ without capacitor | Second gain stage | yes |
| Bass | 220 kΩ, 1 MΩ with 1 nF and 10 nF, 22 kΩ, 270 kΩ to ground | | yes |
| Treble | 470 pF, 1 MΩ, 4.7 nF, 120 kΩ | | yes |
| 270 kΩ | | Joins the channels | yes, with the knobs of the empty channel behind it |

### Power amp

| Part | Value | Function | In our model |
|---|---|---|---|
| Phase inverter | 6SL7GT, 47 kΩ each, 220 Ω, 1 kΩ with 25 µF | The first half amplifies, the second one turns its sound around | yes |
| Between them | 470 kΩ, 510 kΩ, 22 nF, 470 kΩ | Take from both plates, so the second half corrects itself | yes |
| Feedback | 10 kΩ from the 16 Ω winding | Makes the amp firmer | yes |
| Couplings | 22 nF, 270 kΩ, 1 kΩ each | To the power tubes | yes |
| Power tubes | two 6L6GC, 250 Ω with 50 µF at their cathodes | Their bias moves when the amp plays loud | yes |
| Output transformer | 6500 Ω | | partly estimated, see below |

### Supply

| Part | Value | Function | In our model |
|---|---|---|---|
| 5AR4 | | Rectifier | yes, voltage falls while the amp plays loud |
| Capacitors | 40 µF, 1 kΩ, 40 µF | Plates, then screens, which share 1.5 kΩ | yes |
| Two branches | 22 kΩ and 20 µF each | Phase inverter, channels | yes |
| Lamps | | Light the name on the clear sheet | as the light of the power switch |
| Tremolo of the B-12NC | | Not in the B-15NC | left out |
| Hum of the mains | | | no |

## 4. Controls

| Control | Part | Default | Mapping | Origin |
|---|---|---|---|---|
| Volume 1, 2 | 1 MΩ logarithmic | 40 % | 15 % at half | drawing; the taper is ours. Rev. C has a linear one [3] |
| Treble 1, 2 | 1 MΩ logarithmic | 50 % | 10 % at half | drawing, and Rev. C for "log" [3]. 10 % makes the middle flattest, as Ampeg says |
| Bass 1, 2 | 1 MΩ logarithmic | 50 % | 10 % at half | the same |
| Input | three jacks | Bass | | drawing |
| Power | switch and lit name | on | takes the amp and its cabinet out | ours |

Defaults are ours. The drawing does not name its jacks. They stand in the same order as on the panel, and the photo of the inside shows two resistors at the middle one, like the drawing.

The front follows photos of an amp with the number 004052 [1], and of a second one for the print on its panel [10]: the chrome chassis on its black board, the two black transformer boxes, the cage with the tubes behind it, the clear sheet with the lit name, three jacks, six black knobs with a bar, the white lines behind them, three switches and two screws, all in the same order and place. We drew the two names after the lettering of the real ones, the second one is Portuguese for a small hatch. The transformers are lower than the real ones, so that the controls are large enough for a mouse.

Level in dB for very quiet notes, through the 1x15 C15N with its microphone as preset. Bass jack, Volume 1 at 40 %, everything else at 50 %:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| Volume 1 at 40 %, its Treble and Bass at 50 % | -35.5 | -13.1 | -10.0 | -15.5 | -17.3 | -17.4 | -17.1 | -33.2 |
| Volume 1 20 / 100 % | -45.0 / -15.2 | -22.7 / 7.1 | -19.6 / 10.2 | -25.0 / 4.7 | -26.8 / 2.7 | -26.9 / 2.4 | -26.5 / 2.0 | -42.2 / -15.3 |
| Bass 1 0 / 100 % | -43.0 / -23.1 | -17.7 / -4.5 | -12.8 / -6.5 | -17.2 / -15.8 | -18.3 / -18.1 | -17.8 / -17.7 | -17.2 / -17.1 | -33.2 / -33.2 |
| Treble 1 0 / 100 % | -35.2 / -36.1 | -12.4 / -12.9 | -9.2 / -7.7 | -15.8 / -10.0 | -20.7 / -8.2 | -25.9 / -4.3 | -31.4 / -1.4 | -53.0 / -16.2 |
| Treble 2 of the empty channel 0 / 100 % | -35.4 / -35.5 | -13.1 / -12.8 | -10.1 / -9.4 | -15.9 / -14.8 | -18.0 / -16.7 | -18.2 / -17.0 | -18.0 / -17.0 | -34.2 / -33.2 |
| Guitar jack | -39.2 | -16.8 | -13.8 | -19.2 | -21.0 | -21.1 | -20.7 | -36.4 |
| Instrument jack, Volume 2 at 40 % | -35.3 | -12.9 | -9.9 | -15.3 | -17.1 | -17.1 | -16.6 | -32.0 |

## 5. How our code models it

| File | Role |
|---|---|
| `amps/amparo_b15/AmparoB15Circuit.*` | The circuit |
| `amps/amparo_b15/AmparoB15.cpp` | Knobs, switches, layout |
| `render/amps/amparo_b15.json`, `render/parts.py`, `render/wedge.py` | The front and its knob |
| `render/fonts/amparo.py` | Draws the letters of the names |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h` | As for [Marechal 800-2203](marechal_800_2203.md), with a new tube, the 6SL7GT |

- The amp is cut in four: the first tube of the channel, the second one with the tone controls of both channels, the phase inverter, and the power tubes with transformer and speaker. Every part includes the grid of the next tube.
- Only the channel with the cable is calculated as tubes. The other one is silent, so its second tube is a resistor of 117 kΩ behind its tone controls, which load the first channel like the real ones.
- Everything runs at 192 kHz, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| 6SL7GT | A law with five numbers | fitted to the curves of General Electric [8]. Below 3 mA it lies on them. At -2 V and 250 V: 2.31 mA (sheet: 2.3), 1.585 mA/V (1.6), amplification 78 (70). The curves of the sheet itself show about 80 for the small currents in this amp |
| 6L6GC, 5AR4 | As in the Fenda amps | see [Fenda Luxo](fenda_luxo.md) |
| Output transformer, ohms | 6500 Ω | table of an owner [6] |
| Its wire | 278 Ω and 0.41 Ω | derived: the first makes the 10 V between supply and plates on the drawing |
| Its leakage, its inductance | 13.3 mH, 21.1 H | derived: Hammond 1750H [9], 6600 Ω, scaled |
| Its capacitance | 0.5 nF | ours, an estimate |
| Mains transformer and wire | 84 Ω, 370 V | ours: they make the 440 V of the drawing |
| Capacitance from grid to plate | 3.5 pF: 2.8 pF in the tube, the rest wiring | sheet [8]; the wiring is ours |

Voltages at rest:

| Place | Drawing [1] | Our model |
|---|---|---|
| Behind the rectifier, plates of the power tubes | 440, 430 V | 440, 432 V |
| Their screens | 425 V | 413 V |
| Cathodes of the power tubes | 36 V | 32.8 V |
| Plates of the phase inverter | 300, 280 V | 291, 283 V |
| Its cathodes | 3, 2.8 V | 3.0, 2.8 V |
| First tube, plate and cathode | 165, 2.2 V | 175, 2.3 V |
| Second tube, plate and cathode | 175, 2 V | 176, 1.9 V |

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "AmparoB15", "AmparoB15 circuit" and "AmparoB15 cost". References from `tests/spice/amparo_b15.py`, where ngspice solves the whole amp at once, plucked notes.

| Case | Note, peak voltage | Input | Channel 1: Volume / Treble / Bass | Channel 2 | Difference to SPICE | Test limit |
|---|---|---|---|---|---|---|
| clean | 98 Hz, 0.1 V | Bass | 30 / 50 / 50 | 0 / 50 / 50 | -54.3 dB | -51.5 |
| guitar | 196 Hz, 0.2 V | Guitar | 60 / 80 / 30 | 0 / 0 / 100 | -52.8 dB | -49.5 |
| instrument | 110 Hz, 0.1 V | Inst | 50 / 100 / 0 | 70 / 30 / 80 | -57.5 dB | -54 |
| full | 55 Hz, 0.5 V | Bass | 100 / 100 / 100 | 100 / 100 / 100 | -29.6 dB | -27.5 |

What is left in "full" are spikes of a few microseconds, when the coil of the transformer lets go of a power tube. Below 3 kHz every band is at -35 dB or better.

| Check | Limit | Measured |
|---|---|---|
| Power into an 8 Ω resistor at 1 kHz, below 12 % distortion | 25 to 45 W | 31.6 W |
| Power at most | below 60 W | 37 W |
| At rest | the voltages of our SPICE model within 3 %, 65.5 mA per power tube | passes |
| Unwanted sound, Volume, Treble and Bass at 100 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz | -110 / -98 / -74 dB | -118 / -106 / -80 dB |
| After a loud note with every cabinet at six settings, movement from step to step | below 50 mV | 0.002 mV |
| Moving the cable to another jack | -60 dB | -69 dB |
| Every knob does what its name says | 2 dB | passes |
| CPU, stereo at 48 kHz, one amp with its cabinet | 25 % of one core | 7 % on Linux with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- Nobody has compared it with a real B-15, and nobody has judged it by ear yet.
- The output transformer is not published. We know its ohms only from a table, and estimate its inductance and its capacitance.
- The cathodes of the power tubes have 3 V less than on the drawing, and the screens 12 V less. An average 6L6GC takes a little less current through its plate and more through its screen than the ones that Ampeg measured.
- Which resistor belongs to which jack follows from the order of the drawing and from a photo, nobody wrote it down.
- The cabinet is closed, because the size of the vent in the real one is published nowhere.
- Other years sound different. Before 1965 the tone controls came before Volume, and later the bias is fixed and there is more power.

## 8. Sources

1. Ampeg, drawing "Model B-12NC - B-15NC", January 1965, and photos of the amp it is glued into: https://www.gbase.com/gear/ampeg-b-15n-portaflex-1964-blue, the drawing: https://guitars.gbase.com/aza/user/gear/ampeg-b-15n-portaflex-blue-tlK7LqI.jpg. It is sold as one of 1964
2. Ampeg, drawing "Model B-12NC - B-15NC", November 1964, listed as B-12NC in its library: https://ampeg.com/support/schematics.html
3. Ampeg, "Model B15N schematic diagram (Rev. C)", listed as B-15NC in the same place
4. Joe Piazza, drawings of 1962, 1964 and 1968: http://www.schematicheaven.net/ampegamps/b15n_portaflex.pdf, https://drtube.com/schematics/ampeg/b12nc-jp.gif, http://www.schematicheaven.net/ampegamps/b15nf_portaflex.pdf
5. Ampeg, manual of the Heritage B-15N, a new edition with the circuits of 1964 and 1966: https://ampeg.com/pdf/manuals/Heritage_B_15N_OM.pdf
6. Music Electronics Forum, table of Ampeg output transformers: https://music-electronics-forum.com/forum/amplification/guitar-amps/vintage-amps/17824-?p=244499
7. Mercury Magnetics, output transformer for the B-15, OT-208: https://www.mercurymagnetics.com/mmpn/ab15-o/
8. General Electric, 6SL7GT, ET-T1450, 1956: https://frank.pocnet.net/sheets/093/6/6SL7GT.pdf
9. Hammond 1750H, data sheet: https://www.hammfg.com/files/parts/pdf/1750H.pdf
10. Photos of another one, also sold as of 1964, that show the lines and letters on the panel better: https://www.gbase.com/powered/rivington-guitars/gear/ampeg-b-15-portaflex-bass-amp-1964-black
11. Guitar World, who played a B-15: https://guitarworld.com/features/ampeg-b15-portaflex
12. Yamaha, "Back to bassics: the Ampeg story": https://hub.yamaha.com/guitars/bass/back-to-bassics-the-ampeg-story
