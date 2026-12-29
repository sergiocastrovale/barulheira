# Marechal 1992

<img src="images/marechal_1992.webp" alt="Marechal 1992" width="720">

Guitar amp after the Marshall 1992 Super Bass of 1970, 100 watts, made for bass guitar and used by many guitarists. Origins are explained in the [index](../README.md).

## How to use it

The sister of the [Marechal 1959](marechal_1959.md) for the bass guitar: the same tubes and transformers, but no part of the preamp cuts bass or lifts treble. It is rounder, louder in the lows, and stays clean for longer. Many guitarists put a distorted pedal or another amp beside it. It has no master volume, so distortion needs high volumes.

- **Place:** after wah, fuzz and phaser, before delay and reverb. All amps and cabinets are one block in the row.
- **Loudness 1:** channel 1. A small capacitor behind the knob lets some treble pass, so it is the brighter of the two.
- **Loudness 2:** channel 2, darker, with the same bass.
- **Inputs:** click a jack to move the cable there. Left is channel 1, right is channel 2. The upper jacks are the loud ones, the lower ones take half.
- **Both channels at once:** click between the lower left and the upper right jack. A short cable then joins them, and both Loudness knobs mix. The click on it, or on another jack, takes it out.
- **Bass, Middle, Treble:** after the distortion of the preamp and before that of the power tubes.
- **Presence:** lifts the treble of the power amp.
- **Level** (below the amp): loudness only. The sound stays the same.

| To get | Input | Loudness 1 / 2 | Bass / Middle / Treble | Presence | Factory preset |
|---|---|---|---|---|---|
| Round clean sound with a lot of bass | 2 High | 0 / 45 % | 40 / 60 / 60 % | 50 % | |
| Thick rhythm sound for low tunings, beside two other amps | 1 and 2 | 40 / 55 % | 0 / 100 / 30 % | 45 % | Jumbo |
| Singing lead, every tube at work | 1 High | 90 / 0 % | 20 / 70 / 80 % | 50 % | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Marshall, 1992 "Super Bass" |
| Circuit we follow | Drawing 70-13-11 of July 1970 by Unicord, Marshall's American distributor [1] |
| Tubes | Three ECC83 in the preamp and phase inverter, four EL34 |
| Looks | Drawn after photos of one of 1970 in red [2] |
| Cabinet it is meant for | 16 ohms, [4x12 Greenback](../cabs/g12m_4x12.md) here |

The drawing gives two values for some parts, one in brackets. We take the first. What makes it a bass amp:

| Part | Here [1] | Marechal 1959, a Super Lead [3] |
|---|---|---|
| Cathodes of V1 | 820 Ω and 320 µF for both | 820 Ω with 0.68 µF at channel 1, 820 Ω with 330 µF at channel 2 |
| Channel 1, into its knob | 22 nF | 3.3 nF |
| Capacitor around Loudness 1 | none | 4.7 nF |
| Cathode of V2 | 820 Ω (1 kΩ), no capacitor | 820 Ω, 0.68 µF |
| Tone controls | 250 pF, 56 kΩ | 470 pF, 33 kΩ |
| To the power tubes | 0.1 µF twice | 22 nF twice |

At V2 the drawing says "820K". That is a slip of the pen: with 820 kΩ the tube would not work, and the value in brackets is 1 kΩ.

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 100 W, the usual number for four EL34 | others |
| Voltages | Not on the drawing. We use those of its sister with the same supply, see [Marechal 1959](marechal_1959.md) | derived |
| Output transformer | No values on the drawing | [1] |

## 3. Circuit

All values: drawing [1]. It has no part numbers.

### Preamp

| Part | Value | Function | In our model |
|---|---|---|---|
| Jacks | 68 kΩ each | Upper jack: two side by side, 34 kΩ. Lower jack: a divider by two | yes |
| V1 | ECC83, 100 kΩ twice, 820 Ω and 320 µF for both halves | Full gain down to the lowest string of a bass | yes |
| Into the knobs | 22 nF twice | | yes |
| Loudness 1, Loudness 2 | 1 MΩ each | | yes |
| Mixer | 470 kΩ twice, 500 pF at channel 1 | Each knob loads the other a little | yes |
| V2 | ECC83, 100 kΩ, 820 Ω | Second gain stage | yes |
| V2, follower | 100 kΩ | Drives the tone controls | yes |
| Tone controls | 250 pF, 56 kΩ, 22 nF twice, 250 kΩ, 1 MΩ, 25 kΩ | Treble, Bass, Middle | yes |

### Power amp

