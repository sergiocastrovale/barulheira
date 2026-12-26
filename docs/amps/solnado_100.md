# Solnado 100

<img src="images/solnado_100.webp" alt="Solnado 100" width="720">

Guitar amp after the Soldano SLO-100, 100 watts. Origins are explained in the [index](../README.md).

## How to use it

Thick, singing high gain with firm bass. The Overdrive channel has one more tube than a hot-rodded Marshall, and one of them clips early on purpose.

- **Place:** after overdrives and fuzz, before delay and reverb.
- **Channel:** Overdrive or Normal. Tone controls and Presence serve both.
- **Overdrive Gain, Overdrive Master:** distortion and loudness of the Overdrive channel. Most of the sound is made before Master, so it also works quietly.
- **Normal Gain, Normal Master:** the same for the Normal channel.
- **Normal:** Crunch lets about half of the signal on, Clean only a twenty-fifth.
- **Bright:** more treble in the Normal channel while its Gain is low.
- **Presence:** treble of the power amp. The Middle knob does a lot here.

| To get | Channel | Gain | Tone | Master | Factory preset |
|---|---|---|---|---|---|
| Singing lead | Overdrive | 65 % | Bass 50, Middle 70, Treble 55 % | 35 % | Molten Lead |
| Tight rhythm | Overdrive | 45 % | Bass 40, Middle 50, Treble 60 % | 45 % | |
| Classic crunch | Normal, Crunch | 80 % | Bass 50, Middle 65, Treble 55 % | 60 % | |
| Clean | Normal, Clean | 60 % | Bass 50, Middle 50, Treble 60 % | 70 % | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Soldano, SLO-100 Super Lead Overdrive, as drawn in 1996. The amp came out in 1987. Since 2020 another company builds it, with a Depth knob on the front [4] |
| Circuit we follow | A traced drawing of 1996 [1], compared with the annotated one of Rob Robinette [2] |
| Tubes | Five ECC83, one of them for the effects loop; four 6L6GC |
| Looks | Drawn after a photo of the SLO-100 Classic of today [5]. Its Depth knob is left out, because the older amp has none |
| Cabinet it is meant for | 16 ohms, [4x12 Vintage 30](../cabs/v30_4x12.md) here |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 100 W | [2] |
| Output transformer | 2.2 kΩ | others [2] |
| Phase inverter at rest | 34 V at the cathodes, 32.5 V at the tail | others [2] |
| Normal channel | Crunch loses 48 % of the signal, Clean 96 % | others [2] |
| Voltages | 497 V at the anodes, 495 V at the screens, 378, 350 and 359 V for the preamp | others [2] |
| Bias | A trimmer. The parts around it reach from about -55 to -59 V | derived from the drawing [2] |
| Measured by owners | 480 to 505 V, and 25 to 30 mA per tube | others [6] |

## 3. Circuit

All values: schematic [1], unless noted.

### Preamp

| Part | Value | Function | In our model |
|---|---|---|---|
| R1, R2 | 1 MΩ, 68 kΩ | To the first grid | yes |
| V1a, R4, R3, C1 | ECC83, 220 kΩ, 1.8 kΩ, 1 µF | First tube, for both channels | yes |
| C2 | 20 nF | To both channels | yes |
| R6, R7 | 470 kΩ, 39 kΩ | Clean: lowers the Normal channel | yes |
| R10, C5, S2, P2 | 470 kΩ, 470 pF, 500 kΩ | Normal Gain and Bright | yes |
| V1b, R15, R16, C7 | ECC83, 100 kΩ, 2.2 kΩ, 20 nF | Second tube of the Normal channel | yes |
| R5, C3, P1, C100 | 470 kΩ, 2 nF, 500 kΩ, 1 nF | Overdrive Gain. Little bass gets through | yes |
| R8, V2a, R11, R9, C4 | 470 kΩ, ECC83, 100 kΩ, 1.8 kΩ, 1 µF | Second tube of the Overdrive channel | yes |
| C6, R12, R13 | 20 nF, 470 kΩ, 1 MΩ | To the third tube | yes |
| V2b, R19, C9, R14 | ECC83, 100 kΩ, 1 nF, 39 kΩ | Third tube. With so little current it cuts off one half of the wave early | yes |
| C10, R20, R17, C8, R18, R21 | 20 nF, 2.2 MΩ twice, 120 pF, 330 kΩ, 220 kΩ | Mixes the channels | yes |
| V3b, R22, R23, C11 | ECC83, 220 kΩ, 1.8 kΩ, 1 µF | Fourth tube | yes |
| V3a, R25, R24 | ECC83, 100 kΩ, 2.2 kΩ | Cathode follower for the effects loop, straight through here | yes |
| C12, R26, V4b, R28, R27 | 1 µF, 1 MΩ, ECC83, 220 kΩ, 2.2 kΩ | Behind the loop | yes |
| V4a, R29 | ECC83, 100 kΩ | Cathode follower for the tone controls | yes |
| C14, R30, C15, C16 | 470 pF, 47 kΩ, 20 nF twice | Tone controls | yes |
| P3, P4, P5 | 250 kΩ, 1 MΩ, 25 kΩ | Treble, Bass, Middle | yes |
| P6, P7 | 1 MΩ each | Overdrive Master, Normal Master | yes |
| VR1 to VR4 | light dependent resistors | Switch the channels | yes, 250 Ω lit and 50 MΩ dark, within 10 ms |

