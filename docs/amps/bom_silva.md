# Bom Silva

<img src="images/bom_silva.webp" alt="Bom Silva" width="720">

Guitar amp after the Bogner Shiva with EL34 tubes, 80 watts. Origins are explained in the [index](../README.md).

## How to use it

A warm, open clean channel and a full, creamy lead channel, both through one Master.

- **Place:** after overdrives and fuzz, before delay and reverb.
- **Channel:** 1 is clean, 2 is lead. A red light shows which one is on. Each has its own tone controls.
- **Volume, Treble, Bass:** channel 1. It stays clean up to about half and breaks up softly above.
- **Gain, Volume 2:** distortion of channel 2, and its loudness next to channel 1.
- **Bright:** more treble, for each channel. The higher Volume or Gain, the less it does.
- **Shift:** channel 2 gets about 7 dB less gain, for a softer feel.
- **Master, Presence:** loudness and treble of the power amp, for both channels.

| To get | Channel | Gain | Tone | Master | Factory preset |
|---|---|---|---|---|---|
| Full rock rhythm | 2, Bright | 60 % | Treble 55, Middle 55, Bass 50 % | 58 % | Red Ballroom |
| Singing lead | 2 | 80 % | Treble 55, Middle 70, Bass 45 % | 55 % | |
| Blues on the edge | 2, Shift | 70 % | Treble 60, Middle 60, Bass 50 % | 65 % | |
| Warm clean | 1, Bright | Volume 45 % | Treble 55, Bass 45 % | 60 % | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Bogner, Shiva with EL34, the older version without Boost. Later ones have Boost [9]. The 20th Anniversary one has KT88 tubes and another preamp |
| Circuit we follow | A drawing by hand [1], read together with a redrawn one [2] |
| Tubes | Six ECC83, two EL34 |
| Looks | Drawn after a photo of a later Shiva, which has a Boost with its own volume. We left that out |
| Cabinet it is meant for | 16 ohms, [2x12 Vintage 30](../cabs/v30_2x12.md) here. The combos have a Celestion Classic 80 or, as an option, a Vintage 30 [3] |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 80 W with EL34, 60 W with 6L6, 90 W with KT88 | manual [3] |
| Tubes in the preamp | 6 | manual [3] |
| Bright | Does less the higher Volume or Gain | manual [3] |
| Shift | "A more Fender type tone, less mids, softer feel" | manual [3] |
| Supply | 500 to 505 V in the 20th Anniversary version | others [4] |
| Bias | 23 to 38 mA per tube. Bogner's technician is quoted with 29 mA | others [5] [6] |

## 3. Circuit

All values: the drawings [1] [2], unless noted.

### Preamp

| Part | Value | Function | In our model |
|---|---|---|---|
| R7, V1, R5, R6, C3 | 68 kΩ, ECC83, 220 kΩ, 1.8 kΩ, 1 µF | First tube, for both channels | yes |
| C4, R8 | 47 nF, 4.7 MΩ | To both channels | yes |
| OC1, OC2 | light dependent resistors | Switch the channels | yes, 1 Ω and 1 GΩ, faded |
| 220 pF, 100 kΩ, 100 nF, 47 nF, R10 | the last 6.8 kΩ | Tone controls of channel 1 | yes |
| Treble, Bass, Volume | 220 kΩ, 220 kΩ, 1 MΩ | Pots of channel 1 | yes |
| Clean tube, C18, C17 | ECC83, 1.5 kΩ, 10 µF, 47 nF | Second tube of channel 1 | yes, plate resistor 100 kΩ is ours |
| C8, R101, C102 | 2.2 nF, 470 kΩ, 470 pF | To Gain | yes |
| Gain, R17 | 1 MΩ, 100 kΩ | Gain | yes |
| R16 | 100 kΩ | Shift: from the wiper of Gain to ground | yes. See Caveats |
| V2, R15, R11 | ECC83, 100 kΩ and 1 nF, 2.2 kΩ and 1 µF | Second tube of channel 2 | yes |
| C10, R21, R23 | 2.2 nF, 470 kΩ twice | To the third tube | yes |
| V3a, R25, R22 | ECC83, 100 kΩ, 820 Ω and 0.68 µF | Third tube | yes |
| V3b, R24 | ECC83, 100 kΩ | Cathode follower for the tone controls | yes |
| 500 pF, R86, 22 nF twice | 33 kΩ | Tone controls of channel 2 | yes |
| Treble, Bass, Middle, Volume | 220 kΩ, 1 MΩ, 25 kΩ, 1 MΩ | Pots of channel 2 | yes |
| R13 twice, C13 | 1 MΩ, 22 nF | Mix of both channels | yes |
| V4a, R27, R32, R30 | ECC83, 100 kΩ, 470 Ω, 22 kΩ | Cathode follower for the effects loop | yes, straight through |
| R105, 15 kΩ, Master | 4.7 kΩ, 1 MΩ | Behind the loop | yes |
| V4b, R47, R106, C26 | ECC83, 100 kΩ, 10 kΩ, 22 nF | Last tube before the power amp | yes |
| Bright capacitors | not readable | | 120 pF, ours |
| Reverb, an option with a seventh tube | | | no |

