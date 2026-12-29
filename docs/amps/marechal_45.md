# Marechal 45

<img src="images/marechal_45.webp" alt="Marechal 45" width="720">

Guitar amp after the Marshall JTM45 of the middle of the 1960s, about 35 watts, the first amp of its maker. Origins are explained in the [index](../README.md).

## How to use it

Marshall's copy of a Fender Bassman with British parts, and the start of the British sound. Its KT66 tubes and strong feedback make it round, warm and clear, and its rectifier tube gives way when it is played hard. It distorts later and softer than the [Marechal 1959](marechal_1959.md). It has no master volume, so distortion needs high volumes. Boosters and overdrives in front suit it.

- **Place:** after wah, fuzz and phaser, before delay and reverb. All amps and cabinets are one block in the row.
- **Loudness 1:** the high treble channel. A small capacitor around the knob and one behind it let treble pass, most of all when the knob is low.
- **Loudness 2:** the normal channel, rounder, with the same bass.
- **Inputs:** click a jack to move the cable there. Left is channel 1, right is channel 2. The upper jacks are the loud ones, the lower ones take half.
- **Both channels at once:** click between the lower left and the upper right jack. A short cable then joins them, and both Loudness knobs mix. The click on it, or on another jack, takes it out.
- **Bass, Middle, Treble:** after the distortion of the preamp and before that of the power tubes.
- **Presence:** lifts the treble of the power amp.
- **Level** (below the amp): loudness only. The sound stays the same.

| To get | Input | Loudness 1 / 2 | Bass / Middle / Treble | Presence | Factory preset |
|---|---|---|---|---|---|
| Loud British blues lead, both channels joined | 1 and 2 | 85 / 70 % | 45 / 80 / 60 % | 30 % | Hideout |
| Blues lead with a soft edge | 1 High | 65 / 0 % | 30 / 70 / 65 % | 50 % | |
| Clean and round, for pedals in front | 2 High | 0 / 40 % | 40 / 60 / 65 % | 50 % | |
| Everything up, both channels joined | 1 and 2 | 90 / 80 % | 20 / 80 / 70 % | 60 % | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Marshall, JTM45 MK II |
| Circuit we follow | Marshall's own drawing "Basic schematic for Marshall trem amps, types 1961, 1962, 1987T" [1], without the tremolo. The amps without tremolo have the same circuit |
| Tubes | Three ECC83 in the preamp and phase inverter, two KT66, one GZ34 |
| Looks | Drawn after photos of one of 1966 [2] |
| Cabinet it is meant for | 16 ohms, [4x12 Greenback](../cabs/g12m_4x12.md) here |

The drawing says what later ones had: diodes instead of the GZ34, and EL34 instead of KT66. Marshall's reissue of 1989, the only other factory drawing we found, differs in a few parts:

| Part | Here [1] | Reissue of 1989, type 1962 [3] |
|---|---|---|
| Around Loudness 1 | 100 pF | 220 pF |
| Cathode of V3 | 820 Ω | 1 kΩ |
| Power tubes | KT66 | 5881 |

The capacitor beside the mixer resistor of channel 1 is hard to read. It looks like "5...56pF". We take 500 pF, the value that all later Marshalls have there.

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 30 to 45 W, depending on who tells it | others |
| Supply | 450 V after the rectifier, 440 V after the choke, 380 V for V4, 310 V for V1 and V3 | manual [1] |
| V1 | 220 V at its anodes, 1.6 V at its cathodes | manual [1] |
| V3 | 190 V and 1.1 V, follower 190 V | manual [1] |
| V4 | 250 V at both anodes, 40 V at the cathodes | manual [1] |
| V5, V6 | 430 V at the anodes, 440 V at the screens | manual [1] |

## 3. Circuit

All values: drawing [1]. V2 is the tremolo, which we leave out.

### Preamp

