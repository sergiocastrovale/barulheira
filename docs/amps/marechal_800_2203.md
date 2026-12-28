# Marechal 800-2203

<img src="images/marechal_800_2203.webp" alt="Marechal 800-2203" width="720">

Guitar amp after the Marshall JCM800 2203, 100 watts. Origins are explained in the [index](../README.md).

## How to use it

One channel, from clean with the volume of the guitar turned down to the hard rock sound of the 1980s. Its distortion comes from the preamp and from the power tubes, and the two sound different.

- **Place:** after overdrives and fuzz, before delay and reverb. All amps and cabinets are one block in the row.
- **Pre-Amp:** how hard the preamp tubes are driven. This is the main gain knob.
- **Master:** how hard the power tubes are driven. Above about 50 % they compress, and the sound gets thicker rather than louder.
- **Presence:** treble of the power amp. It works around the feedback, so it does less when the power tubes are driven hard.
- **High and Low jack:** click the free one to move the cable there. Low leaves out the first tube. Much less gain, for a clean sound or for a strong pedal in front.
- **Level** (below the amp): loudness only. The sound stays the same.

| To get | Pre-Amp | Master | Bass / Middle / Treble | Presence | Factory preset |
|---|---|---|---|---|---|
| Crunch | 45 % | 45 % | 50 / 65 / 60 % | 40 % | Thunder Crunch |
| Hard rock of 1980, no treble from the power amp | 60 % | 50 % | 50 / 60 / 50 % | 0 % | Heavens Chimes |
| Tight lead, with Crista in front at low gain and high level | 65 % | 40 % | 40 / 60 / 60 % | 40 % | Crest Into Thunder |
| Wide rhythm, one amp per side | 60 and 70 % | 40 % | 50 / 60 and 45 / 60 % | 40 % | Two Storms |
| Clean | 20 % | 50 % | 50 / 50 / 60 % | 50 % | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Marshall, JCM800 "Master Model 100 W Mk 2 Lead", type 2203, as built in 1988 |
| Circuit we follow | Factory drawings "2203 STD Preamp", issue 4, 19 May 1988, and "2203 STD Output Stage & PSU", issue 6, 7 December 1988 [1] |
| Tubes | Three ECC83 in the preamp and phase inverter, four EL34 |
| Looks | Drawn after a photo of the JCM800 2203 that Marshall sells today, the "Vintage Reissue" [11] [12]. The signature on its panel is left out |
| Cabinet it is meant for | 16 ohms, [4x12 Vintage 30](../cabs/v30_4x12.md) here |

Marshall built this amp from 1981 to 1990 and sells it again since 2002 [10]. **Ours is one of 1988.** We compared its drawings with those of April 1981:

| Part | Here, 1988 [1] | 1981 [13] |
|---|---|---|
| Supply of the phase inverter and the preamp | 10 kΩ, then 10 kΩ. In our model that gives 388 V for V3 and V2, 376 V for V1 | 20 kΩ, 10 kΩ, 10 kΩ: 330 V for V3, 290 V for V2, 280 V for V1 |
| Filter capacitors, anodes to V1 | 100, 100, 50 and 50 µF | 50, 50, 100, 50 and 50 µF |
| V1a, from anode to cathode | 100 pF | none |
| Power tubes | EL34 | EL34 or KT77. 6550 in amps for the United States |

Everything else that we can read has the same value on both. Of the pots for Treble and Middle we cannot read all digits in 1981. V1 and V2 get about 85 V more here than in an early one, so they clip a little later.

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 100 W | name of the drawing [1] |
| Power, measured by Marshall | 115 W at clipping with 4 % distortion, 170 W with 10 % | specifications of 1981 [14] |
| Range of the knobs | Treble 35 dB at 10 kHz, Middle 9.5 dB at 600 Hz, Bass 15 dB at 50 Hz, Presence 6 dB at 3 kHz | specifications of 1981 [14] |
| Feedback | From the 4 ohm winding, through R22, 100 kΩ | [1] |
| Low input | Bypasses V1a | [1] |
| Voltage at the anodes of the power tubes | 468 V, and 470 V at the first capacitor. Owners measured 454 to 485 V | drawing of 1981 [13], others [5] to [8] |
| Bias | -42 V for EL34 | drawing of 1981 [13] |
| Idle current | Not on the drawing. 35 to 40 mA per tube is usual | others [5] to [8] |

