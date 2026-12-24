# Feiticeiro 002

Guitar amp after the Dumble Steel String Singer number 002, 100 watts. Origins are explained in the [index](../README.md).

## How to use it

A very clean amp with a fast, firm attack and two filters of its own. It only gets loud when Volume and Level are both far up.

- **Place:** after overdrives and fuzz, before delay and reverb. It takes pedals well.
- **Volume:** level into the filters. **Level:** into the power amp. Both do little below 50 % and a lot above.
- **Treble, Middle, Bass:** start around 45, 60, 70 %.
- **High Filter:** 1 is dark, 7 lets the most upper mids and treble through. **Low Filter:** 1 is lean, 7 has the most bass.
- **Bright:** more treble while Volume is low. **Deep:** more low bass and a little less of the rest.
- **Mid:** more of everything from the middle upwards, and louder. It does most while Level is low.
- **Guitar, Mic:** the third slide switch. Mic takes treble away through another path, for a darker, rounder tone.
- **Reverb Send, Return:** how hard the springs are driven, and how much of them you hear.

| To get | Volume, Level | Tone | Filters | Switches | Factory preset |
|---|---|---|---|---|---|
| Clear clean with springs | 70, 90 % | Treble 45, Middle 60, Bass 70 % | High 3, Low 7 | Bright | Woodcut Clean |
| Dark and round | 75, 95 % | Treble 40, Middle 70, Bass 60 % | High 1, Low 6 | | |
| Lead with an overdrive pedal | 75, 85 % | Treble 45, Middle 70, Bass 55 % | High 5, Low 5 | Mid | |
| On the edge of breaking up | 100, 100 % | Treble 50, Middle 70, Bass 60 % | High 4, Low 6 | | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Dumble, Steel String Singer, number 002 |
| Circuit we follow | A simulation drawing by a builder [1], together with the wiring layout of the same project [2] |
| Tubes | 5751 for the first two stages and the reverb driver, 7025 (an ECC83) elsewhere; four 6L6GC |
| Cabinet it is meant for | [1x12 EVM12L](../cabs/evm12l_1x12.md) here |

These amps were built by hand, one at a time. This is number 002 as those builders understand it.

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Supplies | 438 or 436, 410, 365, 346 and 342 V | others [2] |
| Plates | 210 V at the first tube, 206 and 210 V at the 7025 | others [2] |
| Power tubes | -46 V at the grids, 34.5 mA each | others [2] |

## 3. Circuit

All values: drawing [1], unless noted.

### Preamp

| Part | Value | Function | In our model |
|---|---|---|---|
| R22, R24 | 68 kΩ twice, side by side | To the first grid | yes |
| V1a, R2, R1, C2, R62 | 5751, 100 kΩ, 1.5 kΩ, 5 µF, 100 Ω | First tube | yes |
| C18, R91 | 0.1 µF, 100 kΩ | Feedback from the plate of the second tube to the cathode of the first | yes |
| C1, R3, C34, C3, R7 | 360 pF, 100 kΩ, 47 nF, 0.1 µF, 1.8 kΩ | Tone controls | yes |
| Treble, Bass, Middle | 250 kΩ, 250 kΩ, 100 kΩ linear | Pots | yes |
| S, C35, R63 | switch | Guitar or Mic: another path for Treble | yes |
| Volume, C4 | 1 MΩ, 250 pF | Volume and Bright | yes |
| R64, R65, C36, R66, R67 | 270 kΩ twice, 10 nF, 1 MΩ, 10 kΩ | Deep | yes |
| V1b, R5, R4, C5 | 5751, 100 kΩ, 1.5 kΩ, 5 µF | Second tube | yes |
| Second input with a field effect transistor | | | no, only the 2.15 mA it draws |

### Filters

| Part | Value | Function | In our model |
|---|---|---|---|
| C6 | 10 nF | From the second tube | yes |
| R53, L2 | 100 kΩ, 300 mH | Way of the lows | yes |
| C37, R70 | 1 nF, 820 kΩ | Way of the highs | yes |
| R34 | 470 kΩ | Between both | yes |
| High Filter | 150 pF, 330 pF, 1 nF, 2.4 nF, 5.1 nF, 10 nF across R70 in positions 2 to 7 | How much of the highs gets on | yes |
| C44 | 3 nF to ground | Takes treble away | in position 1 of the High Filter, after the layout [2]. See Caveats |
| Low Filter | 39, 68, 100, 180, 270, 390 kΩ in a row, 12 kΩ to ground, 10 nF across the row | How much of the lows gets on | yes |
| R79, R71 | 270 kΩ, 100 kΩ | Bring both together | yes |

