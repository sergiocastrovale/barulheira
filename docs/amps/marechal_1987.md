# Marechal 1987

<img src="images/marechal_1987.webp" alt="Marechal 1987" width="720">

Guitar amp after the Marshall 1987 Lead Mark II with 6550 tubes, 50 watts, as sold in the United States in the 1970s. Origins are explained in the [index](../README.md).

## How to use it

Half a Super Lead: the preamp of the [Marechal 1959](marechal_1959.md) with two power tubes instead of four. They are big American 6550 instead of EL34, which stay clean longer and break up harder. It has no master volume, so distortion needs high volumes.

- **Place:** after wah, fuzz and phaser, before delay and reverb. All amps and cabinets are one block in the row.
- **Volume 1:** the bright channel, thin and cutting. Treble goes around the knob when it is low.
- **Volume 2:** the dark channel, with full bass.
- **Inputs:** click a jack to move the cable there. Left is channel 1, right is channel 2. The upper jacks are the loud ones, the lower ones take half.
- **Both channels at once:** click between the lower left and the upper right jack. A short cable then joins them, and both Volume knobs mix. The click on it, or on another jack, takes it out.
- **Bass, Middle, Treble:** after the distortion of the preamp and before that of the power tubes.
- **Presence:** in this amp it lifts nearly everything above the bass, most of all the treble. It also makes the amp louder.
- **Level** (below the amp): loudness only. The sound stays the same.

| To get | Input | Volume 1 / 2 | Bass / Middle / Treble | Presence | Factory preset |
|---|---|---|---|---|---|
| Fast lead lines, sharp but with body | 1 High | 60 / 0 % | 100 / 100 / 10 % | 0 % | Sprint With the Demon |
| Rock rhythm | 1 and 2 | 60 / 40 % | 40 / 60 / 60 % | 30 % | |
| Clean, for pedals in front | 2 High | 0 / 25 % | 50 / 60 / 70 % | 50 % | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Marshall, 1987 "Lead Mark II", the version for the United States |
| Circuit we follow | Drawing 70-23-11 of July 1970 by Unicord, Marshall's American distributor [1] |
| Tubes | Three ECC83 in the preamp and phase inverter, two 6550 |
| Looks | Drawn after photos of one of November 1977 with 6550 tubes [2] |
| Cabinet it is meant for | 16 ohms, [4x12 Greenback](../cabs/g12m_4x12.md) here |

The drawing gives two values for two parts, one in brackets. We take the first. The drawings we compared:

| Part | Here [1] | The same with EL34, July 1970 [3] | 1981, for the United States [4] |
|---|---|---|---|
| Cathode of V2 | 820 Ω (1 kΩ), no capacitor | 820 Ω (1 kΩ), 0.68 µF | 1 kΩ, no capacitor |
| Bright channel, into its knob | 2.2 nF | 2.2 nF | 22 nF |
| Feedback | 47 kΩ (100 kΩ) from 4 Ω | 47 kΩ (100 kΩ) from 8 Ω | 100 kΩ from 4 Ω |
| Presence | 5 kΩ and 0.68 µF in a row, 4.7 kΩ beside them | 5 kΩ, 0.1 µF at its wiper | 22 kΩ and 0.1 µF in a row, 4.7 kΩ beside them |
| Screens of the power tubes | 1 kΩ each | connected directly | 1 kΩ each |
| Grids of the power tubes | 150 kΩ | 220 kΩ | 150 kΩ |
| To the supply of V3 | 20 kΩ | 20 kΩ | 10 kΩ |

Unicord's drawing of the 100 watt head with 6550 has the same Presence and no capacitor at V2 either [5].

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 50 W | Marshall, for its later version [4] |
| Voltages | Not on the drawing. An owner of a similar one of 1972 measured 440 V at the anodes with EL34 at 40 mA each, and 453 V at 14 mA | others [6] |
| Bias | The same owner found a range of -49.5 to -66.6 V, before changing it for EL34 | others [6] |
| Output transformer | OT50MkII, no values. The same owner measured 43.9 and 45.2 Ω in its two halves | [1] [6] |
| The later version | 365 V at the anodes, 250 V at the supply of V1, 260 V at that of V2, 145 V at the anode of V2 | [4] |

