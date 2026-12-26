# Frito BE-100

<img src="images/frito_be_100.webp" alt="Frito BE-100" width="720">

Guitar amp after the Friedman BE-100, 100 watts. Origins are explained in the [index](../README.md).

## How to use it

A hot-rodded British amp: tight, thick high gain that keeps its attack, and a separate clean channel.

- **Place:** after overdrives and fuzz, before delay and reverb.
- **Channel:** Clean, BE, or HBE. HBE is BE with one more tube in front: 7 to 12 dB more gain.
- **Gain, Master:** distortion and loudness of BE and HBE. Most of the sound is made before Master.
- **Voice:** Full has more bass and gain. Normal is tighter.
- **Fat:** more bass and low mids, made for single coils. **C45:** more bass and more treble at once.
- **Saturation:** clips once more behind the tubes, for more sustain. It gets quieter, as in the original.
- **Presence:** treble of the power amp, for all channels.
- **Clean Volume, Bass, Treble, Bright:** the clean channel. Bright does more at low volume. Master does not touch it.

| To get | Channel | Gain | Tone | Master | Factory preset |
|---|---|---|---|---|---|
| Tight modern rhythm | HBE | 50 % | Bass 50, Middle 65, Treble 55 % | 58 % | Evil Eye |
| Classic hard rock | BE | 45 % | Bass 50, Middle 70, Treble 60 % | 55 % | |
| Lead with sustain | HBE, Saturation | 65 % | Bass 45, Middle 70, Treble 50 % | 70 % | |
| Single coils | BE, Fat | 55 % | Bass 40, Middle 60, Treble 50 % | 50 % | |
| Clean | Clean, Bright 100 pF | | Bass 45, Treble 55 % | Clean Volume 60 % | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Friedman, BE-100, the first model, in which BE and HBE share one Gain and one Master |
| Circuit we follow | "BE-100 v2", REV 1.5, 3 May 2011 [1] |
| Tubes | Four ECC83, four EL34 |
| Looks | Drawn after a photo of the BE-100 Deluxe of 2019 [6] [7]. Its extra knobs are left out |
| Cabinet it is meant for | 16 ohms, [4x12 Vintage 30](../cabs/v30_4x12.md) here |

The BE-100 Deluxe of 2019 is another amp: HBE has its own Gain and Master there, and the clean channel its own tone controls [6].

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 100 W | manual [2] |
| Bias from the factory | about 32 mA per tube at about 470 V | others [3] |
| Fat | Fatter, for single coils | manual [2] |
| C45 | Another voicing of BE and HBE | manual [2] |
| Sat | More gain and compression, less loud | manual [2] |
| Voice | Left darker with more mids, right brighter with more bass | manual [2] |

## 3. Circuit

All values: schematic [1], unless noted.

### Preamp

| Part | Value | Function | In our model |
|---|---|---|---|
| R2, V1a, R4, C5 | 33 kΩ, ECC83, 2.7 kΩ, 0.68 µF | First tube of Clean, extra tube of HBE | yes |
| R9, R3, C8 | 220 kΩ, 100 kΩ, 500 pF | Its plate, with a tap between both resistors | yes |
| C10, R25, C7, C2, R42 | 50 pF, 100 kΩ, 22 nF twice, 10 kΩ | Tone controls of Clean | yes |
| VR2, VR1, VR5, C11, C12 | 1 MΩ, 250 kΩ, 1 MΩ, 220 and 100 pF | Clean Treble, Bass, Volume, and Bright | yes. The value of VR5 cannot be read, 1 MΩ is ours |
| V1b, R12, R14, C21 | ECC83, 100 kΩ, 820 Ω, 10 µF | Second tube of Clean | yes |
| C3, R5, R6, relay 1 | 2.2 nF, 1 MΩ, 68 kΩ | HBE: from the first tube, 24 dB down | yes |
| R7, V2a, R10, C20, R18, R17, C13 | 33 kΩ, ECC83, 2.7 kΩ, 0.68 µF, 220 kΩ, 100 kΩ, 500 pF | First tube of BE | yes |
| C14, C15 | 2.2 nF, and 22 nF more with Fat | Coupling | yes |
| R20, C16, R19, R16, R26 | 560 kΩ, 680 pF, 68 kΩ, 68 kΩ, 220 kΩ | Divider, changed by C45 | yes |
| V2b, R21, R24, C17 | ECC83, 100 kΩ, 2.7 kΩ, 0.68 µF | Second tube | yes |
| C19, VR4 | 2.2 nF, 1 MΩ | Gain | yes |
| R30, C26, R28 | 470 kΩ, 500 pF, 470 kΩ | To the third tube | yes |
| V3a, R27, C27, R29, C24 | ECC83, 100 kΩ, 500 pF, 820 Ω, 0.68 µF | Third tube | yes |
| C40, C42 | 470 µF at the cathode of V3a, 500 pF at that of V3b | Voice at Full, Voice at Dark | yes |
| V3b, R31 | ECC83, 100 kΩ | Cathode follower for the tone controls | yes |
| R33, C25, Z1, Z2, R38 | 10 kΩ, 100 nF, two MPSA06, 1 MΩ | Saturation | yes. See Caveats |
| C4, R8, C1, C6 | 500 pF, 33 kΩ, 22 nF twice | Tone controls | yes |
| VR8, VR3, VR7 | 250 kΩ, 1 MΩ, 25 kΩ | Treble, Bass, Middle | yes |
| R59, R32, VR6 | 220 kΩ, 1 MΩ, 1 MΩ | Master | yes |
| Effects loop with two LND150 | | | no, only the 2.3 mA it draws |

