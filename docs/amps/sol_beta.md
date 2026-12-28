# Sol Beta

<img src="images/sol_beta.webp" alt="Sol Beta" width="720">

Guitar amp after the Sunn Beta Lead, 100 watts. Origins are explained in the [index](../README.md).

## How to use it

A transistor head whose distortion comes from logic chips. They bend softly, so it sounds thick and rounded, between an overdrive and a fuzz, and it holds a note for long.

- **Two equal channels:** A and B have the same knobs. Click a jack to move the cable there: A, both, or B. A light shows what plays.
- **Drive:** clean up to 20 or 25 %. From 30 % it growls, from 60 % it is a wall. It turns up very steeply, 75 dB from one end to the other, so move it in small steps.
- **Bass, Treble:** more or less of the low and high notes. At 0 they are almost gone.
- **Mid:** at 0 it digs a deep hole at 800 Hz, at 100 % it lifts everything from 400 Hz to 2 kHz. Low settings give the scooped sound of doom and stoner rock, high ones cut through a band.
- **Level:** how loud the channel is. **Master:** everything. Both only change the loudness until the power amp clips. It clips hard, which is best avoided.
- **Reverb:** springs. It rises slowly until 70 % and fast after that.
- **Both:** A driven and B clean at the same time, each with its own tone. A clean B keeps the attack of the pick.

| To get | Jack | Drive | Tone | Level, Master |
|---|---|---|---|---|
| Thick rhythm | A | 45 % | Bass, Mid, Treble 50 % | 50, 55 % |
| Doom | A | 75 % | Bass 80, Mid 15, Treble 45 % | 45, 45 % |
| Clean | B | 20 % | Bass 50, Mid 40, Treble 55 %, Reverb 60 % | 85, 55 % |
| Bite on top of fuzz | both | A 70, B 20 % | A: Mid 30 %. B: Bass 20, Treble 70 % | A 45, B 80, 45 % |

It takes the place of one of three amps in the factory preset Rift.

## 1. Exact model

| | |
|---|---|
| Maker and model | Sunn Musical Equipment Co., Tualatin, Oregon: Beta Lead, the head, about 1980. The combos Beta 212, 410 and 115 have the same circuit |
| Circuit we follow | "Service Manual, Beta series Amplifiers" by Sunn, with the drawings of preamp and power amp, voltages, test points and specs [1] |
| Parts that make the sound | Logic chips 74C04, operational amplifiers RC4558, a power amp with transistors |
| Looks | Drawn after photos of a head of 1980 [3] and of a combo with the same panel [4] |
| Cabinet it is meant for | None in particular: it is a head for 4 Ω. We start with the [4x12 V30](../cabs/v30_4x12.md) |

## 2. Published specs

All from the service manual [1].

| Item | Value | In our model |
|---|---|---|
| Power | 100 W into 4 Ω | the same, a little more before it clips |
| Input | 94 kΩ | 94 kΩ |
| Highest gain, input to speaker | 120 dB | 122 dB at 2.5 kHz |
| of it: channel, master, power amp | 80, 10 and 30 dB | 82.5, 10.5 and 29.3 dB |
| Supply of the logic chips | 8 V, and about 4 V at their outputs | 8.01 and 4.01 V |
| Supplies of the power amp | 45 V at rest, 40 V loaded, both signs | 38 V, see Caveats |

## 3. Circuit

All values: the service manual [1]. Part names are those of channel A. Channel B is the same.

### Drive