## 3. Circuit

All values: drawing [1]. It has no part numbers.

### Preamp

| Part | Value | Function | In our model |
|---|---|---|---|
| Jacks | 68 kΩ each | Upper jack: two side by side, 34 kΩ. Lower jack: a divider by two | yes |
| V1, bright | ECC83, 100 kΩ, 2.7 kΩ, 0.68 µF | Less gain for bass | yes |
| V1, normal | ECC83, 100 kΩ, 820 Ω, 320 µF | Full gain down to the lowest string | yes |
| Into the knobs | 2.2 nF, 22 nF | The bright channel loses bass again | yes |
| Volume 1 | 1 MΩ, 5 nF | Treble goes around the knob | yes |
| Volume 2 | 1 MΩ | | yes |
| Mixer | 470 kΩ twice, 500 pF at the bright one | Each knob loads the other a little | yes |
| V2 | ECC83, 100 kΩ, 820 Ω | Second gain stage | yes |
| V2, follower | 100 kΩ | Drives the tone controls | yes |
| Tone controls | 500 pF, 33 kΩ, 22 nF twice, 250 kΩ, 1 MΩ, 25 kΩ | Treble, Bass, Middle | yes |

### Power amp

| Part | Value | Function | In our model |
|---|---|---|---|
| V3 | ECC83, 82 kΩ, 100 kΩ | Phase inverter | yes |
| Its bias | 470 Ω, 10 kΩ, 1 MΩ twice, 0.1 µF | | yes |
| Feedback, Presence | 47 kΩ, 4.7 kΩ, 5 kΩ, 0.68 µF | Presence takes middle and treble out of the feedback | yes |
| Coupling | 22 nF three times, 47 pF | To the power tubes | yes |
| Grids of the power tubes | 150 kΩ each | Bias | yes. No stoppers in the drawing, 100 Ω in our model |
| V4, V5, screens | 6550, 1 kΩ each | Power tubes | yes |
| Output transformer | OT50MkII | | from a data sheet, see below |

### Supply

| Part | Value | Function | In our model |
|---|---|---|---|
| Capacitors, choke | 100 µF, choke, 50 µF | Anodes, then screens | yes, choke 5 H and 115 Ω |
| To V3, V2, V1 | 20 kΩ, 10 kΩ, 10 kΩ, 50 µF each | | yes |
| Mains transformer, diodes | PT50MkII | Voltage falls while the amp plays loud | as 250 Ω in front of the first capacitor |
| Hum of the mains | | | no |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Presence | 5 kΩ linear | 40 % | resistance in a row with 0.68 µF, none at 100 % | drawing |
| Bass | 1 MΩ audio | 40 % | 15 % of the resistance at half | drawing; the taper is ours |
| Middle | 25 kΩ linear | 60 % | divider | drawing |
| Treble | 250 kΩ linear | 60 % | divider | drawing |
| Volume 1 | 1 MΩ audio | 60 % | 15 % at half | drawing; the taper is ours |
| Volume 2 | 1 MΩ audio | 40 % | 15 % at half | drawing; the taper is ours |
| Input | four jacks | 1 High | one jack, or both channels with a cable from the lower jack of 1 to the upper jack of 2 | drawing; the cable is a habit of players |
| Power | rocker with a lamp | on | takes the amp and its cabinet out | ours |

Defaults are ours.

The front follows the photos [2]: black vinyl with white piping, black corners, a panel of brushed gold with a red and a black rocker, knobs with silver caps, jacks with six-sided nuts. Its name is our own, in a free font. The panel is higher and wider than on the real amp, so that the knobs are large enough for a mouse. Handle and feet are left out, the small lines between the numbers too. "MK II" stands where the real one has the letters of its series. The print above the two volume knobs is worn off on the photos, so their order is that of the Super Lead. The Standby switch is only painted.

