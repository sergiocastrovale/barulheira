# Altivo 103

<img src="images/altivo_103.webp" alt="Altivo 103" width="720">

Guitar amp after the Hiwatt Custom 100, the DR103, with four inputs. Origins are explained in the [index](../README.md).

## How to use it

Known from The Who and Pink Floyd. It is louder and firmer than other amps with the same tubes, and stays clean for longer. When it does break up, the whole amp does it together, tight and with every note of a chord still there.

- **Place:** after fuzz, phaser and flanger, before echo and reverb. It hardly colours pedals, which is why it is a favourite behind them. All amps and cabinets are one block in the row.
- **Normal Vol:** volume of the full channel.
- **Brill Vol:** volume of the bright channel. It has almost no bass, so turn it up for bite.
- **Inputs:** click a jack to move the cable there. Left is Normal, right is Brill. The upper jacks are the loud ones, the lower ones take half.
- **Both channels at once:** click between the upper and the lower jacks. A short cable then joins the channels, as most players do it, and both volume knobs mix. This is the default.
- **Master Vol:** comes before the power tubes. High for the firm clean sound and the crunch of the whole amp. Low with both volumes up gives a bit of dirt that is quieter.
- **Bass, Middle, Treble:** the middle has a hole at 600 Hz, and Middle at 100 % nearly fills it.
- **Presence:** treble of the power amp. It does little on most of its way and a lot near the top.
- **Level** (below the amp): loudness only. The sound stays the same.

| To get | Input | Normal / Brill | Bass / Treble / Middle | Presence / Master | Factory preset |
|---|---|---|---|---|---|
| Big power chords of 1970 | Both | 80 / 78 % | 40 / 56 / 68 % | 50 / 84 % | Windmill Chords |
| Singing lead with a Big Muff in front | Normal High | 44 / 0 % | 42 / 58 / 66 % | 46 / 80 % | Pigs Over London |
| Clean chords with Uni-Vibe and tape echo | Both | 54 / 50 % | 48 / 56 / 50 % | 46 / 84 % | Dark Side of the Valley |

## 1. Exact model

| | |
|---|---|
| Maker and model | Hiwatt (Hylight Electronics), DR103 Custom Hiwatt 100, mid-1970s |
| Circuit we follow | Preamp with four inputs, drawing 1.4 of hiwatt.org [1], with its output stage [2] and supply [3] |
| Tubes | Three ECC83 and one ECC81 in the preamp and phase inverter, four EL34 |
| Looks | Drawn after photos of a head of 1976 [7] |
| Cabinet it is meant for | 16 ohms with Fane speakers, [4x12 F70](../cabs/f70_4x12.md) here |

The preamp changed over the years. We compared three drawings:

| Part | Here, mid-1970s [1] | Early 1970s [4] | The maker's own, 1994 [5] |
|---|---|---|---|
| V2 | 100 kΩ, 1 kΩ with 47 nF | 220 kΩ, 2.2 kΩ alone | both halves of the tube side by side |
| V3A, cathode | 1.5 kΩ. The 47 nF beside it are drawn dashed, and left out here | 2.2 kΩ with 47 nF | 1.5 kΩ alone |
| Into the inverter | 22 nF | straight through a follower | 47 nF |
| Presence, end stop | 100 Ω | 47 nF instead of 100 nF | 470 Ω |
| Supply of V2 | 22 kΩ | | 10 kΩ |
| Master Vol | logarithmic | linear on the layout | linear |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 100 W at least, into 8 Ω | the maker's manual [5] |
| Supply of the anodes | 460 V | drawing [3] |
| Bias | -38 V | drawing [3] |
| Output transformer | 1750 Ω from anode to anode, 3.6 Hz to 112 kHz | hiwatt.org [6] |
| Mains transformer | 350 V at 300 mA into a bridge | hiwatt.org [6] |
| Size | 640 x 288 x 269 mm | the maker's manual [5] |

## 3. Circuit

All values: drawings [1] [2] [3], unless noted.

### Preamp

