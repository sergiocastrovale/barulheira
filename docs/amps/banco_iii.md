# Banco III

<img src="images/banco_iii.webp" alt="Banco III" width="720">

Guitar amp after the Mesa/Boogie Mark III, 85 watts, in its last version, the one with the green stripe. Origins are explained in the [index](../README.md).

## How to use it

A clean rhythm, a crunching rhythm and a lead behind one set of tone controls, with a graphic equalizer at the end.

- **Place:** after overdrives and fuzz, before delay and reverb.
- **Two pull switches choose the mode:** nothing pulled is Rhythm 1. Rhythm 2 is the crunch. Lead goes before Rhythm 2.
- **All modes share Volume, Treble, Bass and Middle.** That is the known weakness of the real one: a good lead setting makes the clean sound sharp. Lead Drive and Lead Master work only in the lead mode.
- **The tone controls come before most of the gain.** So Treble is a second gain knob, and Bass above 30 % turns to mud. Bring the bass back with the 80 Hz slider, which is behind the distortion.
- **Equalizer:** the classic setting is a V: 80 and 6600 Hz up, 750 Hz down.
- **Treble Shift** adds mids, **Bass Shift** and **Deep** add bass, **Bright** adds highs at low Volume. Rhythm 2 switches Treble Shift on by itself.
- **½ PWR** leaves two of the four power tubes on: less loud, softer.
- With everything at 100 % the lead mode begins to pump at about 40 Hz without a note. The circuit does that, also in SPICE. At 80 % it is quiet.

| To get | Pulled | Volume | Tone | Lead Drive, Lead Master | Master | Equalizer |
|---|---|---|---|---|---|---|
| Clean | none | 50 % | Treble 60, Bass 35, Middle 55 % | | 60 % | off |
| Crunch | Rhythm 2 | 75 % | Treble 70, Bass 20, Middle 50 % | | 45 % | 65, 50, 40, 55, 60 % |
| Heavy rhythm | Lead | 70 % | Treble 70, Bass 10, Middle 35 % | 65, 45 % | 45 % | 80, 55, 15, 55, 70 % |
| Lead | Lead, Treble Shift | 70 % | Treble 65, Bass 20, Middle 50 % | 70, 50 % | 45 % | 60, 55, 40, 55, 55 % |

## 1. Exact model

| | |
|---|---|
| Maker and model | Mesa/Boogie, Petaluma, USA, Mark III, head with 85 watts Simul-Class, equalizer and reverb |
| Version | The last of about six, sold with a green stripe over the mains cord. This one from 1989 on |
| Circuit we follow | An owner's drawing "Mark III green stripe CP1G", made after a real board [1] |
| Checked against | Photos of the board of another green one of 1993 or 1994 [2], values that an owner measured in a blue one [3], and Mesa's own drawing of the first version with its voltages [4] |
| Tubes | Five 12AX7, four 6L6GC |
| Looks | The controls follow a dealer's photos of a black head with green stripe of 1989 [5]. The imbuia wood and the caning are those of a combo of 1989 with blue stripe [9]. Presence is at the back of the real one |
| Cabinet it is meant for | 8 or 4 ohms, [4x12 V30](../cabs/v30_4x12.md) here |

What the stripes changed, after Mesa and owners [6]: the green one has a cleaner Rhythm 1 than the blue one, its lead is reshaped, and its outer power tubes work as pentodes instead of triodes.

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 85 W, 25 W with ½ PWR | dealer [5]. Mesa's 75 and 15 W are for the versions with triodes |
| Plates of V1a, V1b, V3a, V3b, V2a, V2b | 228, 258, 260, 175, 266, 237 V, may vary by 20 % | drawing [4], small print |
| Reverb tube | 334, 308 V | drawing [4] |
| Phase inverter | 286, 271 V, cathodes 78 V | drawing [4] |
| Power tubes | 478 to 480 V, grids -56 V inside, -45 V outside | drawing [4] |

## 3. Circuit

All values: drawing [1], unless noted.

### Up to the second tube

