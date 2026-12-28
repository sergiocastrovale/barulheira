# Labareda

<img src="images/labareda.webp" alt="Labareda" height="360">

Distortion after the Boss DS-2 Turbo Distortion, with two characters. Origins are explained in the [index](../README.md).

## How to use it

Two pedals in one box. Turbo I is a flat, hard distortion. Turbo II has a strong hump in the mids that cuts through a band.

- **Place:** after tuner, compressor and wah, before delay and reverb.
- **Clean amp:** Level around 50%, everything else from the pedal.
- **Amp that already distorts:** Distortion below 40% and Level high. II then works as a solo boost.
- **Tone** changes far more in I than one expects from the middle. Start at 50% and move little.

| To get | Level | Tone | Distortion | Turbo |
|---|---|---|---|---|
| Hard rhythm | 50% | 50% | 55% | I |
| Grunge from quiet to loud, amp clean | 60% | 45% | 85% | I |
| Singing lead | 50% | 50% | 60% | II |
| Boost for a solo | 80% | 55% | 15% | II |

## 1. Exact model

| | |
|---|---|
| Maker and model | Boss, DS-2 Turbo Distortion |
| Version | The one of the factory drawing, board 7510952000, with single transistors only |
| Circuit we follow | The factory drawing [1]. Part numbers are theirs |
| Why this one | The maker's own drawing with every value, and the manual of today still describes the same circuit ("All circuits adopt discrete system") |
| Looks | Drawn after the maker's photo of the pedal of today from above [3] |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Input impedance | 1 MΩ | manual [2] |
| Output impedance | 1 kΩ | manual |
| Current | 12 mA at 9 V | manual |
| Turbo I | "Featuring flat characteristics, the created sound is not muffled even when the volume is turned down" | manual |
| Turbo II | "Sticky distortion with unique characteristic in middle range sound" | manual |
| Remote | A footswitch in that jack chooses between I and II | manual |

## 3. Circuit

Signal path: input buffer, booster with two germanium diodes, filter (II only), amplifier of transistors with diodes in its feedback, two silicon diodes to ground, tone control, notch (I only), level, output buffer. Four electronic switches choose the mode.

### Parts (all values: factory drawing)

| Part | Value | Function | In our model |
|---|---|---|---|
| R13, C12, R16 | 10 kΩ, 47 nF, 1 MΩ | Input | yes |
| Q6, R17 | 2SK184-GR, 4.7 kΩ | Input buffer | yes |
| Q21, Q4 | 2SK118-Y | Bypass switches in the way of the signal | yes, 300 Ω each |
| R62, D14, D15 | 4.7 kΩ, germanium | First, soft clipping | yes |
| C40, Q22, R65, R66, R67, C42 | 47 nF, transistor, 2.2 kΩ, 1.5 kΩ, 220 Ω, 10 µF | Booster | yes |
| C39, R61, Q14 | 47 nF, 100 kΩ, 2SK118-Y | Way of Turbo I | yes |
| R69, R70, C43, C44, Q23, R72 | 22 kΩ twice, 47 nF, 1 nF, transistor, 4.7 kΩ | Resonant filter of Turbo II | yes |
| C41, R64, C45, R71, R68, Q15 | 2.2 nF, 10 kΩ, 22 nF, 100 kΩ, 10 kΩ, 2SK118-Y | Adds highs to it, way of Turbo II | yes |
| Q16, Q19, Q17, Q18 | 2SK184-GR twice, PNP, NPN | The amplifier: an op amp made of transistors | yes |
| R50 to R53, C31 | 2.2 kΩ, 2.2 kΩ, 4.7 kΩ, 4.7 kΩ, 1 nF | Its currents and its speed | yes |
| R54, C33 | 1 kΩ, 220 nF | Gain leg | yes |
| DIST (VR1), R55, C32 | 250 kΩ, 1 kΩ, 100 pF | Gain | yes |
| D8, D9, C34, R56, Q20 | silicon, 2.2 nF, 1 MΩ, 2SK118-Y | Clipping in the feedback, in I only | yes |
| C35, R57, D11, D12 | 10 µF, 4.7 kΩ, silicon | Hard clipping | yes |
| TONE (VR2), R45, R46, R58, R59, C37, C29, Q13 | 100 kΩ, 4.7 kΩ, 33 kΩ, 15 kΩ, 1 kΩ, 6.8 nF, 470 pF, transistor | Tone control | yes |
| R33, R44, C28, C21, Q10 | 22 kΩ twice, 4.7 nF, 10 nF, 2SK118-Y | Notch, in I only | yes |
| R42, C26, R41, C25 | 10 kΩ, 1 nF, 10 kΩ, 6.8 nF | Takes highs away | yes |
| LEVEL (VR3) | 50 kΩ | Volume | yes |
| Q11, R38, C24, R40 | transistor, 4.7 kΩ, 1 µF, 1 kΩ | Output buffer | yes |
| Flip-flops, LED | | Switching | no, only what they switch |

### What the stages compute to (derived)

| Stage | Value |
|---|---|
| Resonant filter of II, 1 / (2π · 22 kΩ · √(47 nF · 1 nF)) | 1055 Hz |
| Notch of I, 1 / (2π · 22 kΩ · √(4.7 nF · 10 nF)) | 1055 Hz |
| Gain leg R54, C33 | 723 Hz |
| Largest gain of the amplifier, 1 + 251 kΩ / 1 kΩ | 252 (48 dB) |

Response of the whole pedal to a very quiet signal, Level 100 %, Tone 50 %, from our SPICE netlist (dB):