| Part | Value | Function | In our model |
|---|---|---|---|
| Resistors at the jacks | 68 kΩ each | Upper jack: two side by side. Lower jack: a divider by two | yes |
| V1A | ECC83, 220 kΩ, 2.2 kΩ | Normal channel. Nothing beside the cathode resistor, so it stays clean | yes |
| V1B | ECC83, 220 kΩ, 2.2 kΩ, 47 nF | Brill channel, with more gain for treble | yes |
| Couplings | 22 nF, 1 nF | Into the two knobs. The small one takes the bass out of Brill | yes |
| Normal Vol, Brill Vol | 470 kΩ logarithmic each | | yes |
| Mixers | 470 kΩ each | Join the channels. Each knob loads the other a little | yes |
| V2 | ECC83, 100 kΩ, 1 kΩ, 47 nF | Second gain stage. It drives the tone controls without a follower | yes |
| Treble | 1 nF, 220 pF, 220 kΩ, pot 220 kΩ linear | | yes |
| Middle | 22 kΩ, 1 nF, pot 100 kΩ linear | | yes |
| Bass | 100 kΩ, 47 nF, 47 nF, pot 470 kΩ logarithmic | | yes |
| Master Vol | 22 kΩ, pot 220 kΩ logarithmic | | yes |
| V3A | ECC83, 100 kΩ, 1.5 kΩ | Third gain stage | yes |
| V3B | ECC83, divider 1 MΩ and 220 kΩ, 220 kΩ | Amplifies nothing. It holds the grids of the inverter at a fixed voltage | yes |

### Power amp

| Part | Value | Function | In our model |
|---|---|---|---|
| V4 | ECC81, 82 kΩ and 91 kΩ, 22 kΩ below its cathodes, and 2.2 kΩ below that | Phase inverter with a strong tube, so it can drive the power tubes hard | yes |
| Feedback | 10 kΩ from the 16 Ω winding to the 2.2 kΩ, 470 Ω with 10 nF | Makes the amp firm and holds the speaker | yes |
| Presence | 100 kΩ linear, 1 nF, 100 nF, 100 Ω | One end takes treble from V3A, the other takes it from the feedback | yes, cut at its wiper |
| Couplings, grid resistors | 47 nF, 100 kΩ, 22 kΩ each | To the power tubes | yes |
| V5 to V8, screens | EL34, 100 Ω each, 470 Ω for all | Power tubes and their screens | yes, two and two as one |
| Output transformer | Partridge TG5479 | | from its ohms and its range, see below |

### Supply

| Part | Value | Function | In our model |
|---|---|---|---|
| Capacitors | two of 220 µF in a row | Anodes | yes |
| 100 Ω, 1 kΩ | 50 and 50 µF, standing on 220 µF together | Screens, then the inverter | yes, as 34.4 µF each |
| 22 kΩ, 10 kΩ | 32 µF, 16 µF | V2, then V1 and V3 | yes |
| Resistors across the capacitors | 220 kΩ each | Discharge them | yes |
| Mains transformer, bridge | 350 V | Voltage falls while the amp plays loud, less than in others | as 29 Ω and four diodes |
| Bias supply | | | as -38 V that never move |
| Hum of the mains | | | no |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Normal Vol, Brill Vol | 470 kΩ logarithmic | 60 % | 15 % at half | drawing; the taper is ours |
| Bass | 470 kΩ logarithmic | 45 % | 15 % of the resistance at half | drawing; the taper is ours |
| Treble | 220 kΩ linear | 55 % | divider | drawing |
| Middle | 100 kΩ linear | 60 % | resistance | drawing |
| Presence | 100 kΩ linear | 40 % | the wiper is at ground, each side does its own part | drawing |
| Master Vol | 220 kΩ logarithmic | 80 % | 15 % at half | drawing; the taper is ours |
| Input | four jacks | Normal and Brill | one jack, or both channels with a cable from the lower jack of Normal to the upper jack of Brill | drawing; the cable is a habit of players |
| Power | switch and lamp | on | takes the amp and its cabinet out | ours |

Defaults are ours.

The front follows photos of a head of 1976 [7]: covering like bark, white piping with the short bends at the panel, the line across, the plate with raised letters, the black panel with four jacks, seven pointer knobs, the red lamp and the two switches, all in the same order. Its name is our own, in a free font. The panel is higher and wider than on the real amp, so that the knobs are large enough for a mouse. Handle and corners are left out. The Standby switch is only painted.