### Power amp

| Part | Value | Function | In our model |
|---|---|---|---|
| C31, V4, R36, R35 | 22 nF, ECC83, 82 kΩ, 100 kΩ | Phase inverter | yes |
| R39, R40, R37, R41 | 470 Ω, 10 kΩ, 1 MΩ twice | Its resistors | yes |
| R50, R51, C36 | 47 kΩ, 220 kΩ, 4.7 nF | Feedback from the jack of the speaker | yes |
| VR9, C33 | 5 kΩ, 0.1 µF | Presence | yes |
| C18, C34, C32, R44, R45 | 22 nF twice, 100 pF, 220 kΩ twice | To the power tubes | yes |
| V5 to V8, R46, R47, R64, R65 | four EL34, 1 kΩ for each screen | Power tubes | yes |
| R66, R67 | 1.5 kΩ, for the second tube of each side only | Grids | yes, as one resistor for the pair |
| C37, C45, C46, C47, choke | 100 µF twice, 50 µF twice | Anodes and screens | yes, 5 H and 40 Ω |
| R53, R52, R43, R34, C30, C29, C28 | 4.7, 10, 10, 10 kΩ, 100 µF, 22 µF twice | Inverter and preamp | yes |
| Mains transformer, diodes | | Voltage falls while the amp plays loud | as 100 Ω |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Gain | 1 MΩ | 55 % | 15 % at half | schematic; the taper is ours |
| Bass | 1 MΩ | 50 % | 15 % at half | schematic; the taper is ours |
| Middle | 25 kΩ linear | 60 % | divider | schematic |
| Treble | 250 kΩ linear | 55 % | divider | schematic |
| Master | 1 MΩ | 50 % | 15 % at half | schematic; the taper is ours |
| Presence | 5 kΩ linear | 45 % | divider | schematic |
| Clean Volume, Treble | 1 MΩ each | 60, 50 % | 15 % at half | schematic; the taper is ours |
| Clean Bass | 250 kΩ | 50 % | 15 % at half | schematic; the taper is ours |
| Channel | Clean, BE, HBE | BE | | schematic: two relays |
| Bright | 220 pF, Off, 100 pF | Off | for Clean | schematic |
| Voice | Dark, Normal, Full | Normal | | schematic |
| Fat, C45, Saturation | switches | off | | schematic |
| Power | the orange light, click it | on | takes the amp and its cabinet out | ours: the real switch is elsewhere |

Defaults are ours.

The front follows a photo of the BE-100 Deluxe [7]: black vinyl all over, gold piping and a gold line, a name plate with a gold edge, knobs with gold caps on a black panel at the lower right, a row of small switches below them. Its name is our own, in a free font. The panel is much higher than on the real amp, so that the knobs are large enough for a mouse. Knobs of the newer Deluxe version, which our circuit does not have, are left out. Channel, C45 and Saturation are switches on the front here. The input jack is only painted.

Level in dB for very quiet notes, through the usual cabinet with its microphone as preset. Every other knob at 50 %, Presence at 0 %, Voice at Normal, switches off.