| Part | Value | Function | In our model |
|---|---|---|---|
| Jacks | 68 kΩ each | Upper jack: two side by side, 34 kΩ. Lower jack: a divider by two | yes |
| V1 | ECC83, 100 kΩ twice, 820 Ω and 250 µF for both halves | Full gain down to the lowest string | yes |
| Into the knobs | 20 nF twice | | yes |
| Loudness 1 | 1 MΩ, 100 pF | High treble goes around the knob | yes |
| Loudness 2 | 1 MΩ | | yes |
| Mixer | 270 kΩ twice, about 500 pF at channel 1 | Each knob loads the other a little | yes |
| V3 | ECC83, 100 kΩ, 820 Ω | Second gain stage | yes |
| V3, follower | 100 kΩ | Drives the tone controls | yes |
| Tone controls | 270 pF, 56 kΩ, 20 nF twice, 250 kΩ, 1 MΩ, 25 kΩ | Treble, Bass, Middle | yes, with 22 nF |

### Power amp

| Part | Value | Function | In our model |
|---|---|---|---|
| V4 | ECC83, 82 kΩ, 100 kΩ | Phase inverter | yes |
| Its bias | 470 Ω, 10 kΩ, 1 MΩ twice, 0.1 µF | | yes |
| Feedback, Presence | 27 kΩ from the 16 ohm tap, 5 kΩ, 0.1 µF at its wiper | About 2.5 times as strong as in a Super Lead | yes |
| Coupling | 20 nF, 0.1 µF twice, 47 pF | To the power tubes | yes, the first with 22 nF |
| Grids of the power tubes | 220 kΩ twice | Bias | yes. No stoppers in the drawing, 100 Ω in our model |
| V5, V6, screens | KT66, 470 Ω each, 1 kΩ for both | Power tubes | yes |
| Output transformer | not specified | | from a data sheet, see below |

### Supply

| Part | Value | Function | In our model |
|---|---|---|---|
| V7 | GZ34, 360 V twice | Its voltage falls while the amp plays loud | yes |
| Capacitors, choke | 32 µF, 20 H, 32 µF | Anodes, then screens | yes, choke with 690 Ω |
| To V4, to V1 and V3 | 8.2 kΩ and 16 µF, 10 kΩ and 16 µF | | yes |
| V2 | ECC83 and a transistor | Tremolo | no |
| Hum of the mains | | | no |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Presence | 5 kΩ linear | 50 % | how much of the pot its capacitor bridges | drawing |
| Bass | 1 MΩ audio | 40 % | 15 % of the resistance at half | drawing; the taper is ours |
| Middle | 25 kΩ linear | 60 % | divider | drawing |
| Treble | 250 kΩ linear | 60 % | divider | drawing |
| Loudness 1 | 1 MΩ audio | 70 % | 15 % at half | drawing; the taper is ours |
| Loudness 2 | 1 MΩ audio | 50 % | 15 % at half | drawing; the taper is ours |
| Input | four jacks | 1 High | one jack, or both channels with a cable from the lower jack of 1 to the upper jack of 2 | drawing; the cable is a habit of players |
| Power | switch and lamp | on | takes the amp and its cabinet out | ours |

Defaults are ours.

The front follows the photos [2]: black vinyl with gold piping, a panel of golden plexiglass with "MK II", two switches, a round orange lamp, knobs with silver caps, and jacks with six-sided nuts. The real one says "JTM 45" beside the jacks, ours "M 45". Its name is our own, in a free font. The panel is higher and wider than on the real amp, so that the knobs are large enough for a mouse. Handle and feet are left out. The Standby switch is only painted.

