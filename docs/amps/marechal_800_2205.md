# Marechal 800-2205

<img src="images/marechal_800_2205.webp" alt="Marechal 800-2205" width="720">

Guitar amp after the Marshall JCM800 2205, 50 watts. Origins are explained in the [index](../README.md).

## How to use it

Two channels in one amp. Its Boost channel clips with diodes as well as with tubes, so it is tighter, smoother and more compressed than [Marechal 800-2203](marechal_800_2203.md).

- **Place:** after overdrives and fuzz, before delay and reverb.
- **Boost:** the small button below the red light switches between the channels. The light is on for Boost. Each channel has its own knobs.
- **Boost Gain:** two pots on one shaft, before and after a tube. The diodes come behind both.
- **Boost Volume:** how loud the distorted sound goes on into the tone controls. **Master:** how hard both channels drive the power tubes.
- **Volume, Bass, Treble:** the Normal channel. Clean, with less treble than an American amp.
- **Reverb:** springs, for both channels. 5 to 20 %.
- **Presence:** treble of the power amp.

| To get | Channel | Gain / Volume | Tone | Master | Factory preset |
|---|---|---|---|---|---|
| Tight riffs | Boost | 75 / 60 % | Bass 50, Middle 70, Treble 60 % | 70 % | March On |
| Lead | Boost | 90 / 70 % | Bass 50, Middle 80, Treble 60 % | 70 % | |
| Crunch from the power tubes | Boost | 35 / 80 % | Bass 40, Middle 70, Treble 55 % | 90 % | |
| Clean | Normal | 50 % | Bass 50, Treble 55 % | 70 % | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Marshall, JCM800 "50 W Split Channel Reverb", type 2205, the later circuit, as built in 1988 |
| Circuit we follow | Factory drawings "2205 Preamp", issue 2, 18 May 1988, and "2205 STD Output Stage & PSU", issue 2, 4 May 1988 [1] |
| Tubes | Five ECC83, two EL34 |
| Looks | Drawn after a photo of an old JCM800 head with two channels. We do not know its year |
| Cabinet it is meant for | 16 ohms, [4x12 Greenback](../cabs/g12m_4x12.md) here |

**There are two different amps with this number. Ours is the later one.** The tubes have other jobs in each:

| Part | Here, 1987 and 1988 [1] | Until 1983 or later [4] |
|---|---|---|
| First tube | V1a, shared by both channels | V1a for Normal, V1b for Boost |
| V2 | works in Normal | works in Boost |
| Order in Boost | half of Gain, V1b, other half of Gain, diodes, Volume, V3a, tone controls | V1b, tone controls, Gain, V2, diodes, Volume |
| V1b | 470 kΩ and 10 kΩ, a cold tube that cuts one half of the wave | 220 kΩ, 2.7 kΩ and 0.68 µF |
| Diodes that clip | a bridge W005 with a 1N4007: three in a row each way | four 1N4007: two in a row each way |
| Master | one pot, before the reverb and the loop | two pots on one shaft, behind the phase inverter |
| Screens of the power tubes | 1 kΩ each | 1 kΩ only in amps for the United States |

Owners tell them apart by V2 as well: it belongs to Boost in the early one and to Normal in the later one [10].

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 50 W. "Typical", says Marshall about the early one | [1], specifications [5] |
| Feedback | From the 4 ohm winding, through R47, 100 kΩ | [1] |
| Output transformer | Marshall 789-139 | [1] |
| Mains transformer | Marshall 1202-324 | [1] |
| Voltages with this mains transformer | 367 V at the first capacitor, 365 V at the anodes, bias -30 V for EL34 | Marshall's drawing of its 50 watt amps of 1981 [6]. Those for the 2205 print none |
| The same, measured by owners | 390 V in an amp of 1982 with 6550 tubes, 380 V in another one | others [7] [8] |
| Springs | 4FB2A1C, "Hammond 2 sec. delay". The number says 1.75 to 3 seconds | drawing and specifications of the early one [4] [5], others [9] |

## 3. Circuit

All values: schematic [1], unless noted.

### Normal channel

