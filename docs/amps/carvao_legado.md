# Carvão Legado

<img src="images/carvao_legado.webp" alt="Carvão Legado" width="720">

Head with two channels after the Carvin Legacy VL100 of 1999, 100 watts, four EL34 and springs. Origins are explained in the [index](../README.md).

## How to use it

A singing lead channel with a lot of gain and round treble, and a loud clean channel that takes pedals well.

- **Place:** after all drive pedals, before delay and reverb if you want them behind the amp.
- **Lead:** the switch between the channels. The jewel shows Lead.
- **Drive:** the gain of the lead channel. It has three tubes of its own, so past 70 % notes sustain by themselves.
- **Volume:** how loud the lead channel is. Above about 40 % the power tubes add their own distortion.
- **Presence:** on the lead channel a knob that takes treble *away* as it goes down. On the clean channel a switch that takes the lows out in front of Volume.
- **Reverb:** the same springs for both channels.

| To get | Channel | Drive | Volume | Bass / Middle / Treble | Presence | Reverb | Factory preset |
|---|---|---|---|---|---|---|---|
| Singing lead | Lead | 75 % | 40 % | 50 / 70 / 50 % | 50 % | 10 % | |
| Rock rhythm | Lead | 40 % | 35 % | 45 / 60 / 60 % | 60 % | 0 % | |
| Clean with springs | Clean | none | 45 % | 45 / 50 / 55 % | off | 30 % | |
| Base for pedals | Clean | none | 60 % | 40 / 65 / 50 % | on | 0 % | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Carvin, Legacy VL100 head. The same drawing is for the combo VL212 [1] |
| Years | Drawing 30-32101 revision D, 16 December 1999 [1] |
| Tubes | five 12AX7 (ECC83), four EL34. Silicon diodes as rectifier |
| Looks | Drawn after photos of a VL100 head [2]. The badge of the player whose amp it was is left out |
| Cabinet it is meant for | Carvin's own with four Celestion Vintage 30, here the [4x12 V30](../cabs/v30_4x12.md) |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 100 W with four tubes, 50 W with two | [1] |
| Voltages at the supplies B+, A, B and C | 455, 445, 415, 385 V | [1] |
| Current of all four power tubes | 100 mA | [1] |
| Clean channel, 30 mV at 1 kHz | 19 V at 8 Ω | [1] |
| Return of the effects loop, 240 mV | 25 V at 8 Ω | [1] |
| Feedback | 12 dB | [1] |
| Springs | Carvin 70-00927. TAD's replacement: 8333 Ω in, 2575 Ω out, 3 springs, two lengths | [1] [3] |
| Output transformer | Carvin 15-02116, no data | [1] |

## 3. Circuit

All values: schematic [1]. Part names are those of the drawing.

| Part | Values | In our model |
|---|---|---|
| First tube V1.B, for both channels | 1 kΩ, 220 kΩ to ground, 220 kΩ, 910 Ω with 1 µF | yes |
| Lead, Drive | 2.2 nF, 500 kΩ, 560 pF to ground | yes |
| Lead, V1.A, V2.B, V2.A | 220, 150 and 220 kΩ, each with a capacitor of 560 or 1120 pF across it; 1.5 kΩ with 1 µF, 3.3 kΩ alone, 2.2 kΩ with 47 µF | yes |
| Lead, tone controls | 250 pF, 100 kΩ, 10 nF, 10 and 11.1 nF across the two halves of Bass, 33 nF, 2.2 nF | yes |
| Lead, Volume and Presence | 47 kΩ, 1 MΩ; 500 kΩ with 2.2 nF to ground | yes |
| Clean, tone controls | 250 pF, 100 kΩ, 4.7 and 22 nF across the two halves of Bass, 2.2 nF | yes |
| Clean, Presence | 330 pF past 470 kΩ, in series with 10 nF | yes |
| Clean, Volume and V3.B | 1 MΩ with 82 pF to ground; 220 kΩ, 1.5 kΩ alone | yes |
| Springs, V4 | 82 pF, 47 kΩ, 220 Ω; 220 kΩ, 1.5 kΩ; Reverb 100 kΩ | yes |
| V3.A in front of the phase inverter | 180 and 33 kΩ, 100 kΩ, 910 Ω with 10 µF | yes |
| Phase inverter V5 | 100 kΩ each, 560 Ω, 22 kΩ, 22 kΩ | yes |
| Feedback | 10 µF and 360 kΩ from the 8 Ω tap to the *grid* of the phase inverter | yes, with 2.2 µF |
| Power tubes | 47 nF, 220 kΩ, 4.7 kΩ for each | yes |
| Supply | 66 µF, 350 Ω, 22 µF, 2.2 kΩ, 22 µF, 4.7 kΩ, 22 µF | yes |
| Effects loop, line out, footswitch | | no, the loop is a wire |
| Switches on the back: 100 or 50 W, EL34 or 6L6, ohms | | no: four EL34, 100 W |

