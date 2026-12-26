# Marechal Três-em-Um

<img src="images/marechal_tres.webp" alt="Marechal Três-em-Um" width="720">

Guitar amp after a Marshall Super Lead with the "3-in-1" modification of Jose Arredondo, 100 watts. The name is Portuguese for "three in one". Origins are explained in the [index](../README.md).

## How to use it

The hot-rodded amp of hard rock in the 1980s and 1990s: a [Marechal 1959](marechal_1959.md) with one more tube in front, a knob for it, and a master volume. It is three amps in one: the plain one, the one with both channels joined, and the one with the extra tube.

- **Place:** after wah, overdrive and phaser, before delay and reverb. All amps and cabinets are one block in the row.
- **Tube** (the small light beside Gain, a pull switch on the real amp): sends the guitar through the extra tube. Without it Gain does nothing.
- **Gain:** how hard the extra tube drives the rest. Below a third it only pushes, above it sings.
- **Volume I (High Treble):** volume of the bright channel, and the second gain knob. No treble goes around this knob, unlike in Marechal 1959, so low settings are not thin.
- **Join** (the small light beside the inputs): plays the dark channel as well, which adds bass and body.
- **Volume II (Normal):** volume of the dark channel. It is only heard with Join.
- **Master:** loudness behind the tone controls. Low, the preamp alone distorts. High, the power tubes join in.
- **Bass, Middle, Treble:** behind the distortion of the preamp. With much Gain and Join, turn Bass down.
- **Presence:** treble of the power amp, strong in this amp.
- **Level** (below the amp): loudness only. The sound stays the same.

| To get | Tube / Gain | Volume I / II, Join | Bass / Middle / Treble | Presence | Master | Factory preset |
|---|---|---|---|---|---|---|
| Heavy rhythm of the 1990s | on, 40 % | 40 / 65 %, on | 30 / 55 / 58 % | 45 % | 80 % | Not My Mutt |
| Hard rock of 1987, the power tubes working | on, 30 % | 100 / -, off | 50 / 85 / 70 % | 80 % | 100 % | Greetings From the Swamp |
| Classic crunch without the extra tube | off | 70 / 40 %, on | 40 / 60 / 60 % | 30 % | 100 % | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Marshall 1959 Super Lead, modified by Jose Arredondo in Los Angeles, the "3-in-1" version of the 1980s |
| Circuit we follow | The complete drawing by Richard Baines, 2005, of a Super Lead with such a stage [1], without diodes, and with a master volume of ours |
| Tubes | Four ECC83 in the preamp and phase inverter, the first one half used, four EL34 |
| Looks | Drawn after photos of two real amps with this modification [2] [3], one of them a Super Lead of 1973 |
| Cabinet it is meant for | 16 ohms, [4x12 V30](../cabs/v30_4x12.md) here |

Arredondo never published a drawing, and hardly two of his amps are the same. What is known, and what follows from it:

| Question | What the sources say | Here |
|---|---|---|
| What is the 3-in-1? | An extra tube with its own gain knob, a master volume behind the tone controls, one pull switch for the tube, one that joins the channels, no diodes [2] | the same |
| Where is the extra tube? | A photo shows it in front of V1, fed from the same supply, with its output at a jack of the bright channel [3] | the same |
| Its parts | Read from photos and copied by builders. Baines gives a full set [1] | Baines |
| The master volume | Behind the tone controls. In some amps with diodes to ground [3] | 1 MΩ, no diodes |
| Transformers and voltages | Those of the Super Lead | as in Marechal 1959 |

Frank Levi did similar work on rental amps at S.I.R. in Los Angeles: a Super Lead with one more tube. He never published his values, and builders still argue about them [4]. With Master at 100 % this amp stands in for his.

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 100 W, four EL34 | [2] |
| Voltages | None are published for such an amp | |
| The same without the modification | 276 V at the supply of V2 | an owner, see [Marechal 1959](marechal_1959.md) |

## 3. Circuit

All values: drawing [1], unless noted.