## 3. Circuit

All values: schematic [1], unless noted.

### Preamp

| Part | Value | Function | In our model |
|---|---|---|---|
| R3 | 68 kΩ | In front of the first grid | yes |
| V1a, R4, R1, C1, C2 | ECC83, 100 kΩ, 2.7 kΩ, 0.68 µF, 100 pF | First tube. Less gain for bass | yes |
| C3, R5, C4 | 22 nF, 470 kΩ, 470 pF | Into the knob. Treble passes R5 | yes |
| VR1, C5 | 1 MΩ audio, 1 nF | Pre-Amp. Low settings are brighter | yes |
| V1b, R7, R6 | ECC83, 100 kΩ, 10 kΩ | Cold tube: cuts one half of the wave early | yes |
| C7, R10, C8, R11 | 22 nF, 470 kΩ, 470 pF, 470 kΩ | Halves the level, except for treble | yes |
| V2a, R12, R9 | ECC83, 100 kΩ, 820 Ω | Third gain stage | yes |
| V2b, R13 | ECC83, 100 kΩ | Follower, drives the tone controls | yes |
| C10, VR3, R15, C11, C12, VR5, VR4 | 470 pF, 220 kΩ linear, 33 kΩ, 22 nF, 22 nF, 1 MΩ audio, 22 kΩ linear | Treble, Bass, Middle | yes |
| VR2, C9 | 1 MΩ audio, 22 nF | Master | yes |

### Power amp

| Part | Value | Function | In our model |
|---|---|---|---|
| V3, R18, R21 | ECC83, 82 kΩ, 100 kΩ | Phase inverter | yes |
| R16, R20, R17, R19, C15 | 470 Ω, 10 kΩ, 1 MΩ, 1 MΩ, 0.1 µF | Its bias | yes |
| R22, R23, C17, VR6 | 100 kΩ, 4.7 kΩ, 0.1 µF, 22 kΩ linear | Feedback and Presence | yes |
| C14, C16, C18 | 22 nF, 22 nF, 47 pF | To the power tubes | yes |
| R24, R25, R31 to R34 | 220 kΩ, 5.6 kΩ each | Grids of the power tubes | yes |
| V4 to V7, R35 to R38 | EL34, 1 kΩ each | Power tubes and their screens | yes, two and two as one |
| Output transformer | not specified | | from a data sheet, see below |

### Supply

| Part | Value | Function | In our model |
|---|---|---|---|
| C23, T3, C22 | 100 µF, choke, 100 µF | Anodes, then screens | yes, choke 5 H and 115 Ω |
| R29, C21, R8, C21 | 10 kΩ, 50 µF, 10 kΩ, 50 µF | V2 and V3, then V1 | yes |
| Mains transformer, diodes | | Voltage falls while the amp plays loud | as 110 Ω in front of C23 |
| Hum of the mains | | | no |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Presence | 22 kΩ linear | 40 % | resistance in series with C17 | schematic |
| Bass | 1 MΩ audio | 50 % | 15 % of the resistance at half | schematic; the taper is ours |
| Middle | 22 kΩ linear | 60 % | divider | schematic |
| Treble | 220 kΩ linear | 60 % | divider | schematic |
| Master | 1 MΩ audio | 40 % | 15 % at half | schematic; the taper is ours |
| Pre-Amp | 1 MΩ audio | 55 % | 15 % at half | schematic; the taper is ours |
| Low Input | two jacks | High | switch | schematic |
| Power | rocker switch, lit when on | on | takes the amp and its cabinet out | ours |

Defaults are ours.

The front follows a photo of today's reissue [11] [12]: order of the knobs from Presence to Pre-Amp, knobs with gold caps, white piping, scales from 0 to 10. Its name is our own, in a free font. The panel is higher than on the real amp, so that the knobs are large enough for a mouse. The Standby switch is only painted.

