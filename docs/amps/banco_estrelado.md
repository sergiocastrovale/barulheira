# Banco Estrelado

<img src="images/banco_estrelado.webp" alt="Banco Estrelado" width="720">

Guitar amp after the Mesa/Boogie Lone Star, 100 watts. Origins are explained in the [index](../README.md).

## How to use it

A big American clean, and a second channel that goes from warm drive to smooth lead.

- **Place:** after overdrives and fuzz, before delay and reverb.
- **Channel:** 1 is clean, with the upper row of knobs. 2, with the lower row and a green light, is the same again, with one more tube when Drive is on.
- **Gain:** 1 stays clean for most of its range. **Drive 2:** gain of the extra tube. Set Gain 2 around 50 % first.
- **Thick, Thicker:** more upper mids and gain in channel 2.
- **Treble** also decides how much gain there is, as in [Banco 2C+](banco_2c.md). With Treble low, **Mid** and **Bass** decide more.
- **Presence:** treble before the power amp, for each channel.
- **Watts:** 100 or 50 for each channel, with four or two power tubes. 50 breaks up earlier.
- **Reverb:** springs, for each channel. 10 to 30 %.

| To get | Channel | Gain, Drive | Tone | Master | Factory preset |
|---|---|---|---|---|---|
| Wide clean with reverb | 1 | 45 % | Treble 55, Mid 50, Bass 40 % | 45 % | Night Sky |
| Clean that breaks up | 1, 50 W | 75 % | Treble 60, Mid 60, Bass 30 % | 60 % | |
| Blues lead | 2, Drive on | 60, 50 % | Treble 60, Mid 60, Bass 30 % | 45 % | |
| Rock rhythm | 2, Thick, Drive on | 65, 65 % | Treble 60, Mid 50, Bass 25 % | 40 % | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Mesa/Boogie, Lone Star, the first version, with 100 or 50 W for each channel. Board LS1A1. It came out in 2004, the Special in 2005 [4]. Later ones can also run at 10 W |
| Circuit we follow | Mesa drawing of 1 December 2003, six pages [1] |
| Tubes | Five ECC83, one of them for the effects loop; four 6L6GC, or two at 50 W |
| Looks | Drawn after a photo of the Lone Star Special, its sister with EL84 tubes. Knobs and switches are those of our circuit |
| Cabinet it is meant for | [2x12 Open Classic Lead](../cabs/lead80_2x12.md) here |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 100 or 50 W for each channel | [1] |
| Voltages at 100 W | 456, 455, 395, 315 and 302 V | schematic [1] |
| Bias | -51 V | schematic [1] |
| Output transformer | Mesa 562105, 2 kΩ | others: a dealer of replacements [2] |

## 3. Circuit

All values: schematic [1], unless noted.

### Preamp

| Part | Value | Function | In our model |
|---|---|---|---|
| V1 | ECC83, 100 kΩ, 1.5 kΩ, 15 µF | Extra tube of channel 2, with Drive on | yes |
| Drive 2 | 5 nF, 1 MΩ, 220 kΩ, 1 MΩ, 220 kΩ | Drive | yes |
| V2b | ECC83, 100 kΩ, 1.5 kΩ, 15 µF | First tube of a channel | yes |
| Tone controls | 250 pF, 100 kΩ, 0.1 µF, 47 nF, 250 kΩ, 250 kΩ, 10 kΩ | Treble, Bass, Mid, for each channel | yes |
| Thick, Thicker | 250 pF, 500 pF | Across the treble capacitor of channel 2 | yes |
| Gain | 1 MΩ, 120 pF with 82 kΩ, 100 kΩ | Gain, for each channel | yes |
| V2a | ECC83, 100 kΩ, 1.5 kΩ, 15 µF | Second tube | yes |
| Between | 47 nF, 2.2 MΩ with 20 pF, 680 kΩ or 1.01 MΩ | Lowers the level. The springs join in here | yes |
| V4 | ECC83, 100 kΩ, 1.5 kΩ, 100 µF | Third tube | yes |
| Master, Presence | 47 nF, 220 kΩ, 1 MΩ; 1 nF, 1 MΩ, 120 pF | For each channel | yes |
| Reverb driver | 470 kΩ, 150 kΩ, 1 µF, ECC83, 1.5 kΩ, 750 pF | Drives the springs through a transformer | yes, see the [index](README.md) |
| Behind the springs | ECC83, 100 kΩ, 2.2 kΩ, 1 µF, 3 nF, 56 kΩ, 250 kΩ, 470 kΩ | Reverb | yes |
| Switching | relays and a mute | A pause of about 40 ms, as in the real amp | yes |
| Effects loop, Output, Solo |  |  | no. The loop can be switched off in the real amp too, and takes these two knobs with it. Its tube still draws its current |

### Power amp