### Preamp

| Part | Value | Function | In our model |
|---|---|---|---|
| Input | 68 kΩ and 68 kΩ side by side, 34 kΩ | At the jack | yes |
| V0, one half | ECC83, 100 kΩ, 2.7 kΩ, 0.68 µF | The extra tube. Its supply is that of V1 | yes |
| Behind V0 | 22 nF, 470 kΩ to ground | | yes |
| Gain | 1 MΩ audio | | yes |
| V1, bright channel | ECC83, 100 kΩ, 2.7 kΩ, 0.68 µF | Less gain for bass | yes |
| V1, normal channel | ECC83, 100 kΩ, 820 Ω, 330 µF | Full gain down to the lowest string | yes |
| Into the two knobs | 2.2 nF, 22 nF | The bright channel loses bass again | yes |
| Volume I, Volume II | 1 MΩ audio each | No capacitor across Volume I | yes |
| Mixer | 470 kΩ and 470 kΩ, 500 pF at the bright one | | yes |
| V2, first half | ECC83, 100 kΩ, 820 Ω without a capacitor | Second or third gain stage | yes |
| V2, second half | ECC83, 100 kΩ | Follower, drives the tone controls | yes |
| Tone controls | 500 pF, 33 kΩ, 22 nF, 22 nF | | yes |
| Treble, Bass, Middle | 250 kΩ, 1 MΩ audio, 25 kΩ | | yes |
| Master | 1 MΩ audio | Between Treble and the phase inverter | yes. Its place is from [2], its value from other amps of this maker [3] |

### Power amp

| Part | Value | Function | In our model |
|---|---|---|---|
| V3 | ECC83, 82 kΩ, 100 kΩ | Phase inverter | yes |
| Its bias | 470 Ω, 10 kΩ, 1 MΩ, 1 MΩ, 0.1 µF | | yes |
| Feedback | 47 kΩ from the 8 ohm winding | | yes |
| Presence | 5 kΩ, 0.1 µF | Takes treble out of the feedback | yes |
| To the power tubes | 22 nF each, 47 pF between the sides | | yes |
| Their grids | 220 kΩ, 1.5 kΩ each | | yes |
| V4 to V7, screens | EL34, 1 kΩ each | | yes, two and two as one |
| Output transformer | not specified | | from a data sheet, as in Marechal 1959 |

### Supply

| Part | Value | Function | In our model |
|---|---|---|---|
| Capacitors, choke | 50 µF, choke, 50 µF | Anodes, then screens | yes, choke 5 H and 115 Ω |
| Resistors | 8.2 kΩ and 10 kΩ, then 10 kΩ, then 10 kΩ | V3, then V2, then V1 and V0 | yes, with 100, 50 and 50 µF |
| Mains transformer, diodes | | Voltage falls while the amp plays loud | as 110 Ω in front of the first capacitor |
| Hum of the mains | | | no |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Gain | 1 MΩ audio | 45 % | 15 % at half | drawing; the taper is ours |
| Volume I | 1 MΩ audio | 55 % | 15 % at half | drawing; the taper is ours |
| Volume II | 1 MΩ audio | 40 % | 15 % at half | drawing; the taper is ours |
| Bass | 1 MΩ audio | 40 % | 15 % of the resistance at half | drawing; the taper is ours |
| Middle | 25 kΩ linear | 60 % | divider | drawing |
| Treble | 250 kΩ linear | 60 % | divider | drawing |
| Presence | 5 kΩ linear | 40 % | how much of the pot its capacitor bridges | drawing |
| Master | 1 MΩ audio | 45 % | 15 % at half | ours |
| Tube | pull switch | on | the guitar goes to V0 and from Gain to V1, or straight to V1 | [2]; the exact wiring is ours |
| Join | pull switch | off | connects the grid of the normal channel to that of the bright one, or to ground | [2]; the exact wiring is ours |
| Power | switch and lamp | on | takes the amp and its cabinet out | ours |

Defaults are ours.