### Behind the filters

| Part | Value | Function | In our model |
|---|---|---|---|
| V, R80, R81, C46 | 7025, 100 kΩ, 1 kΩ, 1 µF | Third tube | yes |
| V, R83 | 7025, 100 kΩ | Cathode follower | yes |
| C47, R82 | 0.22 µF, 470 kΩ | Feedback around both | yes |
| R84, R85, C49 | 220 kΩ twice, 10 nF | Mix with the reverb | yes |
| Level, C50 | 1 MΩ, 1 nF | Level and Mid | yes |

### Reverb

| Part | Value | Function | In our model |
|---|---|---|---|
| R35, V, C20, Send | 68 kΩ, 7025, 1 nF, 250 kΩ | Takes the signal behind Volume | yes |
| R40, R39, C21 | 10 kΩ, 2.2 MΩ, 50 nF | To the driver, with feedback from its plate | yes |
| V, R43, C25 | two 5751 halves side by side, 2.2 kΩ, 25 µF | Driver | yes |
| R41 | 2.2 kΩ | Feedback from the springs' transformer | yes, turned round. See Caveats |
| Transformer and springs | | | as in Fender's amps, see the [index](README.md) |
| V, C27, Return | 7025, 3 nF, 100 kΩ linear | Behind the springs | yes |
| V, V, R52, C23 | 7025 and follower, 270 kΩ, 0.1 µF | Second stage with feedback | yes |
| On/Off switch | | | no, turn Return to 0 |

### Power amp

| Part | Value | Function | In our model |
|---|---|---|---|
| C9, V, R13, R14 | 20 nF, 7025, 100 kΩ twice and a 25 kΩ trimmer | Phase inverter | yes, trimmer at 35 % |
| R12, R9, R10, R11, C8 | 820 Ω, 18 kΩ, 1 MΩ twice, 0.1 µF | Its resistors | yes |
| R20, R8 | 2.7 kΩ, 270 Ω, from the 8 ohm winding | Feedback | yes |
| C10, C11, C14 | 0.1 µF twice, 68 pF | To the followers | yes |
| V, R15, R16 | 7025, 220 kΩ to -320 V | A cathode follower for each pair of power tubes | yes |
| R30, R56, R46, R57 | 1.5 kΩ | Grids of the power tubes | yes |
| Power tubes, screens | four 6L6GC, 470 Ω each | | yes |
| Supply | 23.5 µF, choke 4 H and 100 Ω, 50 µF, then 1.8, 4.7, 1 and 22 kΩ with 20 µF each | | yes |
| Mains transformer, diodes | | Voltage falls while the amp plays loud | as 100 Ω |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Volume, Level | 1 MΩ each | 65, 90 % | 10 % at half | schematic |
| Treble, Bass | 250 kΩ each | 45, 70 % | 10 % at half | schematic |
| Middle | 100 kΩ linear | 60 % | resistance | schematic |
| High Filter, Low Filter | rotary switches, 7 positions | 3, 7 | 1 is little, 7 is much | schematic; which way they turn is ours |
| Bright, Deep, Mid | switches | off | | schematic |
| Input | Guitar or Mic | Guitar | | schematic |
| Reverb Send | 250 kΩ | 45 % | 10 % at half | schematic |
| Reverb Return | 100 kΩ linear | 25 % | divider | schematic |
| Power | the red light, click it | on | takes the amp and its cabinet out | ours: the real switch is elsewhere |

Defaults are ours.

The front follows a photo of a Steel String Singer: light suede with copper corners, a brushed panel, metal knobs with dots around them, small slide switches in the same places, the name in quotation marks, black cloth with crossing lines. Its name is our own, in a free font. The panel is higher than on the real amp, so that the knobs are large enough for a mouse. The two jacks are only painted.

