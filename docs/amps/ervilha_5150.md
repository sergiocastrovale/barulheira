# Ervilha 5150

<img src="images/ervilha_5150.webp" alt="Ervilha 5150" width="720">

Guitar amp after the Peavey 5150, 120 watts. Origins are explained in the [index](../README.md).

## How to use it

Dense, dark and percussive. Palm mutes hit like a block of concrete, hence the name.

- **Place:** after overdrives and fuzz, before delay and reverb.
- **Channel:** Lead or Rhythm. The red light is on for Lead, the green one for Rhythm. The tone controls serve both.
- **Lead Gain, Lead Post:** distortion and loudness of the Lead channel. 40 to 60 % is plenty of gain.
- **Rhythm Gain, Rhythm Post:** the same for the Rhythm channel.
- **Rhythm: Crunch or Clean:** Crunch has about 20 dB more gain.
- **Bright:** more treble in the Rhythm channel while its Gain is low.
- **Resonance:** bass of the power amp, around the resonance of the cabinet. **Presence:** its treble.
- An overdrive in front with little gain and a high level, such as [Crista](../pedals/crista.md), makes it tighter. So does Low Cut of the cabinet at 70 to 90 Hz.

| To get | Channel | Gain | Tone | Post | Factory preset |
|---|---|---|---|---|---|
| Heavy rhythm, tightened by Crista | Lead | 50 % | Low 60, Mid 40, High 55 % | 62 % | Concrete Wall |
| Lead | Lead | 60 % | Low 50, Mid 70, High 50 % | 50 % | |
| Crunch | Rhythm, Crunch | 60 % | Low 50, Mid 60, High 55 % | 50 % | |
| Clean | Rhythm, Clean, Bright | 50 % | Low 50, Mid 50, High 50 % | 70 % | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Peavey, 5150, the first one, built from 1992 on. In 2004 it was renamed 6505 [6]. The 5150 II, later 6505 Plus, is another amp |
| Circuit we follow | A redrawn schematic in five pages [1], compared with Peavey's service pack of the 5150 II [2] |
| Tubes | Five ECC83, one of them for the effects loop; four 6L6GC |
| Looks | Drawn after a photo of a first 5150 with Eddie Van Halen's signature on the panel. We left the signature out |
| Cabinet it is meant for | 16 ohms, [4x12 Vintage 30](../cabs/v30_4x12.md) here |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 120 W | manual |
| Output transformer | 2.1 kΩ | others: a dealer of replacements [3] |
| Anode voltage | 481 V | others: measured in a repair [4] |
| Current at rest | about 25 mA in each power tube, which is little | others [4] |
| Bias | Fixed, no trimmer | [1] |

## 3. Circuit

All values: schematic [1], unless noted.

### Preamp