| Part | Value | Function | In our model |
|---|---|---|---|
| R101, C101, R102, C102 | 47 kΩ, 200 pF, 47 kΩ, 2 µF | Input | yes |
| IC101, R116, C144, R112, C103, R114, R115, C104 | RC4558, 2.2 MΩ, 33 pF, 100 kΩ, 2 µF, 120 kΩ, 1 MΩ, 5 pF | Two amplifiers | yes |
| Drive, first half (R113) | 1 MΩ linear | More feedback resistance for the first amplifier, less in front of the second one | yes |
| C105, R117, R118, C106 | 2.2 nF, 47 kΩ, 100 kΩ, 47 nF | More highs into the chips | yes |
| IC104, R119, R120, R121, R124, R125, R126, C108 | 74C04, 330 kΩ, 22 kΩ, 68 kΩ, 22 kΩ, 68 kΩ, 10 kΩ, 82 pF | Three inverters that work as one amplifier. They make the distortion | yes |
| Drive, second half (R127), R123, C109, C110, R128, R129 | 1 MΩ linear, 100 kΩ, 2.2 µF, 2 µF, 100 kΩ, 470 kΩ | The same trick again, around the three inverters and in front of the fourth | yes |
| R122, C107 | 470 Ω, 680 µF | Supply of the chip. Overdriven inverters draw less, so it rises from 8 to 10 V in about a third of a second | yes |
| C111, R130, Q104, IC107, R131, C136 | 10 µF, 100 kΩ, TIS74, RC4558, 120 kΩ, 33 pF | Switch of the channel | yes, 40 Ω for Q104 |

### Tone

| Part | Value | Function | In our model |
|---|---|---|---|
| R194, C139, R195, R196, Bass (R197) | 10 kΩ, 0.1 µF, 12 kΩ, 22 kΩ, 100 kΩ linear | Lows | yes |
| R182, C138, R183 | 15 kΩ, 22 nF, 4.7 kΩ | More highs for Mid, Treble and reverb | yes |
| R184, C140, C141, IC109, R185, R186 | 330 kΩ, 5 nF, 8.2 nF, 1 MΩ, 1.5 kΩ | A resonance. An amplifier plays the part of a coil | yes |
| C142, R235, Mid (R187), C162, R188, R189, R190 | 2.2 µF, 1 MΩ, 100 kΩ linear, 2.2 µF, 12 kΩ, 33 kΩ, 12 kΩ | Loads the resonance at one end, lifts it at the other | yes |
| C143, R191, R192, Treble (R193) | 27 nF, 3.3 kΩ, 15 kΩ, 100 kΩ linear | Highs | yes |
| IC110, R198, R199, C145, Level (R200) | RC4558, 220 kΩ, 150 Ω, 2 µF, 100 kΩ linear | Mixes the three, and sets the level by its feedback | yes |

### Reverb

| Part | Value | Function | In our model |
|---|---|---|---|
| R205, Reverb (R212, R213), R209, R206, C148 | 8.2 kΩ, 30 kΩ with an S curve, 27 kΩ, 4.7 kΩ, 10 nF | What each channel sends | yes |
| IC113, R211, R216, R222, R221, R223 | 74C04, 1 MΩ, 8.2 kΩ, 22 kΩ, 100 Ω twice | Inverters push and pull the first coil | yes, one half counts for both |
| Springs | part number 29-0008 | | as in Fender's amps, but with a coil of 600 Ω. See Caveats |
| C155, R231, IC112, R227, R228, C153, R229, C154, R230 | 47 nF, 39 kΩ, 180 kΩ, 4.7 kΩ, 6.8 nF, 56 kΩ, 750 pF, 15 kΩ | Behind the springs | yes |
| C151, the other end of Reverb, R214, R215 | 2.2 µF, 680 Ω | More gain behind the springs as Reverb goes up | yes |
| R232, R233, C156 | 10 kΩ, 100 kΩ, 2.2 µF | To the master | yes |

### Master and power amp