- **Capacitors across the anode resistors** round the lead channel off, each a little more.
- **The feedback goes to the grid.** With the 100 kΩ in front of it, this works like the summing point of an operational amplifier, and makes the power amp firm.

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Drive | 500 kΩ audio | 60 % | 15 % at half | schematic; the taper is ours |
| Volume | 1 MΩ linear | 45 % | linear | schematic |
| Bass, Treble, for each channel | 1 MΩ linear | 45 to 55 % | linear | schematic |
| Middle, for each channel | 25 kΩ audio | 60, 50 % | 15 % at half | schematic; the taper is ours |
| Presence | 500 kΩ audio | 50 % | 15 % at half | schematic; the taper is ours |
| Clean Volume | 1 MΩ audio | 50 % | 15 % at half | schematic; the taper is ours |
| Reverb | 100 kΩ linear | 15 % | linear | schematic |
| Lead, Clean Presence | switches | on, off | | schematic |
| Power | | on | takes the amp and its cabinet out | ours |

Defaults are ours.

The front follows the photos [2]. The names are our own, in free fonts.

Level in dB for very quiet notes, through the 4x12 V30 with its microphone as preset, Reverb at 0. Lead channel, every knob at 50 %:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| As above | -14.3 | 19.1 | 30.6 | 27.5 | 22.6 | 25.3 | 20.2 | -10.3 |
| Drive 25 / 100 % | -24.9 / 1.8 | 8.6 / 34.7 | 20.2 / 45.1 | 17.2 / 41.2 | 12.4 / 36.3 | 15.7 / 39.9 | 11.9 / 36.5 | -16.3 / 8.6 |
| Bass 0 / 100 % | -42.0 / -10.3 | -3.4 / 22.5 | 13.6 / 32.8 | 17.9 / 28.1 | 20.7 / 21.9 | 25.7 / 25.0 | 20.3 / 20.1 | -10.2 / -10.3 |
| Middle 0 / 100 % | -14.4 / -14.1 | 19.1 / 19.3 | 30.6 / 31.0 | 27.4 / 29.2 | 21.5 / 27.7 | 23.4 / 31.2 | 18.4 / 25.4 | -12.0 / -5.3 |
| Treble 0 / 100 % | -14.1 / -14.4 | 19.4 / 19.4 | 30.9 / 31.1 | 27.4 / 27.6 | 21.3 / 19.8 | 18.5 / 27.1 | 6.6 / 27.4 | -30.2 / 1.1 |
| Presence 0 / 100 % | -14.3 / -14.5 | 19.3 / 18.7 | 31.1 / 30.3 | 28.6 / 28.6 | 23.4 / 26.0 | 23.4 / 30.6 | 13.5 / 26.2 | -22.7 / -4.0 |

Clean channel, every knob at 50 %:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| As above | -30.5 | -12.1 | -9.6 | -15.4 | -17.6 | -12.4 | -14.2 | -37.0 |
| Volume 25 / 100 % | -41.1 / -14.0 | -22.7 / 4.4 | -20.2 / 6.9 | -26.0 / 1.0 | -28.2 / -1.2 | -22.8 / 4.0 | -24.0 / 2.3 | -45.4 / -20.5 |
| Bass 0 / 100 % | -53.9 / -22.7 | -28.3 / -5.4 | -19.4 / -5.7 | -18.9 / -15.4 | -17.4 / -19.5 | -12.1 / -12.9 | -14.1 / -14.3 | -36.9 / -37.0 |
| Middle 0 / 100 % | -30.6 / -30.4 | -12.1 / -11.6 | -9.7 / -7.8 | -16.3 / -10.6 | -20.0 / -10.9 | -14.5 / -6.6 | -16.0 / -8.8 | -38.7 / -31.8 |
| Treble 0 / 100 % | -30.4 / -30.6 | -11.7 / -12.0 | -9.0 / -9.4 | -14.9 / -16.1 | -19.7 / -18.6 | -20.2 / -9.1 | -28.1 / -6.2 | -57.0 / -25.5 |
| Presence on | -31.0 | -12.3 | -9.6 | -15.0 | -16.0 | -8.3 | -7.3 | -28.5 |

## 5. How our code models it