| Mode, Distortion | 150 Hz | 400 Hz | 950 Hz | 1.5 kHz | 2.5 kHz | 5 kHz |
|---|---|---|---|---|---|---|
| I, 0 % | 14 | 16 | 14 | 13 | 14 | 15 |
| I, 100 % | 48 | 55 | 54 | 51 | 49 | 44 |
| II, 0 % | 13 | 19 | 24 | 15 | 2 | 7 |
| II, 100 % | 46 | 58 | 64 | 53 | 36 | 36 |

The notch of I is hard to see in this table: it makes up for the amplifier, which lifts the same region. That is why I is flat.

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Level | 50 kΩ "A" | 50 % | `audioTaper` | drawing, ours for the exact curve |
| Tone | 100 kΩ "G" | 50 % | `sTaper` | same |
| Distortion | 250 kΩ "D" | 50 % | `audioTaper` | same |
| Turbo | switch | I | four transistors open or closed | drawing |

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/labareda/LabaredaCircuit.h` | The circuit, part by part |
| `pedals/labareda/Labareda.cpp` | Knobs, defaults, layout |
| `core/CircuitStage.h` | Oversampling, knob smoothing |
| `render/pedals/labareda.json` | The looks, measured on the photo |

- Four sections, cut behind transistors that drive the next one easily: booster, amplifier, tone, output. What the next section draws is repeated at the end of the one before.
- Both ways of Turbo are always there, as on the board. The mode only changes the resistance of the switches.

| Constant | Value | Origin |
|---|---|---|
| Supply behind the protection | 8 V, half of it for the bias | drawing |
| 2SK184-GR | 4.1 mA at 0 V, threshold -0.55 V | ours, inside its data sheet |
| Gain of the other transistors (2SC3378-GR, 2SA1335-GR) | 300 | ours, inside their data sheets |
| Closed switch | 300 Ω | ours, typical for a 2SK118-Y |
| Diodes | silicon like a 1N4148 for the 1SS133, a small germanium type for the 1SS188 | the usual SPICE models |

Simplifications: Q11, Q12, Q18 and Q23 only follow and never saturate. Left out: noise, the light, and the click of the switches.

### Differences in the looks

- Other names, other emblem on the rubber. "Turbo Distortion" says what it is.
- The knobs are a little smaller and further down, so that their names stay visible when the camera leans.
- The box is as high as all our pedals, and the camera leans 12 degrees towards the player.
- INPUT, OUTPUT and REMOTE are small and run up the sides, without arrows. So the lid is 1 cm shorter, with the jacks further down, and the knobs have more room.
- The name of the type has no number.

## 6. Checks

`tests/MorePedalTests.cpp`, groups "Labareda", "Labareda circuit" and "Labareda cost". References from `tests/spice/labareda.py`. All inputs are plucked notes.

| Case | Note, voltage | Level, tone, distortion, turbo | Output peak | Difference to SPICE | Test limit | What finer device models change |
|---|---|---|---|---|---|---|
| one | 110 Hz, 0.20 V | 50, 50, 50 %, I | 0.129 V | -48.7 dB | -45 | -44 dB |
| two | 196 Hz, 0.20 V | 50, 50, 50 %, II | 0.122 V | -46.5 dB | -45 | -37 dB |
| full | 82 Hz, 0.60 V | 100, 80, 100 %, II | 1.075 V | -43.4 dB | -40 | -31 dB |
| clean | 330 Hz, 4 mV | 80, 100, 0 %, I | 0.020 V | -43.7 dB | -40 | -46 dB |
| loud | 147 Hz, 0.80 V | 100, 0, 100 %, I | 0.803 V | -47.0 dB | -40 | -41 dB |

| Check | Limit | Measured |
|---|---|---|
| Aliasing at full distortion in II, -12 dBFS tone at 440 / 1318.5 / 2637 Hz | -54 / -43 / -38 dB | -58 / -46 / -40 dB at 44.1 kHz, -67 / -56 / -51 dB at 192 kHz |
| I takes 1.3 kHz against 240 Hz and 5 kHz | 1 to 5 dB | passes. Derived: 2.6 dB |
| II lifts 930 Hz against 150 Hz and 5 kHz | 11 to 17 dB | passes. Derived: 14.3 dB |
| Distortion adds at 400 Hz | 25 to 50 dB | passes. Derived: 39 dB |
| Tone brightens 5 kHz | 12 to 40 dB | passes. Derived: 20.6 dB |
| Processing cost, stereo 48 kHz | 18 % of a core | 10 to 14 % typical, 9 to 13 % at its loudest |

## 7. Caveats and open questions

- **Never compared with a real DS-2.** The checks prove that the code solves this drawing.
- **Tapers.** "A", "D" and "G" describe families. The exact curves are ours, so a knob position can differ from the real one.
- **Transistors.** Their gains vary between real pedals. The finer models in SPICE change the sound by -31 to -46 dB, most at full distortion.
- **Germanium diodes.** The drawing names a 1SS188FM. We found no SPICE model of it, so ours is an ordinary small one.

## 8. Sources

1. [Boss DS-2, factory drawing](https://www.synthxl.com/wp-content/uploads/2020/04/boss-ds2-turbodist.pdf), on [synthxl.com](https://www.synthxl.com/boss-ds-2/): all part values.
2. [Boss DS-2, owner's manual](https://static.roland.com/assets/media/pdf/DS-2_eng01_W.pdf): specs, what the modes are for.
3. [Boss, DS-2 product page](https://www.boss.info/us/products/ds-2/): the photo from above, the model for the artwork.
