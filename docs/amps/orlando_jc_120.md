# Orlando JC-120

<img src="images/orlando_jc_120.webp" alt="Orlando JC-120" width="720">

Guitar amp after the Roland JC-120 Jazz Chorus, two times 60 watts. Origins are explained in the [index](../README.md).

## How to use it

The clean amp with no tubes. It stays clean at every volume, and its chorus comes from two speakers that play different things.

- **Place:** after overdrives and fuzz, before delay and reverb. Distortion pedals sound sharp and clear through it.
- **Jacks:** click one to move the cable there. Channel-1 is the Normal channel, Channel-2 the Effect channel with distortion, reverb, chorus and vibrato.
- **Effect:** Chorus and Vibrato both play the plain guitar left and a wavering copy right. Chorus moves at its own slow pace, Vibrato follows Speed and Depth. Off plays both sides alike.
- **Speed, Depth:** for Vibrato only.
- **Distortion:** at 0 it is out of the way. It is buzzy, as in the original.
- **Reverb:** springs, 10 to 30 %.
- **Bright:** more treble while Volume is low. **Low jacks:** 10 dB less, for loud pickups.
- **Stereo:** alone it needs a stereo track, and then a mono guitar comes out wide. In mono, or together with a second amp, its two speakers are mixed into one side.

| To get | Channel | Volume | Tone | Effect, Reverb | Factory preset |
|---|---|---|---|---|---|
| Clean chorus | Effect, Bright | 42 % | Treble, Middle, Bass 50 % | Chorus, 25 % | Black Ice |
| High gain left, ice right | Effect | 42 % | all 50 % | Chorus, 25 % | Fire And Ice, with [Solnado 100](solnado_100.md) |
| Plain clean for pedals | Normal | 40 % | Treble 45, Middle 60, Bass 45 % | Off | |
| Seasick | Effect | 45 % | all 50 % | Vibrato, Speed 40, Depth 60 % | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Roland, JC-120 Jazz Chorus, as built in 1982. Roland makes it since 1975 [4]. The effects loop came later |
| Circuit we follow | Roland service notes, fifth edition, 1982 [1] |
| Parts that make the sound | Field effect transistors 2SK117 and 2SK246, operational amplifiers 4558, a delay chip MN3007, transistor power amps |
| Looks | Drawn after photos of the JC-120 of today [5] |
| Cabinet it is meant for | Its own, open at the back, with two 12-inch speakers. [2x12 Open JC-120](../cabs/jc120_2x12.md) here |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 21.5 V into 8 Ω, about 60 W, for each speaker | manual [1] |
| Supplies | 37 V for the power amps, 30, 26, 15 and 12.5 V | schematic [1] |
| Chorus | One round takes 1.2 s, the clock of the delay chip moves between 2.5 and 12 µs | manual [1] |
| Voltages at rest | Q2 source 13.2 V, Q3 drain 10.4 V, Q15 collector 6.27 V | schematic [1] |

## 3. Circuit

All values: schematic [1]. Both channels use the same part names in the drawing.

### Normal channel

| Part | Value | Function | In our model |
|---|---|---|---|
| R1, R2, C1 | 33 kΩ, 68 kΩ, 100 pF | High and Low input | yes |
| C3, R6, R5, R7, R3 | 82 nF, 1 kΩ, 1 MΩ, 220 kΩ, 6.8 kΩ | To the first transistor | yes |
| Q1, R9, R4, C4 | 2SK117, 12 kΩ, 1 kΩ, 47 pF | First transistor | yes |
| C5, R36, C20, C26, R43 | 150 pF, 100 kΩ, 82 nF, 82 nF or 47 nF, 1 kΩ | Tone controls | yes |
| Treble, Bass, Middle | 250 kΩ, 250 kΩ, 10 kΩ | Pots | yes |
| Volume, C6, R10 | 1 MΩ, 330 pF | Volume and Bright | yes |
| Q2, R8, R17, C10, R18 | 2SK117, 33 kΩ, 2.2 kΩ, 10 µF, 120 Ω | Second transistor | yes |

### Effect channel

