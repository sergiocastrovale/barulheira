# 2x12 Open Oxford

Combo cabinet, open at the back, with two 12-inch Oxford 12T6-10, as in a Twin Reverb from 1971. Origins are explained in the [index](../README.md), the calculation in the [index of the cabinets](README.md).

## How to use it

The sound of a large American combo from the 1970s: clean and wide, with light bass and full low mids.

- **Goes with:** [Fenda Dupla](../amps/fenda_dupla.md), which picks it by itself. Every other amp can use it too.
- **Position:** the most important knob. 0 % is the middle of the cone, bright and sharp. Towards 100 % it gets darker and softer.
- **Distance:** close up there is more bass. Further away, the sound from the open back arrives as well and takes some of the bass away.
- **Microphone:** Dynamic pushes the upper mids. Ribbon is dark and has the most bass close up. Condenser is the most even one.

| To get | Mic | Position | Distance |
|---|---|---|---|
| Vintage clean | Condenser | 30 % | 2.5 cm |
| Round and soft | Ribbon | 30 % | 2.5 cm |
| Rhythm that cuts through | Dynamic | 28 % | 2.5 cm |

## 1. Exact model

| | |
|---|---|
| Speaker | Oxford 12T6-10, 12 inches [1] |
| Cabinet | Fender Twin Reverb combo from 1971, by its recordings [1] |
| Load for the amp | 8 Ω. The original has both speakers in parallel, 4 Ω. Our amps always use the winding that suits the cabinet, so it makes no difference |

## 2. Published specs

We found no published curve of this speaker. Our model starts from the curve of a Jensen C12N [2], and everything that makes this speaker different comes from the recordings.

## 3. Values in our model

| Constant | Value | Origin |
|---|---|---|
| Starting point | Curve of a Jensen C12N, `jensenC12N` in `core/CabRegistry.cpp`, 45 points that stay within 0.8 dB of what we read off | manual [2]. The choice: ours, another 12-inch speaker for open combos |
| Cone | 12.5 cm radius | derived from 12 inches |
| Only the inner part moves above | 1800 Hz | ours |
| Bass of the published curve, and in our box | falls like a speaker without a box at 112 Hz, Q 0.92 | manual [2]. A box without a back hardly changes it |
| Distance to the other speaker | 33 cm | ours, usual for a 2x12 |
| Middle of the cone to the edge of the box | 28 cm | ours, from the usual size of such a combo |
| Way of the sound from the back to that edge | 60 cm | ours, the same |
| Correction, Dynamic | `oxford_2x12` in `core/CabRecordings.h`, from 8 recordings of both speakers, Shure SM57, position 0 to 100 % | recording [1] |
| Correction, Ribbon | the same, 8 recordings, Royer R121 | recording [1] |
| Correction, Condenser | the same, 8 recordings, AKG C414 | recording [1] |
| Positions of the recordings | middle of the cap 0 %, edge of the cap 28 %, halfway to the edge 64 %, edge of the cone 100 % | the names: recording [1]. The numbers: ours, from the usual size of a cap |
| Distance of the recordings | 2.5 cm | ours: they are only called close |
| Coil | 6.95 Ω, 0.465 mH, and 1.08 mH with 8.2 Ω across, those of the C12N | derived from the data sheet [2]. The choice: ours, no values of the Oxford found |
| Resonance that the amp feels | 107.6 Hz, 36.2 Ω, Q 5.4, that of the C12N | the same |

## 4. Checks

`tests/AmpTests.cpp`, group "Cabinet".

| Check | Limit | Measured |
|---|---|---|
| Against the mean of the recordings, thirds of an octave, 80 Hz to 10 kHz | 1 dB | 0.30 dB at most |
| Delay | none | the first sample already sounds |
| Loudness at every position and with every microphone | 0.5 dB | passes |
| Darker towards the edge, more bass close up | | passes |

## 5. Caveats

- The correction makes the tone follow one real cabinet. Without one of its speakers, it is 2.1 to 2.6 dB off the recordings of that speaker. The two speakers differ by 2.0 to 2.5 dB. Nobody has judged it by ear yet.
- The amp feels a Jensen C12N, not an Oxford.
- How the tone changes with distance is a formula with typical sizes, not a measurement.
- Small resonances of the real box are in it as far as they change the tone. How long they ring is not.
- No reflections from a room or the floor.

## 6. Sources

1. Dahman Music, "1971 Fender Twin Reverb, Oxford 12T6-10", used with permission: https://www.tone3000.com/tones/1971-fender-twin-reverb-oxford-12t6-10-6046
2. Jensen, C12N data sheet: https://media.tubetown.net/info/datenblaetter/jensen/c12n.pdf