Level in dB for very quiet notes, through the 4x12 F70 with its microphone as preset. Normal High, with every other knob at 50 % and Presence at 0 %:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| Every knob at 50 % | -36.2 | -19.2 | -19.6 | -24.2 | -21.6 | -17.7 | -14.4 | -30.9 |
| Bass 0 / 100 % | -56.9 / -30.6 | -32.1 / -16.6 | -23.3 / -20.2 | -22.5 / -25.6 | -20.5 / -21.9 | -17.3 / -17.8 | -14.3 / -14.4 | -30.9 / -30.9 |
| Treble 0 / 100 % | -33.9 / -38.1 | -16.7 / -21.1 | -16.5 / -22.0 | -20.6 / -26.8 | -19.3 / -22.5 | -17.6 / -16.8 | -16.8 / -11.9 | -35.8 / -26.9 |
| Middle 0 / 100 % | -35.3 / -37.0 | -17.9 / -20.0 | -18.0 / -19.2 | -29.0 / -20.5 | -29.3 / -19.1 | -20.6 / -17.1 | -15.4 / -14.7 | -31.1 / -31.2 |
| Presence 100 % | -36.4 | -19.3 | -19.4 | -23.5 | -19.8 | -13.2 | -5.0 | -16.0 |
| Normal Vol 25 / 100 % | -46.5 / -20.2 | -29.4 / -3.0 | -29.8 / -3.4 | -34.4 / -8.0 | -31.8 / -5.4 | -28.0 / -1.6 | -24.7 / 1.7 | -41.0 / -14.9 |
| Master Vol 25 / 100 % | -46.8 / -19.7 | -29.7 / -2.7 | -30.2 / -3.1 | -34.7 / -7.7 | -32.2 / -5.2 | -28.3 / -1.4 | -25.0 / 1.8 | -41.5 / -14.6 |
| Low jack of Normal | -42.3 | -25.2 | -25.6 | -30.2 | -27.6 | -23.8 | -20.4 | -36.8 |
| Brill High, Brill Vol at 50 % | -50.6 | -28.1 | -24.1 | -25.6 | -21.4 | -15.6 | -9.8 | -25.2 |
| Both, each at 50 % | -36.1 | -18.2 | -17.1 | -20.1 | -16.6 | -11.5 | -7.1 | -25.0 |

## 5. How our code models it