### Power amp

| Part | Value | Function | In our model |
|---|---|---|---|
| C17, R31, V5 | 20 nF, 1 MΩ, ECC83 | Phase inverter | yes |
| R33, R34, R32, R35, R36 | 82 kΩ, 100 kΩ, 470 Ω, 10 kΩ, 4.7 kΩ | Its resistors | yes |
| Feedback, C19, P8 | 39 kΩ from the 4 ohm winding, 0.1 µF, 25 kΩ | Feedback and Presence | yes |
| To the power tubes | 47 nF, 220 kΩ, 2.2 kΩ each | Coupling, bias, grid resistors | yes |
| V6 to V9, R42, R43 | four 6L6GC, 475 Ω for two screens each | Power tubes | yes |
| C30 to C33 | 200 µF together | Anodes | yes |
| T3, C34, C35 | choke, 100 µF together | Screens | yes, 5 H and 40 Ω |
| R60 to R62, C36 to C38 | 10 kΩ, 15 kΩ twice, 40 µF, 10 µF twice | Inverter and preamp | yes |
| Mains transformer, diodes |  | Voltage falls while the amp plays loud | as 100 Ω |
| Hum of the mains |  |  | no |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Normal Gain, Overdrive Gain | 500 kΩ each | 50, 60 % | 15 % at half | schematic; the taper is ours |
| Bass | 1 MΩ | 50 % | 15 % of the resistance at half | schematic; the taper is ours |
| Middle | 25 kΩ linear | 60 % | divider | schematic |
| Treble | 250 kΩ linear | 55 % | divider | schematic |
| Normal Master, Overdrive Master | 1 MΩ each | 45, 35 % | 15 % at half | schematic; the taper is ours |
| Presence | 25 kΩ linear | 45 % | resistance in series with C19 | schematic |
| Channel | footswitch or switch | Overdrive |  | schematic |
| Normal: Crunch or Clean | switch | Crunch |  | schematic |
| Bright | switch | off |  | schematic |
| Power | switch with a green light | on | takes the amp and its cabinet out | ours |

Defaults are ours.

The front follows a photo of the SLO-100 Classic of today [5]: tubes behind a black diamond mesh, white letters, a white panel, the same order of switches and knobs, a green light. Its name is our own, in a free font. The panel is higher than on the real amp, so that the knobs are large enough for a mouse. Depth is left out, because our circuit does not have it. The input jack and the Standby switch are only painted.

Level in dB for very quiet notes, through the usual cabinet with its microphone as preset. Every other knob at 50 %, Presence at 0 %, Bright off.

Overdrive channel:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | -4.0 | 22.8 | 30.2 | 28.3 | 30.6 | 34.3 | 30.4 | 4.0 |
| Bass 0 / 100 % | -13.1 / -1.0 | 15.7 / 24.2 | 25.8 / 30.5 | 27.9 / 27.7 | 32.0 / 30.2 | 34.9 / 34.2 | 30.6 / 30.4 | 4.0 / 3.9 |
| Middle 0 / 100 % | -4.4 / -3.7 | 22.5 / 23.1 | 29.9 / 30.8 | 26.1 / 30.2 | 24.7 / 33.0 | 31.1 / 35.9 | 28.2 / 31.6 | 2.0 / 5.0 |
| Treble 0 / 100 % | -2.5 / -5.3 | 24.5 / 21.4 | 32.3 / 28.5 | 30.7 / 26.8 | 30.9 / 32.1 | 30.3 / 37.8 | 24.1 / 35.0 | -3.1 / 8.9 |
| Presence 100 % | -4.3 | 21.9 | 30.7 | 30.1 | 34.2 | 40.4 | 40.3 | 17.4 |
| Overdrive Gain 100 % | 12.5 | 39.4 | 46.7 | 43.3 | 42.5 | 42.4 | 35.9 | 8.0 |

Normal channel, Crunch:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | -24.1 | -0.3 | 3.5 | -1.9 | -1.3 | 3.6 | 5.1 | -13.1 |
| Clean | -47.0 | -23.1 | -19.3 | -24.8 | -24.2 | -19.3 | -17.7 | -35.9 |
| Bright | -24.1 | -0.3 | 3.7 | -1.2 | 0.7 | 7.4 | 10.1 | -7.7 |
| Normal Gain 100 % | -7.7 | 16.2 | 20.0 | 14.6 | 15.1 | 19.9 | 21.0 | 2.1 |

