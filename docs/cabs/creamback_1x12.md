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
| Cabinet | An open 1x12 in general. No certain one was copied |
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

## 4. Checks

`tests/AmpTests.cpp`, group "Cabinet".

| Check | Limit | Measured |
|---|---|---|
| One speaker without a box, 1 m away, against the published curve, 200 to 4000 Hz | 1 dB | 0.07 dB |
| Delay | none | the first sample already sounds |
| Loudness at every position and with every microphone | 0.5 dB | passes |
| Darker towards the edge, more bass close up | | passes |

## 5. Caveats

- It is close to the data sheet of the speaker. It is not a recording of a real cabinet, and nobody has judged it by ear yet.
- How much sound comes around the open back is a formula with typical sizes, not a measurement.
- The wood does not sing along. Real cabinets have small resonances of their own.
- No reflections from a room or the floor.

## 6. Sources

1. Celestion, guitar speaker brochure 2024, pages 32 and 33: https://celestion.com/wp-content/uploads/2024/01/Guitar_Brochure_2024.pdf