| Part | Value | Function | In our model |
|---|---|---|---|
| Q1, tone controls | as above, C26 with 47 nF | First transistor | yes |
| Q2 | 2SK117 | Follower | yes, as a gain of 0.976 |
| Q3, R23, R24, C43, R29, VR5, C11 | 2SK117, 15 kΩ, 4.7 kΩ, 1 µF, 330 Ω, 10 kΩ, 100 pF | Distortion | yes |
| Two silicon diodes | behind C10, 82 nF | Clip what Q3 gives | yes |
| Q4 | 2SK246 | Lets Distortion in as soon as its knob leaves 0 | yes, 300 Ω |
| C12, R28, R27, R16, Volume, C5 | 82 nF, 10 kΩ twice, 100 kΩ, 1 MΩ, 220 pF | Volume and Bright | yes |
| Q5, R80, R35 | 2SK117, 12 kΩ, 1 kΩ | Second transistor | yes |
| Q15, Q16, R90, R93, R94 | 33 kΩ, 100 kΩ, 8.2 kΩ | A field effect and a bipolar transistor. They lift the signal for the speakers | yes |

### Reverb and chorus

| Part | Value | Function | In our model |
|---|---|---|---|
| IC, R60, R64, R44, R37 | 4558 and two transistors, 47 kΩ, 680 Ω twice, 0.5 Ω | Pushes a current through the springs | yes |
| Springs | type not named | | as in Fender's amps, see Caveats |
| IC, R68, R72, VR6 | 4558, 56 kΩ, 1 kΩ, 10 kΩ | Behind the springs, Reverb | yes |
| R115, C61, R120, C62, R125, C64 | 5.6 kΩ, 2.2 nF, 56 kΩ, 220 pF, 56 kΩ, 100 pF | Filter in front of the delay chip | yes |
| MN3007 | 1024 steps in 512 pairs | Delay | yes |
| R137, R136, R135, C75, C69, C70 | 8.2 kΩ each, 3.3 nF, 8.2 nF, 470 pF | Filter behind it | yes |
| R111, R112, R113, C58 | 47 kΩ, 22 kΩ, 8.2 kΩ, 4.7 nF | Second filter | yes |
| Oscillator, R140, R148, R149, R150, R153, VR7 | 10, 3.9, 220, 27, 39 kΩ, 100 kΩ | Slow wave for the clock. VR7 is the Speed knob | yes, with 76 kΩ for VR7. See Caveats |
| Q9, Q10 | 2SK246 | Choose direct or delayed sound for the right speaker | yes, 300 Ω |

### Power amps

| Part | Value | Function | In our model |
|---|---|---|---|
| R11, R38, R58, R70, R61, R59, R66 | 47 kΩ and 100 kΩ | Mix of channels, reverb and delay for each speaker | yes |
| Q6, Q11 and what follows | gain 28 through 27 kΩ and 1 kΩ | Two power amps | yes, clean up to the edge of the supply |
| Limit | 34.6 V at the output | Where the supply ends | derived |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Volume (both) | 1 MΩ linear | 40 % | divider | schematic |
| Treble (both) | 250 kΩ linear | 50 % | divider | schematic |
| Middle (both) | 10 kΩ linear | 50 % | resistance | schematic |
| Bass (both) | 250 kΩ | 50 % | 15 % at half | schematic; the taper is ours |
| Distortion | 10 kΩ | 0 % | gain of Q3, 15 % at half | schematic; the taper is ours |
| Reverb | 10 kΩ linear | 20 % | divider | schematic |
| Speed | 100 kΩ, 76 kΩ in our model | 40 % | one round in 387 to 94 ms, 15 % at half | schematic; the taper is ours |
| Depth | 100 kΩ linear | 50 % | how far the clock moves | schematic |
| Channel | the jack you use | Effect | | schematic |
| Effect | Vibrato, Off, Chorus | Chorus | | schematic |
| Bright (both) | switches | off | | schematic |
| Input | High or Low | High | Low is a third | schematic |
| Power | switch with a red light | on | takes the amp and its cabinet out | ours |

Defaults are ours.

The front follows photos of the JC-120 of today [5]: a slate panel with a frame for each channel, a brown field for the chorus, black knobs with a silver middle, silver trims, black cloth with fine white lines, rivets. Its name is our own, in a free font. We only show the upper part, as a head. The panel is higher than on the real amp, but it has twelve knobs and four jacks in one row, so the knobs are a little smaller than on our other amps.

