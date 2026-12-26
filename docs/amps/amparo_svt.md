# Amparo SVT

<img src="images/amparo_svt.webp" alt="Amparo SVT" width="720">

Bass amp after the Ampeg SVT with 6550 tubes, 300 W, as built in the 1970s. Origins are explained in the [index](../README.md).

## How to use it

Huge and clean, with firm lows and a bite that comes in when it is pushed. It appeared in 1969 and was the first bass amp made for big stages [9].

- **Place:** after a compressor or fuzz. All amps and cabinets are one block in the row.
- **Jacks:** click one to move the cable there. One and two are the channels. Bright lets less of the lows in.
- **Cable between both normal jacks:** click below them. The bass then goes through both channels, and each has its own volume and tone.
- **Volume** is very sensitive, like on the real one. Loud bass notes of 0.25 V on channel one: 5 % distortion at 5 %, 10 % at 10 %, 22 % at 15 % and 36 % at 30 %. Channel two has one stage less: 4 % at 10 %, 12 % at 30 %.
- **Midrange** has a switch for its pitch: 220, 800 or 3000 Hz. It takes away or adds up to 20 dB.
- **Ultra Hi:** more highs, up to 16 dB. The further Volume is turned up, the less it does.
- **Ultra Lo of channel one:** + takes out the middle around 600 Hz, so lows and highs stand out. − cuts the lows.
- **Ultra Lo of channel two:** more of the deepest notes, and quieter above them.
- **Polarity:** only painted. **Standby** is at the back and left out.
- **Level** (below the amp): loudness only. The sound stays the same.

| To get | Jack | Volume | Midrange | Switches | Factory preset |
|---|---|---|---|---|---|
| Stage rock with a pick | one, normal | 20 % | 70 % at 800 Hz | none | Stadium Low End |
| Growl of the whole amp | both | 36 and 12 % | 75 % at 800 Hz | Ultra Hi two | Three Hundred Watts |
| Slap and funk | one, normal | 12 % | 50 % | Ultra Lo +, Ultra Hi | Scooped Giant |

## 1. Exact model

| | |
|---|---|
| Maker and model | Ampeg, SVT |
| Circuit we follow | The maker's service manual of 1 May 1977: preamp Rev. D, power amp Rev. J [1] |
| Tubes | Three 12DW7, a 12AX7 and a 6C4 in the preamp. A 12DW7, two 12BH7 and six 6550 in the power amp |
| Looks | Drawn after photos of one sold as "SVT Head 1974 Black Line" [2] |
| Cabinet it is meant for | A closed one with eight 10-inch speakers. We have no recordings of one, so it plays through the closed [1x15 C15N](../cabs/b15_1x15.md) |

The SVT was built for many years. We compared the manual with other drawings:

| Part | Here, 1977 [1] | Others |
|---|---|---|
| Power tubes | 6550 | 6146B in the first ones [6] |
| First tubes | 12DW7 | the same in 1969 [3]. A later drawing of 1982 has 12AX7 and other resistors [4]. The manual tells how to change to those |
| Capacitors at Bright and Treble | 4.7 nF, and 470 pF with 4.7 nF | the same on the maker's drawings. Those of Joe Piazza say 470 pF, and 47 and 470 pF [6] |
| Power amp | as here | the same on the maker's drawing 591720 [4] |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 300 W at least, with less than 3 % distortion, into 4 or 2 Ω, 20 to 20,000 Hz | manual [1] |
| Input for 300 W | 19 mV | manual [1] |
| Input of the power amp for 300 W | 0.25 V | manual [1] |
| Treble, Bass | ±12 dB at 4 kHz, ±12 dB at 40 Hz | manual [1] |
| Midrange | ±20 dB at 220, 800 and 3000 Hz | manual [1] |
| Ultra Hi | +20 dB at 8 kHz, depending on Volume | manual [1] |
| Ultra Lo of channel one | -20 dB at 40 Hz one way, -20 dB at 600 Hz the other way | manual [1] |
| Bias | 72 mV across 1 Ω, which is 24 mA for each power tube | manual [1] |

## 3. Circuit

