# Marechal 45/100

<img src="images/marechal_100.webp" alt="Marechal 45/100" width="720">

Guitar amp after the Marshall JTM45/100 of 1966, 100 watts, with four KT66 tubes at 560 volts. Origins are explained in the [index](../README.md).

## How to use it

The ancestor of all Marshall stacks: the preamp of the [Marechal 45](marechal_45.md) in front of twice as many KT66 tubes, with 100 volts more and silicon diodes. It is as round as its smaller sister, but it stays clean longer, answers faster and is much louder. In 1967 EL34 tubes took over, and the sound of the [Marechal 1959](marechal_1959.md) began. It has no master volume, so distortion needs high volumes.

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
| Singing lead with the tone of the guitar turned down | 2 High | 0 / 100 % | 100 / 100 / 100 % | 100 % | Glimmer of Your Love |
| Big clean sound, for pedals in front | 2 High | 0 / 40 % | 40 / 60 / 65 % | 50 % | |
| Rock rhythm, both channels joined | 1 and 2 | 70 / 60 % | 20 / 80 / 65 % | 60 % | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Marshall, JTM45/100, sold as "Super 100" and as type 1959 |
| Circuit we follow | Marshall's own drawing "Basic schematic for Marshall 100 watt super trem amp, type 1959T" [1], without the tremolo |
| Tubes | Three ECC83 in the preamp and phase inverter, four KT66 |
| Looks | Drawn after photos of a JTM45 of 1966 [2], whose panel these amps had too. "M 45 100" is ours |
| Cabinet it is meant for | 16 ohms, [4x12 Greenback](../cabs/g12m_4x12.md) here |

These amps changed several times in two years [3]:

| When | What |
|---|---|
| 1965 | Two output transformers of the JTM45, about 470 V at the anodes, a choke with 690 Ω |
| Late 1965 to 1966 | One output transformer, Drake 1202-84 with 4 kΩ |
| 1966, our version | 560 V, a choke with 110 Ω |
| February 1967 | EL34 instead of KT66, another output transformer with 1.75 kΩ |

The capacitor beside the mixer resistor of channel 1 is hard to read on the drawing. It is 500 pF, says a history of these amps [3].

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 100 W | manual [1] |
| Power, the version of 1965 | 70 W where it starts to distort, more than 100 W at most | others [3] |
| Supply | 560 V at the anodes, 559 V after the choke, 470 V for V4, 390 V for V1 and V3 | manual [1] |
| V1 | 285 V at its anodes, 2 V at its cathodes | manual [1] |
| V3 | 225 V and 1.4 V, follower 225 V, supply 400 V | manual [1] |
| V4 | 310 and 300 V at the anodes, 52 V at the cathodes | manual [1] |
| Bias | -65 V, or -56 V, both numbers stand there. The chart says -60 V | manual [1] |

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
| Grids of the power tubes | 220 kΩ twice, 1.5 kΩ in front of one tube of each pair | Bias, stoppers | yes, as 1.5 kΩ in front of all four |
| V5 to V8, screens | KT66, 1 kΩ each | Power tubes | yes |
| Output transformer | not specified | | from a data sheet, see below |

### Supply

| Part | Value | Function | In our model |
|---|---|---|---|
| Mains transformer, diodes | | Voltage falls while the amp plays loud | as 110 Ω in front of the first capacitor |
| Capacitors, choke | 32 µF four times, two in a row twice, choke, 32 µF twice in a row | Anodes, then screens | yes, choke 3 H and 110 Ω |
| To V4, to V1 and V3 | 8.2 kΩ and 32 µF, 10 kΩ and 16 µF | | yes |
| V2 | ECC83 and a transistor | Tremolo | no |
| Hum of the mains | | | no |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Presence | 5 kΩ linear | 50 % | how much of the pot its capacitor bridges | drawing |
| Bass | 1 MΩ audio | 30 % | 15 % of the resistance at half | drawing; the taper is ours |
| Middle | 25 kΩ linear | 60 % | divider | drawing |
| Treble | 250 kΩ linear | 60 % | divider | drawing |
| Loudness 1 | 1 MΩ audio | 70 % | 15 % at half | drawing; the taper is ours |
| Loudness 2 | 1 MΩ audio | 50 % | 15 % at half | drawing; the taper is ours |
| Input | four jacks | 1 High | one jack, or both channels with a cable from the lower jack of 1 to the upper jack of 2 | drawing; the cable is a habit of players |
| Power | switch and lamp | on | takes the amp and its cabinet out | ours |