| Part | Value | Function | In our model |
|---|---|---|---|
| R201, C146, IC112, R202, C163, C147, R203, Master (R204) | 27 kΩ, 2.2 µF, RC4558, 1 MΩ, 47 pF, 2.2 µF, 150 Ω, 100 kΩ linear | Mixes the channels, sets the loudness by its feedback | yes |
| C1, R2, C4 | 2.2 µF, 4.7 kΩ, 33 pF | Input of the power amp | yes |
| R7, R31 | 56 kΩ, 1.5 kΩ | Feedback | yes, with 42 kΩ for R7. See below |
| Q2 to Q19 | BC107, 2N4888, MPSA43, MJ and TIP types | Power amp | in SPICE each one. In the plugin an amplifier with the same gain and limit |
| IC1, R44, C12, R22 | RC4558, 82 kΩ, 10 µF, 10 kΩ | Keeps direct current off the speaker | yes |
| Q8, Q15 | | Limit the current into a short circuit | no |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| A and B: Drive | two times 1 MΩ linear | 45 and 20 % | feedback | schematic |
| A and B: Bass, Mid, Treble | 100 kΩ linear | 50 % | dividers | schematic |
| A and B: Reverb | 30 kΩ, "S" | 0 and 30 % | sends more and lifts more at once, 7.5 % at a quarter | schematic; the exact curve is ours |
| A and B: Level | 100 kΩ linear | 50 and 85 % | feedback | schematic |
| Master | 100 kΩ linear | 55 % | feedback | schematic |
| Input | three jacks | A | which channel hears the guitar | schematic |
| Power | switch | on | takes the amp and its cabinet out | ours |

Defaults are ours.

The front follows the photos [3] [4]: a black panel, two rows of black knobs with red caps, white lines from the jacks through a red and a green light, a white frame around the large Master knob with numbers on its skirt, a red sun, and a lit switch, orange on the real one and red on ours. The name and the sun are our own. The panel is higher than on the real head, 10.7 instead of 8.5 cm for this width, like all our amps.

Level in dB for very quiet notes, through the usual cabinet with its microphone as preset. Channel A, every other knob at 50 %, Reverb at 0 %.

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | -17.1 | 0.0 | 3.3 | 0.4 | 5.1 | 9.1 | 11.1 | -8.9 |
| Bass 0 / 100 % | -38.5 / -5.5 | -15.0 / 11.7 | -3.5 / 15.7 | 1.5 / 10.6 | 5.3 / 8.5 | 9.5 / 9.8 | 11.4 / 10.6 | -8.8 / -9.0 |
| Mid 0 / 100 % | -17.0 / -17.0 | 0.0 / 0.0 | 3.7 / 3.9 | -2.6 / 9.2 | -22.3 / 16.2 | 6.4 / 15.9 | 11.3 / 12.3 | -8.8 / -8.8 |
| Treble 0 / 100 % | -17.1 / -17.2 | 0.0 / -0.2 | 3.5 / 2.8 | 0.4 / 2.8 | 5.4 / 9.1 | 9.2 / 21.3 | 4.0 / 25.7 | -23.4 / 5.7 |
| Drive 0 / 25 % | -55.2 / -30.8 | -38.1 / -13.7 | -34.8 / -10.4 | -37.7 / -13.3 | -32.9 / -8.5 | -28.8 / -4.5 | -26.4 / -2.2 | -45.3 / -21.6 |
| Drive 75 / 100 % | -3.5 / 19.7 | 13.6 / 36.8 | 16.9 / 40.1 | 14.0 / 37.1 | 18.7 / 41.8 | 22.6 / 45.6 | 24.4 / 47.3 | 3.9 / 26.3 |
| Both jacks, B like A | -11.1 | 6.0 | 9.5 | 6.4 | 11.2 | 14.9 | 17.1 | -2.8 |

## 5. How our code models it

| File | Role |
|---|---|
| `amps/sol_beta/SolBetaCircuit.*` | The circuit |
| `amps/sol_beta/SolBeta.cpp` | Knobs, layout |
| `render/amps/sol_beta.json`, `render/knobs.py` | The front |
| `core/dsp/Springs.*` | The springs, see the [index](README.md) |
| `core/dsp/Section.h` | Field effect transistors, limits of the operational amplifiers |

- Each inverter is calculated as its two transistors, one up and one down, together with the diodes that protect its input. The distortion is not a drawn curve.
- The amp is cut only where nothing flows back.
- 384 kHz inside, at 48 kHz. The springs run at an eighth of that.
- A channel that has no cable in it is not calculated.

