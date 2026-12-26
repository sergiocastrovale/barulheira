# Banco 2C+

<img src="images/banco_2c.webp" alt="Banco 2C+" width="720">

Guitar amp after the Mesa/Boogie Mark IIC+, 100 watts, with graphic equalizer. Origins are explained in the [index](../README.md).

## How to use it

The amp behind a famous metal rhythm sound and many fluid leads. The tone knobs come before the distortion, so they set the feel. The equalizer comes after it, and makes the sound.

- **Place:** after overdrives and fuzz, before delay and reverb.
- **Lead:** also one of the Pull switches, above Lead Drive. It adds two tubes to the clean way. Off, it is the Rhythm channel.
- **Volume:** gain of both channels. **Lead Drive:** gain of the lead tubes. **Lead Master:** their level. **Master:** how hard the power tubes work.
- **Treble, Bass, Middle:** they come before nearly all the gain. Keep Bass low, 10 to 30 %, when Volume is high, or the lows get muddy. Treble also sets how much gain is left.
- **Equalizer:** five sliders, 80 to 6600 Hz, up to 13 dB up or down. Middle is flat. The first quarter of the way does little, the ends do a lot. The famous shape is a V: outer ones up, 750 Hz down.
- **Pull:** on the original you pull a knob for these. Here you click the word above it, and a red light shows that it is on. Shift above Treble gives more mids and more gain. Shift above Bass and Deep give more bass. Bright above Volume 1 is for both channels, and the one above Lead Master gives more treble in the lead channel.
- **Presence:** more of everything, most in the treble, because less feedback is left.

| To get | Lead | Volume, Treble, Bass, Middle | Drive, Lead Master, Master | Equalizer | Factory preset |
|---|---|---|---|---|---|
| Fluid lead, Treble Shift on | on | 70, 70, 25, 40 % | 65, 40, 40 % | 75, 60, 20, 60, 70 % | Landmark Solo |
| Tight metal rhythm | on | 75, 75, 10, 30 % | 60, 40, 40 % | 85, 60, 10, 60, 80 % | |
| Clean with depth, Bright on | off | 45, 60, 40, 50 % | Master 60 % | off | |
| Edge of breakup, Deep on | off | 80, 60, 20, 60 % | Master 50 % | 60, 60, 40, 55, 55 % | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Mesa/Boogie, Mark IIC+, 100 W, with graphic equalizer, without reverb. An original, built for little more than a year from February 1984 on [8]. The reissue is a Simul-Class amp with 75 or 25 W [9] |
| Circuit we follow | Mesa drawing of the Mark IIC+ [1]. Its small print is hard to read, so the same sheet of the Mark III [2] and the Mark IIB [3] helped, and a set of build documents [4] |
| Tubes | Five ECC83, one of them only for the reverb; four 6L6GC |
| Looks | Drawn after a photo of the reissue of 2024 [9] |
| Cabinet it is meant for | 8 ohms, [1x12 EVM12L](../cabs/evm12l_1x12.md) here |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 60 or 100 W | [1] |
| Voltages, 100 W | 480 V at the anodes, bias -52 V | schematic [2] |
| Equalizer | 80, 240, 750, 2200, 6600 Hz | [1] |
| Sliders | 50 kΩ with a special taper, sold as S50K | others: a dealer of the spare part [5] |

## 3. Circuit

All values: schematic [1], unless noted.

### Preamp