Level in dB for very quiet notes, through the 4x12 Greenback with its microphone as preset. Channel 1, High, with every other knob at 50 % and Presence at 0 %:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| Every knob at 50 % | -30.3 | 5.5 | 11.3 | 8.7 | 10.1 | 15.8 | 24.2 | 8.3 |
| Bass 0 / 100 % | -39.8 / -27.8 | -1.4 / 6.6 | 7.3 / 11.3 | 8.3 / 8.1 | 11.4 / 9.8 | 16.4 / 15.8 | 24.3 / 24.2 | 8.4 / 8.3 |
| Middle 0 / 100 % | -30.7 / -30.0 | 5.3 / 5.8 | 11.1 / 11.8 | 7.0 / 10.4 | 3.6 / 12.5 | 11.8 / 17.5 | 21.4 / 25.4 | 5.9 / 9.4 |
| Treble 0 / 100 % | -30.0 / -30.6 | 5.7 / 5.4 | 11.8 / 10.8 | 9.6 / 8.1 | 9.4 / 11.8 | 11.9 / 18.9 | 18.5 / 27.6 | 1.9 / 11.7 |
| Presence 100 % | -31.4 | 4.8 | 15.6 | 12.7 | 14.4 | 21.2 | 31.5 | 17.7 |
| Volume 1 at 25 / 100 % | -40.0 / -17.0 | -4.0 / 18.0 | 2.0 / 21.2 | 0.2 / 15.2 | 3.3 / 13.8 | 10.9 / 18.2 | 20.3 / 26.0 | 4.9 / 10.0 |
| Low jack of channel 1 | -36.3 | -0.5 | 5.2 | 2.7 | 4.1 | 9.8 | 18.2 | 2.3 |
| Channel 2 instead, Volume 2 at 50 % | -16.3 | 12.4 | 10.0 | -0.1 | -5.5 | -6.2 | -4.2 | -26.1 |
| Both, Volume 1 and 2 at 50 % | -15.9 | 12.7 | 12.7 | 9.1 | 10.2 | 15.5 | 23.1 | 5.8 |

## 5. How our code models it