| Part | Value | Function | In our model |
|---|---|---|---|
| V5 | 3 nF, 330 kΩ, ECC83, 82 kΩ, 100 kΩ, 470 Ω, 15 kΩ, 1 MΩ, 120 pF, 0.1 µF | Phase inverter | yes |
| Feedback | 820 Ω from the 4 ohm winding, 100 Ω | Feedback | yes |
| To the power tubes | 0.1 µF, 220 kΩ, 2.2 kΩ each | Coupling, bias, grid resistors | yes |
| Power tubes | four 6L6GC, 470 Ω at each screen | At 50 W two of them lose their way to ground | yes |
| Supply | 220 µF twice in a row, choke, 30 µF, 5.6 kΩ, 30 µF, 5.6 and 4.7 kΩ, 30 µF, 6.8 kΩ, 30 µF | Anodes, screens, inverter, preamp | yes, choke 5 H and 60 Ω |
| Mains transformer, diodes |  | Voltage falls while the amp plays loud | as 100 Ω |
| Tube rectifier 5U4G, which can be chosen at 50 W |  |  | no, always diodes |
| Hum of the mains |  |  | no |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Gain | 1 MΩ each | 50, 55 % | 15 % at half | schematic; the taper is ours |
| Treble | 250 kΩ each | 55, 60 % | 15 % at half | schematic; the taper is ours |
| Mid | 10 kΩ linear each | 50, 55 % | resistance | schematic |
| Bass | 250 kΩ each | 40, 35 % | 15 % of the resistance at half | schematic; the taper is ours |
| Presence | 1 MΩ each | 50, 55 % | 15 % of the resistance at half | schematic; the taper is ours |
| Master | 1 MΩ each | 45, 40 % | 15 % at half | schematic; the taper is ours |
| Reverb | 250 kΩ each | 20, 15 % | 15 % at half | schematic; the taper is ours |
| Drive 2 | 1 MΩ | 55 % | 15 % at half | schematic; the taper is ours |
| Channel, Drive, Thick, Watts 1 and 2 | switches | 1, on, Normal, 100 W |  | schematic |
| Power | switch with a red light | on | takes the amp and its cabinet out | ours |

Defaults are ours.

The front follows a photo of the Lone Star Special: brown vinyl with leather corners, a cream panel with one row of knobs for each channel, a dark name plate and woven cane. Its name is our own, in a free font. The amp we model is the 100 watt Lone Star, so each channel has its own Reverb, and 100 or 50 watts to choose from. The jacks and the Standby switch are only painted.

Level in dB for very quiet notes, through the usual cabinet with its microphone as preset. Every other knob at 50 %, Presence and Reverb at 0 %, 100 W.

Channel 1:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | -14.6 | 6.0 | 3.8 | -5.0 | -8.4 | -6.7 | -7.0 | -27.7 |
| Bass 0 / 100 % | -27.7 / -8.4 | -5.6 / 8.9 | -5.0 / 4.1 | -8.8 / -5.9 | -8.4 / -9.0 | -6.2 / -6.8 | -6.8 / -7.0 | -27.6 / -27.7 |
| Mid 0 / 100 % | -15.8 / -13.5 | 4.7 / 7.2 | 2.1 / 5.3 | -8.5 / -2.3 | -16.0 / -4.7 | -11.2 / -3.8 | -10.2 / -4.8 | -30.6 / -25.7 |
| Treble 0 / 100 % | -14.4 / -15.4 | 6.3 / 5.2 | 4.1 / 2.9 | -4.4 / -2.7 | -9.1 / 0.4 | -11.7 / 4.4 | -15.0 / 4.5 | -36.6 / -15.8 |
| Presence 100 % | -14.6 | 5.7 | 3.3 | -5.3 | -7.8 | -3.4 | 0.7 | -15.6 |
| Gain 100 % | 1.9 | 22.5 | 20.2 | 11.2 | 7.1 | 7.1 | 4.2 | -18.5 |

Channel 2 with Drive:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | -7.6 | 17.3 | 17.2 | 9.2 | 6.0 | 7.4 | 6.1 | -16.2 |
| Drive off | -13.2 | 7.4 | 5.1 | -3.7 | -7.2 | -5.6 | -6.4 | -27.4 |
| Thick | -7.7 | 17.2 | 16.8 | 8.8 | 7.9 | 11.3 | 10.6 | -10.5 |
| Thicker | -7.7 | 17.1 | 16.7 | 9.4 | 10.6 | 14.2 | 13.5 | -7.5 |
| Drive 100 % | 8.4 | 33.1 | 32.8 | 24.7 | 21.4 | 22.9 | 22.0 | 0.4 |

A note of 0.2 V at the default settings peaks at -17.1 dBFS.

## 5. How our code models it

