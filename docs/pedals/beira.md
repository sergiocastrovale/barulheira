# Beira

<img src="images/beira.webp" alt="Beira" height="360">

Digital delay after the Korg SDD-3000. Origins are explained in the [index](../README.md).

## How to use it

Use it for clear echoes that stay as bright as the guitar, for rhythms of dotted eighths, and to push an amp a little.

- **Place:** in front of an amp that is nearly clean, or behind the amps for echoes that stay clear of the distortion.
- **Level** is the gain of its input. The lamps on the right show how full the converters are: stay in the green, red means that they clip. The output attenuator brings the loudness back. -10 dB with Level at 9 % is as loud as switched off.
- **Balance:** the guitar alone at the left, the echoes alone at the right. 30 to 45 % keeps the echoes a little behind.
- **Feedback:** more repeats. Beyond about three quarters they never end. With Low and High on, that point is higher.
- **Low and High:** each click takes more bass or treble out of the echoes, with every repeat again. Both on: an old and thin echo.
- **Intensity and Frequency:** bend the delay time slowly. A little gives a chorus on the echoes. Waveform Envelope lets your picking do it.
- **INV:** turns the feedback or the echoes around. At a few milliseconds that gives another flanger.
- **Hold:** the last second goes round without an end, and you play over it. Nothing new gets in.
- **Stereo:** the right side hears the echoes turned around, so they become very wide. In mono they are gone.
- **Sync:** makes the delay the closest note length at the tempo of the song. In the app that is the tempo in the bottom row.
- **Switched off**, the echoes ring on, except with Hold or with Feedback above 70 %, where they would not end: then they fade within 2 seconds. [More](../live.md#echoes-ring-on)

Flanger, chorus, doubling and short echo are settings from Korg's own manual [2]:

| To get | Delay | Feedback | Balance | Other | Factory preset |
|---|---|---|---|---|---|
| Dotted eighths at 126 BPM | 357 ms, or Sync on | 16% | 42% | High 8 kHz, Intensity 8% | Where the Roads Lose Their Name |
| Echo behind a solo | 360 ms | 30% | 22% | | |
| Flanger | 4 ms | 50%, INV | 50% | Low 125 Hz, Intensity 60%, Frequency 30% | |
| Chorus | 25 ms | 10% | 40% | Intensity 30%, Frequency 28% | |
| Doubling | 33 ms | 40%, INV | 40% | High 4 kHz, Intensity 30%, Frequency 20% | |
| Short, tight echo | 123 ms | 30% | 30% | Low 125 Hz | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Korg SDD-3000 Programmable Digital Delay, a rack unit |
| Version | The one of the service manual [1]. Input switch at -30 dB, which Korg recommends for a guitar |
| Circuit we follow | Korg's own drawings: main board KLM-800 and converter board KLM-801. Part numbers below are Korg's |
| Why this one | A digital delay of the early eighties with a complete service manual. Korg says that many musicians used its input amplifier even with the effect off [5] |
| Looks | Drawn after Korg's photos of the SDD-3000 PEDAL of 2014 [5], which has the look of the rack in the shape of a pedal. Its knobs and buttons are partly others |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Input | -30, -10, +4 dBm. 470 kΩ at -30 | owner's manual [2] |
| Clipping level of the input at -30 | -13 dBm with Level at 5 | owner's manual |
| Output | -20, -10, +4 dBm, clips at +21 dBm | owner's manual |
| Direct sound | 20 Hz to 20 kHz, ±0.5 dB | owner's manual |
| Echoes | 20 Hz to 17 kHz, +0.5 and -3 dB | owner's manual |
| Dynamic range | 110 dB direct, 94 dB echoes | owner's manual |
| Distortion | 0.005 % direct, 0.03 % echoes | owner's manual |
| Delay | 0 to 1023 ms in steps of 1 ms | owner's manual |
| Low cut | 125, 250, 500 Hz, 3 dB per octave | owner's manual |
| High cut | 8, 4, 2 kHz, 6 dB per octave | owner's manual |
| Modulation | 0.1 to 15 Hz, triangle, square, random, envelope, up to 2:1 | owner's manual |
| Feedback | begins to oscillate above about 7 | owner's manual |
| Hold | always 1023 ms, nothing new can be added | owner's manual |
| Headroom lamps | -20 to 0 dB in steps of 5 dB green, +3 dB red | owner's manual |
| Clock of the converters | 64 kHz ± 2 at rest, 78 to 40 kHz at full intensity | service manual [1] |

## 3. Circuit

Signal path: input amplifier with Level, mixer with the feedback that raises the treble, low-pass filters, converter, memory, converter, low-pass filters, filters that lower the treble again, Balance, output attenuator.

### Parts (all values: schematic, service manual)

**Input at -30 dB**

| Part | Value | Function |
|---|---|---|
| R2, R1, C1, R3 | 5.6 kΩ, 2 MΩ, 100 nF, 560 kΩ | Input |
| IC1-1 | ½ TL072 | Buffer |
| C2, R4, R6, C3 | 4.7 µF, 22 kΩ, 3.3 kΩ, 4.7 µF | Coupling, and the gain together with VR101 |
| IC1-2, VR101, C4 | ½ TL072, 100 kΩ linear, 10 pF | Input amplifier with Level, up to × 30 |

**Mixer with more treble (IC2-1)**

| Part | Value | Function |
|---|---|---|
| C7, R14 | 10 µF, 43 kΩ | Guitar |
| C9, R15 | 1 nF, 22 kΩ | More treble for it |
| VR1, C8, R13 | 22 kΩ trimmer, 4.7 µF, 20 kΩ | Feedback |
| C6, R12 | 3.3 nF, 2.2 kΩ | More treble for it |
| R16, C10 | 43 kΩ, 47 pF | Gain of the mixer |

**Low-pass filters before the converter, 8 poles**

| Part | Value |
|---|---|
| R18, R19, C11, C12 | 13 kΩ, 13 kΩ, 1.5 nF, 1 nF |
| R20, R21, C15, C16 | 13 kΩ, 13 kΩ, 1 nF, 680 pF |
| R22, R23, C18, C17 | 10 kΩ, 10 kΩ, 2.7 nF, 330 pF |
| R24, R25, C20, C19 | 10 kΩ, 10 kΩ, 6.8 nF, 120 pF |
| C21, R26, R27 | 10 µF, 10 kΩ, 47 kΩ |
| IC4-2, R28, R29 | × 2.8 with 2.7 kΩ and 1.5 kΩ |

**Converters and memory (KLM-801)**

| Part | Value | Function |
|---|---|---|
| C28, R25, R26, C29 | 1 µF, 1 kΩ, 34 kΩ, 1 nF | Input |
| Range switch | above ± 3.10 V the signal is divided by 4.01 | Gives the 12 bits two more for soft sounds |
| Converter | 12 bits, AM6012, ± 4.783 V | One converter for both directions |
| Memory | 65536 words | 1024 ms at 64 kHz |

**Low-pass filters after the converter, 6 poles**

| Part | Value |
|---|---|
| R84, R85, C33, C34 | 13 kΩ, 13 kΩ, 1 nF, 680 pF |
| R86, R87, C35, C36 | 10 kΩ, 10 kΩ, 1 nF, 680 pF |
| R88, R89, C37, C38 | 8.2 kΩ, 8.2 kΩ, 5.6 nF, 220 pF |
| C39, R90 | 10 µF, 10 kΩ |

**Treble back to normal, Low and High (IC15-2, switches IC17 and IC18)**

| Part | Value | Function |
|---|---|---|
| R91, C42, R97 | 1.2 kΩ, 47 nF, 510 Ω | Takes back the treble of the mixer |
| C48, R95, C49, R96, C50, R94 | 47 nF, 100 kΩ, 100 nF, 100 kΩ, 100 nF, 13 kΩ | Low cut: the switch chooses how many of the capacitors are in the way |
| R92, C43 | 16 kΩ, 10 pF | Gain |
| C47, C46, C45, R93 | 1.5 nF, 2.7 nF, 5.6 nF, 1 kΩ | High cut 8, 4 and 2 kHz |
| C44, R62 | 10 µF, 47 kΩ | Coupling |

**Feedback, Balance and output**

| Part | Value | Function |
|---|---|---|
| Feedback | ladder of resistors with 8 bits, INV in front of it | |
| Balance | two pots of 20 kΩ linear, R111 4.3 kΩ, R99 5.6 kΩ, R110 1.2 kΩ | One for the guitar, one for the echoes |
| R112, R113, R119 | 62 kΩ, 91 kΩ, 360 kΩ | Output mixer |
| R30, D5, D6 | 1 kΩ, two diodes to the supply of the switches | Limit of the direct sound, about ± 8.8 V |
| C56, R123, R133, R132, R131 | 47 µF, 220 Ω, 6.2 kΩ, 1 kΩ, 470 Ω | Output attenuator |

**Modulation**

| Part | Value | Function |
|---|---|---|
| Frequency | 10 kΩ audio | 0.1 to 16 Hz |
| R167, C65 | 47 kΩ, 10 µF | Smooths Random |
| R210, R148, C62 | 22 kΩ, 220 kΩ, 10 µF | Averages the level for Envelope |

### What the stages compute to (derived)

| Stage | Value |
|---|---|
| Input amplifier | up to × 30 (30 dB) |
| Its bass | -3.4 dB at 20 Hz: C2 and C3 stand in front of only 3.3 kΩ |
| Treble of the mixer | raised above 2.4 kHz, back to normal behind the memory |
| Rounding | about 85 dB below the loudest signal |
| Supply | the amplifiers reach about ± 13.5 V, the converters clip at ± 4.82 V in front of IC4-2 |
| Delay at full intensity | × 0.82 to × 1.6 of the time on the display |

## 4. Controls

| Control | Original | Mapping | Origin |
|---|---|---|---|
| Level | 0 to 10 | VR101, 100 kΩ linear, even | schematic |
| Delay | two buttons, 0 to 1023 ms | whole milliseconds, evenly over the knob | range from the manual, the knob is ours |
| Feedback, INV | 0 to 10 | even | schematic |
| Low, High | one button each, flat and three positions | the same | manual |
| Waveform | triangle, square, random, envelope | the same | manual |
| Intensity | 0 to 10 | even | manual |
| Frequency | 0.1 to 15 Hz | 0.1 to 16 Hz, audio taper | service manual, taper from its parts list |
| Balance | two pots on one shaft | the same | schematic |
| Output INV | turns the echoes around | the same | manual |
| Output attenuator | +4, -10, -20 dB | the same, -10 at first | schematic |
| Hold | button or foot switch | foot switch | manual |
| Stereo | second output with the echoes turned around (-MIX) | foot switch: the right side is -MIX | manual, the switch is ours |
| Sync | none | Delay jumps to the closest note, dotted ones included, that the memory can hold | ours |

The input attenuator stays at -30 dB. The nine programs with their buttons and display are left out: scenes and presets do that here.

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/beira/BeiraCircuit.h` | The circuit, part by part |
| `pedals/beira/BeiraMemory.h` | The converters and the memory |
| `pedals/beira/Beira.cpp` | Knobs, defaults, layout |
| `core/NoteLength.h` | The closest note for Sync |
| `core/dsp/SampleAndHold.h` | Takes samples at the moments of the clock |
| `core/CircuitStage.h`, `core/dsp/Netlist.h`, `core/dsp/Section.h` | Oversampling and the equations of the circuit |
| `render/pedals/beira.json` | The looks, measured on the photos |

- Runs at about 192 kHz: 4× below 60 kHz, 2× at 88 and 96 kHz, 1× above.
- **Six networks** in a row: input, mixer, two for the filters before the converter, the filters after it, the last one with Low and High. Op amps count as perfect until they reach their supply.
- **Memory:** 65536 samples at the moments of a clock of 64 kHz. Modulation changes the clock, as in the original, and not the place where it reads. So everything that is in the memory changes its pitch together.
- **Hold:** the memory goes round once in 1023 ms, whatever Delay says.
- **Steep filters:** calculated in steps, high tones come out too low. Their capacitors are changed a little so that they are right at 16 kHz.

| Constant | Value | Origin |
|---|---|---|
| Clock | 64 kHz, with full intensity 78 to 40 kHz | service manual |
| Triangle | the delay follows it evenly, not the clock | derived from the circuit that bends the triangle |
| Feedback trimmer | 11.5 kΩ | found with the service manual's rule: it just oscillates at 10 with both filters at their narrowest |
| R12 | 2.2 kΩ | the scan reads 22 kΩ. Only 2.2 kΩ mirrors the filter behind the memory |
| R94 | 13 kΩ | hard to read on the scan. Only this value gives 125, 250 and 500 Hz |
| Envelope | up within 2 ms, down with 2.2 s, full at 5.3 V | the second from R148 and C62, the third from the service manual, the first is ours |
| Bend at the limits | short and even on both sides | ours |
| Lamps | red where the converters clip | ours. The manual only says that red is too much |
| New delay time | fades within 10 ms | ours: the original jumps |
| Level at first | 9 % | ours: as loud as switched off at -10 dB. The converters clip at about 1.6 V then |

Left out on purpose: hiss, the rounding of the converters, C52 (5 pF).

### Differences in the looks

- Other names, in similar letters. The maker's name and the bar in front of the foot switches are left out, so the knobs have more room.
- The pedal of 2014 has a second display and lamps for programs and kinds of delay. Ours has the controls of the rack in those places: Level in white, five yellow knobs, a knob for Waveform, buttons with lamps for Low and High, two for INV.
- Its foot switches are for tempo, banks and two programs. Ours are Sync, Hold, Stereo and On.
- The box is as high as all our pedals.

## 6. Checks

`tests/TimePedalTests.cpp`, groups "Beira", "Beira circuit" and "Beira cost".

**Against what Korg published**, compared with 1 kHz:

| Point | Sheet | Test accepts |
|---|---|---|
| Echoes, 25 Hz to 15 kHz | +0.5 to -3 dB | the same |
| Echoes, 17 kHz | -3 dB | -4.5 dB: ours is about 1 dB lower than the sheet |
| Echoes, 24 kHz | | below -40 dB |
| Direct sound, 100 Hz to 20 kHz | ±0.5 dB | the same |
| Direct sound, 20 Hz | ±0.5 dB | -3.2 to -3.6 dB, from the drawing |
| Low at 125, 250 and 500 Hz | -3 dB | -2 to -4.5 dB |
| High at 8, 4 and 2 kHz | -3 dB | -2.5 to -4.5 dB |
| Slope of High | -6 dB per octave | -3.5 to -6.5 dB |
| Clipping at -13 dBm with Level at 5 | | the converters stand 1.6 dB under their limit there |
| Feedback at 10, narrow filters | just oscillates | the same, and dies away at 9 |
| Feedback, filters flat | oscillates above about 7 | measured by hand: above about 7.7 |

**Against ngspice** (`tests/spice/beira.py`): all filters part by part, converters and memory as an ideal delay, modulation off. Plucked notes:

| Case | Level / Feedback / Balance | Delay, filters | Difference to SPICE | Test limit |
|---|---|---|---|---|
| guitar | 30 / 60 / 50 | 60 ms, flat | -57.6 dB | -55 |
| wet | 50 / 70 / 100, INV | 30 ms, 250 Hz and 4 kHz | -45.9 dB | -44 |
| narrow | 40 / 90 / 80 | 25 ms, 500 Hz and 2 kHz | -44.1 dB | -42 |
| hot | 90 / 30 / 60 | 40 ms, 125 Hz and 8 kHz | -64.7 dB | -60 |

**Measured in the plugin:**

| | Result |
|---|---|
| Delay at 0.2 / 10 / 50 / 100 % | 2 / 102 / 512 / 1023 ms, within 0.5 ms |
| Delay with Sync | on the note, within 0.5 ms. Without a tempo as without Sync |
| Feedback at half | dies away |
| Hold | three rounds later as loud as before, within 0.2 dB |
| Stereo | the echoes are gone from the sum of both sides, more than 60 dB lower |
| Modulation | pitch up and down as calculated from the clock, within 4 cents |
| Cost, stereo 48 kHz | 1.7 % of a core |

Also checked: silence, clicks, left and right apart, broken input, block sizes, four sample rates.

## 7. Caveats and open questions

- **Not compared with a real one.** Everything is from drawings and published figures.
- **Two resistors are not readable for sure** on the scan of the service manual, R12 and R94. Both follow from the filters that they belong to.
- **20 Hz of the direct sound.** The sheet says ±0.5 dB, the drawing gives -3.4 dB with the input at -30 dB. The figure of the sheet may belong to the other two positions.
- **The clipping of the amplifiers** is ours. TL072 and TL074 clip hard, so it should be close.
- **How the envelope starts.** IC22 fills C62 as fast as it can. 2 ms is a guess.
- **Hiss.** The original's converters are quiet for their time, but not silent. We leave that out.

## 8. Sources

1. [Korg SDD-3000 service manual](https://www.florian-anwander.de/korg_sdd3000/Korg_SDD-3000_ServiceManual.pdf), on [Florian Anwander's page about the SDD-3000](https://www.florian-anwander.de/korg_sdd3000/): drawings with every part value, adjustments, clock, waveforms. A second copy is at [synthxl.com](https://www.synthxl.com/korg-sdd-3000/).
2. [Korg SDD-3000 owner's manual](https://www.synthxl.com/wp-content/uploads/2020/06/korg-SDD-3000-owners-manual.pdf): controls, specs, headroom lamps.
3. [Review of 1983, muzines](https://www.muzines.co.uk/articles/korg-sdd3000-digital-delay/2829), and [a second one](https://www.muzines.co.uk/articles/korg-sdd-3000/6004): how it was used and judged when it was new.
4. [Korg, SDD-3000 PEDAL specifications](https://korg.com/uk/products/effects/sdd3000_pedal/specifications.php): size of the box.
5. [Korg, SDD-3000 PEDAL](https://korg.com/sg/products/effects/sdd3000_pedal/features.php): photos, for the artwork.