| Part | Value | Function | In our model |
|---|---|---|---|
| C1, R1 | 47 nF, 1 MΩ | In front of the first grid | yes |
| V1a, R4, R2, C2 | ECC83, 100 kΩ, 2.7 kΩ, 0.47 µF | First tube, for both channels | yes |
| C6, VR3, R26, C3 | 22 nF, 1 MΩ, 100 kΩ, 5 nF | Bass | yes |
| R5, R6, C5, VR2, C23 | 100 kΩ, 330 kΩ, 10 nF, 1 MΩ, 2 nF | Treble | yes |
| VR1, C4 | 1 MΩ, 100 pF | Volume | yes |
| V2a, R14, R13 | ECC83, 150 kΩ, 10 kΩ | Second tube | yes |
| V2b, C13, R15, R17, R16 | ECC83, 22 nF, 470 kΩ, 100 kΩ, 1.5 kΩ | Third tube | yes |
| C14, R18, R19, C15, R21 | 22 nF, 150 kΩ, 100 kΩ, 470 pF, 470 kΩ | On to Master | yes |

### Boost channel

| Part | Value | Function | In our model |
|---|---|---|---|
| C7, R11, VR4a, C39, R12 | 2 nF, 100 kΩ, 1 MΩ, 47 nF, 220 kΩ | Gain, first half. Little bass gets through | yes |
| V1b, R7, R3, D1 | ECC83, 470 kΩ, 10 kΩ, 1N4007 | Second tube | yes |
| C8, VR4b, R20, C16 | 22 nF, 1 MΩ, 27 kΩ, 2 nF | Gain, second half | yes |
| DB1, D6 | bridge W005 and 1N4007 | Clips, three diodes in a row each way | yes |
| VR5, C48 | 1 MΩ, 47 pF | Boost Volume | yes |
| V3a, R27, C22, R24, C18 | ECC83, 100 kΩ, 2 nF, 1.5 kΩ, 22 µF | Third tube | yes |
| R28, C17, VR6 | 10 kΩ, 470 pF, 220 kΩ linear | Treble | yes |
| R23, C19, C21, VR7 | 56 kΩ, 22 nF twice, 100 kΩ | Middle | yes |
| VR8, C20 | 1 MΩ and 4.7 kΩ, 2 nF | Bass | yes |
| R22 | 100 kΩ | On to Master | yes |
| Switching of the channels | IC1, a CA3046, shorts C40, C11 and C12 to ground | | as a switch |

### Behind both

| Part | Value | Function | In our model |
|---|---|---|---|
| VR10 | 1 MΩ | Master | yes |
| R35, C27, R36, V3b, R37, C28 | 220 kΩ, 10 nF, 1 MΩ, ECC83, 1 kΩ, 22 µF | Drives the springs through a transformer | yes, see the [index](README.md) |
| V4b, R38, R39, C29, R42, VR9 | ECC83, 100 kΩ, 1.5 kΩ, 10 nF, 10 kΩ, 100 kΩ | Behind the springs, Reverb | yes |
| R32, C24, R29, R31 | 470 kΩ, 100 pF, 10 kΩ, 56 kΩ | Lowers the level, springs join in | yes |
| V4a, C26, R34, R30, R25 | ECC83, 0.22 µF, 1 MΩ, 100 kΩ, 1.5 kΩ | Last tube of the preamp | yes |
| C25, R41 | 22 nF, 330 kΩ | To the phase inverter | yes |
| V5, R49, R50, R43, R45, R44, C30, C33 | ECC83, 82 kΩ, 100 kΩ, 470 Ω, 22 kΩ, 120 kΩ, 0.1 µF, 100 pF | Phase inverter | yes |
| R47, R48, C31, VR11 | 100 kΩ, 4.7 kΩ, 0.1 µF, 22 kΩ | Feedback and Presence | yes |
| C32, C34, R52, R53, R60, R61 | 22 nF, 220 kΩ, 5.6 kΩ | To the power tubes | yes |
| V6, V7, R62, R63 | EL34, 1 kΩ each | Power tubes and their screens | yes |
| C43, choke, C43 | 50 µF twice | Anodes, then screens | yes, choke 5 H and 150 Ω |
| R59, C44, R58, C44 | 10 kΩ, 50 µF, twice | Phase inverter, then preamp | yes |
| Mains transformer, diodes | | Voltage falls while the amp plays loud | as 160 Ω |
| Effects loop, hum of the mains | | | no |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Boost Gain | two of 1 MΩ on one shaft | 60 % | 15 % at half, both | schematic; the taper is ours |
| Boost Volume | 1 MΩ | 65 % | 15 % at half | schematic; the taper is ours |
| Boost Bass | 1 MΩ | 50 % | 15 % of the resistance at half | schematic; the taper is ours |
| Boost Middle | 100 kΩ | 60 % | 15 % of the resistance at half | schematic; the taper is ours |
| Boost Treble | 220 kΩ linear | 60 % | divider | schematic |
| Volume, Bass, Treble | 1 MΩ each | 50 % | 15 % at half | schematic; the taper is ours |
| Master | 1 MΩ | 70 % | 15 % at half | schematic; the taper is ours |
| Reverb | 100 kΩ | 10 % | 15 % at half | schematic; the taper is ours |
| Presence | 22 kΩ linear | 40 % | resistance in series with C31 | schematic |
| Boost | button with a light | on | On the real amp a footswitch does it | schematic |
| Power | rocker switch, lit when on | on | takes the amp and its cabinet out | ours |