| Part | Value | Function | In our model |
|---|---|---|---|
| V1a | ECC83, 150 kΩ, 1.5 kΩ, 0.47 µF and 15 µF over Bass Shift, 22 kΩ | First tube | yes |
| Tone controls | 250 pF, 750 pF over Treble Shift, 100 kΩ, 0.1 µF, 47 nF, 250 kΩ, 250 kΩ, 10 kΩ | Treble, Bass, Middle | yes |
| Volume | 1 MΩ, 180 pF over Bright | Volume | yes |
| V1b | ECC83, 100 kΩ, 1.5 kΩ, 15 µF | Second tube | yes |
| To V2a | 47 nF, 100 kΩ, 3.3 MΩ with 10 pF | Rhythm channel. The lead channel comes back this way too | yes |
| V2a | ECC83, 100 kΩ, 1.5 kΩ | Third tube | yes |
| Lead Master, effects loop | 47 nF, 47 kΩ, 250 kΩ, 150 kΩ, 4.7 kΩ, 47 kΩ, 120 pF | Lead Master works only with Lead on. Nothing is plugged into the loop | yes |
| V2b | ECC83, 120 kΩ, 1 kΩ, 0.47 µF, 15 µF over Deep, 15 kΩ | Fourth tube | yes |
| Master | 47 nF, 100 kΩ | Master | yes |
| Switches LDR1 to LDR5 | light dependent resistors | Switch channels, Treble Shift and equalizer | yes, 250 Ω lit and 50 MΩ dark, the channels within 10 ms |

### Lead channel

| Part | Value | Function | In our model |
|---|---|---|---|
| Lead Drive | 680 kΩ, 1 MΩ, 470 kΩ, 120 pF | From V1b | yes |
| V3b | ECC83, 82 kΩ, 1.5 kΩ, 15 µF | First lead tube | yes |
| Between | 20 nF, 270 kΩ, 68 kΩ, 1 nF | Lowers the level, takes away treble | yes |
| V4a | ECC83, 270 kΩ, 1 nF, 3.3 kΩ, 0.22 µF over Lead Bright, 22 kΩ | Second lead tube | yes |
| Out | 47 nF, 220 kΩ with 250 pF, 100 kΩ, 500 pF, 680 kΩ, 47 pF | Into V2a | yes |

### Equalizer

| Part | Value | Function | In our model |
|---|---|---|---|
| Q1 | 47 nF, 470 kΩ, 1 MΩ, 3.3 kΩ | Transistor in front | yes |
| Q2 to Q4 | 22 kΩ, 3.3 kΩ twice | Amplifier. The sliders go to its input or into its feedback | as an ideal amplifier that clips at +27 and -14 V |
| 80 Hz | 470 Ω, 1.5 H, 3.3 µF | Resonant circuit | yes |
| 240 Hz | 470 Ω, 0.39 H, 0.47 µF | Resonant circuit | yes |
| 750 Hz | 470 Ω, 0.22 H, 0.22 µF | Resonant circuit | yes |
| 2200 Hz | 1 kΩ, 68 mH, 0.15 µF | Resonant circuit | yes |
| 6600 Hz | 1 kΩ, 33 mH, 33 nF | Resonant circuit | yes |

### Power amp

| Part | Value | Function | In our model |
|---|---|---|---|
| V5 | ECC83, 47 nF, 100 kΩ, 82 kΩ, 91 kΩ, 470 Ω, 22 kΩ, 150 kΩ, 0.1 µF | Phase inverter | yes |
| Feedback and Presence | 250 kΩ, 3.3 kΩ, 56 kΩ with 5 nF from the 8 ohm winding; 3.3 kΩ with 47 nF, 1.5 kΩ | Feedback | yes |
| To the power tubes | 0.1 µF, 220 kΩ, 2.2 kΩ each | Coupling, bias, grid resistors | yes |
| V6 to V9 | four 6L6GC, 470 Ω at each screen | Power tubes | yes |
| Supply | 220 µF twice in a row, choke, 30 µF, 5.6 kΩ, 30 µF, 1 kΩ, 30 µF | Anodes, screens, inverter and late tubes, V1 | yes, choke 5 H and 230 Ω |
| Mains transformer, diodes |  | Voltage falls while the amp plays loud | as 100 Ω |
| Reverb, hum of the mains |  |  | no |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Volume, Lead Drive | 1 MΩ each | 70, 60 % | 15 % at half | schematic; the taper is ours |
| Treble | 250 kΩ linear | 70 % | divider | schematic |
| Bass | 250 kΩ | 25 % | 15 % of the resistance at half | schematic; the taper is ours |
| Middle | 10 kΩ linear | 40 % | resistance | schematic |
| Master | 100 kΩ | 40 % | 15 % of the resistance at half | schematic; the taper is ours |
| Lead Master | 250 kΩ | 40 % | 15 % of the resistance at half | schematic; the taper is ours |
| Presence | 250 kΩ | 40 % | 15 % of the resistance at half | schematic; the taper is ours |
| 80, 240, 750, 2200, 6600 Hz | 50 kΩ sliders | 75, 60, 20, 60, 70 % | 10 % at a quarter, half in the middle, 90 % at three quarters | value: schematic. Taper: others [5], and one measured slider of that kind [6] |
| Lead, Bright (Volume 1), Shift (Treble), Shift (Bass), Deep, Bright (Lead Master), EQ | switches | Lead and EQ on |  | schematic |
| Power | switch with a blue light | on | takes the amp and its cabinet out | ours |