| File | Role |
|---|---|
| `amps/carvao_legado/CarvaoLegadoCircuit.*` | The circuit |
| `amps/carvao_legado/CarvaoLegado.cpp` | Knobs, switches, layout |
| `render/amps/carvao_legado.json` | The front |
| `core/dsp/Springs.h` | The springs, as in [Fenda Dupla](fenda_dupla.md) |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h` | As for [Marechal 800-2203](marechal_800_2203.md) |

- The amp is cut in front of every tube but the first. The channel that is not in use sleeps.
- 192 kHz inside, at 48 kHz. The springs run at a quarter of that.

| Constant | Value | Origin |
|---|---|---|
| ECC83, EL34 | As in [Marechal 800-2203](marechal_800_2203.md) | data sheets |
| Bias | -42.7 V | for the 100 mA of the drawing |
| Output transformer | 1700 Ω, 8.85 H, leakage 7.97 mH, wire 31.9 and 0.32 Ω | that of [Marechal 800-2203](marechal_800_2203.md), which has the same four tubes. An estimate for this amp |
| Its capacitance | 2 nF | ours, an estimate |
| Springs | input 735 Ω and 1.32 H, output 200 Ω and 0.41 H | from the ohms of the replacement at 1 kHz [3] |
| Their gain and decay | those of the tank in the Fender amps, scaled to the coil | ours, an estimate |

At rest the model has 455.0, 447.1, 419.0 and 386.8 V at the four supplies, and 19.4 mA at the anode of each power tube. The drawing has 455, 445, 415 and 385 V.

| Tube, V at the anode | Drawing | SPICE |
|---|---|---|
| V1.A | 160 | 187 |
| V1.B, V2.A | 185 | 217 (V2.A) |
| V2.B | 185 | 280 |
| V3.A | 280 | 231 |
| V3.B | 195 | 187 |
| Both of the phase inverter | 300 | 301 |

**Two of the printed voltages must be exchanged.** V2.B has 150 kΩ and 3.3 kΩ, which leaves 280 V at its anode, and V3.A has 100 kΩ and 910 Ω, which leaves about 230. The drawing prints 185 V for the first and 280 V for the second. We follow the resistors.

With the printed test signals the model is louder: 26.3 V in place of 19 (2.8 dB) for the clean channel, and 31.5 V in place of 25 (2.0 dB) from the return of the loop. Its feedback is 13.2 dB, the drawing says 12.

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "CarvaoLegado", "CarvaoLegado circuit" and "CarvaoLegado cost". References from `tests/spice/carvao_legado.py`, where ngspice solves the whole amp at once with real windings but without the springs, plucked notes.

| Case | Note, peak voltage | Channel | Settings | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| clean | 196 Hz, 50 mV | Clean | Volume 30, tone at 50 | -40.1 dB | -38 |
| loud | 110 Hz, 0.3 V | Clean | Volume 90, Bass 30, Middle 80, Treble 60, Presence on | -37.8 dB | -36.5 |
| crunch | 146.8 Hz, 30 mV | Lead | Drive 35, Volume 10, 40 / 60 / 60, Presence 50 | -40.9 dB | -38.5 |
| lead | 196 Hz, 0.1 V | Lead | Drive 70, Volume 30, tone at 50, Presence 80 | -29.8 dB | -28 |
| full | 82.4 Hz, 0.3 V | Lead | everything at 100 | -29.1 dB | -27 |

| Check | Limit | Measured |
|---|---|---|
| Power into a resistor at 1 kHz, below 12 % distortion | 105 to 140 W | 126 W |
| Power at most | below 190 W | 166 W |
| At rest | the four supplies within 3 %, 19.4 mA per tube | passes |
| Calm without a signal | with every cabinet, six settings | passes |
| Unwanted sound, Drive 90, Volume 60, Presence 100 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz | -46 / -35 / -26 dB | -51 / -40 / -37 dB |
| Every switch is quiet itself | -60 dB | passes |
| Every knob does what its name says | 2 dB | passes |
| CPU, stereo at 48 kHz, one amp with its cabinet | 25 % of one core | 11.3 % on Linux with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- **The capacitor in the feedback has 2.2 µF in place of 10.** With 10 µF it takes about a minute to forget loud notes, and the amp could not stop calculating in silence without a difference afterwards. Both values pass everything above 1 Hz.
- Nobody has compared it with a real Legacy, and nobody has judged it by ear yet.
- **Two printed voltages contradict the resistors,** see section 5.
- The output transformer has the values of another amp with the same tubes.
- How long and how loud the springs sound is an estimate. Only the ohms of a replacement are known.
- The drawing is of the first VL100. Later versions have other values.
- The switches on the back and the effects loop are missing.
- With the printed test signals the model is 2 to 3 dB louder than the drawing says, and its feedback is 13.2 instead of 12 dB.

## 8. Sources

1. Carvin, schematic of the Legacy VL100 and VL212, 30-32101 and 80-32101 revision D: https://www.thetubestore.com/lib/thetubestore/schematics/Carvin/Carvin-Legacy-Vl100-Vl212-Schematic.pdf
2. Audiofanzine, photos of the Legacy VL100 head: https://en.audiofanzine.com/tube-guitar-amp-head/carvin/Legacy-VL100-Head/
3. Tube Amp Doctor, reverb tank 9GB2C1B in place of Carvin's: https://www.tubeampdoctor.com/en/9gb2c1b-tad-reverb-can-3x2-springs
4. Music Electronics Forum, a repair with voltages measured: https://music-electronics-forum.com/forum/amplification/guitar-amps/maintenance-troubleshooting-repair/29035-carvin-legacy-help-needed