Level in dB for very quiet notes, through the usual cabinet with its microphone as preset. Every other knob at 50 %, High Filter 3, Low Filter 7, reverb and switches off:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | -55.0 | -39.0 | -33.4 | -35.5 | -33.8 | -21.5 | -13.8 | -44.2 |
| Bass 0 / 100 % | -76.0 / -35.7 | -54.1 / -19.8 | -43.2 / -15.7 | -42.7 / -21.0 | -40.1 / -23.3 | -27.3 / -13.5 | -19.4 / -6.8 | -49.8 / -37.4 |
| Middle 0 / 100 % | -54.6 / -53.8 | -43.2 / -36.4 | -47.1 / -30.7 | -40.3 / -33.7 | -36.4 / -32.7 | -23.5 / -20.6 | -15.7 / -13.1 | -46.1 / -43.5 |
| Treble 0 / 100 % | -54.6 / -56.2 | -38.8 / -35.7 | -34.3 / -25.0 | -38.1 / -24.5 | -37.8 / -21.9 | -25.9 / -9.0 | -18.4 / -0.9 | -48.9 / -30.8 |
| Volume 100 % | -35.2 | -19.3 | -13.8 | -15.9 | -14.5 | -2.5 | 5.5 | -23.7 |
| Bright | -54.9 | -39.0 | -33.1 | -34.3 | -30.4 | -14.3 | -2.8 | -29.7 |
| Deep | -49.5 | -35.3 | -33.1 | -37.3 | -36.0 | -23.6 | -15.7 | -45.7 |
| Mid | -55.2 | -38.4 | -30.6 | -28.8 | -23.2 | -8.4 | 0.3 | -30.0 |
| Input at Mic | -55.9 | -39.1 | -32.0 | -35.2 | -36.8 | -27.0 | -20.5 | -51.2 |

The filters, all else as above:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| High Filter 1 | -55.1 | -39.2 | -33.7 | -35.2 | -35.6 | -32.2 | -34.2 | -73.3 |
| High Filter 2 | -55.0 | -39.0 | -33.3 | -34.7 | -33.7 | -24.6 | -17.8 | -47.6 |
| High Filter 3 | -55.0 | -39.0 | -33.4 | -35.5 | -33.8 | -21.5 | -13.8 | -44.2 |
| High Filter 4 | -55.0 | -39.1 | -33.8 | -37.0 | -29.9 | -16.5 | -10.2 | -41.8 |
| High Filter 5 | -55.0 | -39.1 | -34.0 | -36.4 | -26.8 | -14.5 | -9.0 | -41.0 |
| High Filter 6 | -55.0 | -38.9 | -33.8 | -34.9 | -25.4 | -13.7 | -8.6 | -40.8 |
| High Filter 7 | -54.8 | -38.6 | -33.5 | -33.9 | -24.8 | -13.4 | -8.4 | -40.6 |
| Low Filter 1 | -67.8 | -51.9 | -43.4 | -37.7 | -31.5 | -20.5 | -13.5 | -44.2 |
| Low Filter 2 | -61.8 | -46.6 | -41.5 | -39.1 | -31.8 | -20.0 | -13.0 | -43.8 |
| Low Filter 3 | -59.5 | -44.3 | -39.3 | -39.2 | -32.3 | -20.1 | -13.0 | -43.8 |
| Low Filter 4 | -57.8 | -42.3 | -37.2 | -38.5 | -32.8 | -20.4 | -13.2 | -43.9 |
| Low Filter 5 | -56.6 | -41.0 | -35.7 | -37.5 | -33.3 | -20.8 | -13.4 | -44.0 |
| Low Filter 6 | -55.6 | -39.8 | -34.3 | -36.3 | -33.6 | -21.2 | -13.6 | -44.1 |
| Low Filter 7 | -55.0 | -39.0 | -33.4 | -35.5 | -33.8 | -21.5 | -13.8 | -44.2 |

A note of 0.2 V at the default settings peaks at -18.5 dBFS.

## 5. How our code models it

