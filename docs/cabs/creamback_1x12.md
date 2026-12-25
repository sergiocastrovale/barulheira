# 1x12 Open Creamback

Combo cabinet, open at the back, with one 12-inch Celestion G12M-65 Creamback. Origins are explained in the [index](../README.md), the calculation in the [index of the cabinets](README.md).

## How to use it

Warm and round. A Greenback that stands more power, in a small open box.

- **Goes with:** any amp. None picks it by itself.
- **Position:** the most important knob. 0 % is the middle of the cone, bright and sharp. Towards 100 % it gets darker and softer.
- **Distance:** close up there is more bass. Further away, the sound from the open back arrives as well and takes some of the bass away.
- **Microphone:** Dynamic pushes the upper mids. Ribbon is dark and has the most bass close up. Condenser is the most even one.

| To get | Mic | Position | Distance |
|---|---|---|---|
| Warm clean | Condenser | 40 % | 7.5 cm |
| Blues lead | Dynamic | 30 % | 2.5 cm |
| Dark jazz | Ribbon | 45 % | 5 cm |

## 1. Exact model

| | |
|---|---|
| Speaker | Celestion G12M-65 Creamback, 12 inches, 65 W [1] |
| Cabinet | Mesa/Boogie Badlander 50, an open 1x12 combo, by its recordings [2]. The sizes are those of such a combo in general |
| Load for the amp | 8 Ω |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Response on the axis | Curve. We keep 40 points of it, which stay within 0.8 dB of what we read off | [1] |
| Resonance | 75 Hz | [1] |
| Sensitivity | 97 dB | [1] |

## 3. Values in our model

| Constant | Value | Origin |
|---|---|---|
| Curve | `creamback65` in `core/CabRegistry.cpp` | manual [1] |
| Cone | 13 cm radius | derived from 12 inches |
| Only the inner part moves above | 1800 Hz | ours |
| Bass of the published curve | falls like a closed box at 90 Hz, Q 0.6 | derived from the curve |
| Bass in our box | 75 Hz, Q 0.9, a speaker without a box | resonance: manual [1]. Q: ours |
| Middle of the cone to the edge of the box | 26 cm | ours, from the usual size of such a combo |
| Way of the sound from the back to that edge | 55 cm | ours, the same |
| Coil | 6.7 Ω, 0.25 mH, and 0.5 mH with 10 Ω across | resistance: manual [1]. The rest: ours, typical |
| Resonance that the amp feels | 75 Hz, 50 Ω, Q 7 | ours, typical |
| Correction, Dynamic | `creamback_1x12` in `core/CabRecordings.h`, from 6 recordings, Shure SM57 at the grille, position 20 to 44 % | recording [2] |
| Correction, Ribbon | the same, 6 recordings, Beyerdynamic M160, 3 inches from the grille, 10 to 34 % | recording [2] |
| Correction, Condenser | the same, 7 recordings, "BU87", 1 inch from the grille, 0 to 29 % | recording [2] |

## 4. Checks

`tests/AmpTests.cpp`, group "Cabinet".

| Check | Limit | Measured |
|---|---|---|
| One speaker without a box, 1 m away, against the published curve, 200 to 4000 Hz | 1 dB | 0.07 dB |
| Against the recordings, thirds of an octave, 80 Hz to 10 kHz | 1 dB | 0.81 dB at most |
| Delay | none | the first sample already sounds |
| Loudness at every position and with every microphone | 0.5 dB | passes |
| Darker towards the edge, more bass close up | | passes |

## 5. Caveats

- The correction makes the tone follow one speaker in one combo. It is 4 to 5 dB off without the correction, and 0.2 to 0.6 dB off at a position that the correction had not seen. Another combo of the same kind will differ more than that. Nobody has judged it by ear yet.
- Outside the positions named above, the position changes the tone as calculated, not as recorded.
- How the sound around the open back changes with distance is a formula with typical sizes, not a measurement.
- Small resonances of the real box are in it as far as they change the tone. How long they ring is not.
- No reflections from a room or the floor.

## 6. Sources

1. Celestion, guitar speaker brochure 2024, pages 32 and 33: https://celestion.com/wp-content/uploads/2024/01/Guitar_Brochure_2024.pdf
2. OutmodedElectronics, on tone3000.com, used with permission: "Celestion Creamback M65, Mesa Badlander 50 1x12"