Defaults are ours.

The front follows a photo of the reissue of the Mark IIC+ [9]: a black panel with a silver edge, black knobs with the numbers 0 to 10 on them, a grey field for the equalizer, woven cloth held by four screws, a blue light. Its name is our own, in a free font. The panel is higher than on the real amp, so that the knobs are large enough for a mouse. Presence is on the back of the original, and here beside the others. The two jacks and the Standby switch are only painted.

Level in dB for very quiet notes, through the usual cabinet with its microphone as preset. Every other knob at 50 %, sliders in the middle, Presence at 0 %, all switches but EQ off.

Rhythm channel:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | -27.4 | -5.9 | -5.0 | -9.4 | -3.7 | 2.8 | 3.0 | -17.7 |
| Bass 0 / 100 % | -39.7 / -21.2 | -16.3 / -3.3 | -11.3 / -5.4 | -9.1 / -11.1 | -2.5 / -4.0 | 3.2 / 2.8 | 3.1 / 3.0 | -17.7 / -17.7 |
| Middle 0 / 100 % | -28.7 / -26.3 | -7.3 / -4.6 | -7.2 / -3.2 | -14.7 / -6.3 | -6.0 / -1.7 | 1.7 / 3.8 | 2.2 / 3.7 | -18.4 / -17.0 |
| Treble 0 / 100 % | -26.7 / -28.0 | -5.0 / -6.5 | -3.6 / -5.8 | -8.2 / -7.3 | -8.8 / 1.0 | -9.3 / 7.8 | -12.7 / 8.3 | -34.7 / -12.1 |
| Bright | -27.4 | -5.9 | -4.9 | -8.9 | -2.0 | 7.1 | 10.7 | -7.2 |
| Treble Shift | -27.6 | -6.1 | -3.6 | -1.1 | 4.8 | 7.7 | 5.0 | -17.0 |
| Bass Shift | -20.9 | 0.7 | 0.5 | -6.0 | -2.2 | 3.3 | 3.2 | -17.6 |
| Deep | -22.4 | 1.1 | 2.4 | -3.4 | -0.3 | 4.1 | 3.3 | -17.6 |
| Presence 100 % | -24.5 | 1.7 | 1.8 | -3.7 | 2.9 | 12.5 | 18.1 | 2.8 |
| Volume 100 % | -11.0 | 10.6 | 11.4 | 7.0 | 12.7 | 19.1 | 19.3 | -0.9 |

Equalizer:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | -27.4 | -5.9 | -5.0 | -9.4 | -3.7 | 2.8 | 3.0 | -17.7 |
| 80 Hz 0 / 100 % | -39.6 / -15.1 | -17.3 / 5.6 | -10.3 / 0.3 | -11.0 / -7.7 | -4.2 / -3.2 | 2.7 / 3.0 | 2.9 / 3.1 | -17.7 / -17.6 |
| 240 Hz 0 / 100 % | -28.7 / -26.1 | -9.1 / -2.6 | -12.4 / 2.5 | -22.0 / 3.2 | -9.5 / 2.2 | 0.8 / 4.9 | 2.3 / 3.7 | -18.0 / -17.4 |
| 750 Hz 0 / 100 % | -27.8 / -27.0 | -6.8 / -4.9 | -7.5 / -2.5 | -16.4 / -2.3 | -16.1 / 8.8 | -2.4 / 8.1 | 1.1 / 4.9 | -18.5 / -16.9 |
| 2200 Hz 0 / 100 % | -27.6 / -27.2 | -6.4 / -5.3 | -6.5 / -3.5 | -13.2 / -5.6 | -10.8 / 3.4 | -6.4 / 12.1 | -4.4 / 10.5 | -22.3 / -13.1 |
| 6600 Hz 0 / 100 % | -27.4 / -27.4 | -5.9 / -5.8 | -5.1 / -4.9 | -9.7 / -9.1 | -4.6 / -2.8 | -0.3 / 6.0 | -4.8 / 10.9 | -27.0 / -8.4 |

