# Voz 30

<img src="images/voz_30.webp" alt="Voz 30" width="720">

Guitar amp after the Vox AC30 with Top Boost, 30 watts. Origins are explained in the [index](../README.md).

## How to use it

The British combo: it chimes when clean, and gets a bright, grainy crunch as soon as you turn it up. Its power tubes have no feedback from the speaker, so it reacts strongly to how hard you play.

- **Place:** after boosts and overdrives, before delay and reverb.
- **Channel:** a lever with three positions, instead of a cable between the inputs. Top Boost has the tone controls and more gain. Normal is darker, plainer and has only its volume. Both plays them together: fuller, and the two volumes become a tone control.
- **Top Boost Volume:** clean up to about 35 %, crunch at 50 to 60 %.
- **Treble, Bass:** they influence each other. Both up takes out the middle.
- **Cut:** takes treble away in the power amp. It works for all channels, and backwards: more Cut is darker.

| To get | Channel | Volume | Treble / Bass | Cut | Factory preset |
|---|---|---|---|---|---|
| Chime on the edge of crunch | Top Boost | 52 % | 60 / 50 % | 25 % | Church Bell |
| One side of a wide clean, with Fenda Dupla on the other | Top Boost | 45 % | 55 / 50 % | 30 % | Bell And Glass |
| Full and loud | Both | Normal 60 %, Top Boost 55 % | 50 / 40 % | 30 % | |
| Dark and simple, for a treble booster in front | Normal | 60 % | | 20 % | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Vox (Jennings Musical Industries), AC30/6 Normal of 1964, with the add-on unit "Top Boost" |
| Circuit we follow | Factory drawings OS/065, the AC30/6 Normal with its changes until 11 September 1964 [1], and OS/010, "Optional brilliance unit" [2]. There are at least four versions of OS/010, the first of December 1961. Ours is the fourth, with 320 V |
| Channels | Normal and Brilliant. The Vibrato/Tremolo channel is left out |
| Tubes | ECC83 in the preamp and phase inverter, four EL84, GZ34 |
| Looks | Drawn after a photo of a modern AC30 of the Custom series, sold since 2010 [5], with a magenta panel. It is not the amp of the circuit |
| Cabinet it is meant for | Its own, open at the back: [2x12 Open Blue](../cabs/blue_2x12.md) here |

We chose OS/065 because it is a factory drawing of the six-input amp that fits the drawing of the Top Boost unit. The unit began in 1961 as an addition in the back of the amp. From 1963 on Vox built it in, with its knobs on the panel [5]. No factory drawing of an AC30/6 with Top Boost built in is known [1], so we joined the two.

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Voltage of the supply of the Top Boost unit | 320 V, and 290 V behind its 10 kΩ | [2] |
| Voltages in the Top Boost unit | plate 180 V, cathode 1.65 V, follower 180 V | [2] |
| Power | 30 W is in the name | [1] |

## 3. Circuit

All values: schematics [1] and [2], with their part numbers where we could read them.

### Preamp

| Part | Value | Function | In our model |
|---|---|---|---|
| Inputs | two 68 kΩ side by side, 1 MΩ | In front of both first grids | yes |
| First tubes | ECC83, R5 and R6 220 kΩ, R4 1.5 kΩ and C1 25 µF shared by both | One per channel | yes |
| C3, VR2, 100 pF | 500 pF, 500 kΩ log | Top Boost Volume. The small capacitor lets only treble through | yes |
| C2, VR1 | 47 nF, 500 kΩ log | Normal Volume | yes |
| Second tube | ECC83, 100 kΩ, 1.5 kΩ, 25 µF, then a follower with 56 kΩ | Top Boost unit | yes |
| Tone controls | 50 pF, 100 kΩ, 22 nF twice, Treble 1 MΩ log, Bass 1 MΩ log, 10 kΩ | | yes |
| R9, R7 | 220 kΩ each | The channels meet | yes |
| Vibrato/Tremolo channel | | | no |

### Power amp