All values: service manual [1].

### Channel one

| Part | Value | Function | In our model |
|---|---|---|---|
| Jacks | 100 kΩ with 4.7 nF at Bright, 47 kΩ at Normal, 5.6 MΩ | An empty Normal jack is connected to ground, so Bright loses lows | yes |
| First tube | 12DW7: 220 kΩ, 3.3 kΩ, then a cathode follower with 47 kΩ | First gain stage | yes |
| Ultra Lo | 150 kΩ twice, 2 nF three times, 820 kΩ, 68 kΩ | A bridge that cancels 600 Hz, or only two of its capacitors | yes |
| Volume | 1 MΩ linear, Ultra Hi with 500 pF | | yes |
| Second tube | half a 12DW7: 47 kΩ, 1.5 kΩ | Second gain stage | yes |
| Bass, Treble | 1 MΩ logarithmic each, 220 kΩ, 1 nF, 10 nF, 22 kΩ, 120 kΩ, 470 pF, 4.7 nF | | yes |
| Midrange | three halves of 12DW7 in a loop, 50 kΩ, a coil of 0.77 H with two taps, 0.15 µF, 33 nF | The knob moves a tuned coil from one side of the loop to the other | yes |

### Channel two, and where both meet

| Part | Value | Function | In our model |
|---|---|---|---|
| Two halves of a 12AX7 | 220 and 100 kΩ, 3.3 kΩ each | Gain stages before and after Volume | yes |
| Ultra Lo | 1 nF with 10 MΩ, or 0.1 µF with 68 kΩ to ground | | yes, see Caveats |
| Volume, Ultra Hi, Bass, Treble | as in channel one | | yes |
| 6C4 | 100 kΩ from each channel, 1 kΩ, 47 kΩ | Mixes and drives the cable to the power amp | yes |

### Power amp

| Part | Value | Function | In our model |
|---|---|---|---|
| Two diodes 1N456 | after 2 kΩ | Keep the input below about 0.6 V | yes, as 1N914 |
| 12DW7 | 220 kΩ, 2.2 kΩ, then 15 kΩ at the plate and at the cathode | Gain, then two halves of opposite direction | yes, the control for balance set to equal halves |
| Feedback | 47 kΩ with 120 pF from the 4 Ω winding | Makes the amp firm and clean | yes |
| Two 12BH7 | 47 kΩ, 1.8 kΩ, then cathode followers with 47 kΩ to -150 V | Can push the grids of the power tubes far above their usual limit | yes |
| Six 6550 | three each side, 47 kΩ, 5.1 Ω, 22 Ω, 1 Ω | | yes, each three as one |
| Output transformer | 320825-1 | | partly estimated, see below |

### Supply

| Part | Value | Function | In our model |
|---|---|---|---|
| Plates | 660 V, 50 µF, then 8.2 and 15 kΩ to the first tubes | | yes, the voltage falls while the amp plays loud |
| Screens | 350 V, 100 µF, then 1 kΩ to the drivers | | yes |
| -150 V | | Bias and cathode followers | yes, constant |
| Diodes from the screens, 10 Ω at the input | | Protect parts | left out |
| Hum of the mains, fan | | | no |

## 4. Controls

| Control | Part | Default | Mapping | Origin |
|---|---|---|---|---|
| Volume 1, 2 | 1 MΩ linear | 10 % | linear | drawing [1] |
| Treble 1, 2, Bass 1, 2 | 1 MΩ logarithmic | 50 % | 10 % at half | drawing [1]; the taper is ours and makes the middle flattest |
| Midrange | 50 kΩ linear | 50 % | linear | drawing [1] |
| Midrange Frequency | switch | 800 Hz | | drawing [1] |
| Ultra Hi 1, 2 | switch | 0 | | drawing [1] |
| Ultra Lo 1, 2 | switch | 0 | | drawing [1] |
| Input | four jacks, and a cable from Normal to Normal | one, normal | | drawing [1]; the cable is ours |
| Power | switch and lamp | on | takes the amp and its cabinet out | ours |

Defaults are ours.