BE:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | -36.1 | -0.1 | 6.2 | 5.7 | 7.0 | 9.7 | 9.7 | -9.9 |
| Bass 0 / 100 % | -45.1 / -33.6 | -6.6 / 1.0 | 2.3 / 6.3 | 5.3 / 5.1 | 8.3 / 6.7 | 10.2 / 9.7 | 9.8 / 9.7 | -9.8 / -9.9 |
| Middle 0 / 100 % | -36.5 / -35.8 | -0.3 / 0.2 | 6.0 / 6.7 | 3.9 / 7.3 | 0.7 / 9.3 | 5.7 / 11.3 | 6.9 / 10.9 | -12.3 / -8.8 |
| Treble 0 / 100 % | -35.0 / -37.1 | 1.2 / -1.2 | 7.7 / 4.9 | 7.5 / 4.4 | 7.2 / 8.2 | 6.4 / 12.9 | 4.4 / 13.7 | -15.7 / -5.5 |
| Presence 100 % | -36.3 | -1.0 | 7.0 | 7.5 | 11.3 | 18.2 | 23.3 | 8.4 |
| Voice at Dark | -36.2 | -0.1 | 6.2 | 5.7 | 7.0 | 9.7 | 9.7 | -9.9 |
| Voice at Full | -32.2 | 3.6 | 9.2 | 7.4 | 7.7 | 10.0 | 9.8 | -9.8 |
| Fat | -23.0 | 8.5 | 11.7 | 8.4 | 8.1 | 10.1 | 9.8 | -9.8 |
| C45 | -27.7 | 6.1 | 10.0 | 7.8 | 9.8 | 14.2 | 14.9 | -4.5 |
| Saturation | -36.1 | -0.1 | 6.2 | 5.7 | 7.0 | 9.7 | 9.7 | -9.9 |
| HBE | -31.1 | 7.3 | 16.0 | 17.0 | 18.8 | 21.4 | 20.6 | -0.4 |
| Gain 100 % | -31.2 | 11.5 | 21.2 | 21.9 | 23.7 | 26.7 | 27.1 | 8.5 |

Clean:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | -28.9 | -3.5 | -4.6 | -11.4 | -16.4 | -18.2 | -16.7 | -33.1 |
| Clean Bass 0 / 100 % | -37.4 / -19.7 | -11.7 / 3.3 | -12.2 / -1.3 | -16.9 / -11.3 | -18.7 / -17.6 | -18.2 / -18.7 | -16.5 / -16.8 | -33.1 / -33.2 |
| Clean Treble 0 / 100 % | -27.8 / -33.3 | -2.4 / -8.0 | -3.5 / -9.2 | -10.0 / -15.8 | -15.0 / -16.7 | -18.6 / -12.1 | -20.4 / -7.5 | -38.5 / -22.1 |
| Bright at 100 pF | -28.9 | -3.5 | -4.6 | -11.2 | -15.8 | -16.3 | -12.0 | -25.4 |
| Bright at 220 pF | -28.9 | -3.5 | -4.5 | -10.6 | -14.2 | -13.0 | -8.4 | -22.4 |
| Clean Volume 100 % | -12.5 | 12.9 | 11.8 | 5.1 | 0.0 | -1.9 | -0.5 | -16.8 |

Saturation and Dark show nothing here, because they only act on loud notes, and Dark hardly on those.

A note of 0.2 V at the default settings peaks at -17.5 dBFS.

## 5. How our code models it