Level in dB for very quiet notes, through the 4x12 Greenback with its microphone as preset. Channel 1, High, with every other knob at 50 % and Presence at 0 %:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| Every knob at 50 % | -18.6 | 3.5 | 3.8 | -5.3 | -9.4 | -4.9 | 6.1 | -6.4 |
| Bass 0 / 100 % | -28.7 / -15.6 | -4.4 / 4.9 | -1.1 / 3.8 | -6.1 / -6.0 | -7.8 / -9.8 | -4.2 / -4.9 | 6.2 / 6.1 | -6.4 / -6.4 |
| Middle 0 / 100 % | -18.9 / -18.3 | 3.3 / 3.9 | 3.4 / 4.6 | -7.7 / -3.1 | -18.7 / -6.1 | -9.0 / -2.7 | 3.7 / 7.4 | -8.3 / -5.3 |
| Treble 0 / 100 % | -18.5 / -18.6 | 3.6 / 3.5 | 4.2 / 3.5 | -4.5 / -6.0 | -9.7 / -7.6 | -9.2 / -1.2 | -1.3 / 10.1 | -15.1 / -2.6 |
| Presence 100 % | -18.7 | 3.7 | 5.0 | -2.2 | -3.0 | 5.9 | 22.2 | 16.7 |
| Loudness 1 at 25 / 100 % | -28.2 / -1.4 | -6.0 / 21.0 | -5.8 / 21.3 | -14.9 / 12.1 | -18.8 / 7.5 | -13.8 / 10.6 | -2.0 / 18.6 | -13.2 / 2.5 |
| Low jack of channel 1 | -24.6 | -2.5 | -2.2 | -11.4 | -15.5 | -10.9 | 0.1 | -12.4 |
| Channel 2 instead, Loudness 2 at 50 % | -18.5 | 3.5 | 3.7 | -5.9 | -11.5 | -10.7 | -5.8 | -24.7 |
| Both, Loudness 1 and 2 at 50 % | -13.4 | 8.7 | 8.9 | -0.6 | -5.9 | -3.9 | 4.7 | -9.5 |

## 5. How our code models it