| Part | Value | Function | In our model |
|---|---|---|---|
| R27, R30, C20, C15, R25, R22 | 22 kΩ twice, 39 pF, 0.1 µF, 1 MΩ, 68 kΩ | To the first grid | yes |
| V1a, R2, R12, C3 | ECC83, 220 kΩ, 1.82 kΩ, 1 µF | First tube, for both channels | yes |
| C6 | 22 nF | To both channels | yes |
| R29, C17, R41, VR2, C19, R40 | 470 kΩ, 2.2 nF, 1 MΩ, 1 MΩ, 1 nF, 1 MΩ | Lead Gain. Little bass gets through | yes |
| R19, C51 or R43, C13 | 470 kΩ, 270 pF or 2.2 MΩ, 470 pF | Rhythm, Clean or Crunch | yes |
| R21, C10, R75, S1, R23, C63 | 1 MΩ, 470 pF, 2.2 MΩ, 39 kΩ, 0.1 µF | Bright, and the way to ground in Clean | yes |
| VR1, C27 | 1 MΩ, 180 pF | Rhythm Gain | yes |
| V1b, R3, R17, C4, C26, R18 | ECC83, 100 kΩ, 1.82 kΩ, 1 µF, 22 µF | Second tube. Lead gets more bass | yes |
| C2, R6, R9, R20 | 22 nF, 470 kΩ, 1 MΩ, 220 kΩ | To the third tube | yes |
| V2a, R1, R15, C1, C48 | ECC83, 100 kΩ, 39 kΩ, 22 nF, 1 nF | Third tube. It cuts off one half of the wave early | yes |
| R11, R7, V2b, R4, R13, C5 | 330 kΩ, 220 kΩ, ECC83, 220 kΩ, 1.82 kΩ, 1 µF | Fourth tube | yes |
| R32, C57, R101, V5b, R96, R102 | 1 MΩ, 22 nF, 100 kΩ, ECC83, 220 kΩ, 2.2 kΩ | Fifth tube | yes |
| R87, C56, R88, R91, V5a, R86, R93, C58 | 1 MΩ, 22 nF, 1 MΩ twice, ECC83, 100 kΩ, 2.2 kΩ, 22 nF | Sixth tube, with feedback around it | yes |
| R89, C59, R94, R24 | 470 kΩ, 10 nF, 47 kΩ, 33 kΩ | Lowers the level, and shapes the bass | yes |
| R28, C14, C60, C18, C21 | 47 kΩ, 570 pF together, 22 nF twice | Tone controls | yes |
| VR5, VR3, VR4, R95 | 250 kΩ, 1 MΩ, 50 kΩ, 47 kΩ | High, Low, Mid | yes |
| VR6, VR7, R81 | 1 MΩ each, 2.2 MΩ | Rhythm Post, Lead Post | yes |
| C52, R79, R80, R16, V3 | 22 nF, 1 MΩ, 1 kΩ, 100 kΩ | Cathode follower for the effects loop, straight through here | yes |
| C53, R103, C65, R33, R85, C11, R26 | 0.33 µF twice, 100 kΩ, 220 kΩ, 100 kΩ, 47 nF, 1 MΩ | Behind the loop | yes |
| V3b, R5, R14, C61 | ECC83, 68 kΩ, 3.3 kΩ, 4.7 nF | Last tube of the preamp | yes |
| K1, K2, K4 | relays | Switch channels and Crunch | yes, fading within 10 ms |

### Power amp

| Part | Value | Function | In our model |
|---|---|---|---|
| C49, R50, R48, V4 | 22 nF, 1 MΩ, 100 kΩ, ECC83 | Phase inverter | yes |
| its resistors | 82 kΩ, 100 kΩ, 470 Ω, 10 kΩ, 4.7 kΩ |  | yes |
| R56, VR8, C12, C30 | 39 kΩ from the 8 ohm winding, 1 MΩ, 6.8 nF, 22 µF | Feedback and Resonance | yes |
| C8, C62, VR9 | 0.133 µF together, 10 kΩ | Presence | yes |
| To the power tubes | 47 nF, 220 kΩ, 2.2 kΩ each, C201 and C202 | Coupling, bias, grid resistors | yes |
| V6 to V9, R203 to R209 | four 6L6GC, 100 Ω at each screen | Power tubes | yes |
| CR200, CR201 | diodes from the anodes to ground | Catch voltage peaks | yes |
| C34, C38, R210, C35, C39 | 165 µF, 400 Ω, 50 µF together | Anodes, then screens. There is no choke | yes |
| R59 to R61, C36, C37, C33 | 4 kΩ, 22 kΩ, 10 kΩ, 47 µF, 22 µF twice | Inverter and preamp | yes |
| Mains transformer, diodes |  | Voltage falls while the amp plays loud | as 100 Ω |
| Hum of the mains |  |  | no |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Rhythm Gain, Lead Gain | 1 MΩ each | 50 % | 5 % at half | schematic; the taper is ours |
| Low | 1 MΩ | 55 % | 15 % of the resistance at half | schematic; the taper is ours |
| Mid | 50 kΩ linear | 50 % | divider | schematic |
| High | 250 kΩ linear | 55 % | divider | schematic |
| Rhythm Post, Lead Post | 1 MΩ each | 40, 30 % | 15 % at half | schematic; the taper is ours |
| Resonance | 1 MΩ | 50 % | 5 % at half | schematic; the taper is ours |
| Presence | 10 kΩ | 50 % | 15 % at half | schematic; the taper is ours |
| Channel | footswitch or switch | Lead |  | schematic |
| Rhythm: Crunch or Clean | switch | Crunch |  | schematic |
| Bright | switch | off |  | schematic |
| Power | switch with a red light | on | takes the amp and its cabinet out | ours |