| Constant | Value | Origin |
|---|---|---|
| Transistors of the 74C04 | threshold 1.3 V, 0.476 mA/V², current rises 1.64 % per volt | derived: threshold from the transfer curves of National's application note [2], strength from the 8 V that the drawing gives behind R122, the rise from the gain in the same note |
| Gain of one inverter | 105, 36 and 22 at 5, 10 and 15 V | the note [2] has 100, 38 and 28 |
| Gain of the power amp | 29.3 dB | calculated in SPICE from the drawing. Without feedback the amplifier only has a gain of about 120, so R7 and R31 alone, 31.7 dB, promise too much |
| Highest output voltage | 34.5 V peak | derived from SPICE with 38 V |
| First coil of the springs | 58 Ω, 95 mH, 9.0 times as loud per ampere as the one of 8 Ω | data of Accutronics' coil of 600 Ω, as quoted in [5] |

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "SolBeta", "SolBeta circuit" and "SolBeta cost". References from `tests/spice/sol_beta.py`, where ngspice solves channel A and the whole power amp transistor by transistor, plucked notes, without reverb.

| Case | Settings | Difference to SPICE | Below 6 kHz |
|---|---|---|---|
| clean | Drive 0, Bass 60, Mid 30, Treble 70, Level 70, Master 30 | -45.6 dB | -46 dB |
| crunch | Drive 40, Bass 40, Mid 60, Treble 50, Level 40, Master 20 | -42.0 dB | -42 dB |
| lead | Drive 80, Bass 80, Mid 10, Treble 60, Level 50, Master 30 | -32.9 dB | -33 dB |
| full | everything at 100 % | -21.2 dB | -28 dB |

In "full" the power amp of SPICE clips against a speaker that pushes back, which ours does not hear.

| Check | Limit | Measured |
|---|---|---|
| Supply and output of an inverter at rest | 8.0 ± 0.2 and 4.0 ± 0.1 V, by the service manual | 8.01 and 4.01 V |
| Gain with everything turned up | 120 ± 3 dB, by the service manual | 122 dB |
| Power at 1 kHz into 4 Ω, below 12 % distortion | 100 to 200 W | 177 W |
| Unwanted sound, Drive 70 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz, without a cabinet | -54 / -55 / -50 dB | -58 / -62 / -54 dB |
| CPU, stereo at 48 kHz, without a cabinet, both channels | 25 % of one core | 9.4 % on Linux, with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation, every knob does what its name says | passes |

## 7. Caveats

- Nobody has compared it with a real one, and nobody has judged it by ear yet.
- **One number of the manual does not fit:** it wants 460 mV at the input, with Drive and Level at 5 and Master at 10, for 56 V at the speaker. By the drawing 46 mV do that. The voltages it gives further inside, and its 120 dB for the whole amp, fit the drawing and 46 mV too, so we take the 460 for a misprint.
- **Logic chips:** Sunn fitted 74C04, and "4069" stands next to it in the parts list. Such chips differ from maker to maker and from piece to piece, so two real amps do not distort alike either.
- **Springs:** the manual only gives a part number, and photos show a label of O.C. Electronics without its data. Tone and length are those of our other amps, and 600 Ω for the first coil is an assumption, because chips like these cannot drive less. How loud the reverb is may be off.
- **Supply of the power amp:** it stays at 38 V, about what is left of the 40 V under load. A real one has more for the first moment of a loud note.
- **Highest notes:** the output of a real power amp has a coil and a filter behind it. We leave them out, they lie above 100 kHz.
- **Hum and hiss** are left out.

## 8. Sources

1. Sunn Musical Equipment Co., Service Manual, Beta series Amplifiers: https://el34world.com/charts/Schematics/files/Sunn/Sunn_Schematics.htm, "SunnBeta_part1.zip" and "SunnBeta_part2.zip"
2. National Semiconductor, AN-88, CMOS Linear Applications, 1973: https://music-electronics-forum.com/filedata/fetch?id=922499
3. Photos of a head of 1980: https://gbase.com/gear/sunn-beta-lead-1980-black
4. Photos of a combo with the same panel: https://en.audiofanzine.com/solid-state-combo-guitar-amp/sunn/beta-lead-combo/
5. Rod Elliott, Spring Reverb Units, with a table of the coils: https://sound-au.com/articles/reverb.htm
