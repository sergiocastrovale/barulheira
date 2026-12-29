# Banco IV

<img src="images/banco_iv.webp" alt="Banco IV" width="720">

Guitar amp after the Mesa/Boogie Mark IV, 85 watts. Origins are explained in the [index](../README.md).

## How to use it

Three sounds with their own Gain, Treble, Presence and Master: a clean rhythm, a crunching rhythm and a singing lead. Behind them all is a graphic equalizer.

- **Place:** after overdrives and fuzz, before delay and reverb.
- **The lights R1, R2 and LD** between the two rows of knobs choose the mode.
- **R1 and R2** share Bass and Mid. **LD** has a full set of its own in the lower row, with a second gain knob, Lead Drive.
- **The tone controls come before most of the gain.** So Treble is a second gain knob, and Bass above 30 % turns to mud. Bring the bass back with the 80 Hz slider, which is behind the distortion.
- **The red lights beside the knobs** are the pull switches of the real one. Fat adds lower mids, Bright adds highs. Shift lets Presence do more and makes the amp a little quieter.
- **Equalizer:** the classic setting is a V: 80 and 6600 Hz up, 750 Hz down.
- **Triode** is softer than Pentode. **Class A** switches two of the four power tubes off. **Mid Gain** makes the lead thicker and louder. In R2 it does next to nothing, and in R1 nothing.
- Low Cut of the cabinet at 70 to 90 Hz keeps low tunings clear.

| To get | Mode | Gain | Tone | Master | Equalizer |
|---|---|---|---|---|---|
| Clean | R1 | 50 % | Treble 50, Bass 35, Mid 60 % | 60 % | off |
| Crunch | R2, Fat | 75 % | Treble 65, Bass 25, Mid 60 % | 45 % | 65, 50, 40, 55, 60 % |
| Heavy rhythm | LD, Fat, Bright | 70, Drive 55 % | Treble 65, Bass 20, Mid 45 % | 45 % | 75, 55, 20, 55, 70 % |
| Lead | LD, Fat, Mid Gain | 75, Drive 65 % | Treble 65, Bass 20, Mid 55 % | 45 % | 60, 55, 40, 55, 55 % |

## 1. Exact model

| | |
|---|---|
| Maker and model | Mesa/Boogie, Petaluma, USA, Mark IV, 85 watt head with four 6L6GC |
| Year | New in 1990, six years after the Mark III [2]. The drawings are of August and October 1992 |
| Circuit we follow | Mesa's drawings "Mark IV", five pages [1] |
| Tubes | Four 12AX7, one 12AT7, four 6L6GC |
| Looks | Drawn after the panel in Mesa's manual [2] and photos of a late black head [3], which has the rockers beside the sliders. Reverb, Triode and Class A are at the back of the real one |
| Cabinet it is meant for | 8 or 4 ohms, [4x12 V30](../cabs/v30_4x12.md) here |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 85 W as pentodes, 70 W as triodes, in class A 50 and 30 W | manual [2] |
| Plates of V1a, V1b, V3a, V3b, V2a, V2b | 210, 265, 265, 220, 257, 215 V, may vary by 20 % | drawing [1] |
| Reverb tube | 320 and 80 V | drawing [1] |
| Class A | Two of the four tubes | drawing [1], manual [2] |

## 3. Circuit

All values: drawings [1], unless noted.

### Up to the second tube

| Part | Value | Function | In our model |
|---|---|---|---|
| V1a, R201, R251, C321 | 12AX7, 150 kΩ, 1.5 kΩ, 0.47 µF | First tube, for all modes | yes |
| C331, R222, LDR7 | 2.2 µF, 22 kΩ | More bass in R2 | yes |
| C31, C11, R211, C242, C232 | 750 pF, 250 pF, 100 kΩ, 100 nF, 47 nF | Tone controls of the lead mode | yes |
| C32, C12, R212, C241, C231 | the same values | Tone controls of R1 and R2. Both sets hang on V1a all the time | yes |
| R361, R362 with LDR1, LDR3 | 10 MΩ | Fat puts the 750 pF beside the 250 pF | yes |
| Treble of R2, 68 kΩ | 250 kΩ | At the same parts as the Treble of R1 | yes |
| 120 pF, R264 | 470 kΩ | Bright of R1 | yes |
| Gain, three times | 1 MΩ | | yes |
| V1b, R213, R252, C343 | 12AX7, 100 kΩ, 1.5 kΩ, 15 µF | Second tube | yes |