| File | Role |
|---|---|
| `amps/shared/FourInputCircuit.*` | The circuit. It is shared with [Marechal 1959](marechal_1959.md), [Marechal 1987](marechal_1987.md), [Marechal 1992](marechal_1992.md), [Marechal 45/100](marechal_100.md) and [Lenha Supergrupo](lenha_supergrupo.md): each amp is a list of parts |
| `amps/marechal_45/Marechal45Circuit.*` | The parts of this one |
| `amps/marechal_45/Marechal45.cpp` | Knobs, jacks, layout |
| `render/amps/marechal_45.json` | The front |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h` | As for [Marechal 800-2203](marechal_800_2203.md) |

- The amp is cut in four: both halves of V1 with the inputs and the Loudness knobs, V2 with the tone controls, V3, and the power tubes with transformer and speaker.
- Both halves of V1 stand on one cathode resistor, so each channel moves the other a little.
- The feedback arrives one step late, 5.2 µs, and `fromSpeaker` predicts a part of it. The value is near the best of twelve that we compared with SPICE. All twelve keep the amp quiet with every cabinet.
- The three small supplies are loaded by the currents through the resistors at the anodes, not by those of the tubes. They differ, because the resistors also charge the coupling capacitors. With the currents of the tubes, the case "full" below was 9 dB further from SPICE.
- 192 kHz inside, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| ECC83 | As in [Marechal 800-2203](marechal_800_2203.md) | others |
| KT66 | See `PentodeType::kt66()` | derived: fitted to the curves of the maker's data sheet [4]. At 250 V and -15 V it gives 85 instead of 86 mA, and 6.9 instead of 7 mA/V. Most points of the curves are within 10 %, those with a screen below 150 V up to 34 % too low |
| Its grid current | that of a 6L6GC | ours, not in the data sheet |
| GZ34 | 84 Ω and 46 V at 1 A | as in [Fenda Luxo](fenda_luxo.md) |
| Output transformer | 7371 Ω, 38 H, leakage 19.87 mH, wire 84.9 Ω and 0.580 Ω | manual: Hammond 1750Q, sold as a replacement [5] |
| Its capacitance | 1 nF | ours, an estimate |
| Bias | -47 V, which gives 39 mA per tube with its screen | ours. The voltage on the drawing, "10.5" or "105", cannot be meant for the grids |
| Choke | 20 H, 690 Ω | drawing, and a usual one of that time for the ohms |

At rest, against the chart on the drawing:

| Place | Model | Drawing [1] |
|---|---|---|
| Rectifier, screens' supply | 447, 438 V | 450, 440 V |
| Supply of V4, of V1 and V3 | 373, 321 V | 380, 310 V |
| V1, anode and cathode | 220.5, 1.64 V | 220, 1.6 V |
| V3, anode, cathode, follower | 184, 1.12, 185 V | 190, 1.1, 190 V |
| V4, anodes and cathodes | 253, 245, 40.4 V | 250, 250, 40 V |

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "Marechal45", "Marechal45 circuit" and "Marechal45 cost". References from `tests/spice/marechal_45.py`, where ngspice solves the whole amp at once, with real windings, plucked notes.

| Case | Note, peak voltage | Input | Loudness 1 / 2 / Bass / Middle / Treble / Presence | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| clean | 196 Hz, 30 mV | 2 High | 0 / 30 / 50 / 50 / 50 / 50 | -55.0 dB | -52 |
| crunch | 110 Hz, 0.2 V | 1 High | 50 / 0 / 30 / 70 / 60 / 40 | -51.2 dB | -48 |
| both | 146.8 Hz, 0.2 V | 1 and 2 | 60 / 40 / 40 / 60 / 60 / 30 | -43.4 dB | -41 |
| record | 196 Hz, 0.2 V | 1 High | 60 / 0 / 30 / 90 / 70 / 50 | -39.4 dB | -37 |
| full | 82.4 Hz, 0.6 V | 1 and 2 | 100 / 100 / 100 / 100 / 100 / 100 | -34.4 dB | -32 |

| Check | Limit | Measured |
|---|---|---|
| Power into a 16 Ω resistor at 1 kHz, below 12 % distortion | 30 to 50 W | 46 W |
| Power at most | below 65 W | 57 W |
| At rest | the voltages above, 39.3 mA per tube | passes |
| Unwanted sound, both channels, Loudness 70 and 50 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz | -85 / -60 / -33 dB | -95 / -66 / -36 dB |
| After a loud note with every cabinet at eight settings, movement from step to step | below 50 mV | 0.02 mV |
| Moving the cable between the jacks | -60 dB, with the second cable -27 dB | -146 dB, with the second cable -37 dB |
| Every knob does what its name says | 2 dB | passes |
| CPU, stereo at 48 kHz, one amp with its cabinet | 25 % of one core | 10 % on Linux with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- Nobody has compared it with a real one, and nobody has judged it by ear yet.
- The data sheet of the output transformer is suspicious: it has the same measurements as that of another model, the 1750N. The first JTM45 had a Radiospares transformer with 6.6 kΩ, later ones a Drake with about 8 kΩ. Nobody published measurements of either.
- The drawing shows the amps with tremolo. We found none from Marshall for the plain JTM45, and rely on what the drawing itself says: a basic one for all of them.
- With every knob at 100 % the model is 34 dB from SPICE, which is about 2 %.
- High notes at full Loudness contain sound that is not harmonic, a side effect of calculating in steps: around -36 dB at 2.6 kHz.
- Joining the channels thumps a little, as in a real amp.
- The amp does not know the volume in a room.

What would help: measurements of an output transformer of the 1960s.

## 8. Sources

1. Marshall, "JTM 45, basic schematic for Marshall trem amps, types 1961, 1962, 1987/T", with a chart of voltages: https://www.drtube.com/schematics/marshall/jtm45tr.gif
2. Photos of one of 1966: https://www.premierguitar.com/pro-advice/vintage-vault/1966-marshall-jtm45-amp
3. Marshall, the reissue of the 1962 combo of 1989: https://www.drtube.com/schematics/marshall/1962ri89.gif
4. The M-O Valve Company, KT66 data sheet of April 1977: https://frank.pocnet.net/sheets/086/k/KT66.pdf
5. Hammond 1750Q, data sheet: https://www.tubeampdoctor.com/media/pdf/87/b3/de/1750q.pdf