Defaults are ours.

The front follows a photo of a JCM800 head with two channels: knobs with silver caps, cream piping, and brackets for Master, Boost and Normal. Its name is our own, in a free font. The panel is higher than on the real amp, so that the knobs are large enough for a mouse. The Standby switch and the input are only painted.

Level in dB for very quiet notes, through the 4x12 with its microphone as preset. Every other knob at 50 %, Presence and Reverb at 0 %.

Boost channel:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | -34.8 | -8.4 | -7.7 | -14.0 | -12.8 | -8.4 | -6.2 | -23.4 |
| Bass 0 / 100 % | -55.0 / -31.0 | -25.9 / -6.2 | -19.7 / -6.7 | -18.5 / -13.9 | -14.1 / -12.9 | -9.2 / -8.4 | -6.8 / -6.2 | -23.7 / -23.4 |
| Middle 0 / 100 % | -34.5 / -35.0 | -8.0 / -7.4 | -7.6 / -4.0 | -17.5 / -7.1 | -19.0 / -7.0 | -11.2 / -5.8 | -7.8 / -5.9 | -24.4 / -23.8 |
| Treble 0 / 100 % | -32.0 / -36.8 | -5.2 / -10.8 | -3.8 / -10.6 | -9.8 / -15.8 | -11.7 / -11.5 | -11.6 / -5.2 | -12.0 / -1.4 | -30.9 / -17.4 |
| Presence 100 % | -35.0 | -9.4 | -7.3 | -12.7 | -10.6 | -4.8 | -0.4 | -15.7 |
| Gain 100 % | -10.5 | 18.5 | 22.0 | 17.9 | 20.1 | 25.0 | 27.4 | 10.5 |

Normal channel:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | -35.2 | -8.4 | -4.6 | -7.5 | -6.9 | -4.0 | 0.5 | -12.9 |
| Bass 0 / 100 % | -41.2 / -26.5 | -13.2 / -2.3 | -8.1 / -0.6 | -10.0 / -5.0 | -8.8 / -5.4 | -5.5 / -2.9 | -1.0 / 1.4 | -14.3 / -12.0 |
| Treble 0 / 100 % | -35.2 / -35.2 | -8.1 / -7.5 | -4.1 / -2.2 | -6.9 / -3.3 | -7.6 / -1.7 | -8.1 / 1.8 | -8.6 / 6.8 | -26.8 / -5.7 |
| Volume 100 % | -18.6 | 8.1 | 11.8 | 8.9 | 9.0 | 10.5 | 12.3 | -3.6 |

A note of 110 Hz with 0.2 V peaks at -20.7 dBFS at the default settings.

## 5. How our code models it