| File | Role |
|---|---|
| `amps/shared/FourInputCircuit.*` | The circuit. It is shared with [Marechal 1959](marechal_1959.md) and [Lenha Supergrupo](lenha_supergrupo.md): each amp is a list of parts |
| `amps/marechal_1987/Marechal1987Circuit.*` | The parts of this one |
| `amps/marechal_1987/Marechal1987.cpp` | Knobs, jacks, layout |
| `render/amps/marechal_1987.json` | The front |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h` | As for [Marechal 800-2203](marechal_800_2203.md) |

- The amp is cut in four: both halves of V1 with the inputs and the Volume knobs, V2 with the tone controls, V3, and the power tubes with transformer and speaker.
- The feedback arrives one step late, 5.2 µs, and `fromSpeaker` predicts a part of it. The values are those closest to SPICE among 24 that we tried.
- 192 kHz inside, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| ECC83 | As in [Marechal 800-2203](marechal_800_2203.md) | others |
| 6550 | As in [Amparo SVT](amparo_svt.md) | derived from the data sheet |
| Output transformer | 3200 Ω, 18.3 H, leakage 13.41 mH, wire 84.9 Ω and 0.770 Ω | manual: Hammond 1750N, sold as a replacement [7]. The wire of a real one has 89.1 Ω [6] |
| Its capacitance | 1.5 nF | ours, an estimate |
| Idle voltage at the anodes | 440 V | others: measured by an owner [6] |
| Bias | -50 V, which gives 41 mA per tube with its screen | ours, inside the range that the owner found [6] |
| Mains transformer and diodes | 250 Ω | derived: 453 V with 14 mA a tube and 440 V with 40 mA [6] |
| Choke | 5 H, 115 Ω | ours, as in Marechal 1959 |

At rest the model has 440 V at the anodes of the power tubes, 438 V at their screens, and 308, 265 and 248 V at the supplies of V3, V2 and V1. Marshall printed 295, 260 and 250 V for the last three in 1981 [4].

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "Marechal1987", "Marechal1987 circuit" and "Marechal1987 cost". References from `tests/spice/marechal_1987.py`, where ngspice solves the whole amp at once, with real windings, plucked notes.

| Case | Note, peak voltage | Input | Volume 1 / 2 / Bass / Middle / Treble / Presence | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| clean | 196 Hz, 30 mV | 2 High | 0 / 30 / 50 / 50 / 50 / 50 | -58.6 dB | -52 |
| crunch | 110 Hz, 0.2 V | 1 High | 50 / 0 / 30 / 70 / 60 / 40 | -40.3 dB | -39 |
| both | 146.8 Hz, 0.2 V | 1 and 2 | 60 / 40 / 40 / 60 / 60 / 30 | -37.1 dB | -36 |
| record | 329.6 Hz, 0.2 V | 1 High | 60 / 0 / 100 / 100 / 10 / 0 | -31.5 dB | -30 |
| full | 82.4 Hz, 0.6 V | 1 and 2 | 100 / 100 / 100 / 100 / 100 / 100 | -41.4 dB | -39 |

| Check | Limit | Measured |
|---|---|---|
| Power into a 16 Ω resistor at 1 kHz, below 12 % distortion | 45 to 90 W | 76 W |
| Power at most | below 130 W | 99 W |
| At rest | the voltages above, 41.4 mA per tube | passes |
| Unwanted sound, Volume 1 at 70 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz | -55 / -37 / -29 dB | -58 / -38 / -31 dB |
| After a loud note with every cabinet at eight settings, movement from step to step | below 50 mV | 0.13 mV |
| Moving the cable between the jacks | -60 dB, with the second cable -27 dB | -139 dB, with the second cable -31 dB |
| Every knob does what its name says | 2 dB | passes |
| CPU, stereo at 48 kHz, one amp with its cabinet | 25 % of one core | 12 % on Linux with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- Nobody has compared it with a real one, and nobody has judged it by ear yet.
- 76 W before 12 % distortion is more than the name says. The 6550 can give more than 50 W at 440 V, but the voltage was measured in an amp with EL34. Another owner measured 353 V in one of 1979 with 6550 [8], which would have less power.
- The voltages come from one owner on a forum, and only the anodes and the bias. Marshall's own of 1981 are for a lower supply.
- High notes at full volume contain sound that is not harmonic, a side effect of calculating in steps: around -30 dB at 2.6 kHz.
- Joining the channels thumps a little, as in a real amp.
- The amp does not know the volume in a room.

What would help: the voltages of an unchanged one with 6550 tubes, and measurements of its output transformer.

## 8. Sources

1. Unicord, drawing 70-23-11 of July 1970, "Marshall 1987 Lead Mark II": https://www.drtube.com/schematics/marshall/1987mk2u.gif, and page 3 of https://schematicheaven.net/marshallamps/jmp_lead_50w_1987.pdf
2. Photos of one of 23 November 1977 with 6550 tubes: https://www.creamcitymusic.com/vintage-1977-marshall-jmp-mk-ii-model-1987-50w-tube-amp-head
3. Unicord, the version with EL34: https://www.drtube.com/schematics/marshall/1987u.gif
4. Marshall, drawings of 24 April 1981 with voltages, here the "Standard Lead" with 50 W. Preamps: https://drtube.com/schematics/marshall/jcm800pr.gif, output stages: https://drtube.com/schematics/marshall/jcm800pw.gif
5. Unicord, the head with 100 W and 6550: https://www.drtube.com/schematics/marshall/1959mk2u.gif
6. An owner measures and repairs a 50 watt Marshall of 1972, replies 54 to 99: https://el34world.com/Forum/index.php?topic=20247.50
7. Hammond 1750N, data sheet: https://www.hammfg.com/files/parts/pdf/1750N.pdf
8. An owner of one of 1979 with 6550 tubes: https://music-electronics-forum.com/forum/amplification/guitar-amps/maintenance-troubleshooting-repair/17212-