The front follows the photos [2]: the grey strip with five sliding switches above the silver panel, the four jacks in their black cross, the two frames with their gaps below, the seven grooved knobs with silver caps and the black points behind them, all words, two toggles, the red lamp, the strips of metal, the cloth and the chrome corners below, all in the same order and place. The real box leans back below the panel, and its cloth is about twice as high: ours is lower, so that the controls are large enough for a mouse. The name is ours in similar letters, and the "a" in the sign is a lifebelt, because "amparo" is Portuguese for something to hold on to.

Level in dB for very quiet notes, through the 1x15 C15N with its microphone as preset. Normal jack of channel one, Volume 1 at 10 %, tone at 50 %, switches at 0:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All as above | -28.9 | -9.3 | -8.6 | -13.8 | -15.2 | -15.1 | -15.3 | -33.0 |
| Volume 1 5 / 100 % | -34.4 / -9.3 | -15.3 / 10.7 | -14.7 / 11.3 | -19.8 / 6.2 | -21.2 / 4.8 | -21.1 / 4.9 | -21.3 / 4.7 | -39.0 / -13.0 |
| Bass 1 0 / 100 % | -37.8 / -14.5 | -15.1 / 1.4 | -11.8 / -3.3 | -15.5 / -12.9 | -16.1 / -15.3 | -15.4 / -15.2 | -15.4 / -15.3 | -33.0 / -33.0 |
| Treble 1 0 / 100 % | -28.5 / -29.3 | -8.6 / -8.5 | -8.0 / -5.7 | -14.5 / -7.9 | -19.1 / -5.5 | -24.2 / -1.0 | -30.3 / 2.0 | -53.4 / -14.4 |
| Midrange at 220 Hz 0 / 100 % | -32.8 / -24.1 | -19.4 / 2.3 | -25.6 / 11.0 | -24.6 / -1.8 | -20.3 / -9.5 | -17.0 / -13.2 | -16.0 / -15.0 | -33.3 / -32.9 |
| Midrange at 800 Hz 0 / 100 % | -29.0 / -28.8 | -10.0 / -8.6 | -11.1 / -5.9 | -21.2 / -5.5 | -32.7 / 4.8 | -22.7 / -6.6 | -17.9 / -12.5 | -33.9 / -32.1 |
| Midrange at 3000 Hz 0 / 100 % | -29.0 / -28.8 | -9.6 / -9.3 | -9.2 / -8.5 | -14.8 / -13.1 | -17.8 / -12.4 | -22.8 / -6.4 | -32.8 / 4.9 | -39.9 / -25.0 |
| Ultra Lo 1 at − / + | -43.4 / -31.4 | -17.1 / -12.9 | -12.2 / -14.7 | -15.0 / -26.9 | -15.5 / -32.3 | -15.2 / -21.7 | -15.3 / -17.6 | -33.0 / -33.8 |
| Ultra Hi 1 at +, Volume 1 at 10 / 40 % | -28.8 / -17.2 | -9.0 / 2.9 | -7.5 / 3.8 | -10.3 / -0.2 | -7.7 / 0.5 | -2.7 / 2.9 | 1.1 / 3.9 | -14.5 / -13.4 |
| Bright jack of channel one | -37.7 | -18.8 | -17.4 | -20.5 | -19.0 | -16.5 | -15.8 | -33.1 |
| Normal jack of channel two, Volume 2 at 10 % | -40.0 | -16.2 | -11.1 | -14.2 | -15.3 | -15.4 | -15.8 | -33.4 |
| The same with Ultra Lo 2 at + | -38.4 | -19.2 | -17.1 | -21.7 | -23.3 | -23.5 | -23.9 | -41.5 |
| Both channels, both Volumes at 10 % | -27.5 | -6.9 | -4.5 | -8.3 | -9.4 | -9.4 | -9.7 | -27.4 |

## 5. How our code models it