### Power amp

| Part | Value | Function | In our model |
|---|---|---|---|
| Inverter | ECC83, 82 kΩ, 100 kΩ, 470 Ω, 10 kΩ, 4.7 kΩ | Phase inverter | yes |
| Feedback, C22, Presence | 100 kΩ from the 8 ohm winding, 0.1 µF, 25 kΩ | Feedback and Presence | yes |
| 47 nF, 220 kΩ, 4.7 kΩ, 47 pF | twice each | To the power tubes | yes |
| Power tubes, screens | two EL34, 1 kΩ | Power tubes | yes |
| Supply | not on the drawings | | 490 V, choke 5 H and 100 Ω, then 10 kΩ and 33 µF three times: ours |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Volume (1) | 1 MΩ | 50 % | 15 % at half | schematic; the taper is ours |
| Treble, Bass (1) | 220 kΩ each | 55, 45 % | 15 % at half | schematic; the taper is ours |
| Gain | 1 MΩ | 55 % | 15 % at half | schematic; the taper is ours |
| Treble (2) | 220 kΩ | 55 % | 15 % at half | schematic; the taper is ours |
| Middle (2) | 25 kΩ linear | 55 % | resistance | schematic |
| Bass (2) | 1 MΩ | 50 % | 15 % at half | schematic; the taper is ours |
| Volume (2) | 1 MΩ | 50 % | 15 % at half | schematic; the taper is ours |
| Master | 1 MΩ | 50 % | 15 % at half | schematic; the taper is ours |
| Presence | 25 kΩ linear | 45 % | resistance in series with C22 | schematic |
| Channel | footswitch or switch | 2 | | schematic |
| Bright (1), Bright (2) | switches | off | | manual; the capacitors are ours |
| Shift | switch | off | | manual; which part it switches is ours |
| Power | switch with a green light | on | takes the amp and its cabinet out | ours |

Defaults are ours.

The front follows a photo of a later Shiva: a gold panel set into black vinyl, gold piping, black knobs with a white line in the same order, small switches between them, red lights for the channels, salmon cloth with a white script. Its name is our own, in a free font. The panel is higher than on the real amp, so that the knobs are large enough for a mouse. The input jack is only painted.

Level in dB for very quiet notes, through the usual cabinet with its microphone as preset. Every other knob at 50 %, Presence at 0 %, switches off.

Channel 2:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | -20.5 | 10.7 | 17.0 | 13.4 | 12.7 | 13.5 | 10.7 | -13.4 |
| Bass 0 / 100 % | -32.9 / -17.7 | 0.8 / 11.9 | 9.6 / 17.2 | 9.3 / 13.1 | 11.4 / 12.4 | 13.4 / 13.4 | 10.7 / 10.7 | -13.4 / -13.4 |
| Middle 0 / 100 % | -21.2 / -20.0 | 10.2 / 11.0 | 16.8 / 17.4 | 12.6 / 14.7 | 8.8 / 15.2 | 4.9 / 16.3 | 1.5 / 13.3 | -22.3 / -10.9 |
| Treble 0 / 100 % | -20.3 / -21.7 | 10.9 / 9.3 | 17.3 / 15.3 | 13.8 / 11.5 | 12.9 / 13.9 | 12.6 / 19.0 | 8.8 / 18.0 | -15.6 / -5.6 |
| Presence 100 % | -20.8 | 9.7 | 17.6 | 15.0 | 15.7 | 18.2 | 18.0 | -3.5 |
| Bright | -20.6 | 10.5 | 16.8 | 13.2 | 12.8 | 15.0 | 15.5 | -4.8 |
| Shift | -28.2 | 3.1 | 9.5 | 6.0 | 5.4 | 6.7 | 4.4 | -19.5 |
| Gain 100 % | -4.2 | 27.0 | 33.3 | 29.3 | 27.9 | 28.5 | 26.6 | 3.6 |

Channel 1:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | -27.3 | -4.0 | -2.6 | -10.0 | -12.5 | -9.4 | -6.3 | -23.6 |
| Bass 0 / 100 % | -38.7 / -20.8 | -14.3 / -1.1 | -10.5 / -2.3 | -13.7 / -10.9 | -12.8 / -13.1 | -9.0 / -9.6 | -6.1 / -6.3 | -23.5 / -23.6 |
| Treble 0 / 100 % | -27.0 / -28.7 | -3.6 / -5.6 | -2.1 / -4.8 | -9.2 / -10.5 | -12.3 / -5.6 | -12.5 / 1.3 | -12.3 / 5.6 | -30.7 / -11.1 |
| Bright | -27.3 | -3.9 | -2.5 | -9.8 | -11.6 | -6.6 | -0.2 | -14.2 |
| Volume 100 % | -10.8 | 12.5 | 13.9 | 6.6 | 4.1 | 7.2 | 10.7 | -5.4 |

A note of 0.2 V at the default settings peaks at -19.8 dBFS.