One slider moved, the others in the middle, at its own pitch:

| Slider | 0 % | 10 | 25 | 40 | 60 | 75 | 90 | 100 % |
|---|---|---|---|---|---|---|---|---|
| 80 Hz | -13.4 | -6.9 | -2.7 | -0.8 | 0.8 | 2.7 | 6.9 | 13.4 |
| 240 Hz | -9.3 | -6.0 | -2.5 | -0.8 | 0.8 | 2.5 | 6.0 | 9.3 |
| 750 Hz | -12.9 | -6.4 | -2.4 | -0.7 | 0.7 | 2.4 | 6.4 | 12.9 |
| 2200 Hz | -8.8 | -5.4 | -2.3 | -0.7 | 0.7 | 2.3 | 5.4 | 8.8 |
| 6600 Hz | -8.9 | -5.7 | -2.5 | -0.8 | 0.8 | 2.5 | 5.7 | 8.9 |

Lead channel:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | -5.3 | 17.4 | 18.5 | 13.8 | 18.4 | 21.9 | 16.2 | -13.6 |
| Lead Bright | -5.7 | 17.5 | 19.8 | 17.5 | 24.5 | 30.5 | 27.2 | -0.4 |
| Lead Drive 100 % | 11.7 | 33.1 | 33.4 | 28.1 | 31.7 | 33.9 | 26.6 | -4.5 |

A note of 0.2 V at the default settings peaks at -16.7 dBFS.

## 5. How our code models it