| Part | Value | Function | In our model |
|---|---|---|---|
| V1a, R104, R206, C213 | 12AX7, 150 kΩ, 1.5 kΩ, 0.47 µF | First tube | yes |
| C205, R226 | 15 µF, 22 kΩ | Bass Shift shorts R226 | yes |
| C29, C22, R218, C514, C507 | 750 pF, 250 pF, 100 kΩ, 0.1 µF, 47 nF | Tone controls | yes |
| R128, LDR1, LDR8 | 10 MΩ | Treble Shift puts the 750 pF beside the 250 pF. Rhythm 2 does too | yes |
| 120 pF | | Bright | yes |
| V1b, R216, R207, C204 | 12AX7, 100 kΩ, 1.5 kΩ, 15 µF | Second tube | yes |

### From the second tube to the equalizer

| Part | Value | Function | In our model |
|---|---|---|---|
| C506, R217, R106, C27 | 47 nF, 100 kΩ, 3.3 MΩ, 20 pF | The way to V2a | yes |
| R105, C47, R133, C28 | 475 kΩ, 82 pF, 3.3 MΩ, 250 pF | To ground, except in Rhythm 2, where a relay lifts them. That gives the gain | yes |
| LDR2, R26, Lead Drive, R153, C32 | 680 kΩ, 1 MΩ, 330 kΩ, 120 pF | Into the two extra tubes of the lead mode | yes |
| V3a, R281, R203, C202 | 12AX7, 82.5 kΩ, 1.5 kΩ, 2.2 µF | The first one | yes |
| C502, R271, R101 | 22 nF, 274 kΩ, 68 kΩ, 1 nF | | yes |
| V3b, R272, R201, C215, R224 | 12AX7, 274 kΩ, 1.5 kΩ, 0.22 µF, 22 kΩ | The second one. Lead Bright shorts R224 | yes |
| C501, R243, C21, R212, C50 | 47 nF, 475 kΩ, 180 pF, 475 kΩ, 680 pF | Back to V2a | yes |
| V2a, R215, R204, C214 | 12AX7, 100 kΩ, 1.5 kΩ, 0.47 µF | For all modes. C214 only in Rhythm 2 | yes |
| C505, R113, Lead Master, R124, R230, R130 | 47 nF, 47.5 kΩ, 250 kΩ, 332 kΩ, 4.7 kΩ, 15 kΩ | Level in front of the effects loop. R130 makes Rhythm 2 quieter | yes |
| V4, R131, R242, C33, C515 | 12AX7, 1.5 MΩ, 221 kΩ, 3 nF, 10 nF | Reverb | yes |
| V2b, R213, R125, C212, C203, R223 | 12AX7, 120 kΩ, 1 kΩ, 0.47 µF, 15 µF, 15 kΩ | Last tube of the preamp. Deep shorts R223 | yes |
| Effects loop | | | no, as if nothing were plugged in |

### Behind the preamp