| File | Role |
|---|---|
| `amps/marechal_800_2205/Marechal2205Circuit.*` | The circuit |
| `core/dsp/Springs.*` | Reverb |
| `amps/marechal_800_2205/Marechal2205.cpp` | Knobs, layout |
| `render/amps/marechal_800_2205.json` | The front |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h` | As for [Marechal 800-2203](marechal_800_2203.md) |

- The amp is cut in front of V1b, V2, V3a, V4a, V5 and the power tubes. Every part includes the grid of the next tube.
- The channel that is not in use is not calculated.
- 192 kHz inside, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| ECC83, EL34 | As in Marechal 800-2203 | see [Marechal 800-2203](marechal_800_2203.md) |
| Diodes | 1N4007: 76.9 pA, 1.45. The bridge gets the same values | manual: SPICE model of Diodes Incorporated |
| Output transformer | 3200 Ω, 18.3 H, leakage 13.41 mH, wire 84.9 Ω and 0.770 Ω | manual: Hammond 1750N, sold as a replacement for 50 watt Marshalls [2]. The original may differ |
| Its capacitance | 1.5 nF | ours, an estimate |
| Idle voltage at the first capacitor | 367 V | drawing of 1981 [6] |
| Bias | -30 V, which gives 37.8 mA per tube | drawing of 1981 [6] |
| Mains transformer and diodes | 160 Ω | ours, an estimate |
| Choke | 5 H, 150 Ω | ours, an estimate |
| Springs | those of the Fender amps, but gone after 1.9 s instead of 2.7 s | the decay follows [4] and [5] |
| Transformer in front of the springs | the same as in the Fender amps | ours. The drawings only give a number, C2659 |

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "Marechal2205", "Marechal2205 circuit", "Marechal2205 cost" and "Springs". References from `tests/spice/marechal_800_2205.py`, where ngspice solves the whole amp at once without the reverb, with real windings, plucked notes.

| Case | Note, peak voltage | Settings | Difference to SPICE |
|---|---|---|---|
| normal | 196 Hz, 50 mV | Normal: Volume 50, Bass 60, Treble 50, Master 70, Presence 50 | -46.1 dB |
| crunch | 110 Hz, 0.4 V | Normal: Volume 90, Bass 40, Treble 70, Master 100, Presence 80 | -34.1 dB |
| boost | 196 Hz, 50 mV | Boost: Gain 50, Volume 50, Treble 60, Middle 50, Bass 40, Master 70, Presence 50 | -25.2 dB |
| lead | 110 Hz, 0.2 V | Boost: Gain 100, Volume 70, Treble 70, Middle 80, Bass 60, Master 100, Presence 80 | -25.6 dB |

| Check | Limit | Measured |
|---|---|---|
| Power at 1 kHz, below 12 % distortion | 32 to 50 W | 35 W |
| Power at most | below 60 W | 44 W |
| The same in SPICE, but with the screens connected directly as in 1981 | about 50 W, as sold | 48 W below 12 % distortion, 56 W at most |
| Unwanted sound, Gain 80 %, Volume and Master 60 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz | -65 / -48 / -35 dB | -76 / -64 / -41 dB |
| Every knob does what its name says | 2 dB | passes |
| Added latency at 48 kHz | below 0.5 ms | 4 samples, 0.08 ms |
| CPU, stereo at 48 kHz, without a cabinet | 25 % of one core | 10 % on Linux, 12 % on Windows, both with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- Nobody has compared it with a real 2205, and nobody has judged it by ear yet.
- The voltages come from a drawing of 1981 for amps with the same mains transformer. Owners report up to 25 V more, so some real ones are a little louder.
- It has 35 W before 12 % distortion, less than the 50 W it is sold with. The resistors R62 and R63 at the screens, which only came later, cost about 10 W.
- The Boost channel differs more from SPICE than the other amps do. It has the most tubes in a row, and every cut adds a little.
- The transistors that switch the channels are left out. A real one may let a little of the other channel through.
- An early 2205 sounds different, because its Boost channel is another circuit. See the table in section 1.
- The effects loop is missing.

## 8. Sources

1. Marshall, factory drawings of the 2205: https://schematicheaven.net/marshallamps/jcm800_splitch_50w_2205.pdf
2. Hammond 1750N, data sheet: https://www.hammfg.com/files/parts/pdf/1750N.pdf
3. Tubes: see [Marechal 800-2203](marechal_800_2203.md)
4. Marshall, drawing of the 4210 and 2205, issue 5, 12 September 1983: https://drtube.com/schematics/marshall/4210.gif
5. Marshall, specifications of the 4210, the combo with the same circuit as the early 2205: https://drtube.com/schematics/marshall/4210specs.gif
6. Marshall, drawing of the output stages of 24 April 1981, with voltages: https://drtube.com/schematics/marshall/jcm800pw.gif
7. An owner measured a JCM800 of 1982 with the mains transformer 1202-324, post 16: https://music-electronics-forum.com/forum/amplification/guitar-amps/maintenance-troubleshooting-repair/21239-1982-jcm-800-2204-problems?p=286762
8. Others about the voltage of 50 watt Marshalls, posts 4 and 15: https://music-electronics-forum.com/forum/amplification/guitar-amps/maintenance-troubleshooting-repair/21746-marshall-jmp-50w-voltage-question?p=317283
9. Amplified Parts, what the numbers of reverb tanks mean: https://www.amplifiedparts.com/tech_corner/spring_reverb_tanks_explained_and_compared
10. Rig-Talk, which 2205 is which: https://rig-talk.com/forum/threads/jcm800-2210-2205-which-year-version.185916

We know 9 and 10 only from excerpts that a search engine shows.