Defaults are ours.

The front follows the photos of the smaller sister [2]: black vinyl with gold piping, a panel of golden plexiglass with "MK II", two switches, a square red lamp as on the first Super Leads, knobs with silver caps, and jacks with six-sided nuts. Beside the jacks stands "M 45 100". Its name is our own, in a free font. The panel is higher and wider than on the real amp, so that the knobs are large enough for a mouse. Handle and feet are left out. The Standby switch is only painted.

Level in dB for very quiet notes, through the 4x12 Greenback with its microphone as preset. Channel 1, High, with every other knob at 50 % and Presence at 0 %:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| Every knob at 50 % | -22.4 | -0.4 | -0.0 | -9.1 | -13.2 | -8.8 | 2.1 | -10.4 |
| Bass 0 / 100 % | -32.5 / -19.4 | -8.4 / 0.9 | -4.9 / 0.0 | -9.8 / -9.7 | -11.6 / -13.6 | -8.0 / -8.8 | 2.3 / 2.1 | -10.3 / -10.4 |
| Middle 0 / 100 % | -22.7 / -22.1 | -0.7 / -0.1 | -0.5 / 0.8 | -11.5 / -6.9 | -22.5 / -9.9 | -12.9 / -6.6 | -0.2 / 3.5 | -12.2 / -9.3 |
| Treble 0 / 100 % | -22.3 / -22.4 | -0.4 / -0.5 | 0.3 / -0.3 | -8.2 / -9.7 | -13.5 / -11.4 | -13.1 / -5.0 | -5.2 / 6.2 | -19.1 / -6.5 |
| Presence 100 % | -22.5 | -0.3 | 1.2 | -5.9 | -6.6 | 2.3 | 18.8 | 13.7 |
| Loudness 1 at 25 / 100 % | -32.0 / -5.2 | -10.0 / 17.1 | -9.6 / 17.5 | -18.6 / 8.3 | -22.5 / 3.8 | -17.6 / 6.8 | -6.0 / 14.7 | -17.2 / -1.4 |
| Low jack of channel 1 | -28.4 | -6.5 | -6.0 | -15.1 | -19.2 | -14.8 | -3.9 | -16.4 |
| Channel 2 instead, Loudness 2 at 50 % | -22.4 | -0.4 | -0.1 | -9.7 | -15.3 | -14.6 | -9.7 | -28.7 |
| Both, Loudness 1 and 2 at 50 % | -17.2 | 4.7 | 5.1 | -4.4 | -9.7 | -7.8 | 0.7 | -13.6 |

## 5. How our code models it