| Part | Value | Function | In our model |
|---|---|---|---|
| V3 | ECC83, 82 kΩ, 100 kΩ | Phase inverter | yes |
| Its bias | 470 Ω, 10 kΩ, 1 MΩ twice, 0.1 µF | | yes |
| Feedback, Presence | 47 kΩ (100 kΩ) from the 8 ohm tap, 5 kΩ, 0.1 µF at its wiper | Presence takes treble out of the feedback | yes |
| Coupling | 0.1 µF twice, 47 pF | To the power tubes | yes |
| Grids of the power tubes | 220 kΩ twice, 5.6 kΩ each | Bias, stoppers | yes |
| V4 to V7, screens | EL34, 1 kΩ each | Power tubes | yes |
| Output transformer | not specified | | from a data sheet, see below |

### Supply

| Part | Value | Function | In our model |
|---|---|---|---|
| Capacitors, choke | 100 µF twice in a row, choke, the same again | Anodes, then screens | yes, choke 5 H and 115 Ω |
| To V3, V2, V1 | 20 kΩ and 100 µF, 10 kΩ and 50 µF, 10 kΩ and 50 µF | | yes |
| Mains transformer, diodes | | Voltage falls while the amp plays loud | as 110 Ω in front of the first capacitor |
| Hum of the mains | | | no |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Presence | 5 kΩ linear | 40 % | how much of the pot its capacitor bridges | drawing |
| Bass | 1 MΩ audio | 30 % | 15 % of the resistance at half | drawing; the taper is ours |
| Middle | 25 kΩ linear | 60 % | divider | drawing |
| Treble | 250 kΩ linear | 60 % | divider | drawing |
| Loudness 1 | 1 MΩ audio | 60 % | 15 % at half | drawing; the taper is ours |
| Loudness 2 | 1 MΩ audio | 50 % | 15 % at half | drawing; the taper is ours |
| Input | four jacks | 1 High | one jack, or both channels with a cable from the lower jack of 1 to the upper jack of 2 | drawing; the cable is a habit of players |
| Power | switch and lamp | on | takes the amp and its cabinet out | ours |

Defaults are ours.

The front follows the photos [2]: red vinyl with gold piping and a dark line across it, a panel of brushed gold with "M.J.R." where the real one has the letters of its series, knobs with silver caps, a square red lamp, jacks with six-sided nuts. Its name is our own, in a free font. Most of these amps were black, and only the back of the real one says "Super Bass". The panel is higher and wider than on the real amp, so that the knobs are large enough for a mouse. Handle and feet are left out, the small lines between the numbers too. The Standby switch is only painted.

Level in dB for very quiet notes, through the 4x12 Greenback with its microphone as preset. Channel 1, High, with every other knob at 50 % and Presence at 0 %:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| Every knob at 50 % | -17.6 | 5.5 | 5.1 | -4.3 | -8.5 | -5.3 | 2.7 | -13.6 |
| Bass 0 / 100 % | -27.7 / -14.6 | -2.5 / 6.9 | 0.1 / 5.1 | -5.1 / -4.9 | -6.9 / -8.9 | -4.5 / -5.3 | 2.8 / 2.7 | -13.6 / -13.6 |
| Middle 0 / 100 % | -17.9 / -17.3 | 5.2 / 5.8 | 4.6 / 5.8 | -6.6 / -2.1 | -18.1 / -5.2 | -9.7 / -3.0 | 0.3 / 4.1 | -15.5 / -12.6 |
| Treble 0 / 100 % | -17.5 / -17.7 | 5.6 / 5.4 | 5.5 / 4.7 | -3.4 / -5.0 | -8.5 / -7.0 | -9.2 / -1.7 | -4.4 / 6.7 | -22.2 / -9.8 |
| Presence 100 % | -17.8 | 5.5 | 6.5 | -1.1 | -2.6 | 4.0 | 16.1 | 3.9 |
| Loudness 1 at 25 / 100 % | -27.5 / -0.7 | -4.4 / 22.6 | -4.8 / 22.2 | -14.2 / 12.9 | -18.4 / 8.7 | -15.0 / 12.0 | -7.0 / 20.1 | -23.0 / 4.0 |
| Low jack of channel 1 | -23.6 | -0.5 | -0.9 | -10.3 | -14.6 | -11.3 | -3.3 | -19.7 |
| Channel 2 instead, Loudness 2 at 50 % | -17.6 | 5.4 | 4.7 | -5.5 | -12.1 | -12.5 | -7.9 | -26.1 |
| Both, Loudness 1 and 2 at 50 % | -12.4 | 10.6 | 10.0 | 0.1 | -5.4 | -3.7 | 2.9 | -15.3 |

## 5. How our code models it