| File | Role |
|---|---|
| `amps/altivo_103/Altivo103Circuit.*` | The circuit |
| `amps/altivo_103/Altivo103.cpp` | Knobs, jacks, layout |
| `amps/shared/FourJacks.h` | The jacks, as in [Marechal 1959](marechal_1959.md) |
| `render/amps/altivo_103.json`, `render/parts.py` | The front |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h` | As for [Marechal 800-2203](marechal_800_2203.md) |

- The amp is cut in five: V1 with the inputs and volumes, V2 with the tone controls and the master, V3, V4, and the power tubes with transformer and speaker. Every part includes the grid of the next tube.
- The feedback arrives one step late, 5.2 µs, and `fromSpeaker` predicts part of it. This transformer reaches higher than all the others here, so it needs more of that than they do.
- V3B is calculated as a tube with a load that never changes. The 1 MΩ to the second grid of V4 is too small a load to matter and is not counted for it.
- 192 kHz inside, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| ECC83, EL34 | As in Marechal 800-2203 | see [Marechal 800-2203](marechal_800_2203.md) |
| ECC81 | As in the other amps that have one | derived from the data sheet |
| Output transformer, ohms | 1750 Ω | others [6] |
| Its coils | 38.7 H, leakage 4.97 mH | derived: they give the published 3.6 Hz and 112 kHz, if those were measured with a source of as many ohms as the load |
| Its wire | 28 Ω and 0.256 Ω | derived from the figures for the 200 W transformer of the same maker [6] |
| Its capacitance | 1 nF | ours, an estimate |
| Mains transformer and wire | 29 Ω | derived: it gives the 460 V of the drawing |
| Diodes | 2.5 V at one ampere | ours, usual for two in a row |
| Capacitance from grid to plate | 2.3 pF: 1.6 pF in the tube, the rest wiring | manual; the wiring is ours |

At rest the model has 459 V at the anodes of the power tubes, 456 V at their screens, and 449, 354 and 325 V at the supplies of V4, V2 and V1. Each power tube takes 45 mA with its screen.

An owner measured another DR103 [8]: 460 V with 37 mA in each tube, and 440 V with 80 mA. Our 29 Ω give the same fall of 20 V for the same rise in current.

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "Altivo103", "Altivo103 circuit" and "Altivo103 cost". References from `tests/spice/altivo_103.py`, where ngspice solves the whole amp at once with one presence pot, plucked notes. Its transformer there is an ideal one beside one coil, because ngspice stops at three coupled coils of this size. With smaller coils both ways agree to -127 dB.

| Case | Note, peak voltage | Input | Normal / Brill / Bass / Treble / Middle / Presence / Master | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| clean | 196 Hz, 0.1 V | Normal High | 40 / 0 / 50 / 50 / 50 / 50 / 50 | -46.9 dB | -44.5 |
| bright | 329.6 Hz, 0.1 V | Brill Low | 0 / 70 / 30 / 70 / 50 / 80 / 60 | -43.2 dB | -39.5 |
| both | 110 Hz, 0.25 V | Both | 60 / 60 / 50 / 50 / 70 / 30 / 70 | -46.3 dB | -43 |
| full | 82.4 Hz, 0.6 V | Both | 100 / 100 / 100 / 100 / 100 / 100 / 100 | -24.6 dB | -23 |

What is left in "full" are spikes of a few microseconds, when the coil of the transformer lets go of a power tube. Below 8 kHz every band is at -33 dB or better.

| Check | Limit | Measured |
|---|---|---|
| Power into a 16 Ω resistor at 1 kHz, below 12 % distortion | 90 to 140 W | 123 W |
| Power at most | below 200 W | 187 W |
| At rest | the voltages above, 44.6 mA per tube | passes |
| Unwanted sound, both volumes at 80 % and Master at 100 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz | -62 / -31 / -26.5 dB | -65 / -33 / -28 dB |
| After a loud note with every cabinet at six settings, movement from step to step | below 50 mV | 0.01 mV |
| Moving the cable between the jacks | -42 dB | -45 dB |
| Every knob does what its name says | 2 dB | passes |
| CPU, stereo at 48 kHz, one amp with its cabinet | 25 % of one core | 10 % on Linux with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- Nobody has compared it with a real DR103, and nobody has judged it by ear yet.
- High notes with everything turned up contain sound that is not harmonic, a side effect of calculating in steps: around -28 dB at 2.6 kHz. With Master at 60 % it is 16 dB less.
- The bias supply of a real amp gives way by a few volts when the amp is overdriven for seconds. Ours does not.
- Moving the cable thumps a little, because the first grids then see another resistance and rest at another voltage. A real amp does the same.
- Amps of other years have another preamp, see above. Those of the 1960s and the later ones with two inputs sound different.
- The amp does not know the volume in a room, and this is one of the loudest ever made.

## 8. Sources

1. hiwatt.org, M. Huss, preamp with four inputs, revision 1.4: https://hiwatt.org/Schematics/DR_Pre4Input_v2.pdf, and the order of the jacks: https://hiwatt.org/Layouts/FourInputs.png
2. hiwatt.org, output stage of the 100 W amps: https://hiwatt.org/Schematics/DR_100wOutput.pdf
3. hiwatt.org, supply of the 100 W amps: https://hiwatt.org/Schematics/DR_100wPS.pdf
4. hiwatt.org, preamp of the early 1970s: https://hiwatt.org/Schematics/DR_Pre4Input_v1a.pdf, and layout: https://hiwatt.org/Layouts/DR103hiwattlayout.pdf
5. Hiwatt, owner's manual with drawings, 1994: https://el34world.com/charts/Schematics/files/Hiwatt/Hiwatt_100w_dr103.pdf
6. hiwatt.org, data of the transformers: https://www.hiwatt.org/tech.html. Their numbers by year: https://www.dalmura.com.au/static/Partridge%20information.pdf
7. Photos of a head of 1976: https://www.gbase.com/gear/hiwatt-dr103-custom-100-watt-guitar-1976
8. Voltages measured by an owner: https://music-electronics-forum.com, thread 41586