### From the second tube to the equalizer

| Part | Value | Function | In our model |
|---|---|---|---|
| C233, R214, R102, C2, R362, C1 | 47 nF, 100 kΩ, 3.3 MΩ, 20 pF, 680 kΩ, 47 pF | The way to V2a in R1. In R2 a relay shorts R102, which gives much more gain | yes |
| R361, Lead Drive, R261, C3 | 680 kΩ, 1 MΩ, 470 kΩ, 120 pF | Into the two extra tubes of the lead mode | yes |
| V3a, R282, R255, C333 | 12AX7, 82 kΩ, 1.5 kΩ, 2.2 µF | The first one | yes |
| C222, R275, R105, C4 | 20 nF, 270 kΩ, 68 kΩ, 1 nF | | yes |
| V3b, R276, C23, R234, C311, R225 | 12AX7, 270 kΩ, 500 pF, 3.3 kΩ, 0.22 µF, 22 kΩ | The second one. Bright shorts R225 | yes |
| C236, R323, C14, R216, C21 | 47 nF, 220 kΩ, 250 pF, 100 kΩ, 500 pF | Back to V2a | yes |
| V2a, R215, R253, C344, R223, C332 | 12AX7, 100 kΩ, 1.5 kΩ, 15 µF, 22 kΩ, 2.2 µF | For all modes. C332 is Mid Gain | yes |
| C234, R372, R203, Masters, R241 | 47 nF, 47 kΩ, 150 kΩ, 100 kΩ, 4.7 kΩ | The Master of R1 is behind R203, the others in front of it | yes |
| V4, R403, C322, R111, C213 | 12AT7, 22 kΩ, 0.47 µF, 150 kΩ, 5 nF | Reverb | yes |
| V2b, R103, R311, C235, R224 | 12AX7, 120 kΩ, 1 kΩ, 47 nF, 22 kΩ | Last tube of the preamp | yes |
| Output Level | 250 kΩ | | yes |
| Effects loops | | | no, as if nothing were plugged in |

### Behind the preamp

| Part | Value | Function | In our model |
|---|---|---|---|
| C51, R263, R392, Q1 to Q4 | 10 nF, 470 kΩ, 1 MΩ, MPSA63, MPSA70, MPSA20 | Follower and amplifier of the equalizer | as an ideal amplifier with their limits |
| Five sliders | 50 kΩ, 1 H to 33 mH with 3.3 µF to 33 nF | Five resonant circuits. Off, 47 kΩ take them away | yes |
| C411 | 0.1 µF | Behind the equalizer. See the caveats | yes |
| R100, L1, C212, C221 | 10 kΩ, 0.22 H, 5 nF, 20 nF | Recording output, only as a load | yes |
| R227, C52, V5, R281, R101, R343, R226 | 22 kΩ, 100 nF, 12AX7, 82 kΩ, 91 kΩ, 470 Ω, 22 kΩ | Phase inverter | yes |
| 0.1 µF, Presence, R232, C22, R104, C211 | 250 kΩ, 3.3 kΩ, 500 pF, 56 kΩ, 5 nF | Feedback from the 8 ohm winding | yes |
| 680 pF, 1 nF | | In the feedback of R2 and LD. Shift shorts them | yes |
| Inner tubes V6, V7 | 6L6GC, 2.2 kΩ at the grid, 470 Ω at the screen | Lose their cathodes in class A | yes |
| Outer tubes V8, V9 | 6L6GC, 220 kΩ and 2.2 MΩ at the grid, 2.7 kΩ at the screen | Lower bias, pentode or triode | yes |
| Supply | 110 µF, choke, 30 µF, 4.7 kΩ, 30 µF, 3.3 kΩ, 30 µF | Not on the drawings. Chosen so that the plates get their printed volts | ours |
| Mains transformer, diodes | | Voltage falls while the amp plays loud | as 100 Ω |
| Tweed power, EL34, direct output | | | no |
| Hum of the mains | | | no |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| R1 Gain, R2 Gain, Lead Gain | 1 MΩ | 55, 75, 70 % | 15 % at half | drawing |
| Lead Drive | 1 MΩ | 60 % | 15 % at half | drawing |
| Treble, three times | 250 kΩ | 50, 65, 65 % | 15 % at half | drawing |
| Bass, twice | 250 kΩ | 30, 25 % | 15 % of the resistance at half | drawing |
| Mid, twice | 10 kΩ | 60, 50 % | 15 % of the resistance at half | drawing |
| Presence, three times | 250 kΩ | 40, 40, 35 % | 15 % of the resistance at half | drawing |
| Master, three times | 100 kΩ | 55, 45, 45 % | resistance, 15 % at half | drawing |
| Output Level | 250 kΩ | 50 % | resistance, 15 % at half | drawing |
| Reverb | 100 kΩ | 0 % | linear | drawing |
| Five sliders | 50 kΩ | 70, 55, 25, 55, 70 % | flat at 50 % | drawing |
| R1 Bright | pull switch | off | | drawing |
| R2 Fat, Lead Fat, Lead Bright | pull switch | on | | drawing |
| R2 Shift, Lead Shift | pull switch | off | | drawing |
| Equalizer, Mid Gain | switch | on, off | | drawing |
| Pentode, Class A | switch | off, off | | drawing |
| Mode | the three lights | Lead | | ours. The real one has a switch at the back and a foot switch |
| Power | switch | on | takes the amp and its cabinet out | ours |