| File | Role |
|---|---|
| `amps/frito_be_100/FritoBE100Circuit.*` | The circuit |
| `amps/frito_be_100/FritoBE100.cpp` | Knobs, layout |
| `render/amps/frito_be_100.json`, `render/parts.py` | The front |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h` | As for [Marechal 800-2203](marechal_800_2203.md) |

- The amp is cut in front of a grid. Every part includes the grid of the next tube. V2b, Gain and V3a stay in one part, because the capacitor C26 lets V3a pull at V2b.
- The clean channel is always calculated, as it always plays in the real amp too.
- 192 kHz inside, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| ECC83 | As in Marechal 800-2203, with 2.3 pF from grid to anode and 1.6 pF from grid to cathode | see [Marechal 800-2203](marechal_800_2203.md); the capacitances are manual, with our estimate for the wiring |
| EL34 | As in [Marechal 800-2203](marechal_800_2203.md) | see there |
| Output transformer | 1700 Ω, as in Marechal 800-2203 | ours. No data for the original found |
| Its capacitance | 2 nF | ours, an estimate |
| MPSA06 | Clips at 8 V in both directions, both together | ours. The data sheet promises at least 4 V for one [4] |
| Idle voltage at the anodes | 470 V | others [3] |
| Bias | -42.1 V, which gives 31.9 mA per tube | derived from the 32 mA others report [3] |
| Mains transformer and diodes | 100 Ω | ours, an estimate |
| Choke | 5 H, 40 Ω | ours, an estimate |

At rest the model has 470, 469, 324, 273 and 248 V.

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "FritoBE100", "FritoBE100 circuit" and "FritoBE100 cost". References from `tests/spice/frito_be_100.py`, where ngspice solves the whole amp at once, with real windings, plucked notes.

| Case | Settings | Difference to SPICE | Below 6 kHz |
|---|---|---|---|
| clean | Clean, Bright 100 pF: Clean Bass and Treble 60 | -42.5 dB | -42 dB |
| crunch | BE, Full, C45: Gain 40, Bass 40, Middle 70, Treble 60, Master 40 | -43.9 dB | -44 dB |
| lead | BE, Dark, Fat: Gain 70 | -34.4 dB | -35 dB |
| full | HBE, Saturation: Gain 100, Bass 60, Middle 80, Treble 70, Master 100, Presence 80 | -31.6 dB | -40 dB |

Knobs that are not named are at 50 %.

| Check | Limit | Measured |
|---|---|---|
| Power at 1 kHz, below 12 % distortion | 85 to 150 W | 136 W |
| Power at most | below 220 W | 169 W |
| Unwanted sound, BE: Gain 70 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz, without a cabinet | -56 / -49 / -37 dB | -60 / -53 / -43 dB |
| Click of Channel, from BE to HBE | -43 dB | -45.6 dB. A real relay makes a noise too |
| Steady at every setting | 2025 combinations of knobs and switches, after a kick | none of them rings |
| Added latency at 48 kHz | below 0.5 ms | 4 samples, 0.08 ms |
| CPU, stereo at 48 kHz, without a cabinet | 25 % of one core | 12 % on Linux, 13 % on Windows, both with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation, every knob does what its name says | passes |

## 7. Caveats

- Nobody has compared it with a real one, and nobody has judged it by ear yet.
- We read the drawing from a preview picture, where many horizontal lines are missing. We joined the ends of the wires by their height. The result works as an amp and fits the reported voltages, but a wrong joint is possible.
- Hard to read: C30, C37, C40, C45, C46, C47 and the Presence pot. The value of the clean Volume pot cannot be read at all.
- **Voice at Dark** hardly changes anything. The drawing shows 500 pF behind a cathode follower, which is too little to be heard, while the manual promises a darker sound with more mids. The amp may differ from this drawing here.
- The two transistors of Saturation clip where their data sheet promises nothing but a minimum. We took 8 V for both together. A real pair may clip higher, and then the switch does less.
- The effects loop is left out.
- It gives more clean power than the 100 W it is sold with, as Marechal 800-2203 does. The transformer is not the original.

## 8. Sources

1. "BE-100 v2", REV 1.5, 3 May 2011: https://elektrotanya.com/freidman_be100_-v2_rev1.5_amplifier_sch.pdf/download.html
2. Friedman, manual of the BE-100: https://www.manualslib.com/manual/880520/Friedman-Be-100.html
3. Bias in Friedman BE-100, a thread at Rig-Talk: https://www.rig-talk.com/forum/threads/bias-rating-of-the-el34-tubes-in-your-friedman-be-100.146903
4. Diodes Incorporated, MPSA06: https://diodes.com/datasheet/download/MPSA06%28Z%29+%28Discontinued%29.pdf
5. Tubes: see [Marechal 800-2203](marechal_800_2203.md)
6. Premier Guitar, the BE-100 Deluxe, July 2019: https://www.premierguitar.com/articles/29226-friedman-unveils-the-be100-deluxe
7. Photos of the BE-100 Deluxe: https://www.thomannmusic.com/friedman_be_100_deluxe_head.htm

We know 2 and 3 only from excerpts that a search engine shows.