| File | Role |
|---|---|
| `amps/shared/FourInputCircuit.*` | The circuit. It is shared with [Marechal 1959](marechal_1959.md), [Marechal 1987](marechal_1987.md), [Marechal 1992](marechal_1992.md), [Marechal 45](marechal_45.md) and [Lenha Supergrupo](lenha_supergrupo.md): each amp is a list of parts |
| `amps/marechal_100/Marechal100Circuit.*` | The parts of this one |
| `amps/marechal_100/Marechal100.cpp` | Knobs, jacks, layout |
| `render/amps/marechal_100.json` | The front |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h` | As for [Marechal 800-2203](marechal_800_2203.md) |

- The amp is cut in four: both halves of V1 with the inputs and the Loudness knobs, V2 with the tone controls, V3, and the power tubes with transformer and speaker.
- Both halves of V1 stand on one cathode resistor, so each channel moves the other a little.
- The feedback arrives one step late, 5.2 µs, and `fromSpeaker` predicts a part of it. The value is the smallest of twelve that keeps the amp quiet with every cabinet, with a margin.
- The three small supplies are loaded by the currents through the resistors at the anodes, not by those of the tubes. They differ, because the resistors also charge the coupling capacitors.
- 192 kHz inside, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| ECC83 | As in [Marechal 800-2203](marechal_800_2203.md) | others |
| KT66 | As in [Marechal 45](marechal_45.md) | derived from the data sheet |
| Output transformer | 3686 Ω, 19 H, leakage 9.94 mH, wire 42.4 Ω and 0.290 Ω | derived: two of the Hammond 1750Q [4] side by side, as the version of 1965 had two of the JTM45's |
| Its capacitance | 2 nF | ours, an estimate |
| Idle voltage at the anodes | 560 V | drawing |
| Bias | -65 V, which gives 30 mA per tube with its screen | drawing |
| Mains transformer and diodes | 110 Ω | ours, as in Marechal 1959 |
| Choke | 3 H, 110 Ω | others [3]. The drawing says 20 H, like that of the JTM45, but a choke with 690 Ω would lose more than the 1 V between 560 and 559 |

At rest, against the chart on the drawing:

| Place | Model | Drawing [1] |
|---|---|---|
| Supply of the anodes, of the screens | 560, 558 V | 560, 559 V |
| Supply of V4, of V1 and V3 | 475, 408 V | 470, 390 V |
| V1, anode and cathode | 281, 2.09 V | 285, 2 V |
| V3, anode, cathode, follower | 233, 1.43, 234 V | 225, 1.4, 225 V |
| V4, anodes and cathodes | 320, 310, 51.9 V | 310, 300, 52 V |

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "Marechal100", "Marechal100 circuit" and "Marechal100 cost". References from `tests/spice/marechal_100.py`, where ngspice solves the whole amp at once, with real windings, plucked notes.

| Case | Note, peak voltage | Input | Loudness 1 / 2 / Bass / Middle / Treble / Presence | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| clean | 196 Hz, 30 mV | 2 High | 0 / 30 / 50 / 50 / 50 / 50 | -54.5 dB | -52 |
| crunch | 110 Hz, 0.2 V | 1 High | 50 / 0 / 30 / 70 / 60 / 40 | -49.8 dB | -47 |
| both | 146.8 Hz, 0.2 V | 1 and 2 | 60 / 40 / 40 / 60 / 60 / 30 | -41.1 dB | -39 |
| record | 293.7 Hz, 0.2 V | 2 High | 0 / 100 / 100 / 100 / 100 / 100 | -33.8 dB | -32 |
| full | 82.4 Hz, 0.6 V | 1 and 2 | 100 / 100 / 100 / 100 / 100 / 100 | -32.9 dB | -31 |

| Check | Limit | Measured |
|---|---|---|
| Power into a 16 Ω resistor at 1 kHz, below 12 % distortion | 110 to 175 W | 141 W |
| Power at most | below 220 W | 194 W |
| At rest | the voltages above, 30.0 mA per tube | passes |
| Unwanted sound, both channels, Loudness 70 and 50 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz | -85 / -60 / -33 dB | -98 / -70 / -37 dB |
| After a loud note with every cabinet at eight settings, movement from step to step | below 50 mV | 0.03 mV |
| Moving the cable between the jacks | -60 dB, with the second cable -27 dB | -146 dB, with the second cable -37 dB |
| Every knob does what its name says | 2 dB | passes |
| CPU, stereo at 48 kHz, one amp with its cabinet | 25 % of one core | 9 % on Linux with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- Nobody has compared it with a real one, and nobody has judged it by ear yet.
- **The output transformer is the weakest part.** Nobody published measurements of a Drake 1202-84. Two smaller ones side by side have the right 4 kΩ, but its real bass and treble may differ.
- 141 W before 12 % distortion is more than the name says. Real supplies sag more, or real transformers lose more, than our estimates.
- The drawing shows the amp with tremolo. We found none from Marshall for the plain one.
- With every knob at 100 % the model is 33 dB from SPICE, which is about 2 %.
- High notes at full Loudness contain sound that is not harmonic, a side effect of calculating in steps: around -37 dB at 2.6 kHz.
- Joining the channels thumps a little, as in a real amp.
- The amp does not know the volume in a room.

What would help: measurements of a Drake 1202-84.

## 8. Sources

1. Marshall, "Basic schematic for Marshall 100 watt super trem amp, type 1959T", with a chart of voltages: https://www.drtube.com/schematics/marshall/1959t-66.gif
2. Photos of a JTM45 of 1966: https://www.premierguitar.com/pro-advice/vintage-vault/1966-marshall-jtm45-amp
3. A history of the early 100 watt Marshalls, with transformers and serial numbers: https://folk.ntnu.no/roef/JTM100.html
4. Hammond 1750Q, data sheet: https://www.tubeampdoctor.com/media/pdf/87/b3/de/1750q.pdf