The switches stand as in the first example of Mesa's manual. The drawing prints the ohms of the pots, but not how they turn. Painted, but without a function: Standby.

Level in dB for very quiet notes, through the usual cabinet with its microphone as preset. Knobs at 50 %, pull switches in, Reverb at 0 %, no equalizer.

R1:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | -28.8 | -0.5 | 4.5 | -1.8 | -6.0 | 3.3 | 6.2 | -13.3 |
| Bright | -28.8 | -0.5 | 4.6 | -1.5 | -5.1 | 6.2 | 12.5 | -3.1 |
| Treble 0 / 100 % | -28.5 / -29.8 | -0.2 / -1.8 | 5.1 / 2.3 | -0.1 / 0.4 | -4.9 / 7.8 | -4.2 / 18.3 | -7.6 / 21.3 | -29.9 / 2.0 |
| Bass 0 / 100 % | -49.6 / -21.7 | -19.9 / 3.4 | -10.9 / 5.7 | -9.1 / -2.2 | -4.6 / -7.2 | 4.4 / 3.2 | 6.5 / 6.2 | -13.3 / -13.3 |
| Mid 0 / 100 % | -29.2 / -26.9 | -0.9 / 1.5 | 4.0 / 7.2 | -2.8 / 3.4 | -9.5 / 2.7 | 1.6 / 9.3 | 5.1 / 10.6 | -14.4 / -9.4 |
| Presence 0 / 100 % | -29.1 / -27.8 | -2.2 / 2.4 | 2.7 / 7.6 | -3.4 / 1.0 | -8.1 / -2.7 | -0.6 / 7.6 | -1.4 / 10.9 | -25.6 / -9.2 |
| Gain 100 % | -11.3 | 17.0 | 22.2 | 16.0 | 11.8 | 21.3 | 24.3 | 5.3 |
| Output Level 100 % | -21.4 | 5.6 | 10.2 | 3.8 | -0.5 | 8.9 | 11.7 | -7.9 |
| 80 Hz 100 % | -17.6 | 12.8 | 12.6 | 1.5 | -5.0 | 3.7 | 6.4 | -13.3 |
| 240 Hz 100 % | -27.5 | 2.6 | 12.0 | 11.0 | -0.4 | 5.3 | 6.9 | -13.1 |
| 750 Hz 100 % | -28.4 | 0.4 | 7.0 | 5.2 | 6.5 | 8.5 | 8.1 | -12.6 |
| 750 Hz 0 % | -29.1 | -1.4 | 2.0 | -8.7 | -18.5 | -1.8 | 4.3 | -14.0 |
| 2200 Hz 100 % | -28.5 | 0.0 | 6.0 | 2.0 | 1.1 | 12.5 | 13.6 | -9.0 |
| 6600 Hz 100 % | -28.7 | -0.5 | 4.6 | -1.5 | -5.1 | 6.4 | 14.0 | -4.3 |
| Pentode | -27.4 | 2.3 | 6.1 | -0.6 | -4.9 | 4.7 | 8.2 | -10.4 |
| Class A | -32.7 | -3.3 | 1.6 | -5.0 | -9.1 | 0.5 | 3.5 | -16.3 |

