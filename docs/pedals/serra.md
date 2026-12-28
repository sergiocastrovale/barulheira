# Serra

<img src="images/serra.webp" alt="Serra" height="360">

Distortion after the Boss HM-2 Heavy Metal. Origins are explained in the [index](../README.md).

## How to use it

Known for one sound: everything fully up, the "chainsaw" of Swedish death metal. It can do more, because its two Color Mix knobs are strong equalizers.

- **Place:** after compressor and overdrives, before modulation and echo.
- **The chainsaw:** Color Mix L and H at 100 %, Distortion high, into an amp that is nearly clean or an amp with a little gain.
- **Color Mix L** lifts or takes away the lows around 87 Hz, by up to 20 dB. **H** does the same to the mids around 1 kHz.
- **For anything else:** both around 50 %, then turn them in small steps.
- **Noise:** between notes the pedal is quiet, because two germanium diodes only let through what is loud enough. A gate in front of it still helps.

| To get | Level | Low | High | Distortion | Factory preset |
|---|---|---|---|---|---|
| Middle of the road | 75% | 50% | 50% | 50% | |
| Swedish death metal | 62% | 100% | 100% | 100% | Left Hand Saw |
| Singing 1980s lead, with echo | 72% | 58% | 60% | 62% | Turned Away |

## 1. Exact model

| | |
|---|---|
| Maker and model | Boss (Roland), HM-2 Heavy Metal |
| Version | Made in Japan, 1983 to 1988, with M5218L op amps |
| Circuit we follow | The factory drawing, with part numbers |
| Second source | Aion FX, "Graviton" documentation: a parts list and drawing of the same circuit. They agree on every value in the signal path |
| Looks | Drawn after photos of two Japanese units [6, 7] |

### Where the sources disagree

| Part | Factory drawing | Others | We use |
|---|---|---|---|
| C9, C10, C14 | 100 pF | 10 pF in the drawing most often found on the web [3] | 100 pF |
| R25, bias in front of the op amp | 68 kΩ to 9 V | to 4.5 V in [3] | to 9 V |
| Mixer amplifier | Color Mix knobs lift when turned right | the ends of the knobs are swapped in [3] | as in the factory drawing |
| R53 and Level | 10 kΩ, 10 kΩ log | Level 100 kΩ in a build guide by Kurt Ballou | as in the factory drawing |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Controls | Level, Color Mix L, Color Mix H, Distortion | the pedal itself |
| Current | 10 mA at 9 V | Roland [4] |
| Color Mix | about ±20 dB around 88 and 1000 Hz | Aion FX [2] |
| Centres of the three filters | 87, 958 and 1278 Hz, Q of 3.7 | Electric Druid [5] |
| Op amp M5218 | 7 MHz, 3 V/µs, output from 1.3 V above ground to 0.55 V below 9 V | data sheet [8], the last from its curve |

## 3. Circuit

Signal path: FET as input buffer, two transistor boosters, amplifier with uneven diodes, germanium diodes in series, silicon diodes to ground, mixer with three gyrators, Level, transistor as output buffer.

### Parts (all values: factory drawing)