## 5. How our code models it

| File | Role |
|---|---|
| `amps/bom_silva/BomSilvaCircuit.*` | The circuit |
| `amps/bom_silva/BomSilva.cpp` | Knobs, layout |
| `render/amps/bom_silva.json`, `render/parts.py` | The front |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h` | As for [Marechal 800-2203](marechal_800_2203.md) |

- The amp is cut in front of a grid. Every part includes the grid of the next tube.
- Both channels are always calculated, as they always play in the real amp too.
- 192 kHz inside, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| ECC83, EL34 | As in Marechal 800-2203, with 2.3 pF from grid to anode and 1.6 pF from grid to cathode for the ECC83 | see [Marechal 800-2203](marechal_800_2203.md) |
| Output transformer | Hammond 1750N: 3200 Ω, 18.3 H, leakage 13.4 mH, wire 84.9 and 0.770 Ω | manual [7]: sold for 50 watt Marshalls with the same two tubes. The original may differ |
| Its capacitance | 1.5 nF | ours, an estimate |
| Idle voltage at the anodes | 490 V | ours, a little below what others measured in the later version [4] |
| Bias | -43.5 V, which gives 33.9 mA per tube | ours, within what owners report |
| Mains transformer and diodes | 120 Ω | ours, an estimate |

At rest the model has 490, 488, 387, 317 and 293 V.

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "BomSilva", "BomSilva circuit" and "BomSilva cost". References from `tests/spice/bom_silva.py`, where ngspice solves the whole amp at once, with real windings, plucked notes.

| Case | Settings | Difference to SPICE | Below 6 kHz |
|---|---|---|---|
| clean | Channel 1, Bright: Treble 60, Bass 40 | -39.7 dB | -40 dB |
| shift | Channel 2, Shift: Middle 70, Master 40 | -32.0 dB | -32 dB |
| lead | Channel 2, Bright: Gain 80, Treble 60, Volume 60 | -30.8 dB | -32 dB |
| full | Channel 2: Gain 100, Treble 70, Middle 80, Bass 60, Volume 100, Master 100, Presence 80 | -25.1 dB | -30 dB |

Knobs that are not named are at 50 %.

| Check | Limit | Measured |
|---|---|---|
| Power at 1 kHz, below 12 % distortion | 75 to 150 W | 81 W |
| Power at most | below 220 W | 115 W |
| Unwanted sound, channel 2: Gain 70 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz, without a cabinet | -58 / -45 / -23 dB | -63 / -51 / -54 dB. At 44.1 kHz the last one is -25 dB |
| Click of Shift | -52 dB | -54.7 dB |
| Steady at every setting | 1944 combinations of knobs and switches, after a kick | none of them rings |
| Added latency at 48 kHz | below 0.5 ms | 4 samples, 0.08 ms |
| CPU, stereo at 48 kHz, without a cabinet | 25 % of one core | 11 % on Linux, 13 % on Windows, both with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation, every knob does what its name says | passes |

## 7. Caveats

- Nobody has compared it with a real one, and nobody has judged it by ear yet.
- Neither drawing is from Bogner. The redrawn one leaves out the clean tube, but the drawing by hand and the number of tubes in the manual say that it exists. Its plate resistor is our guess.
- The whole supply and the bias are ours, because no drawing shows them.
- The part behind **Shift** is our reading: 100 kΩ from the wiper of Gain to ground. It fits the manual's softer feel, but it lowers all pitches alike and does not take away mids in particular.
- Reverb and the send levels of the effects loop are left out. Boost belongs to later Shivas [9], Mode and Excursion to the 20th Anniversary version.
- At a sample rate of 44.1 kHz, high notes above 2 kHz with much gain leave more tones that do not belong to them than in our other amps.

## 8. Sources

1. Bogner Shiva, drawn by hand: https://elektrotanya.com/bogner_shiva._hand_drawn_sch.pdf/download.html
2. Bogner Shiva, redrawn: https://elektrotanya.com/bogner_shiva_sch.pdf/download.html
3. Bogner, Shiva manual, 2012: https://manualzilla.com/doc/5971997/shiva-manual-2012
4. Rig-Talk, bias of a 20th Anniversary Shiva: https://www.rig-talk.com/forum/threads/6550s-in-my-bogner-20th-shiva-bias.159424/
5. Rig-Talk, bias of a Shiva: https://rig-talk.com/forum/threads/bogner-shiva-bias.115388
6. Seymour Duncan forum, tubes in a Shiva: https://forum.seymourduncan.com/threads/bogner-shiva-tube-questions.91336
7. Hammond 1750N, data sheet: https://www.hammfg.com/files/parts/pdf/1750N.pdf
8. Tubes: see [Marechal 800-2203](marechal_800_2203.md)
9. Eddie's Guitars, the Shivas and their Boost: https://eddiesguitars.com/product/amplifiers/types-of-guitar-amps/guitar-amplifier-heads/bogner-20th-anniversary-shiva-head-reverb-metal-grill/

We know 4 to 6 only from excerpts that a search engine shows.