R2:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | -22.5 | 12.4 | 17.7 | 8.6 | 3.4 | 14.0 | 16.9 | -3.7 |
| Fat | -22.6 | 12.1 | 17.2 | 12.0 | 14.9 | 21.9 | 20.9 | -2.3 |
| Treble 0 / 100 % | -22.3 / -22.8 | 12.6 / 12.0 | 18.1 / 16.7 | 9.3 / 8.0 | 2.3 / 12.6 | 10.6 / 23.3 | 13.6 / 26.0 | -7.0 / 5.6 |
| Shift | -24.2 | 7.4 | 12.9 | 4.6 | -0.8 | 9.7 | 14.1 | -4.5 |

LD:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | -18.5 | 16.8 | 23.5 | 16.9 | 12.4 | 18.7 | 13.8 | -19.0 |
| Fat | -18.6 | 16.6 | 23.4 | 19.5 | 20.6 | 23.9 | 15.8 | -18.5 |
| Bright | -18.9 | 16.7 | 24.8 | 20.7 | 18.5 | 26.5 | 23.4 | -7.1 |
| Treble 0 / 100 % | -18.3 / -19.5 | 17.1 / 15.5 | 24.1 / 21.4 | 18.5 / 19.1 | 13.2 / 25.7 | 11.4 / 33.4 | 0.7 / 28.7 | -34.6 / -3.9 |
| Bass 0 / 100 % | -38.6 / -11.3 | -1.8 / 20.6 | 8.9 / 24.5 | 10.0 / 16.4 | 13.5 / 11.3 | 19.7 / 18.5 | 14.1 / 13.7 | -19.0 / -19.1 |
| Mid 0 / 100 % | -18.9 / -16.5 | 16.3 / 18.9 | 23.0 / 26.3 | 15.9 / 22.1 | 9.2 / 20.8 | 17.0 / 24.6 | 12.6 / 18.2 | -20.1 / -15.1 |
| Lead Gain 100 % | -2.1 | 33.1 | 39.8 | 33.1 | 28.2 | 34.9 | 30.4 | -1.6 |
| Lead Drive 100 % | -3.6 | 31.9 | 38.6 | 31.8 | 26.5 | 31.1 | 24.1 | -10.3 |
| Shift | -20.3 | 11.6 | 18.8 | 13.2 | 8.5 | 15.1 | 11.7 | -19.4 |
| Mid Gain | -16.5 | 21.4 | 30.6 | 25.2 | 20.9 | 27.2 | 22.1 | -10.9 |

## 5. How our code models it