| Part | Value | Function | In our model |
|---|---|---|---|
| R1, C1, R8 | 10 kΩ, 47 nF, 1 MΩ | Input | yes |
| Q1, R7 | 2SK30A, 10 kΩ | Input buffer | yes |
| C4, R11, R15, C6 | 1 µF, 1 MΩ, 1 MΩ, 47 nF | Coupling | yes |
| Q4, Q10 | FETs | Bypass switches, on | as 300 Ω each |
| R19, R21, R16, C10 | 22 kΩ, 100 kΩ, 470 kΩ, 100 pF | Around the first booster | yes |
| Q6, R17, R18 | 2SC2240GR, 10 kΩ, 22 Ω | First booster | yes |
| R10, C5 | 1 kΩ, 47 µF | Supply of both boosters | yes, it moves with the signal |
| R49, C31 | 150 Ω, 10 µF | Distortion knob loads the first booster | yes |
| C11, R22, R26, R29, C14 | 47 nF, 22 kΩ, 100 kΩ, 470 kΩ, 100 pF | Around the second booster | yes |
| Q7, R28, R27, R25 | 2SA970GR, 120 Ω, 10 kΩ, 68 kΩ | Second booster | yes |
| DIST | 250 kΩ "D" taper, wiper to ground | One half loads the first booster, the other is the gain leg of the op amp | yes |
| IC 1b, R20, C9, R42, C22 | M5218L, 220 kΩ, 100 pF, 47 kΩ, 47 nF | Amplifier | yes |
| D3, D4, D5 | 1S2473, one one way, two the other | Uneven clipping in the feedback | yes |
| C12, R23, R30 | 1 µF, 10 kΩ, 10 kΩ | Around the germanium diodes | yes |
| D6, D7 | 1S188FM, one each way | Germanium diodes in the way of the signal | yes |
| D8, D9, C16 | 1S2473, one each way, 1 nF | Clipping to ground | yes |
| C15, R24, IC 1a | 1 µF, 68 kΩ | Follower | yes, as ideal |
| R54, IC 3a, R52, C33 | 3.3 kΩ, 3.3 kΩ, 470 pF | Mixer amplifier | yes |
| COLOR MIX L, H | 10 kΩ "G" taper | Move a filter from the input to the feedback of the mixer | yes |
| C35, C30, R51, R47, IC 3b | 1.5 µF, 68 nF, 100 kΩ, 330 Ω | Filter for the lows | yes |
| C28, C27, R43, R41, IC 2a | 0.15 µF, 6.8 nF, 82 kΩ, 330 Ω | First filter for the mids | yes |
| C29, C26, R44, R45, IC 2b | 0.1 µF, 4.7 nF, 100 kΩ, 330 Ω | Second filter for the mids | yes |
| C34, R53, LEVEL | 10 µF, 10 kΩ, 10 kΩ log | Level | yes |
| C32, R60, R48, C7, R12 | 1 µF, 1 MΩ, 1 MΩ, 47 nF, 470 kΩ | Coupling | yes |
| Q3, R13, R4, C3, R3 | 10 kΩ, 1 kΩ, 1 µF, 100 kΩ | Output buffer | yes |
| Q2, Q5, Q8, Q9 | flip-flop and dry path | Electronic bypass switch | no |

The types of D6 and D7 and of the op amps come from a parts list quoted by others, because the drawing leaves them out.

### What the stages compute to (derived)

Gain for very small signals from input to output, Level at 100 %, in dB. "Small" is below what opens the germanium diodes, so a real note comes out louder.

| | 50 Hz | 87 Hz | 100 Hz | 200 Hz | 400 Hz | 720 Hz | 1 kHz | 1.1 kHz | 1.3 kHz | 2 kHz | 5 kHz | 10 kHz |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| All at 50 %, Distortion 0 % | 3.0 | 6.3 | 6.9 | 8.8 | 9.4 | 9.4 | 9.2 | 9.1 | 8.9 | 8.1 | 2.3 | -7.7 |
| Distortion 50 % | 17.3 | 24.8 | 26.3 | 31.2 | 32.9 | 33.2 | 33.0 | 32.9 | 32.7 | 31.5 | 23.7 | 10.1 |
| Distortion 100 % | 23.5 | 33.4 | 35.3 | 41.5 | 43.7 | 44.0 | 43.8 | 43.7 | 43.5 | 42.2 | 33.6 | 18.5 |
| Distortion 0 %, Low 0 % | -5.7 | -13.4 | -9.5 | 5.6 | 8.8 | 9.1 | 8.9 | 8.9 | 8.7 | 7.8 | 2.0 | -7.9 |
| Low 100 % | 11.6 | 26.1 | 23.3 | 11.9 | 9.9 | 9.7 | 9.5 | 9.4 | 9.2 | 8.3 | 2.6 | -7.4 |
| High 0 % | 2.6 | 5.9 | 6.5 | 7.4 | 2.4 | -6.9 | -12.2 | -11.2 | -13.3 | -5.7 | -2.5 | -9.5 |
| High 100 % | 3.3 | 6.7 | 7.3 | 10.2 | 16.4 | 25.7 | 30.6 | 29.4 | 31.2 | 21.8 | 7.0 | -5.9 |

- The two mid filters sit so close together that they act as one wide hump.
- With both knobs fully up the mixer amplifier reaches the ends of its supply on loud notes. The model has that.

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Level | 10 kΩ log | 75 % | `audioTaper()` | schematic, ours for the exact curve |
| Color Mix Low | 10 kΩ "G" | 50 % | `sTaper()`, flat in the middle | the same |
| Color Mix High | 10 kΩ "G" | 50 % | the same | the same |
| Distortion | 250 kΩ "D" | 50 % | logarithmic, 8 % of the resistance at half a turn | schematic, the 8 % are ours |