| Part | Value | Function | In our model |
|---|---|---|---|
| C5, C7 | 47 nF | To the phase inverter | yes |
| Phase inverter | ECC83, 100 kΩ twice, 1.2 kΩ, 47 kΩ, two 1 MΩ | | yes |
| Cut | 250 kΩ and 4.7 nF between both sides | | yes |
| To the power tubes | 0.15 µF, 220 kΩ, 1.5 kΩ each | | yes |
| Power tubes | four EL84, 100 Ω at each screen, 50 Ω and 250 µF for all cathodes | They make their own bias | yes, two and two as one |
| Feedback from the speaker | none | | |
| Output transformer | not specified | | from a data sheet, see below |

### Supply

| Part | Value | Function | In our model |
|---|---|---|---|
| Capacitors | 16 µF, choke, 16 µF | Anodes, then screens | yes, choke 15 H and 200 Ω |
| R11, R10 | 22 kΩ and 8 µF each | Phase inverter, first tubes | yes |
| Top Boost unit | 10 kΩ, 32 µF | | yes |
| Mains transformer, GZ34 | | Voltage falls while the amp plays loud | as 250 Ω |
| Hum of the mains | | | no |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Normal Volume | 500 kΩ log | 40 % | 15 % at half | schematic; the taper is ours |
| Top Boost Volume | 500 kΩ log | 50 % | 15 % at half | schematic; the taper is ours |
| Treble | 1 MΩ log | 55 % | 15 % at half | schematic; the taper is ours |
| Bass | 1 MΩ log | 50 % | 15 % at half. Turned up, the wiper moves towards ground | schematic; the taper is ours |
| Cut | 250 kΩ | 30 % | 15 % of the resistance at half, less resistance when turned up | schematic; the taper is ours |
| Channel | input jacks | Top Boost | lever with three positions: Normal, Both, Top Boost | ours, for the choice of jack and a cable |
| Power | switch with a red light | on | takes the amp and its cabinet out | ours |

Defaults are ours. On the original, the tone controls of the add-on unit sit on the back.

The front follows a photo of the top of an AC30 Custom of today, where its panel is: vents, handle, straps, and a magenta panel with the controls in white frames. Its name is our own, in a free font. The panel is higher than on the real amp, so that the knobs are large enough for a mouse. Reverb, tremolo and master volume of that later AC30 are left out, because our circuit does not have them, and Channel takes their place. The input jacks, the Standby switch and its light are only painted.

Level in dB for very quiet notes, through the 2x12 with its microphone as preset. Channel Top Boost, every other knob at 50 %, Cut at 0 %:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | -20.5 | 8.2 | 18.2 | 11.0 | 9.0 | 12.5 | 19.6 | 8.2 |
| Bass 0 / 100 % | -36.2 / -16.2 | -4.9 / 10.7 | 7.9 / 19.0 | 5.4 / 9.9 | 7.7 / 3.0 | 13.0 / 2.0 | 19.9 / 14.3 | 8.3 / 4.0 |
| Treble 0 / 100 % | -18.4 / -28.5 | 10.4 / 1.0 | 20.6 / 10.3 | 13.8 / 1.9 | 11.9 / 6.1 | 13.2 / 16.4 | 16.9 / 26.6 | 3.9 / 17.5 |
| Cut 100 % | -20.2 | 8.8 | 18.8 | 10.4 | 5.3 | 3.7 | 5.2 | -10.8 |
| Top Boost Volume 100 % | -4.0 | 24.6 | 34.6 | 27.2 | 24.8 | 27.8 | 33.4 | 19.5 |
| Normal channel, volume 50 % | -21.2 | 1.4 | 8.1 | 0.0 | -1.4 | 0.2 | 2.6 | -12.9 |

A note of 0.2 V at the default settings peaks at -17.6 dBFS.

## 5. How our code models it