| File | Role |
|---|---|
| `amps/banco_2c/Banco2CCircuit.*` | The circuit |
| `amps/banco_2c/Banco2C.cpp` | Knobs, layout |
| `render/amps/banco_2c.json`, `render/parts.py` | The front |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h` | As for [Marechal 800-2203](marechal_800_2203.md) |

- The amp is cut in front of every grid, and behind V1b, V2b and the equalizer. Every part includes the grid of the next tube.
- The lead tubes are always calculated, as they always play in the real amp too.
- The feedback from the speaker comes one step late, so most of it is predicted: see `StrongFeedback` in `core/dsp/PowerAmp.h`. The prediction of version 1.0 did not fit. With Presence near 0, where the feedback is strongest, the amp whistled at 1.1 kHz and -56 dB. The price: tones that do not belong to the note are about 1 dB louder than in version 1.0 without a cabinet, and at most 0.4 dB behind one.
- 192 kHz inside, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| ECC83 | As in Marechal 800-2203, with 2.3 pF from grid to anode and 1.6 pF from grid to cathode | see [Marechal 800-2203](marechal_800_2203.md); the capacitances are manual, with our estimate for the wiring |
| 6L6GC | As in [Fenda Dupla](fenda_dupla.md) | see there |
| Output transformer | 2000 Ω from anode to anode | ours: that of another Mesa for four 6L6GC, see [Banco Estrelado](banco_estrelado.md) |
| Its coils and wire | Hammond 1750U, scaled to that | ours. No data for the original found |
| Its capacitance | 2 nF | ours, an estimate |
| Idle voltage at the anodes | 480 V | schematic [2] |
| Bias | -52 V, which gives 30.8 mA per tube | schematic [2] |
| Mains transformer and diodes | 100 Ω | ours, an estimate |
| Choke | 5 H, 230 Ω | ours, an estimate |
| Sliders | S taper, `sTaper (travel, 0.2)` | see Controls |

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "Banco2C", "Banco2C circuit" and "Banco2C cost". References from `tests/spice/banco_2c.py`, where ngspice solves the whole amp at once, with real windings, plucked notes.

| Case | Note, peak voltage | Settings | Difference to SPICE |
|---|---|---|---|
| clean | 196 Hz, 50 mV | Bright: Volume 50, Treble 60, Bass 40, Master 60 | -43.7 dB |
| crunch | 110 Hz, 0.4 V | Treble Shift, Bass Shift, Deep: Volume 90, Treble 70, Bass 30, Master 80, Presence 70, EQ 80 60 25 60 75 | -33.1 dB |
| lead | 196 Hz, 50 mV | Lead, Treble Shift, Lead Bright: Volume 70, Treble 70, Bass 20, Middle 40, Drive 70, EQ the same | -27.1 dB |
| full | 110 Hz, 0.2 V | Lead and all switches: Volume 100, Treble 80, Bass 40, Middle 60, Master 100, Drive 100, Lead Master 100, Presence 90, EQ flat | -27.6 dB |

Knobs that are not named are at 50 %. With finer steps all four come to about -40 dB.

| Check | Limit | Measured |
|---|---|---|
| Power at 1 kHz, below 12 % distortion | 85 to 150 W | 128 W |
| Power at most | below 230 W | 176 W |
| Unwanted sound, Lead: Drive 70 %, Lead Master and Master 50 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz, without a cabinet | -34.5 / -32 / -28 dB | -36.5 / -33 / -29 dB |
| Click of Lead | -56 dB | -58 dB. A real one makes a noise too |
| Added latency at 48 kHz | below 0.5 ms | 4 samples, 0.08 ms |
| CPU, stereo at 48 kHz, without a cabinet | 25 % of one core | 13 % on Linux, 14 % on Windows, both with AVX2 |
| Silence after a loud note, 24 random settings with Volume up to 60 %, every cabinet | below -90 dB | passes |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation, every knob does what its name says | passes |

## 7. Caveats

- Nobody has compared it with a real one, and nobody has judged it by ear yet.
- Very high gain leaves tones that do not belong to the note, because the inside rate is limited. Behind the usual cabinet they are 45 dB below a loud 440 Hz tone and 36 dB below 1318.5 Hz.
- With Lead on, and Volume and Lead Drive both above about 75 %, it can start to hum at 20 Hz by itself, loudly. ngspice does the same with the whole circuit: the tubes hear each other through the supply. We do not know if a real one does it, because old amps differ. Turn one of the two down.
- No reverb. It was an option of the real amp.
- The transformer is an estimate. The Simul-Class version is a different power amp.
- A capacitor of 120 pF and a resistor of 470 kΩ at V3b are dashed on the drawing. We put them in.
- The IIC++ is not covered.

## 8. Sources

1. Mesa/Boogie, drawing of the Mark IIC+: https://schematicheaven.net/boogieamps/boogie_mkiic_plus.pdf
2. Mesa/Boogie, drawing of the Mark III, 1985: https://schematicheaven.net/boogieamps/boogie_mkiii.pdf
3. Mesa/Boogie, drawing of the Mark IIB: https://schematicheaven.net/boogieamps/boogie_mkiib.pdf
4. DIY Fever, Mark IIC+ build documents: https://diy-fever.com/amps/mesa-mark-iic-pcb/
5. Tube Amp Doctor, slide pot S50K for the equalizer of the Mark series: https://www.tubeampdoctor.com/en/mesa-boogie-slidepot.-for-equalizer-in-mk-i-mk
6. EEVblog forum, a slide pot for equalizers measured, 10 to 90 % between a quarter and three quarters: https://www.eevblog.com/forum/projects/ebay-75mm-slide-pots-interesting-taper
7. Tubes: see [Marechal 800-2203](marechal_800_2203.md) and [Fenda Dupla](fenda_dupla.md)
8. Wikipedia, the Mark IIC+: https://en.wikipedia.org/wiki/Mesa/Boogie_Mark_IIC%2B
9. Photos of the reissue: https://www.thomannmusic.com/mesa_boogie_mark_iic_head.htm