Level in dB for very quiet notes, through the 4x12 with its microphone as preset. Every other knob at 50 %, Presence at 0 %:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | -18.7 | 6.5 | 10.5 | 7.2 | 9.6 | 18.1 | 24.6 | 9.8 |
| Bass 0 / 100 % | -28.6 / -16.1 | -0.9 / 7.6 | 5.8 / 10.7 | 6.3 / 6.7 | 10.9 / 9.2 | 18.8 / 18.1 | 24.8 / 24.6 | 9.9 / 9.8 |
| Middle 0 / 100 % | -19.0 / -18.4 | 6.3 / 6.7 | 10.4 / 10.9 | 5.9 / 8.7 | 3.2 / 12.1 | 13.9 / 19.9 | 22.0 / 25.9 | 7.5 / 10.9 |
| Treble 0 / 100 % | -17.9 / -19.3 | 7.3 / 5.7 | 11.6 / 9.6 | 8.7 / 6.0 | 9.9 / 10.7 | 14.7 / 21.4 | 18.9 / 28.6 | 3.4 / 14.1 |
| Presence 100 % | -18.9 | 5.5 | 10.9 | 8.8 | 12.7 | 23.0 | 32.2 | 19.5 |
| Pre-Amp 100 % | -2.3 | 22.3 | 25.0 | 19.7 | 19.8 | 25.4 | 28.9 | 12.4 |
| Low input | -46.7 | -23.6 | -22.1 | -27.6 | -26.0 | -17.5 | -10.3 | -24.1 |

Normal playing comes out with peaks near -16.5 dBFS at every setting that distorts.

## 5. How our code models it

| File | Role |
|---|---|
| `amps/marechal_800_2203/Marechal2203Circuit.*` | The circuit |
| `amps/marechal_800_2203/Marechal2203.cpp` | Knobs, layout |
| `render/amps/marechal_800_2203.json` | The front |
| `core/dsp/Tube.h` | Triode and power tube |
| `core/dsp/PowerAmp.h` | Output transformer, speaker, supply |
| `core/dsp/Section.h` | Solves the circuit |

- One big matrix would be too slow, so the amp is cut in four: V1, V2 with the tone controls, V3, and the power tubes with transformer and speaker. Every part includes the grid of the next tube, because a grid that is driven above its cathode takes current and moves the bias.
- What the next tube does to that grid is mostly predicted, and only the rest arrives one step late. The same goes for the feedback from the speaker: `v3` and `fromSpeaker` say how much is predicted. Version 1.0 predicted none of the feedback. With Master between about 70 and 90 %, where the grid of V3 is held most loosely, the amp then crackled in silence at -55 dB. One step is 5.2 µs.
- The speaker is part of the last matrix. Its resonance and its coil push back into the power tubes.
- 192 kHz inside, at 48 kHz. The output is scaled so that 904 V at the speaker are 0 dBFS. With a cabinet, a cranked amp is then about as loud as a pedal.

| Constant | Value | Origin |
|---|---|---|
| ECC83 | Model and constants of Dempwolf and Zölzer, "RSD-1" | others [2] [3] |
| EL34 | Fitted to the curves of Philips | derived from the data sheet [4]; errors of a few percent |
| Grid current of the EL34 | 0.6 mA/V^1.5 | ours. The data sheet does not have it |
| Output transformer | 1700 Ω, 8.85 H, leakage 7.97 mH, wire 31.9 Ω and 0.320 Ω | manual: Hammond 1750U, sold as a replacement [9]. The original may differ |
| Its capacitance | 2 nF | ours, an estimate |
| Idle voltage at the anodes | 470 V | drawing of 1981 [13] |
| Bias | -40.4 V, which gives 35.3 mA per tube | ours, for a usual current. Every amp has a trimmer for it |
| Mains transformer and diodes | 110 Ω | ours, an estimate |
| Choke | 5 H, 115 Ω | manual: Hammond 194F, a usual replacement |
| Capacitance from grid to plate | 2.3 pF: 1.6 pF in the tube, the rest wiring | manual; the wiring is ours |

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "Marechal2203", "Marechal2203 circuit" and "Marechal2203 cost". References from `tests/spice/marechal_800_2203.py`, where ngspice solves the whole amp at once, with real windings, plucked notes.

