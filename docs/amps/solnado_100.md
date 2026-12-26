# Solnado 100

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
| Maker and model | Soldano, SLO-100 Super Lead Overdrive |
| Circuit we follow | A traced drawing of 1996 [1], compared with the annotated one of Rob Robinette [2] |
| Tubes | Five ECC83, one of them for the effects loop; four 6L6GC |
| Cabinet it is meant for | 16 ohms, [4x12 Vintage 30](../cabs/v30_4x12.md) here |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 100 W | [2] |
| Output transformer | 2.2 kΩ | others [2] |
| Phase inverter at rest | 32.5 V at the cathodes, 34 V at the tail | others [2] |
| Normal channel | Crunch loses 48 % of the signal, Clean 96 % | others [2] |
| Voltages, bias | Not on the drawing |  |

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

The front follows a photo of an SLO-100: tubes behind a black diamond mesh, white letters, a white panel, the same order of switches and knobs, a green light. Its name is our own, in a free font. The panel is higher than on the real amp, so that the knobs are large enough for a mouse. Depth is left out, because our circuit does not have it. The input jack and the Standby switch are only painted.

Level in dB for very quiet notes, through the usual cabinet with its microphone as preset. Every other knob at 50 %, Presence at 0 %, Bright off.

Overdrive channel:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | 0.7 | 21.3 | 30.2 | 29.5 | 29.9 | 36.5 | 34.5 | -8.6 |
| Bass 0 / 100 % | -8.6 / 3.7 | 14.1 / 22.8 | 25.6 / 30.4 | 29.0 / 28.9 | 31.3 / 29.6 | 37.0 / 36.4 | 34.6 / 34.5 | -8.5 / -8.6 |
| Middle 0 / 100 % | 0.3 / 1.0 | 21.0 / 21.6 | 29.8 / 30.7 | 27.3 / 31.3 | 24.0 / 32.3 | 33.3 / 38.0 | 32.3 / 35.6 | -10.5 / -7.6 |
| Treble 0 / 100 % | 2.2 / -0.6 | 23.0 / 19.9 | 32.2 / 28.5 | 31.9 / 27.9 | 30.1 / 31.5 | 32.4 / 40.0 | 28.2 / 39.0 | -15.6 / -3.6 |
| Presence 100 % | 0.2 | 20.4 | 30.5 | 31.4 | 33.9 | 43.3 | 45.2 | 6.7 |
| Overdrive Gain 100 % | 17.2 | 37.9 | 46.6 | 44.4 | 41.6 | 44.5 | 39.9 | -4.7 |

Normal channel, Crunch:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | -19.3 | -1.6 | 3.5 | -0.7 | -2.0 | 5.8 | 9.1 | -24.5 |
| Clean | -42.2 | -24.4 | -19.4 | -23.6 | -24.9 | -17.1 | -13.8 | -47.4 |
| Bright | -19.3 | -1.5 | 3.6 | 0.0 | 0.1 | 9.6 | 14.0 | -19.1 |
| Normal Gain 100 % | -2.9 | 14.9 | 19.9 | 15.8 | 14.4 | 22.0 | 25.0 | -9.5 |

A note of 0.2 V at the default settings peaks at -21.1 dBFS.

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
| Idle voltage at the anodes | 497 V | ours. The drawing gives none |
| Bias | -52 V, which gives 39 mA per tube | ours, an estimate |
| Mains transformer and diodes | 100 Ω | ours, an estimate |
| Choke | 5 H, 40 Ω | ours, an estimate |

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "Solnado100", "Solnado100 circuit" and "Solnado100 cost". References from `tests/spice/solnado_100.py`, where ngspice solves the whole amp at once, with real windings, plucked notes.

| Case | Note, peak voltage | Settings | Difference to SPICE | Below 6 kHz |
|---|---|---|---|---|
| clean | 196 Hz, 50 mV | Normal, Clean, Bright: Gain 70, Master 60 | -46.0 dB | -46 dB |
| crunch | 110 Hz, 0.4 V | Normal, Crunch: Gain 90, Bass 40, Middle 70, Treble 60, Master 80, Presence 80 | -19.4 dB | -25 dB |
| lead | 196 Hz, 50 mV | Overdrive: Gain 40, Master 50 | -25.2 dB | -28 dB |
| full | 110 Hz, 0.2 V | Overdrive: Gain 100, Bass 60, Middle 80, Treble 70, Master 100, Presence 80 | -15.1 dB | -21 dB |

Knobs that are not named are at 50 %. In a nearly square wave a shift of one microsecond already makes a difference of -20 dB, so the loud cases look worse than they are.

| Check | Limit | Measured |
|---|---|---|
| Power at 1 kHz, below 12 % distortion | 90 to 160 W | 152 W |
| Power at most | below 230 W | 199 W |
| Unwanted sound, Overdrive: Gain 70 %, Master 40 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz, without a cabinet | -32 / -30.5 / -28 dB | -35 / -34 / -32 dB |
| Click of Channel | -52 dB | -54 dB. A real one makes a noise too |
| Added latency at 48 kHz | below 0.5 ms | 4 samples, 0.08 ms |
| CPU, stereo at 48 kHz, without a cabinet | 25 % of one core | 12 % on Linux, 14 % on Windows, both with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation, every knob does what its name says | passes |

## 7. Caveats

- Nobody has compared it with a real one, and nobody has judged it by ear yet.
- Very high gain leaves tones that do not belong to the note, because the inside rate is limited. Behind the usual cabinet they are 44 dB below a loud 440 Hz tone and 37 dB below 1318.5 Hz.
- It gives more clean power than the 100 W it is sold with. The voltage and the bias are our choice, because the drawing does not show them.
- The drawing was traced from an amp, it is not from Soldano. It agrees with the annotated one in everything we compared.
- The effects loop is left out, but its two tubes are there.

## 8. Sources

1. Drawing of the SLO-100, 1996: https://schematicheaven.net/newamps/soldano_slo100.pdf
2. Rob Robinette, How the Soldano SLO-100 works: https://robrobinette.com/How_the_Saldano_SLO-100_Works.htm
3. Tubes: see [Marechal 800-2203](marechal_800_2203.md) and [Fenda Dupla](fenda_dupla.md)