| File | Role |
|---|---|
| `amps/banco_iv/BancoIVCircuit.*` | The circuit |
| `amps/banco_iv/BancoIV.cpp` | Knobs, layout |
| `render/amps/banco_iv.json` | The front |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h`, `core/dsp/Springs.h` | As for [Marechal 800-2203](marechal_800_2203.md) |

- The circuit is cut in front of the grids, and what a tube does to the one before it is predicted for the next step.
- V3a and V3b are only calculated in the lead mode. In the rhythm modes they still draw their current.
- When a relay moves, ours fades out in 5 ms, waits 15 and comes back in 5.
- The inner and the outer pair of power tubes are two devices on the same transformer. Each has its own grids. They share one screen for each side, with 1145 Ω, which has the same average as 470 Ω for both and 2.7 kΩ more for the outer one.
- The feedback from the speaker is predicted for the next step, as in [Banco V](banco_v.md).
- 192 kHz inside, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| 12AX7 | ECC83 of [Marechal 800-2203](marechal_800_2203.md) | see there |
| 12AT7 | ECC81 of [Fenda Dupla](fenda_dupla.md) | see there |
| 6L6GC | See [Fenda Dupla](fenda_dupla.md) | see there |
| Output transformer | 2000 Ω from anode to anode, coils and wire of a Hammond 1750U, scaled, 2 nF | ours, as Mesa's other ones for four 6L6GC |
| Bias | -51 V | from Mesa's drawing of the Mark V, which has the same pairs of tubes |
| Volts at the anodes | 447.5 | the same |
| Optocouplers | 250 Ω lit, 50 MΩ dark | as in [Banco 2C+](banco_2c.md) |
| Current at rest | 41.3 mA for each power tube | result |

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "BancoIV", "BancoIV circuit" and "BancoIV cost". References from `tests/spice/banco_iv.py`, where ngspice solves the whole amp at once without its springs, plucked notes.

| Case | Note, peak voltage | Settings | Difference to SPICE |
|---|---|---|---|
| clean | 196 Hz, 0.1 V | R1: Treble 60, Bass 40, Master and Level 60 | -36.9 dB |
| edge | 110 Hz, 0.3 V | R1, Bright, class A: Gain 90, Treble 70, Bass 30, Master and Level 70 | -26.9 dB |
| crunch | 110 Hz, 0.15 V | R2, Fat: Gain 80, Treble 70, Bass 30 | -37.9 dB |
| mids | 196 Hz, 0.1 V | R2, Shift, Mid Gain, Triode: Gain 60, Treble 60, Bass 30 | -32.1 dB |
| lead | 196 Hz, 50 mV | LD, Fat, Bright: Gain 70, Drive 60, Treble 60, Mid 40, Bass 20, sliders as a V | -30.5 dB |
| full | 110 Hz, 0.2 V | LD, Bright: Gain, Drive, Master and Level 100, Treble 80, Mid 60, Presence 90 | -40.0 dB |

Knobs that are not named are at 50 %. Pentode, if nothing else is said.

Volts at rest in SPICE, against the drawing:

| | V1a | V1b | V3a | V3b | V2a | V2b | V4a | V4b |
|---|---|---|---|---|---|---|---|---|
| Drawing | 210 | 265 | 265 | 220 | 257 | 215 | 320 | 80 |
| Ours | 218 | 254 | 276 | 227 | 261 | 216 | 325 | 53 |

| Check | Limit | Measured |
|---|---|---|
| Power at 1 kHz, below 12 % distortion | 75 to 125 W | 82 W, 67 W with Triode |
| Power at most | | 114 W, 94 W with Triode |
| Unwanted sound, LD with Gain and Drive at 100 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, every rate, without a cabinet | -58 / -35.5 / -32 dB | -60.4 / -37.7 / -34.4 dB at worst |
| Click when the mode or a switch changes | -44 dB | -67 dB at worst, from LD to R1 |
| CPU, stereo at 48 kHz, without a cabinet | 25 % of one core | 17 % on Linux with AVX2 |
| Silence after a loud note, every cabinet | below -90 dB | passes |
| Also | silence, stereo against mono, block sizes, damaged input, no memory allocation, every knob does what its name says | passes |

## 7. Caveats

- Nobody has compared it with a real one, and nobody has judged it by ear yet.
- **C411 behind the equalizer:** the drawing prints ".1/50v" beside the symbol of an electrolytic capacitor. With 0.1 µF the recording output behind it takes away the bass below about 145 Hz. Electrolytics that small are rare, so it can be a misprint for a larger one. The Mark V has 10 µF at this place. Ours follows the print. If it is wrong, the real amp has more bass.
- The supply, the bias and the output transformer are not on the drawings. See section 5.
- In class A ours gives 26 W with 12 % distortion as pentodes and 21 W as triodes. Mesa's manual says 50 and 30 W.
- V4b, the second tube of the reverb, has 53 V at its plate instead of 80. So our 12AT7 draws more current there than Mesa's.
- The drawing puts the inner tubes on taps of the output transformer and gives no numbers. Ours are all on the whole winding.
- Mesa changed details of this amp over the years. Ours is the circuit of 1992 with the front of a late one.

## 8. Sources

1. Mesa/Boogie, drawings "Mark IV", August and October 1992: https://el34world.com/charts/Schematics/files/Mesa_boogie/Boogie_mkiv.pdf
2. Mesa/Boogie, manual: https://www.gibson.com/cdn/shop/files/Mark_4.pdf
3. Photos: https://en.audiofanzine.com/tube-guitar-amp-head/mesa-boogie/mark-iv-head/
4. Mesa/Boogie, page of the amp: https://legacy.mesaboogie.com/support/out-of-production/mark-iv.html
5. Output transformer: Hammond 1750U, see [Marechal 1959](marechal_1959.md)
6. Tubes: see [Marechal 800-2203](marechal_800_2203.md) and [Fenda Dupla](fenda_dupla.md)