Level in dB for very quiet notes, through the usual cabinet with its microphone as preset. Every other knob at 50 %, Distortion and Reverb at 0 %, Effect off.

Effect channel:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | -16.4 | 0.0 | 1.7 | -5.7 | -6.1 | -0.4 | 3.3 | -13.2 |
| Bass 0 / 100 % | -28.6 / -10.2 | -10.9 / 3.1 | -5.8 / 2.0 | -6.6 / -7.3 | -4.1 / -6.6 | 0.3 / -0.5 | 3.5 / 3.3 | -13.1 / -13.2 |
| Middle 0 / 100 % | -17.7 / -15.3 | -1.4 / 1.2 | -0.2 / 3.4 | -11.2 / -2.4 | -10.3 / -3.0 | -1.7 / 0.8 | 2.5 / 4.0 | -13.8 / -12.6 |
| Treble 0 / 100 % | -14.8 / -17.7 | 1.8 / -1.5 | 4.0 / -0.2 | -2.4 / -6.8 | -6.6 / -2.4 | -8.8 / 3.9 | -10.3 / 8.0 | -29.1 / -7.8 |
| Bright | -16.4 | -0.0 | 1.5 | -6.1 | -6.4 | 0.4 | 5.9 | -9.3 |
| Low input | -26.1 | -9.7 | -8.0 | -15.4 | -15.8 | -10.1 | -6.4 | -22.9 |
| Distortion 50 % | -13.8 | 6.7 | 10.3 | 3.6 | 3.5 | 9.0 | 12.2 | -5.7 |
| Volume 100 % | -9.0 | 7.3 | 8.9 | 1.1 | 0.2 | 5.5 | 9.1 | -7.2 |

Normal channel:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | -17.3 | 0.7 | 2.7 | -4.4 | -4.1 | 0.3 | 1.5 | -17.9 |
| Bass 0 / 100 % | -29.2 / -11.5 | -9.6 / 3.2 | -3.8 / 2.6 | -4.4 / -5.9 | -2.3 / -4.5 | 0.9 / 0.3 | 1.7 / 1.5 | -17.9 / -17.9 |
| Middle 0 / 100 % | -18.7 / -16.1 | -0.8 / 2.0 | 0.4 / 4.7 | -11.4 / -0.6 | -7.8 / -1.2 | -0.9 / 1.5 | 0.7 / 2.2 | -18.6 / -17.4 |
| Treble 0 / 100 % | -16.1 / -18.3 | 2.1 / -0.5 | 4.7 / 1.0 | -1.5 / -4.6 | -5.6 / -0.3 | -8.3 / 4.4 | -11.6 / 5.7 | -33.2 / -13.0 |
| Bright | -17.3 | 0.6 | 2.5 | -4.9 | -4.4 | 1.3 | 4.8 | -11.7 |

A note of 0.2 V at the default settings peaks at -17.6 dBFS.

Chorus, measured in the model:

| Item | Value |
|---|---|
| Delay | 1.23 to 6.16 ms |
| One round | 1.22 s |
| Pitch | up to 27.5 cents up and down |
| Delayed sound against the direct one | -1.7 dB at 100 Hz, +0.4 at 1 kHz, +3.2 at 3 kHz, -2.7 at 10 kHz |
| Vibrato, one round | 387 ms at Speed 0, 241 ms at 50 %, 94 ms at 100 % |

## 5. How our code models it

| File | Role |
|---|---|
| `amps/orlando_jc_120/OrlandoJC120Circuit.*` | The circuit |
| `amps/orlando_jc_120/OrlandoJC120.cpp` | Knobs, layout |
| `render/amps/orlando_jc_120.json`, `render/parts.py` | The front |
| `core/dsp/BucketBrigade.h` | The delay chip, as in [Saudade](../pedals/saudade.md) |
| `core/dsp/Springs.*` | The springs, see the [index](README.md) |
| `core/dsp/Section.h` | Field effect transistor with all of its regions, limits of the operational amplifiers |

- The amp is cut only where nothing flows back, so no prediction is needed, unlike in the tube amps.
- The oscillator of the chorus is calculated from its parts: it charges, falls and starts again as in the drawing. It stops when nobody plays, as the original does.
- The 12.6 V supply that Q5, Q15 and Q16 share is part of the model, because they hear each other through it.
- 192 kHz inside, at 48 kHz. The springs run at a quarter of that.
- `AmpRig` tells the amp whether it has both sides to itself. If not, both speakers are averaged.