The front follows the photos [2] [3]: black vinyl with gold piping, a gold metal panel, the lamp and two toggle switches at the left, then Master, Presence, Bass, Middle, Treble and both Volumes, three jacks, and Gain in the place of the fourth. The real amps pull a knob to switch. Here two small lights do it, because a mouse cannot pull. The jacks are only a picture: the guitar is always in the upper one of channel I. The name is our own, in a free font. The panel is higher and wider than on the real amp, so that the knobs are large enough for a mouse, and handle and feet are left out.

Level in dB for very quiet notes, measured with eight steady tones through the 4x12 V30 with its microphone as preset. Tube on, Join off, every other knob at 50 % and Presence at 0 %:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| Every knob at 50 % | -33.3 | -7.7 | 0.7 | -1.6 | -1.9 | 4.8 | 4.1 | -18.3 |
| Bass 0 / 100 % | -42.5 / -30.7 | -14.5 / -6.6 | -3.3 / 0.7 | -1.9 / -2.1 | -0.6 / -2.2 | 5.3 / 4.7 | 4.2 / 4.0 | -18.3 / -18.3 |
| Middle 0 / 100 % | -33.7 / -33.0 | -7.9 / -7.4 | 0.5 / 1.2 | -3.3 / 0.1 | -8.3 / 0.5 | 0.8 / 6.4 | 1.3 / 5.3 | -20.8 / -17.3 |
| Treble 0 / 100 % | -32.5 / -34.0 | -6.8 / -8.5 | 1.8 / -0.4 | -0.1 / -2.6 | -2.1 / -0.4 | 1.2 / 8.0 | -1.4 / 8.0 | -24.4 / -14.2 |
| Presence 100 % | -33.6 | -7.8 | 2.1 | 1.6 | 3.9 | 14.0 | 17.6 | -0.2 |
| Gain 25 / 100 % | -43.9 / -16.9 | -18.3 / 8.7 | -9.9 / 17.1 | -12.2 / 14.8 | -12.5 / 14.4 | -5.7 / 21.2 | -6.0 / 20.9 | -27.1 / -0.2 |
| Volume I at 25 / 100 % | -43.1 / -20.3 | -17.6 / 6.7 | -9.2 / 16.4 | -11.4 / 14.8 | -11.7 / 14.8 | -5.0 / 21.7 | -5.5 / 21.1 | -27.5 / -1.0 |
| Master 25 / 100 % | -43.7 / -16.8 | -18.2 / 8.8 | -9.8 / 17.1 | -12.0 / 14.9 | -12.4 / 14.6 | -5.7 / 21.3 | -6.5 / 20.5 | -29.2 / -2.1 |
| Tube off | -42.6 | -19.4 | -14.1 | -18.6 | -19.9 | -13.4 | -13.5 | -34.1 |
| Join on, Volume II at 50 % | -19.0 | 2.6 | 8.1 | 4.1 | 2.1 | 7.0 | 4.6 | -19.8 |

## 5. How our code models it