| Part | Value | Function | In our model |
|---|---|---|---|
| Master, C504, R121, R263, Q1 to Q4 | 250 kΩ, 0.1 µF, 475 kΩ, 1 MΩ | Follower and amplifier of the equalizer | as an ideal amplifier with their limits |
| Five sliders | 50 kΩ, 1 H to 33 mH with 3.3 µF to 33 nF | Five resonant circuits. Off, 56 kΩ take them away | yes |
| C503, V5, R282, R129, R253, R225, R103 | 0.1 µF, 12AX7, 82.5 kΩ, 90.9 kΩ, 470 Ω, 22 kΩ, 150 kΩ | Phase inverter | yes |
| Presence, R238, R122, C516, R239, C518, R205 | 250 kΩ, 1.5 kΩ, 56 kΩ, 4.7 nF, 3.3 kΩ, 47 nF, 1.5 kΩ | Feedback from the 8 ohm winding | yes |
| Inner tubes V6, V7 | 6L6GC, 2.2 kΩ at the grid, 470 Ω at the screen | Lose their cathodes with ½ PWR | yes |
| Outer tubes V8, V9 | 6L6GC, 221 kΩ and 1 MΩ at the grid, 2.7 kΩ at the screen | Less bias, pentodes | yes |
| Supply | 220 µF, choke, 30 µF, 5.6 kΩ, 30 µF, 1 kΩ, 30 µF | | yes |
| Mains transformer, diodes | | Voltage falls while the amp plays loud | as 100 Ω |
| EL34 in the outer sockets | | | no |
| Hum of the mains | | | no |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Volume, Lead Drive | 1 MΩ | 65, 60 % | 15 % at half | drawing |
| Treble | 250 kΩ | 65 % | 15 % at half | drawing |
| Bass | 250 kΩ | 20 % | 15 % of the resistance at half | drawing |
| Middle | 10 kΩ | 45 % | 15 % of the resistance at half | drawing |
| Master, Lead Master | 250 kΩ | 45 % | resistance, 15 % at half | drawing |
| Reverb | 100 kΩ | 0 % | linear | drawing |
| Presence | 250 kΩ | 35 % | 15 % of the resistance at half | drawing |
| Five sliders | 50 kΩ | 70, 55, 25, 55, 70 % | flat at 50 % | drawing |
| Lead | pull switch | on | | drawing |
| Rhythm 2, Bright, Treble Shift, Bass Shift, Deep, Lead Bright | pull switch | off | | drawing |
| Equalizer | switch | on | | drawing. EQ. OUT is ours: the real one has EQ. AUTO, which leaves it to the foot switch |
| Full Power | switch | on | ½ PWR takes the inner tubes out | drawing |
| Power | switch | on | takes the amp and its cabinet out | ours |

The drawing prints the ohms of the pots, but not how they turn. Defaults are ours. Painted, but without a function: Standby.

Level in dB for very quiet notes, through the usual cabinet with its microphone as preset. Knobs at 50 %, pull switches in, Reverb at 0 %, no equalizer, unless named.

Rhythm 1:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | -30.4 | -8.1 | -7.4 | -14.6 | -17.3 | -6.4 | -2.5 | -21.1 |
| Volume 100 % | -13.9 | 8.3 | 9.0 | 1.9 | -0.9 | 10.1 | 14.3 | -3.4 |
| Treble 0 / 100 % | -30.2 / -31.4 | -7.8 / -9.4 | -6.8 / -9.6 | -12.9 / -12.3 | -16.2 / -3.4 | -14.0 / 8.6 | -16.4 / 12.6 | -37.8 / -5.7 |
| Bass 0 / 100 % | -51.9 / -23.0 | -28.0 / -4.2 | -23.0 / -6.3 | -21.9 / -15.0 | -15.9 / -18.5 | -5.3 / -6.6 | -2.2 / -2.5 | -21.0 / -21.1 |
| Middle 0 / 100 % | -30.8 / -28.4 | -8.6 / -6.0 | -7.9 / -4.6 | -15.6 / -9.2 | -20.9 / -8.5 | -8.1 / -0.4 | -3.6 / 2.0 | -22.1 / -17.0 |
| Presence 0 / 100 % | -31.8 / -28.9 | -10.9 / -4.5 | -9.9 / -3.5 | -16.6 / -11.4 | -19.7 / -13.7 | -10.8 / -1.5 | -11.3 / 3.9 | -35.7 / -13.2 |
| Master 100 % | -22.7 | -0.9 | -0.5 | -7.9 | -11.1 | -0.7 | 3.1 | -15.5 |
| Bright | -30.4 | -8.1 | -7.4 | -14.3 | -16.4 | -3.7 | 3.5 | -11.5 |
| Treble Shift | -30.5 | -8.3 | -7.6 | -12.0 | -8.7 | -1.1 | -0.5 | -20.5 |
| Bass Shift | -23.9 | -1.6 | -1.9 | -11.1 | -15.9 | -5.9 | -2.3 | -21.0 |
| Deep | -25.4 | -2.1 | -1.6 | -10.2 | -15.1 | -5.7 | -2.3 | -21.0 |
| ½ power | -34.1 | -10.5 | -10.0 | -17.5 | -20.1 | -8.9 | -4.6 | -22.7 |
| 80 Hz 0 / 100 % | -41.6 / -19.2 | -21.5 / 5.2 | -15.5 / 0.7 | -17.9 / -11.3 | -18.4 / -16.3 | -6.8 / -6.1 | -2.6 / -2.3 | -21.1 / -21.0 |
| 240 Hz 0 / 100 % | -31.6 / -29.2 | -11.2 / -5.0 | -14.9 / 0.0 | -27.4 / -1.7 | -23.0 / -11.7 | -8.4 / -4.4 | -3.2 / -1.8 | -21.3 / -20.8 |
| 750 Hz 0 / 100 % | -30.8 / -30.0 | -9.1 / -7.2 | -10.0 / -4.9 | -21.5 / -7.6 | -29.9 / -4.8 | -11.6 / -1.3 | -4.4 / -0.6 | -21.8 / -20.3 |
| 2200 Hz 0 / 100 % | -30.6 / -30.2 | -8.7 / -7.6 | -8.9 / -5.9 | -18.3 / -10.8 | -24.5 / -10.2 | -15.6 / 2.8 | -9.9 / 5.0 | -25.4 / -16.7 |
| 6600 Hz 0 / 100 % | -30.4 / -30.4 | -8.2 / -8.1 | -7.5 / -7.3 | -14.9 / -14.3 | -18.3 / -16.4 | -9.5 / -3.3 | -10.3 / 5.3 | -30.1 / -12.0 |