| Constant | Value | Origin |
|---|---|---|
| 2SK117 | 13.7 mA/V², threshold -0.547 V | others [2]. Fits the 15 mS of the data sheet |
| Its capacitances | 3 and 10 pF | manual, typical |
| 2SK246, switched on | 300 Ω | ours, an estimate |
| Highest output voltage | 34.6 V peak | derived from the supplies |
| MN3007 | gain 1.35, bends towards 4 V, leaves 5 % of its charge behind | ours. With this gain the voltages of the service notes come out |
| Clock | 7.86 µs times the logarithm of the voltage from the oscillator | derived from the drawing, fits the 2.5 to 12 µs of the service notes |
| VR7 | 76 kΩ instead of 100 kΩ | derived: gives the 1.2 s of the service notes |

At rest the source of Q2 has 13.0 V and the collector of Q15 6.2 V, against 13.2 and 6.27 V in the service notes.

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "OrlandoJC120", "OrlandoJC120 circuit", "OrlandoJC120 cost" and "Two speakers". References from `tests/spice/orlando_jc_120.py`, where ngspice solves the way to the left speaker at once, plucked notes, without reverb.

| Case | Settings | Difference to SPICE | Below 6 kHz |
|---|---|---|---|
| normal | Normal channel, Bright: Volume 40, Treble 60 | -44.7 dB | -45 dB |
| effect | Effect channel, Bright: Volume 40, Treble 70, Middle 70, Bass 40 | -40.0 dB | -40 dB |
| distortion | Effect channel: Volume 30, Distortion 70 | -36.1 dB | -36 dB |
| full | Normal channel: Volume 100, Treble 70, Middle 80, Bass 60 | -28.6 dB | -29 dB |

Knobs that are not named are at 50 %.

| Check | Limit | Measured |
|---|---|---|
| Power at 1 kHz, below 12 % distortion, for each speaker | 54 to 90 W | 88 W |
| Unwanted sound, Distortion 50 %, Volume 60 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz, without a cabinet | -77 / -58 / -49 dB | -81 / -63 / -53 dB |
| Chorus | 1.3 ± 0.2 to 6.1 ± 0.3 ms, one round in 1.2 ± 0.1 s, rests in silence | passes |
| Sides | left and right differ with Chorus on, and are the same with a second amp or in mono | passes |
| Loud notes with Chorus on | both speakers within 4 dB of each other at -20, -6 and 0 dB, 110 Hz and 1 kHz | passes |
| Added latency at 48 kHz | below 0.5 ms | 4 samples, 0.08 ms |
| CPU, stereo at 48 kHz, without a cabinet | 25 % of one core | 8 % on Linux, 10 % on Windows, both with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation, every knob does what its name says | passes |

## 7. Caveats

- Nobody has compared it with a real one, and nobody has judged it by ear yet.
- **Speakers:** Roland's own speaker has no published curve. The tone of ours follows six recordings of a real JC-120. What the amp feels is a Jensen C12N, also 12 inches.
- **Springs:** the service notes do not name them. We use the ones of the Fender amps, so tone and length of the reverb are an estimate. The original may be shorter and brighter.
- **Speed of the chorus:** with all parts as printed, one round would take longer than the 1.2 s of the service notes. We made VR7 smaller to match the time.
- **Noise:** the delay chip of a real one hisses. We leave that out.
- In a room, the chorus is mixed by the air between two speakers. In headphones left and right stay apart, which sounds wider than the amp does.
- The later JC-120 with a loop, and the 22 and 40 models, have other circuits.

## 8. Sources

1. Roland, Service Notes JC-120 and JC-160, fifth edition, 1982: https://music-electronics-forum.com/filedata/fetch?id=834969, the page with the circuit: https://music-electronics-forum.com/filedata/fetch?id=819115
2. SPICE model of the 2SK117 in a thread at diyAudio: https://www.diyaudio.com/community/goto/post?id=3089980
3. Springs: see the [index](README.md)
4. Wikipedia, Roland Jazz Chorus: https://en.wikipedia.org/wiki/Roland_Jazz_Chorus
5. Roland, the JC-120 of today, with photos: https://www.roland.com/global/products/jc-120/