| File | Role |
|---|---|
| `amps/marechal_tres/MarechalTresCircuit.*` | The circuit |
| `amps/marechal_tres/MarechalTres.cpp` | Knobs, switches, layout |
| `render/amps/marechal_tres.json` | The front |
| `core/dsp/Glides.h` | Both switches |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h` | As for [Marechal 800-2203](marechal_800_2203.md) |

- The amp is cut in four: V0 and both halves of V1 with Gain and both Volumes, V2 with the tone controls and Master, V3, and the power tubes with transformer and speaker. Every part includes the grid of the next tube.
- The feedback arrives one step late, 5.2 µs, and `fromSpeaker` predicts part of it. This step and the time between two samples are most of the difference to SPICE in the case "full" below: it falls from -24.6 to -27.2, -30.0 and -31.7 dB at two, four and eight times the rate.
- Both switches are five resistances that change over a few milliseconds.
- 192 kHz inside, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| ECC83, EL34 | As in [Marechal 800-2203](marechal_800_2203.md) | others, and derived from the data sheet |
| Output transformer, its capacitance | As in [Marechal 1959](marechal_1959.md) | a data sheet, and an estimate |
| Idle voltage at the anodes, bias | 480 V, -41 V | as in Marechal 1959 |
| Mains transformer, choke | 110 Ω, 5 H and 115 Ω | as in Marechal 1959 |
| Capacitance from grid to plate | 2.3 pF: 1.6 pF in the tube, the rest wiring | manual; the wiring is ours |

At rest the model has 480 V at the anodes of the power tubes, 475 V at their screens, and 337, 285 and 262 V at the supplies of V3, V2 and V1. They are higher than in Marechal 1959 because 1.8 kΩ less is in front of V3.

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "MarechalTres", "MarechalTres circuit" and "MarechalTres cost". References from `tests/spice/marechal_tres.py`, where ngspice solves the whole amp at once, with real windings, plucked notes.

| Case | Note, peak voltage | Tube, Join | Gain / Volume I / II / Bass / Middle / Treble / Presence / Master | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| clean | 196 Hz, 30 mV | off, off | 0 / 40 / 0 / 50 / 50 / 50 / 50 / 60 | -44.7 dB | -43 |
| plain | 146.8 Hz, 0.2 V | off, on | 0 / 70 / 40 / 40 / 60 / 60 / 30 / 100 | -43.2 dB | -41 |
| crunch | 110 Hz, 0.1 V | on, off | 30 / 50 / 0 / 30 / 70 / 60 / 40 / 50 | -47.7 dB | -46 |
| lead | 220 Hz, 0.2 V | on, on | 70 / 70 / 30 / 40 / 80 / 60 / 50 / 30 | -30.6 dB | -29 |
| quiet | 440 Hz, 3 mV | on, off | 50 / 40 / 0 / 20 / 0 / 100 / 0 / 40 | -34.9 dB | -33 |
| full | 82.4 Hz, 0.6 V | on, on | 100 / 100 / 100 / 100 / 100 / 100 / 100 / 100 | -24.6 dB | -23 |

| Check | Limit | Measured |
|---|---|---|
| Power into a 16 Ω resistor at 1 kHz, below 12 % distortion | 90 to 150 W | 136 W |
| Power at most | below 220 W | 165 W |
| At rest | the voltages above, 41.4 mA per tube | passes |
| Unwanted sound, everything full, 440 / 1318.5 / 2637 Hz, 48 kHz | -45 / -35 / -25 dB | -55 / -58 / -36 dB |
| After a loud note with every cabinet at eight settings, movement from step to step | below 50 mV | 0.13 mV |
| The switches Tube and Join | -60 dB and -27 dB | -66 dB and -57 dB |
| Every knob does what its name says | 2 dB | passes |
| CPU, stereo at 48 kHz, one amp with its cabinet | 25 % of one core | 10 % on Linux with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- Nobody has compared it with a real amp of this kind, and nobody has judged it by ear yet.
- The parts are those of a builder's drawing, not of one certain amp by Arredondo. The switches and the master volume are wired as the sources describe them, but no drawing of them exists.
- Amps with the diodes behind the master volume sound different, more compressed. They are left out on purpose.
- Everything full is far from what anybody plays, and it is where the model is least exact.
- After a big turn of the knobs the supply of the first tubes needs some seconds to settle, as in a real amp.
- The amp does not know the volume in a room.

## 8. Sources

1. Richard Baines, "Bainzy gain stage mod", complete layout of 2005 with values: https://1978guitarsandspecs.wordpress.com/2023/03/31/jose-omar-arredondo/
2. What the 3-in-1 modification contains, with photos of a Super Lead of 1973: https://www.metallicagearhistory.com/post/gear-spotlight-hetfield-s-1973-jose-modded-marshall-super-lead
3. Photos of other amps by Arredondo, inside and outside, and his master volume. The same page as [1]
4. Builders about the amps of Frank Levi: https://ampgarage.com/forum/viewtopic.php?t=36176