| File | Role |
|---|---|
| `amps/banco_estrelado/BancoEstreladoCircuit.*` | The circuit |
| `amps/banco_estrelado/BancoEstrelado.cpp` | Knobs, layout |
| `render/amps/banco_estrelado.json`, `render/parts.py` | The front |
| `core/dsp/Springs.*` | Reverb |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h` | As for [Marechal 800-2203](marechal_800_2203.md) |

- The amp is cut in front of every grid. Every part includes the grid of the next tube.
- The two channels use the same tubes with other pots, so switching only changes the pots, during the mute.
- The driver of the springs cuts off loud signals at its grid. That is a load for the tube in front of it, also with Reverb at 0 %.
- 192 kHz inside, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| ECC83 | As in Marechal 800-2203, with 2.3 pF from grid to anode and 1.6 pF from grid to cathode | see [Marechal 800-2203](marechal_800_2203.md); the capacitances are manual, with our estimate for the wiring |
| 6L6GC | As in [Fenda Dupla](fenda_dupla.md) | see there |
| Output transformer | 2000 Ω from anode to anode | others [2] |
| Its coils and wire | Hammond 1750U, scaled to that | ours. No data for the original found |
| Its capacitance | 2 nF | ours, an estimate |
| Idle voltage at the anodes | 456 V, at 50 W 461 V | schematic. The second is derived |
| Bias | -51 V, which gives 26.4 mA per tube | schematic |
| Mains transformer and diodes | 100 Ω | ours, an estimate |
| Choke | 5 H, 60 Ω | ours, an estimate |
| Switch of the springs, Bright or Warm | Warm | ours |
| Transformer and springs of the reverb | the same as in the Fender amps | ours. The drawing does not name them |

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "BancoEstrelado", "BancoEstrelado circuit" and "BancoEstrelado cost". References from `tests/spice/banco_estrelado.py`, where ngspice solves the whole amp at once without the springs, with real windings, plucked notes.

| Case | Note, peak voltage | Settings | Difference to SPICE | Below 6 kHz |
|---|---|---|---|---|
| clean | 196 Hz, 0.1 V | Channel 1: Treble 60, Bass 40 | -35.3 dB | -39 dB |
| crunch | 110 Hz, 0.4 V | Channel 2, Drive off, Thicker, 50 W: Gain 90, Treble 70, Mid 60, Bass 30, Presence 80, Master 60 | -26.2 dB | -30 dB |
| lead | 196 Hz, 50 mV | Channel 2, Drive 70, Thick: Gain 70, Treble 70, Bass 30, Presence 60, Master 40 | -26.1 dB | -28 dB |
| full | 110 Hz, 0.2 V | Channel 2, Drive 100: Gain 100, Treble 80, Mid 80, Bass 50, Presence 100, Master 100 | -23.0 dB | -32 dB |

Knobs that are not named are at 50 %. With finer steps they come to -44, -29, -32 and -37 dB.

| Check | Limit | Measured |
|---|---|---|
| Power at 1 kHz, below 12 % distortion | 85 to 150 W | 115 W |
| The same at 50 W | 40 to 80 W | 45 W |
| Power at most | below 220 W, 120 W | 156 W, 64 W |
| Unwanted sound, channel 2: Gain 60 %, Drive 70 %, Master 50 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz, without a cabinet | -70 / -48 / -35 dB | -74 / -54 / -41 dB |
| Click of Drive | -54 dB | -56 dB. A real one makes a noise too |
| Added latency at 48 kHz | below 0.5 ms | 4 samples, 0.08 ms |
| CPU, stereo at 48 kHz, without a cabinet | 25 % of one core | 9 % on Linux, 11 % on Windows, both with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation, every knob does what its name says | passes |

## 7. Caveats

- Nobody has compared it with a real one, and nobody has judged it by ear yet.
- Very high gain leaves tones that do not belong to the note, because the inside rate is limited. Behind the usual cabinet they are 95 dB below a loud 440 Hz tone and 58 dB below 1318.5 Hz.
- Two controls of the real amp are missing, Output and Solo. Use Level under the amp.
- Real springs differ a lot, and the drawing does not name the tank.
- The Lone Star Special with EL84 tubes is another amp.

## 8. Sources

1. Mesa/Boogie, drawing of the Lone Star, 2003: https://schematicheaven.net/boogieamps/boogie_lonestar.pdf
2. Tube Amp Doctor, output transformer for four 6L6GC by Mesa: https://www.tubeampdoctor.com/en/output-transf.-for-mesa-boogie-dual-rectifier-heartbreaker-dc-10-2-ninety-2-100?c=232
3. Tubes: see [Marechal 800-2203](marechal_800_2203.md) and [Fenda Dupla](fenda_dupla.md)
4. Premier Guitar, history of Mesa/Boogie: https://www.premierguitar.com/gear/a-mesa-boogie-history?page=2