Defaults are ours.

The front follows a photo of a first 5150 head: grey vinyl and corners, a honeycomb grille with the number behind it, a silver panel with the same groups, black pointer knobs from 1 to 10. Its name is our own, in a free font, and there is no signature. The panel is higher than on the real amp, so that the knobs are large enough for a mouse. The input jacks are only painted, and the Standby switch is left out.

Level in dB for very quiet notes, through the usual cabinet with its microphone as preset. Every other knob at 50 %, Resonance and Presence at 0 %, Bright off.

Lead channel:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | -5.5 | 19.8 | 27.4 | 26.4 | 29.9 | 33.3 | 29.3 | 3.4 |
| Low 0 / 100 % | -14.4 / -2.4 | 12.5 / 21.2 | 23.1 / 27.5 | 25.6 / 26.0 | 30.1 / 29.8 | 33.3 / 33.3 | 29.1 / 29.3 | 3.2 / 3.4 |
| Middle 0 / 100 % | -5.7 / -5.1 | 19.6 / 20.3 | 26.6 / 28.3 | 22.0 / 27.7 | 22.9 / 31.0 | 28.9 / 34.0 | 25.8 / 29.9 | 0.1 / 4.0 |
| High 0 / 100 % | -4.0 / -6.7 | 21.4 / 18.4 | 29.4 / 25.8 | 28.1 / 25.7 | 29.3 / 31.6 | 29.7 / 36.6 | 24.4 / 33.4 | -1.9 / 7.8 |
| Resonance 100 % | 0.3 | 33.0 | 32.5 | 29.4 | 31.7 | 34.1 | 29.5 | 3.4 |
| Presence 100 % | -5.7 | 18.7 | 27.6 | 28.5 | 34.2 | 40.2 | 40.0 | 17.5 |
| Lead Gain 100 % | 17.2 | 42.1 | 48.9 | 45.6 | 45.3 | 44.3 | 37.1 | 9.4 |

Rhythm channel, Clean:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | -36.3 | -14.4 | -10.7 | -16.2 | -15.7 | -12.9 | -15.3 | -39.2 |
| Bright | -36.5 | -14.9 | -11.2 | -15.5 | -12.9 | -7.7 | -6.9 | -27.0 |
| Crunch | -18.2 | 5.4 | 10.5 | 6.4 | 7.0 | 7.8 | 1.5 | -26.3 |
| Rhythm Gain 100 % | -10.3 | 11.5 | 15.1 | 9.0 | 8.0 | 7.4 | 0.1 | -28.2 |

A note of 0.2 V at the default settings peaks at -28.2 dBFS.

## 5. How our code models it