| File | Role |
|---|---|
| `amps/voz_30/Voz30Circuit.*` | The first tubes and the values |
| `amps/shared/TopBoostPower.*` | Top Boost unit, phase inverter and power amp, shared with [Sem Igual 30](sem_igual_30.md) |
| `amps/voz_30/Voz30.cpp` | Knobs, layout |
| `render/amps/voz_30.json`, `render/parts.py` | The front |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h` | As for [Marechal 800-2203](marechal_800_2203.md) |

- The amp is cut in front of the second tube, the phase inverter and the power tubes. Every part includes the grid of the next tube.
- The bias of the power tubes is worked out all the time: they share one resistor and a large capacitor, so loud notes push the bias up and the amp compresses.
- 192 kHz inside, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| ECC83 | Model and constants of Dempwolf and Zölzer, "RSD-1" | others, see [Marechal 800-2203](marechal_800_2203.md) |
| EL84 | Fitted to the curves of Philips | derived from the data sheet [3]; errors of a few percent |
| Output transformer | 4000 Ω, 6.3 H, leakage 5.14 mH, wire 140.7 Ω and 0.720 Ω | manual: Hammond 1750V, made for the AC30 [4]. The original may differ |
| Its capacitance | 1 nF | ours, an estimate |
| Mains transformer and GZ34 | 250 Ω | ours, an estimate |
| Choke | 15 H, 200 Ω | ours, an estimate |

At rest the model has 325 V at the anodes, 319.9 V at the screens, 294 V at the phase inverter and 280.8 V in the preamp, 10.4 V at the cathodes and 47.3 mA in each power tube. That is more than the 12 W an EL84 may turn into heat, as in the real amp, which is known for wearing out its tubes.

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "Voz30", "Voz30 circuit" and "Voz30 cost". References from `tests/spice/voz_30.py`, where ngspice solves the whole amp at once, with real windings, plucked notes.

| Case | Note, peak voltage | Channel | Normal / Volume / Treble / Bass / Cut | Difference to SPICE |
|---|---|---|---|---|
| clean | 196 Hz, 10 mV | Top Boost | 0 / 35 / 50 / 50 / 30 | -54.2 dB |
| loud | 110 Hz, 0.15 V | Top Boost | 0 / 60 / 60 / 30 / 0 | -51.2 dB |
| normal | 196 Hz, 0.1 V | Normal | 60 / 0 / 50 / 50 / 50 | -49.5 dB |
| full | 82.4 Hz, 0.5 V | Both | 100 / 100 / 100 / 100 / 0 | -29.0 dB |

| Check | Limit | Measured |
|---|---|---|
| Power at 1 kHz, below 12 % distortion | 25 to 38 W | 31 W |
| Power at most | below 60 W | 34 W |
| Unwanted sound, Volume 80 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz | -60 / -47 / -30 dB | -64 / -51 / -32.5 dB |
| Every knob does what its name says | 2 dB | passes |
| Added latency at 48 kHz | below 0.5 ms | 4 samples, 0.08 ms |
| CPU, stereo at 48 kHz, without a cabinet | 25 % of one core | 9 % on Linux, 10 % on Windows, both with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- Nobody has compared it with a real AC30, and nobody has judged it by ear yet.
- There are many AC30 circuits. This is the one of 1964 with the Top Boost unit, not a later or reissued one. The front shows a later one.
- The Vibrato/Tremolo channel is missing.
- High notes at high Volume contain sound that is not harmonic, a side effect of calculating in steps.
- Tubes, transformers and pots differ from amp to amp.

## 8. Sources

1. Vox, factory drawing OS/065, shown at: https://www.voxac30.org.uk/vox_ac30_circuit_diagrams.html
2. Vox, factory drawing OS/010, shown at: https://www.voxac30.org.uk/vox_ac30_top_boost_circuit.html
3. Philips, EL84 data sheet: https://frank.pocnet.net/sheets/010/e/EL84.pdf
4. Hammond 1750V, data sheet: https://www.hammfg.com/files/parts/pdf/1750V.pdf
5. Wikipedia, versions of the AC30: https://en.wikipedia.org/wiki/Vox_AC30
