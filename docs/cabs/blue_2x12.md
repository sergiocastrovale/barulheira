# 2x12 Open Blue

Combo cabinet, open at the back, with two 12-inch Celestion Blue. Origins are explained in the [index](../README.md), the calculation in the [index of the cabinets](README.md).

## How to use it

The chime of the British combo: a peak near 2.4 kHz, a dip near 1.5 kHz, and open bass.

- **Goes with:** [Voz 30](../amps/voz_30.md), which picks it by itself. Every other amp can use it too.
- **Position:** the most important knob. 0 % is the middle of the cone, bright and sharp. Towards 100 % it gets darker and softer.
- **Distance:** close up there is more bass. Further away, the sound from the open back arrives as well and takes some of the bass away.
- **Microphone:** Dynamic pushes the upper mids. Ribbon is dark and has the most bass close up. Condenser is the most even one.

| To get | Mic | Position | Distance |
|---|---|---|---|
| Chiming clean | Condenser | 35 % | 5 cm |
| Crunch | Dynamic | 35 % | 2.5 cm |
| Less edge | Ribbon | 25 % | 5 cm |

## 1. Exact model

| | |
|---|---|
| Speaker | Celestion Blue, 12 inches, 15 W [1] |
| Cabinet | An open combo in the size of an AC30. No certain one was copied |
| Load for the amp | 16 Ω |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Response on the axis | Curve. We keep 45 points of it, which stay within 0.8 dB of what we read off | [1] |
| Resonance | 75 Hz | [1] |
| Sensitivity | 100 dB | [1] |

## 3. Values in our model

| Constant | Value | Origin |
|---|---|---|
| Curve | `celestionBlue` in `core/CabRegistry.cpp` | manual [1] |
| Cone | 13 cm radius | derived from 12 inches |
| Only the inner part moves above | 1800 Hz | ours |
| Bass of the published curve | falls like a closed box at 90 Hz, Q 0.58 | derived from the curve |
| Bass in our box | 75 Hz, Q 0.9, a speaker without a box | resonance: manual [1]. Q: ours |
| Distance to the other speaker | 33 cm | ours, usual for a 2x12 |
| Middle of the cone to the edge of the box | 28 cm | ours, from the usual size of such a combo |
| Way of the sound from the back to that edge | 62 cm | ours, the same |
| Coil | 11.8 Ω, 0.4 mH, and 0.9 mH with 20 Ω across | ours, typical |
| Resonance that the amp feels | 80 Hz, 90 Ω, Q 7 | ours, typical |
| Correction | `open_back` in `core/CabRecordings.h`, what four recorded open cabinets have in common | [index](README.md#what-open-cabinets-have-in-common) |

## 4. Checks

`tests/AmpTests.cpp`, group "Cabinet".

| Check | Limit | Measured |
|---|---|---|
| One speaker without a box, 1 m away, against the published curve, 200 to 4000 Hz | 1 dB | 0.07 dB |
| Delay | none | the first sample already sounds |
| Against a recording of an AC30 from 1964 with an M160, which corrects nothing | none | 2.6 dB, 4.1 dB without the correction |
| Against one of another with SM57 and R121 | none | 3.7 dB, the same without it |
| Loudness at every position and with every microphone | 0.5 dB | passes |
| Darker towards the edge, more bass close up | | passes |

## 5. Caveats

- The tone comes from the data sheet of the speaker and from other open cabinets. It follows no certain AC30, and nobody has judged it by ear yet.
- How much sound comes around the open back is a formula with typical sizes, not a measurement.
- The wood does not sing along. Real cabinets have small resonances of their own.
- No reflections from a room or the floor.

## 6. Sources

1. Celestion, guitar speaker brochure 2024, pages 32 and 33: https://celestion.com/wp-content/uploads/2024/01/Guitar_Brochure_2024.pdf