Defaults are ours. Level 75 % is about as loud as the clean signal.

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/serra/SerraCircuit.h` | The circuit, part by part |
| `pedals/serra/Serra.cpp` | Knobs, defaults, layout |
| `render/pedals/serra.json` | The looks, measured on the photos |

- Five sections, split where nothing flows back: buffer with both boosters, amplifier with uneven diodes, germanium and silicon diodes, mixer, Level with output buffer.
- The first three use `FineSection` (`core/dsp/Section.h`), which divides the steps where edges are steep.
- 8× oversampling at 44.1 and 48 kHz. Knobs glide over 30 ms.

| Constant | Value | Origin |
|---|---|---|
| M5218 | 7 MHz, 3 V/µs, output 1.3 to 8.45 V | data sheet [8] |
| 2SC2240, 2SA970 | gain 300, 2e-14 A | ours: the middle of their GR group |
| 2SK30A | 0.89 mA/V², -1.5 V | ours: about 2 mA at zero volts, the middle of the Y group |
| Germanium diodes | shared germanium model, 0.23 V at 0.1 mA | see the index |
| Silicon diodes | shared silicon model | see the index |

Left out: what the op amp does when its input comes closer than a volt to the supply, the limits of the three filter amplifiers (they stay 1.7 V away from them), the load of the next pedal, noise.

### Differences in the looks

- Other names, in similar letters. The big words are those of the original.
- The box is as high as all our pedals, and the camera leans 12 degrees towards the player.
- INPUT and OUTPUT are small and run up the sides, without arrows. So the lid is 1 cm shorter, with the jacks further down, and the knobs have more room.
- The name of the type has no number.
- No line below COLOR MIX.

## 6. Checks

`tests/ClassicPedalTests.cpp`, groups "Serra", "Serra circuit" and "Serra cost". References from `tests/spice/serra.py`. All inputs are plucked notes.

| Case | Note, peak voltage | Low / High / Level / Distortion | Output peak | Difference to SPICE | Test limit | What finer device models change |
|---|---|---|---|---|---|---|
| guitar | 196 Hz, 0.25 V | 50 / 50 / 60 / 50 % | 0.090 V | -59.4 dB | -56 dB | -35.0 dB |
| full | 82.4 Hz, 0.5 V | 100 / 100 / 100 / 100 % | 2.1 V | -47.3 dB | -44 dB | -42.1 dB |
| low | 329.6 Hz, 0.1 V | 30 / 70 / 70 / 0 % | 0.24 V | -59.1 dB | -55 dB | -40.0 dB |
| quiet | 110 Hz, 0.3 mV | 70 / 20 / 50 / 80 % | 0.004 V | -62.9 dB | -59 dB | -42.8 dB |
| bass | 41.2 Hz, 0.4 V | 80 / 0 / 60 / 30 % | 0.23 V | -59.1 dB | -55 dB | -51.3 dB |

| Check | Limit | Measured |
|---|---|---|
| Low knob at 87 Hz | ±18 to 21.5 dB | passes |
| High knob at 958 and 1278 Hz | 18.5 to 23 dB | passes |
| Folded tones, all knobs up, 440 Hz | -84 dB | -97 dB |
| The same, 1318.5 Hz | -82 dB | -92.6 dB |
| The same, 2637 Hz | -72 dB | -78.6 dB |
| Processing cost, stereo 48 kHz | 18 % of a core | 10.5 %, with AVX2 |

At full settings the difference to SPICE is larger, because a steep edge that comes a microsecond later counts as much as a wrong sound.

## 7. Caveats and open questions

- **Never compared with a real HM-2.**
- **The Distortion taper.** The drawing says "D". No data sheet we found defines it. Ours is steeper than a normal log pot, which fits reports that the knob does little until its end.
- **Germanium diodes vary a lot** from one to the next, and there is no curve for the 1S188FM. Ours is typical for the kind.

## 8. Sources

1. [Boss, HM-2 circuit diagram](https://electricdruid.net/?p=3978): factory drawing, shown in Electric Druid's article. All part values.
2. [Aion FX, Graviton Metal Distortion](https://aionfx.com/app/files/docs/graviton_documentation.pdf): second source with parts list and drawing.
3. [Boss HM-2, redrawn](https://schematicheaven.net/effects/boss_hm2_heavymetal_dist.pdf): the most common drawing, with mistakes. Not used.
4. [Roland, HM-2 specifications](https://support.roland.com/hc/en-us/articles/201951149-HM-2-Specifications).
5. [Electric Druid, article on the DOD PDS-1550](https://electricdruid.net/?p=3978): the filters of the HM-2, calculated.
6. [Soundgas, Boss HM-2 Heavy Metal](https://soundgas.com/products/boss-hm-2-heavy-metal): photos, the one from above is the main one for the artwork.
7. [Chicago Music Exchange, HM-2 Black Label](https://www.chicagomusicexchange.com/products/boss-hm-2-heavy-metal-distortion-black-label-1395690): photos of a worn unit, for the knobs.
8. [Mitsubishi, M5218](https://www.datasheetcafe.com/m5218-pdf-11270/): data sheet of the op amp.