| File | Role |
|---|---|
| `amps/ervilha_5150/Ervilha5150Circuit.*` | The circuit |
| `amps/ervilha_5150/Ervilha5150.cpp` | Knobs, layout |
| `render/amps/ervilha_5150.json`, `render/parts.py` | The front |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h` | As for [Marechal 800-2203](marechal_800_2203.md) |

- The amp is cut in front of every grid. Every part includes the grid of the next tube.
- The first two tubes serve both channels, so nothing sleeps.
- 192 kHz inside, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| ECC83 | As in Marechal 800-2203, with 2.3 pF from grid to anode and 1.6 pF from grid to cathode | see [Marechal 800-2203](marechal_800_2203.md); the capacitances are manual, with our estimate for the wiring |
| 6L6GC | As in [Fenda Dupla](fenda_dupla.md) | see there |
| Output transformer | 2100 Ω from anode to anode | others [3] |
| Its coils and wire | Hammond 1750U, scaled to that | ours. No data for the original found |
| Its capacitance | 2 nF | ours, an estimate |
| Idle voltage at the anodes | 481 V | others [4] |
| Bias | -53.5 V, which gives 26.4 mA per tube | derived, to come close to [4] |
| Mains transformer and diodes | 100 Ω | ours, an estimate |

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "Ervilha5150", "Ervilha5150 circuit" and "Ervilha5150 cost". References from `tests/spice/ervilha_5150.py`, where ngspice solves the whole amp at once, with real windings, plucked notes.

| Case | Note, peak voltage | Settings | Difference to SPICE | Below 6 kHz |
|---|---|---|---|---|
| clean | 196 Hz, 50 mV | Rhythm, Clean, Bright: Gain 60, Post 60 | -40.6 dB | -42 dB |
| crunch | 110 Hz, 0.4 V | Rhythm, Crunch: Gain 80, Low 40, Mid 70, High 60, Post 80, Resonance 80, Presence 30 | -24.4 dB | -31 dB |
| lead | 196 Hz, 50 mV | Lead | -16.8 dB | -33 dB |
| full | 110 Hz, 0.2 V | Lead: Gain 100, Low 60, Mid 80, High 70, Post 100, Resonance 70, Presence 90 | -23.8 dB | -31 dB |

Knobs that are not named are at 50 %. In a nearly square wave a shift of one microsecond already makes a difference of -20 dB, so the loud cases look worse than they are.

| Check | Limit | Measured |
|---|---|---|
| Power at 1 kHz, below 12 % distortion | 100 to 170 W | 137 W |
| Power at most | below 250 W | 188 W |
| Unwanted sound, Lead: Gain 60 %, Post 40 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz, without a cabinet | -34.5 / -31 / -28.5 dB | -40 / -36 / -31 dB |
| Click of Channel | -49 dB | -52 dB. A real one makes a noise too |
| Added latency at 48 kHz | below 0.5 ms | 4 samples, 0.08 ms |
| CPU, stereo at 48 kHz, without a cabinet | 25 % of one core | 14 % on Linux, 17 % on Windows, both with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation, every knob does what its name says | passes |

## 7. Caveats

- Nobody has compared it with a real one, and nobody has judged it by ear yet.
- Very high gain leaves tones that do not belong to the note, because the inside rate is limited. Behind the usual cabinet they are 53 dB below a loud 440 Hz tone and 44 dB below 1318.5 Hz.
- The drawing was redrawn by somebody. The labels PLATE and SCREEN of the supply are swapped on it. The 5150 II shows how they belong.
- Real 5150s run their power tubes at even less current when the bias is left as it came. Ours follows one measured amp.
- The effects loop is left out, but its tube is there.

## 8. Sources

1. Schematic of the 5150: https://schematicheaven.net/newamps/peavey_evh5150.pdf
2. Peavey, service pack of the 5150 II: https://www.thetubestore.com/peavey-5150-ii-schematic
3. Tube Amp Doctor, output transformer for the 5150: https://www.tubeampdoctor.com/en/output-transformer-for-peavey-5150-5150-ii-6505-6505-6534
4. The Judybox amp blog, biasing a Peavey 5150: https://judyboxamp.blogspot.com/2013/10/biasing-peavey-5150.html
5. Tubes: see [Marechal 800-2203](marechal_800_2203.md) and [Fenda Dupla](fenda_dupla.md)
6. Wikipedia, versions of the Peavey 5150: https://en.wikipedia.org/wiki/Peavey_5150
