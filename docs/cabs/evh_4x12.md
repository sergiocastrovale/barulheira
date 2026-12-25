# 4x12 EVH

Closed cabinet with four 12-inch Celestion G12EVH. Origins are explained in the [index](../README.md), the calculation in the [index of the cabinets](README.md).

## How to use it

A Greenback made for one player: the warm mids of the [4x12 Greenback](g12m_4x12.md), and a little firmer.

- **Goes with:** [Helena 5150-3](../amps/helena_5150_3.md), which picks it by itself. Every other amp can use it too.
- **Position:** the most important knob. 0 % is the middle of the cone, bright and sharp. Towards 100 % it gets darker and softer.
- **Distance:** close up there is more bass. Above about 10 cm the other speakers join in.
- **Microphone:** Dynamic pushes the upper mids. Ribbon is dark and has the most bass close up. Condenser is the most even one.

| To get | Mic | Position | Distance |
|---|---|---|---|
| Hard rock rhythm | Dynamic | 30 % | 2.5 cm |
| Lead | Ribbon | 20 % | 5 cm |
| High gain with less fizz | Dynamic | 50 % | 2.5 cm |

## 1. Exact model

| | |
|---|---|
| Speaker | Celestion G12EVH, 12 inches, 20 W [1] |
| Cabinet | EVH 5150III 4x12, closed, by its recordings [2]. The sizes are those of a closed 4x12 in general |
| Load for the amp | 16 Ω |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Response on the axis | Curve. We keep 41 points of it, which stay within 0.8 dB of what we read off | [1] |
| Resonance | 75 Hz | [1] |
| Sensitivity | 96 dB | [1] |

## 3. Values in our model

| Constant | Value | Origin |
|---|---|---|
| Curve | `g12evh` in `core/CabRegistry.cpp` | manual [1] |
| Cone | 13 cm radius | derived from 12 inches |
| Only the inner part moves above | 1800 Hz | ours |
| Bass of the published curve | falls like a closed box at 90 Hz, Q 0.7 | derived from the curve |
| Bass in our box | 110 Hz, Q 0.95 | ours |
| Distance to the other speakers | 33 cm | ours, usual for a 4x12 |
| Coil | 12.13 Ω, 0.4 mH, and 0.9 mH with 20 Ω across | resistance: manual [1]. The rest: ours, typical |
| Resonance that the amp feels | 110 Hz, 85 Ω, Q 6 | ours, typical |
| Correction | `evh_4x12` in `core/CabRecordings.h`, from 56 recordings of all four speakers, Shure SM57 at the grille, position 20 to 49 % | recording [2] |

## 4. Checks

`tests/AmpTests.cpp`, group "Cabinet".

| Check | Limit | Measured |
|---|---|---|
| One speaker without a box, 1 m away, against the published curve, 200 to 4000 Hz | 1 dB | 0.07 dB |
| Against the mean of the recordings, thirds of an octave, 80 Hz to 10 kHz | 1 dB | 0.92 dB at most |
| Delay | none | the first sample already sounds |
| Loudness at every position and with every microphone | 0.5 dB | passes |
| Darker towards the edge, more bass close up | | passes |

## 5. Caveats

- The correction makes the tone follow one real cabinet. Against recordings it had not seen, it is 1.7 dB off, and 4.2 dB without the correction, and two speakers of that cabinet differ by 2.0 dB. Nobody has judged it by ear yet.
- Below 20 % and above 49 %, the position changes the tone as calculated, not as recorded.
- All recordings were made with a Shure SM57. Ribbon and Condenser use the same correction, so they are less certain than Dynamic.
- Small resonances of the real box are in it as far as they change the tone. How long they ring is not.
- No reflections from a room or the floor.

## 6. Sources

1. Celestion, guitar speaker brochure 2024, pages 32 and 33: https://celestion.com/wp-content/uploads/2024/01/Guitar_Brochure_2024.pdf
2. OutmodedElectronics, on tone3000.com, used with permission: "Celestion G12-EVH, EVH 5150III 4x12", https://www.tone3000.com/tones/celestion-g12-evh-evh-5150iii-4x12-40738