A note of 110 Hz with 0.2 V peaks at -17.3 dBFS at the default settings.

## 5. How our code models it

| File | Role |
|---|---|
| `amps/solnado_100/Solnado100Circuit.*` | The circuit |
| `amps/solnado_100/Solnado100.cpp` | Knobs, layout |
| `render/amps/solnado_100.json`, `render/parts.py` | The front |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h` | As for [Marechal 800-2203](marechal_800_2203.md) |

- The amp is cut in front of every grid. Every part includes the grid of the next tube.
- Both channels are always calculated, as they always play in the real amp too. A trace of the Normal channel gets through while Overdrive is on.
- 192 kHz inside, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| ECC83 | As in Marechal 800-2203, with 2.3 pF from grid to anode and 1.6 pF from grid to cathode | see [Marechal 800-2203](marechal_800_2203.md); the capacitances are manual, with our estimate for the wiring |
| 6L6GC | As in [Fenda Dupla](fenda_dupla.md) | see there |
| Output transformer | 2200 Ω from anode to anode | others [2] |
| Its coils and wire | Hammond 1750U, scaled to that | ours. No data for the original found |
| Its capacitance | 2 nF | ours, an estimate |
| Idle voltage at the anodes | 497 V | others [2] |
| Bias | -55.5 V, which gives 28 mA per tube | derived: within reach of the trimmer, and what owners set [6] |
| Mains transformer and diodes | 100 Ω | ours, an estimate |
| Choke | 5 H, 40 Ω | ours, an estimate |

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "Solnado100", "Solnado100 circuit" and "Solnado100 cost". References from `tests/spice/solnado_100.py`, where ngspice solves the whole amp at once, with real windings, plucked notes.

| Case | Note, peak voltage | Settings | Difference to SPICE | Below 6 kHz |
|---|---|---|---|---|
| clean | 196 Hz, 50 mV | Normal, Clean, Bright: Gain 70, Master 60 | -44.2 dB | -44 dB |
| crunch | 110 Hz, 0.4 V | Normal, Crunch: Gain 90, Bass 40, Middle 70, Treble 60, Master 80, Presence 80 | -19.5 dB | -25 dB |
| lead | 196 Hz, 50 mV | Overdrive: Gain 40, Master 50 | -24.9 dB | -28 dB |
| full | 110 Hz, 0.2 V | Overdrive: Gain 100, Bass 60, Middle 80, Treble 70, Master 100, Presence 80 | -15.1 dB | -22 dB |

Knobs that are not named are at 50 %. In a nearly square wave a shift of one microsecond already makes a difference of -20 dB, so the loud cases look worse than they are.

| Check | Limit | Measured |
|---|---|---|
| Power at 1 kHz, below 12 % distortion | 90 to 160 W | 147 W |
| Power at most | below 230 W | 195 W |
| Unwanted sound, Overdrive: Gain 70 %, Master 40 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz, without a cabinet | -32 / -30.5 / -28 dB | -36 / -36 / -33 dB |
| Click of Channel | -52 dB | -54 dB. A real one makes a noise too |
| Added latency at 48 kHz | below 0.5 ms | 4 samples, 0.08 ms |
| CPU, stereo at 48 kHz, without a cabinet | 25 % of one core | 12 % on Linux, 14 % on Windows, both with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation, every knob does what its name says | passes |

## 7. Caveats

- Nobody has compared it with a real one, and nobody has judged it by ear yet.
- Very high gain leaves tones that do not belong to the note, because the inside rate is limited. Behind the usual cabinet they are 44 dB below a loud 440 Hz tone and 37 dB below 1318.5 Hz.
- It gives more clean power than the 100 W it is sold with, 147 W. Real transformers and supplies lose more than our estimates.
- The drawing was traced from an amp, it is not from Soldano. It agrees with the annotated one in everything we compared.
- The effects loop is left out, but its two tubes are there.

## 8. Sources

1. Drawing of the SLO-100, 1996: https://schematicheaven.net/newamps/soldano_slo100.pdf
2. Rob Robinette, How the Soldano SLO-100 works: https://robrobinette.com/How_the_Saldano_SLO-100_Works.htm
3. Tubes: see [Marechal 800-2203](marechal_800_2203.md) and [Fenda Dupla](fenda_dupla.md)
4. Wikipedia, history of the SLO-100: https://en.wikipedia.org/wiki/Soldano_SLO-100
5. Photos of the SLO-100 Classic: https://www.thomannmusic.com/soldano_slo_100_classic_head.htm
6. Rig-Talk, new tubes for an SLO-100: https://www.rig-talk.com/forum/threads/retube-time-soldano-slo-100.183627/, and the voltage of newer ones: https://www.rig-talk.com/forum/threads/bad-slo-innards-plate-voltage-n-such.281006/

We know 6 only from excerpts that a search engine shows.