Rhythm 2:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | -14.4 | 8.2 | 10.2 | 7.1 | 8.8 | 12.4 | 9.0 | -13.8 |
| Volume 100 % | 2.1 | 24.7 | 26.6 | 23.5 | 25.2 | 29.0 | 25.8 | 4.0 |
| Treble 0 / 100 % | -14.1 / -15.7 | 8.7 / 7.1 | 11.2 / 13.9 | 6.9 / 19.2 | 2.8 / 23.6 | 0.7 / 27.7 | -6.4 / 24.5 | -30.9 / 1.8 |
| Bass 0 / 100 % | -34.7 / -7.0 | -7.7 / 11.9 | 1.9 / 10.5 | 5.8 / 5.5 | 9.0 / 8.3 | 12.5 / 12.3 | 9.0 / 9.0 | -13.7 / -13.8 |
| Middle 0 / 100 % | -14.8 / -12.4 | 7.7 / 10.5 | 9.5 / 13.5 | 5.8 / 12.0 | 7.6 / 13.3 | 11.4 / 16.5 | 8.0 / 13.0 | -14.8 / -9.9 |
| Presence 0 / 100 % | -15.8 / -12.9 | 5.5 / 11.8 | 7.7 / 14.1 | 5.0 / 10.2 | 6.4 / 12.5 | 8.1 / 17.3 | 0.2 / 15.4 | -28.4 / -5.9 |
| Treble Shift | -14.4 | 8.2 | 10.2 | 7.1 | 8.8 | 12.4 | 9.0 | -13.8 |