| File | Role |
|---|---|
| `amps/amparo_svt/AmparoSVTCircuit.*` | The circuit |
| `amps/amparo_svt/AmparoSVT.cpp` | Knobs, switches, layout |
| `render/amps/amparo_svt.json`, `render/parts.py`, `render/classics.py` | The front, its knobs and switches |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h` | As for [Marechal 800-2203](marechal_800_2203.md), with new tubes: 12AU7, 12BH7, 6550 |

- The amp is cut in nine: first tube, tone controls and midrange of channel one, first tube of channel two, the place where both meet, the splitter, the two drivers, and the power tubes with transformer and speaker. Every part includes the grid of the next tube.
- Both channels are always calculated as tubes, because an empty one is still connected to the other.
- Everything runs at 192 kHz, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| Larger half of the 12DW7, 6C4 | A law with four numbers, "12AU7" | fitted to the curves of Tung-Sol [7]. At -8.5 V and 250 V: 11.2 mA (sheet: 10.5), 2.3 mA/V (2.2) |
| 12BH7 | The same law | fitted to the curves of Tung-Sol [7]. At -10.5 V and 250 V: 11.6 mA (sheet: 11.5), 3.3 mA/V (3.1) |
| 6550 | As the 6L6GC, with other numbers | fitted to the curves of Tung-Sol [7]. At -14 V and 250 V: 136 mA (sheet: 140), 11.3 mA/V (11), 13 mA at the screen (12) |
| Output transformer, ratio | 372 V at a plate make 34.6 V at 4 Ω: 1850 Ω | measured by Ampeg, on the drawing [1] |
| Its wire, leakage, inductance | 32 Ω and 0.135 Ω, 3.56 mH, 152 H | derived: Hammond 1650WA [8], 1900 Ω and 280 W, scaled |
| Its capacitance | 1 nF | ours, an estimate |
| Coil of the midrange | 0.77 H, taps at 0.31 and 0.088 H | drawing [1] |
| Its wire | 150 Ω for the whole coil | ours: with it the knob reaches the ±20 dB that Ampeg gives |
| Resistor from plates to first tubes | 8.2 kΩ | ours. Drawing and list say 4.7 kΩ, but the voltages at both of its ends ask for 8.2 |
| Mains transformer and wire | 105 Ω and 417 Ω | ours: with them the supply falls about as far as such transformers let it |

Voltages at rest:

| Place | Drawing [1] | Our model |
|---|---|---|
| Plates of the power tubes | 660 V | 660 V |
| Behind the 8.2 kΩ, first tubes of the power amp, preamp | 462, 362, 300 V | 452, 350, 298 V |
| Screens, drivers | 350, 342 V | 350, 342 V |
| Channel one: first tube, follower | 170, 190 V | 191, 194 V |
| Second tube, plate and cathode | 200, 3.2 V | 134, 5.3 V |
| Tubes of the midrange, plates | 180, 130 V | 197, 135 V |
| Channel two: second tube, plate and cathode | 230, 2.2 V | 239, 2.0 V |
| Power amp: first tube, plate and cathode | 207, 1.7 V | 203, 1.7 V |
| Splitter, plate and cathode | 280, 95 V | 261, 92 V |
| Drivers, plate and cathode | 159, 7 V | 153, 7.3 V |
| Followers, cathode | -47 V | -47 V |

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "AmparoSVT", "AmparoSVT circuit" and "AmparoSVT cost". References from `tests/spice/amparo_svt.py`, where ngspice solves the whole amp at once, plucked notes.

| Case | Note, peak voltage | Jack | Channel one | Channel two | Difference to SPICE | Test limit |
|---|---|---|---|---|---|---|
| clean | 82 Hz, 0.1 V | one, normal | Volume 12 | | -45.9 dB | -43 |
| switches | 110 Hz, 0.1 V | one, bright | Volume 30, Bass 80, Treble 30, Midrange 100, Ultra Lo +, Ultra Hi + | | -45.5 dB | -43 |
| two | 98 Hz, 0.1 V | two, normal | | Volume 35, Bass 60, Treble 70, Ultra Lo +, Ultra Hi + | -41.0 dB | -38.5 |
| both | 65 Hz, 0.2 V | both | Volume 15, Midrange 20 at 220 Hz, Ultra Lo − | Volume 20, Treble 100 | -44.5 dB | -42 |
| full | 55 Hz, 0.5 V | one, normal | Volume, Bass, Treble 100, Midrange 70 at 3000 Hz | Volume, Bass 100, Treble 0, Ultra Lo + | -41.6 dB | -39 |

The preamp alone is at -51 dB or better in all of them. What is left comes from the feedback around the power amp, which arrives one step late, 5 microseconds, and is predicted.

| Check | Limit | Measured |
|---|---|---|
| Power into a 4 Ω resistor at 1 kHz, below 12 % distortion | 300 to 380 W | 338 W |
| Power at most | below 530 W | 493 W |
| Power amp alone in SPICE | Ampeg: 300 W with 3 % distortion for 0.25 V | 315 W with 3.2 % for 0.3 V |
| At rest | the voltages of our SPICE model within 3 %, 23.8 mA per power tube | passes |
| Unwanted sound, both Volumes at 50 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz | -77 / -52 / -37 dB | -83 / -58 / -43 dB |
| After a loud note with every cabinet at six settings, movement from step to step | below 50 mV | 0.03 mV |
| Moving the cable to another jack, any switch | -60 dB | -66 dB. Plugging in the cable between both channels: -55 dB, because the first tube then rests elsewhere, as in a real amp |
| Every knob does what its name says | 2 dB | passes |
| CPU, stereo at 48 kHz, one amp with its cabinet | 25 % of one core | 15 % on Linux with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- Nobody has compared it with a real SVT, and nobody has judged it by ear yet.
- **The cabinet is not the real one.** An SVT belongs on eight closed 10-inch speakers. With a [recording of one](../cabs/README.md) in the cabinet slot it comes closer.
- The drawings do not say which way the Ultra Lo switch of channel two is on. We read it as Ampeg's manual of the new edition describes it, as more lows [5], and as its small board shows the contacts.
- The second tube of channel one has 200 V at its plate on the drawing. No 12DW7 on its sheet does that with these resistors, so ours has 134 V.
- Of the output transformer only the ratio is published. We estimate its inductance and its capacitance from another maker's.
- The manual lists the 4.7 kΩ resistor twice, and the voltages say 8.2 kΩ. The difference in sound is small: the first tubes get 10 V more or less.

## 8. Sources

1. Ampeg, "Model SVT amplifier" service manual AV9311, 1 May 1977, with specifications, drawings, voltages and parts, attached to the 31st message here: https://music-electronics-forum.com/forum/amplification/guitar-amps/vintage-amps/50886-help-me-understand-an-ampeg-svt-schematic
2. Photos of the front: https://www.gbase.com/gear/ampeg-svt-head-1974-black-line, and of another one: https://musicgoround.com/locations/minnetonka-mn/product/S000041430/Ampeg-1974-SVT-BLACK-LINE
3. Ampeg, preamp drawing 05804, June 1969, in its library: https://ampeg.com/support/schematics.html
4. Ampeg, preamp 591719 and power amp 591720, in the same place
5. Ampeg, manual of the Heritage 50th Anniversary SVT: https://ampeg.com/data/6/0a0005090a1a661da4a5d84dd/application/pdf/Heritage%2050th%20Anniversary%20SVT%20Owner's%20Manual%20-%20English%20.pdf
6. Joe Piazza, drawings of the preamp and of both power amps: http://www.schematicheaven.net/ampegamps/svtpreamp.pdf, http://www.schematicheaven.net/ampegamps/svtpoweramp6550a.pdf, http://www.schematicheaven.net/ampegamps/svtpoweramp6146b.pdf
7. Tung-Sol data sheets: 12DW7, July 1960: https://frank.pocnet.net/sheets/127/1/12DW7.pdf, 12BH7, October 1950: https://frank.pocnet.net/sheets/127/1/12BH7.pdf, 6550, July 1963: https://frank.pocnet.net/sheets/127/6/6550.pdf
8. Hammond 1650WA, data sheet: https://www.hammfg.com/files/parts/pdf/1650WA.pdf
9. Yamaha, "Back to bassics: the Ampeg story": https://hub.yamaha.com/guitars/bass/back-to-bassics-the-ampeg-story