| Case | Note, peak voltage | Pre-Amp / Master / Bass / Middle / Treble / Presence | Difference to SPICE | Test limit |
|---|---|---|---|---|
| clean | 196 Hz, 30 mV | 25 / 50 / 50 / 50 / 50 / 50 | -52.6 dB | -50 |
| crunch | 110 Hz, 0.2 V | 50 / 40 / 50 / 60 / 60 / 40 | -49.4 dB | -47.5 |
| quiet | 440 Hz, 2 mV | 40 / 30 / 30 / 0 / 100 / 0 | -33.6 dB | -32 |
| lead | 329.6 Hz, 0.2 V | 90 / 70 / 70 / 80 / 70 / 70 | -24.8 dB | -23 |
| full | 82.4 Hz, 0.6 V | 100 / 100 / 100 / 100 / 100 / 100 | -27.9 dB | -26 |

The pedals come much closer to SPICE. The rest here is the price of cutting the amp in four.

| Check | Limit | Measured |
|---|---|---|
| Power into a 16 Ω resistor at 1 kHz, below 12 % distortion | 90 to 150 W | 135 W |
| Power at most | below 220 W | 188 W |
| At rest | 465 to 475 V, 32 to 38 mA per tube | passes |
| Voltages that Marshall printed in 1981 [13], against our SPICE model with the supply of that year | | all 15 that a meter can read right are within 7 % |
| ECC83 and EL34 at the typical values of their data sheets | see the test | passes |
| Unwanted sound, Pre-Amp 85 %, Master 40 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz | -60 / -36 / -32 dB | -66 / -39 / -35 dB |
| Every knob does what its name says | 2 dB | passes |
| Added latency at 48 kHz | below 0.5 ms | 4 samples, 0.08 ms |
| CPU, stereo at 48 kHz, one amp with its cabinet | 25 % of one core | 10 % on Linux, 11 % on Windows, both with AVX2 |
| Silence after a loud note, 24 random settings, every cabinet | below -90 dB | passes |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- Nobody has compared it with a real 2203, and nobody has judged it by ear yet.
- High notes at full gain contain sound that is not harmonic, a side effect of calculating in steps: around -20 dB with every knob at 100 %. Twice the internal rate would lower it by 10 to 14 dB and cost nearly twice the time.
- 135 W before 12 % distortion is more than the name says. Marshall itself measured 115 W with 4 % and 170 W with 10 % [14], so ours is a little weaker than that when it is pushed.
- Switching the Input thumps a little, at -45 dB. The grid of the next tube rests at another voltage then, so a real amp does the same.
- Tubes, transformers and pots differ from amp to amp. This is a late 2203. The table in section 1 tells what was different in 1981.
- The amp does not know the volume in a room. A real one sounds different at stage level, because ears and guitar strings react to it.

## 8. Sources

1. Marshall, factory drawings of the 2203: https://schematicheaven.net/marshallamps/jcm800_lead_mstvol_100w_2203.pdf
2. Kristjan Dempwolf and Udo Zölzer, "A physically-motivated triode model for circuit simulations", DAFx-11: https://www.dafx.de/paper-archive/2011/Papers/76_e.pdf
3. The same constants in a paper from CCRMA, table 1: https://ccrma.stanford.edu/~jingjiez/publications/Real-Time%20Wave%20Digital%20Simulation%20of%20Cascaded%20Vacuum%20Tube%20Amplifiers%20using%20Modified%20Blockwise%20Method.pdf
4. Philips, EL34 data sheet, January 1969: https://frank.pocnet.net/sheets/010/e/EL34.pdf
5. EL34 World forum, measured voltages: https://el34world.com
6. Marshall Forum, measured voltages and bias: https://www.marshallforum.com
7. The Amp Garage, measured voltages: https://ampgarage.com
8. Tone Lizard, biasing Marshall amps: https://tone-lizard.com/marshall-bias
9. Hammond 1750U, data sheet: https://www.farnell.com/datasheets/4011642.pdf
10. Guitar World, history of the JCM800 2203: https://www.guitarworld.com/features/marshall-jcm800-2203
11. Marshall, the reissue: https://www.marshall.com/th/en/product/jcm800-2203-vintage-reissue-head
12. Photos of the reissue: https://www.thomannmusic.com/marshall_2203.htm
13. Marshall, drawings of the JCM800 of 24 April 1981 with voltages. Preamps: https://drtube.com/schematics/marshall/jcm800pr.gif, output stages: https://drtube.com/schematics/marshall/jcm800pw.gif
14. Marshall, specifications of the 2203, November 1981: https://drtube.com/schematics/marshall/2203specs.gif