| File | Role |
|---|---|
| `amps/shared/FourInputCircuit.*` | The circuit. It is shared with [Marechal 1959](marechal_1959.md), [Marechal 1987](marechal_1987.md) and [Lenha Supergrupo](lenha_supergrupo.md): each amp is a list of parts |
| `amps/marechal_1992/Marechal1992Circuit.*` | The parts of this one |
| `amps/marechal_1992/Marechal1992.cpp` | Knobs, jacks, layout |
| `render/amps/marechal_1992.json` | The front |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h` | As for [Marechal 800-2203](marechal_800_2203.md) |

- The amp is cut in four: both halves of V1 with the inputs and the Loudness knobs, V2 with the tone controls, V3, and the power tubes with transformer and speaker.
- Both halves of V1 stand on one cathode resistor, so each channel moves the other a little.
- The feedback arrives one step late, 5.2 µs, and `fromSpeaker` predicts a part of it. The value is the smallest of twelve that keeps the amp quiet with every cabinet, with a margin.
- 192 kHz inside, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| ECC83, EL34 | As in [Marechal 800-2203](marechal_800_2203.md) | others, and derived from the data sheet |
| Output transformer | 1700 Ω, 8.85 H, leakage 7.97 mH, wire 31.9 Ω and 0.320 Ω | manual: Hammond 1750U, sold as a replacement [4]. The original may differ |
| Its capacitance | 2 nF | ours, an estimate |
| Idle voltage at the anodes | 480 V | as in Marechal 1959, from measured voltages there |
| Bias | -41 V, which gives 41 mA per tube with its screen | ours |
| Mains transformer and diodes | 110 Ω | ours, an estimate |
| Choke | 5 H, 115 Ω | manual: Hammond 194F, a usual replacement |

At rest the model has 480 V at the anodes of the power tubes, 477 V at their screens, and 336, 290 and 273 V at the supplies of V3, V2 and V1.

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "Marechal1992", "Marechal1992 circuit" and "Marechal1992 cost". References from `tests/spice/marechal_1992.py`, where ngspice solves the whole amp at once, with real windings, plucked notes.

| Case | Note, peak voltage | Input | Loudness 1 / 2 / Bass / Middle / Treble / Presence | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| clean | 196 Hz, 30 mV | 2 High | 0 / 30 / 50 / 50 / 50 / 50 | -52.4 dB | -50 |
| crunch | 110 Hz, 0.2 V | 1 High | 50 / 0 / 30 / 70 / 60 / 40 | -49.2 dB | -47 |
| both | 146.8 Hz, 0.2 V | 1 and 2 | 60 / 40 / 40 / 60 / 60 / 30 | -43.1 dB | -41 |
| record | 73.4 Hz, 0.2 V | 1 and 2 | 40 / 55 / 0 / 100 / 30 / 45 | -49.9 dB | -47 |
| full | 82.4 Hz, 0.6 V | 1 and 2 | 100 / 100 / 100 / 100 / 100 / 100 | -33.4 dB | -32 |

| Check | Limit | Measured |
|---|---|---|
| Power into a 16 Ω resistor at 1 kHz, below 12 % distortion | 100 to 170 W | 136 W |
| Power at most | below 210 W | 167 W |
| At rest | the voltages above, 41.4 mA per tube | passes |
| Unwanted sound, both channels, Loudness 70 and 50 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz | -56 / -52 / -37 dB | -58 / -56 / -40 dB |
| After a loud note with every cabinet at eight settings, movement from step to step | below 50 mV | 0.19 mV |
| Moving the cable between the jacks | -60 dB, with the second cable -27 dB | -147 dB, with the second cable -36 dB |
| Every knob does what its name says | 2 dB | passes |
| CPU, stereo at 48 kHz, one amp with its cabinet | 25 % of one core | 9 % on Linux with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- Nobody has compared it with a real one, and nobody has judged it by ear yet.
- 136 W before 12 % distortion is more than the name says. Real supplies sag more, or real transformers lose more, than our estimates.
- The voltages are those of the Super Lead, because no published ones of a Super Bass were found.
- With 100 kΩ, the feedback value in brackets, the amp would be louder and wilder. The drawing does not say when Marshall used it.
- High notes at full Loudness contain sound that is not harmonic, a side effect of calculating in steps: around -40 dB at 2.6 kHz.
- Joining the channels thumps a little, as in a real amp.
- The amp does not know the volume in a room.

What would help: the voltages of a real one, and measurements of its output transformer.

## 8. Sources

1. Unicord, drawing 70-13-11 of July 1970, "Marshall 1992": https://www.drtube.com/schematics/marshall/1992u.gif
2. Photos of a red one of 1970: https://cartervintage.com/shop/marshall-super-bass-1992-head-1960b-4x12-cabinet-1970-red/2sMOltudbrOFwpdDzUcCDnEabyM
3. Marshall, factory drawing of the 1959SLP: https://schematicheaven.net/marshallamps/slp_reissue_100w_1959.pdf
4. Hammond 1750U, data sheet: https://www.farnell.com/datasheets/4011642.pdf