Lead:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | -6.6 | 19.2 | 22.0 | 15.3 | 11.4 | 19.3 | 18.1 | -8.5 |
| Volume 100 % | 9.5 | 35.6 | 38.5 | 31.7 | 27.8 | 35.9 | 35.0 | 9.2 |
| Treble 0 / 100 % | -6.4 / -7.6 | 19.5 / 17.9 | 22.6 / 19.8 | 16.9 / 17.5 | 12.6 / 25.4 | 11.7 / 34.3 | 4.2 / 33.2 | -25.2 / 6.8 |
| Bass 0 / 100 % | -28.0 / 0.7 | -0.6 / 23.1 | 6.4 / 23.1 | 7.9 / 14.8 | 12.8 / 10.2 | 20.4 / 19.1 | 18.5 / 18.1 | -8.4 / -8.5 |
| Middle 0 / 100 % | -7.1 / -4.6 | 18.8 / 21.4 | 21.5 / 24.8 | 14.2 / 20.6 | 7.8 / 20.2 | 17.6 / 25.3 | 17.0 / 22.6 | -9.6 / -4.5 |
| Presence 0 / 100 % | -8.0 / -5.1 | 16.5 / 22.8 | 19.5 / 25.9 | 13.2 / 18.4 | 9.0 / 15.0 | 14.9 / 24.2 | 9.3 / 24.5 | -23.2 / -0.7 |
| Lead Drive 100 % | 9.0 | 35.1 | 37.7 | 30.4 | 25.3 | 31.6 | 28.4 | 0.0 |
| Lead Master 100 % | 0.7 | 26.7 | 29.5 | 22.8 | 18.9 | 26.8 | 25.6 | -1.1 |
| Lead Bright | -6.8 | 19.1 | 22.2 | 16.4 | 13.9 | 22.8 | 21.9 | -4.3 |
| Treble Shift | -6.7 | 19.0 | 21.8 | 17.9 | 20.0 | 24.6 | 20.2 | -7.9 |
| Rhythm 2 pulled too | -2.8 | 22.9 | 25.4 | 18.2 | 13.5 | 20.6 | 19.1 | -7.7 |

## 5. How our code models it