| File | Role |
|---|---|
| `amps/feiticeiro_002/Feiticeiro002Circuit.*` | The circuit |
| `amps/feiticeiro_002/Feiticeiro002.cpp` | Knobs, layout |
| `render/amps/feiticeiro_002.json`, `render/parts.py` | The front |
| `core/dsp/Springs.*` | The springs, see the [index](README.md) |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h` | As for [Marechal 800-2203](marechal_800_2203.md) |

- The amp is cut in front of a grid. Every part includes the grid of the next tube.
- The two feedback loops that cross a cut, C18 with R91 and C47 with R82, use the voltage of one step before, which is 5 µs old.
- 192 kHz inside, at 48 kHz. The reverb runs at a quarter of that.

| Constant | Value | Origin |
|---|---|---|
| 7025 | As ECC83 in Marechal 800-2203 | see [Marechal 800-2203](marechal_800_2203.md) |
| 5751 | The same model, fitted to the curves of General Electric | derived from the data sheets [3] [4] |
| 6L6GC | As in [Fenda Dupla](fenda_dupla.md) | see there |
| Output transformer | Hammond 1750W: 2000 Ω, 2.5 H, leakage 1.31 mH, wire 22.8 and 0.410 Ω | manual. The layout names its sister 1760W |
| Its capacitance | 2 nF | ours, an estimate |
| Bias | -50.65 V before the followers, which gives 34.6 mA in each power tube | derived from the 34.5 mA of the layout [2] |
| Mains transformer and diodes | 100 Ω | ours, an estimate |

At rest the model has 438, 435, 406, 342, 337 and 389 V, -46.5 V at the grids of the power tubes, and 208.6 V at the plate of the first tube.

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "Feiticeiro002", "Feiticeiro002 circuit" and "Feiticeiro002 cost". References from `tests/spice/feiticeiro_002.py`, where ngspice solves the whole amp at once, with real windings, plucked notes, without reverb.

| Case | Settings | Difference to SPICE | Below 6 kHz |
|---|---|---|---|
| clean | Volume 50, Treble 60, Middle 50, Bass 40, Level 50, filters 5 and 5, Deep | -32.0 dB | -32 dB |
| mic | Volume 60, Middle 50, Bass 60, Level 60, filters 3 and 3, Bright, Mic, Mid | -34.8 dB | -35 dB |
| loud | Volume 70, Treble 60, Middle 60, Level 70, filters 6 and 6, Bright | -39.8 dB | -40 dB |
| full | Volume 100, Treble 80, Middle 70, Level 100, filters 7 and 7, Bright, Deep, Mid | -25.2 dB | -31 dB |

Knobs that are not named are at 50 %.

| Check | Limit | Measured |
|---|---|---|
| Power at 1 kHz, below 12 % distortion | 85 to 150 W | 97 W |
| Power at most | below 220 W | 116 W |
| Unwanted sound, Volume and Level 80 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz, without a cabinet | -90 / -61 / -42 dB | -96 / -67 / -53 dB |
| Click of Deep | -45 dB | -47.7 dB. A real one makes a noise too |
| Steady at every setting | 2916 combinations of knobs and switches, after a kick | none of them rings |
| Added latency at 48 kHz | below 0.5 ms | 4 samples, 0.08 ms |
| CPU, stereo at 48 kHz, without a cabinet | 25 % of one core | 11 % on Linux, 13 % on Windows, both with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation, every knob does what its name says | passes |

## 7. Caveats

- Nobody has compared it with a real one, and nobody has judged it by ear yet.
- The drawing is a builder's simulation file, not a drawing from Dumble. The name of the file says that the bias was edited, and people in forums report errors in older drawings of this amp [5].
- Drawing and layout disagree about C44 of the High Filter. In the drawing it always goes from the way of the highs to ground, and position 1 bridges R70. In the layout it is in use only in position 1. We follow the layout, because that is what was built and measured. With the drawing's version, all positions would be darker.
- As drawn, the feedback from the reverb transformer would make the reverb howl. We turned that winding round, so it steadies the driver instead.
- The second input and the reverb switch are left out.
- The amp is loud only near the top of Volume and Level. That follows from the pots in the drawing, which reach 10 % at half a turn.

## 8. Sources

1. Ryan Colgan, "SSS No 002 Edited Bias", drawing for LTspice: https://github.com/colganr/steel-string-singer-sn-002. No licence is given, so we only link to it.
2. "Steel String Singer 002 Full Layout" in the same project, with measured voltages
3. General Electric, 5751: https://frank.pocnet.net/sheets/093/5/5751.pdf
4. RCA, 5751: https://frank.pocnet.net/sheets/049/5/5751.pdf
5. The Amp Garage, threads on number 002: https://ampgarage.com/forum/viewtopic.php?p=397996
6. Tubes and transformer: see [Marechal 800-2203](marechal_800_2203.md) and [Fenda Dupla](fenda_dupla.md)