| File | Role |
|---|---|
| `amps/banco_iii/BancoIIICircuit.*` | The circuit |
| `amps/banco_iii/BancoIII.cpp` | Knobs, layout |
| `render/amps/banco_iii.json` | The front |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h`, `core/dsp/Springs.h` | As for [Marechal 800-2203](marechal_800_2203.md) |

- The circuit is cut in front of the grids, and what a tube does to the one before it is predicted for the next step.
- V3a and V3b are only calculated in the lead mode. In the rhythm modes they still draw their current.
- When a switch moves, ours fades out in 5 ms, waits 15 and comes back in 5.
- The inner and the outer pair of power tubes are two devices on the same transformer. Each has its own grids. They share one screen for each side, with 650 Ω. That comes closest to SPICE with a screen for each tube.
- The feedback from the speaker is predicted for the next step, as in [Banco V](banco_v.md).
- 192 kHz inside, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| 12AX7 | ECC83 of [Marechal 800-2203](marechal_800_2203.md) | see there |
| 6L6GC | See [Fenda Dupla](fenda_dupla.md) | see there |
| Output transformer | 2000 Ω from anode to anode, coils and wire of a Hammond 1750U, scaled, 2 nF | ours, as Mesa's other ones for four 6L6GC |
| Bias | -67 V before the resistors | drawing [4] |
| Mains transformer, choke | 100 Ω, 5 H with 230 Ω | ours, as in [Banco 2C+](banco_2c.md) |
| Optocouplers | 250 Ω lit, 50 MΩ dark | as in [Banco 2C+](banco_2c.md) |
| Limits of the equalizer | -14 and +27 V | from the resting volts on drawing [4] |
| Current at rest | 33.9 mA for each power tube | result |

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "BancoIII", "BancoIII circuit" and "BancoIII cost". References from `tests/spice/banco_iii.py`, where ngspice solves the whole amp at once without its springs, plucked notes.

| Case | Note, peak voltage | Settings | Difference to SPICE |
|---|---|---|---|
| clean | 196 Hz, 0.1 V | Rhythm 1: Treble 60, Bass 40, Master 60 | -34.5 dB |
| edge | 110 Hz, 0.3 V | Rhythm 1, Bright, Deep, ½ power: Volume 90, Treble 70, Bass 30, Master 70 | -34.1 dB |
| crunch | 110 Hz, 0.15 V | Rhythm 2: Volume 80, Treble 70, Bass 30 | -28.6 dB |
| lead | 196 Hz, 50 mV | Lead, Treble Shift, Lead Bright: Volume 70, Drive 60, Treble 60, Middle 40, Bass 20, sliders as a V | -33.4 dB |
| both | 196 Hz, 50 mV | Lead and Rhythm 2, Bass Shift: Volume 60, Treble 60, Bass 30 | -27.5 dB |
| full | 110 Hz, 0.2 V | Lead, Lead Bright: Volume, Drive, Lead Master and Master 100, Treble 80, Middle 60, Presence 90 | -29.8 dB |

Knobs that are not named are at 50 %.

Volts at rest in SPICE, against Mesa's drawing:

| | V1a | V1b | V3a | V3b | V2a | V2b | V4a | V4b | V5 |
|---|---|---|---|---|---|---|---|---|---|
| Drawing | 228 | 258 | 260 | 175 | 266 | 237 | 334 | 308 | 286, 271 |
| Ours | 232 | 271 | 289 | 173 | 273 | 226 | 348 | 323 | 284, 281 |

| Check | Limit | Measured |
|---|---|---|
| Power at 1 kHz, below 12 % distortion | 75 to 125 W, 20 to 40 W with ½ PWR | 110 W, 35 W with ½ PWR |
| Power at most | | 165 W, 53 W with ½ PWR |
| Unwanted sound, lead with Volume, Drive and both Masters at 80 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, every rate, without a cabinet | -52.5 / -39 / -35 dB | -55.2 / -41.4 / -37.4 dB at worst |
| Click when a switch changes | -44 dB | -55 dB at worst, Rhythm 2 |
| CPU, stereo at 48 kHz, without a cabinet | 25 % of one core | 15 % on Linux with AVX2 |
| Silence after a loud note, every cabinet | below -90 dB | passes |
| Pumping with everything at 100 %, lead | none asked | 73 V at the speaker, in SPICE too |
| Also | silence, stereo against mono, block sizes, damaged input, no memory allocation, every knob does what its name says | passes |

## 7. Caveats

- Nobody has compared it with a real one, and nobody has judged it by ear yet.
- Mesa never published a drawing of the green version. Ours comes from owners. The parts that can be read on the photos [2] agree with it: 20 and 82 pF, 475 kΩ, 470 Ω and 2.7 kΩ at the screens.
- **R106** cannot be read for sure on the photos. The drawing says 3.3 MΩ, another owner says 2.2 MΩ. With 2.2 MΩ, Rhythm 2 would have more gain.
- **C21 and R243:** a note on the drawing says that they can be left out on Simul-Class amps "for less brightness". We read it as advice, and both are in.
- The boards of 1993 and 1994 have another number and can differ in small things.
- The output transformer is not specified anywhere. The drawing puts the inner tubes on taps and gives no numbers. Ours are all on the whole winding.
- Ours gives 110 W where Mesa says 85. Its volts at rest fit the drawing, but the losses of the real transformers are not known.
- With 6L6GC in all sockets. Many owners have EL34 in the outer ones.

## 8. Sources

1. jrb32, drawing of the circuit and the board of a green stripe, in "Putting together a Mark III guide": https://boogieforum.com/threads/putting-together-a-mark-iii-guide.83605/
2. Photos of the board of a green stripe of 1993 or 1994, second page of the same thread
3. Values of a blue stripe, "Updated Mark III info": https://boogieforum.com/threads/updated-mark-iii-info.74710/
4. Mesa/Boogie, drawing "Mark III", 1985 and 1986: https://el34world.com/charts/Schematics/files/Mesa_boogie/Boogie_mkiii.pdf
5. Cream City Music, photos of a green stripe of 1989: https://www.creamcitymusic.com/vintage-mesa-boogie-mark-iii-simul-class-85w-tube-amp-head-green-stripe-1989
6. Differences between the stripes: https://thermionic-studios.com/wiki/index.php?title=Mark_III and https://thegearforum.com/threads/mesa-revisions-and-color-stripes.9083
7. Output transformer: Hammond 1750U, see [Marechal 1959](marechal_1959.md)
8. Tubes: see [Marechal 800-2203](marechal_800_2203.md) and [Fenda Dupla](fenda_dupla.md)
9. Tonefest Guitar Gallery, photos of a combo in imbuia: https://www.tonefestguitargallery.com/products/mesa-boogie-mark-iii-blue-stripe-100w-drg-imbuia-combo-1989
