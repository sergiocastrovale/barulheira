# Enxame

<img src="images/enxame.webp" alt="Enxame" height="360">

Fuzz, locked oscillator and subharmonics after the EarthQuaker Devices Data Corrupter. Origins are explained in the [index](../README.md).

## How to use it

Use it to turn a guitar or bass into an old synthesizer: stacked intervals, sub-basses, lasers.

- **Place:** first, or right after a compressor. It needs a strong, clean signal, otherwise it loses the note.
- **Play:** one note at a time, cleanly muted. Chords give chaos, which can be the point.
- **Start simple:** bring up one voice at a time with Square, Sub and Osc, then choose the intervals.
- **Pitch and Rate:** Glide slides to each new note. Vibrato swings around it.
- **Between notes:** the Gate at the top of the window keeps it quiet.

| To get | Square / Sub / Osc | Osc Interval | Sub Interval | Pitch, Rate | Factory preset |
|---|---|---|---|---|---|
| A swarm of voices | 35 / 50 / 50% | x3 | /2 | Glide, 80% | Swarm |
| Laser sounds | 0 / 50 / 70% | x4 | /4 | Vibrato, 55% | Laser Descent |
| Synth bass | 0 / 60 / 0% | any | /2 | any | |

## 1. Exact model

| | |
|---|---|
| Maker and model | EarthQuaker Devices, Data Corrupter, "Modulated Monophonic Harmonizing PLL" |
| Circuit we follow | Madbean Pedals "Tone Virus" (2020), a clone with a public build document [1] |
| Is it the same? | Madbean calls it "based on the EQD Data Corrupter". Every control of the original's manual [2] exists in it and does what the manual says |
| Looks | Drawn after EarthQuaker's own photos of the Data Corrupter in black and white [6] |

It plays one note at a time. The manual promises "chaos" for chords.

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Input / output impedance | 1 MΩ / below 1 kΩ | manual [2] |
| Current | 26 mA at 9 V | manual [2] |
| Voices | Square, Subharmonic, Master Oscillator, mixed | manual [2] |
| Master Oscillator | eight intervals over three octaves, from the note, one or two octaves below it | manual [2] |
| Subharmonic | eight intervals "between one and three octaves below", of the note or of the oscillator | manual [2] |
| Frequency Modulator | Glide or Vibrato, with Rate | manual [2] |
| Weak signals | "will lead to poor tracking and gating" | manual [2] |

## 3. Circuit

The guitar is amplified until only a square wave is left. That square is one voice, and the clock of everything else. The oscillator is a phase locked loop: it is pushed up or down until its own wave, divided by the interval, rises together with the guitar's. The subharmonic is a counter.

### Analog part (all values: schematic [1])

| Part | Value | Function | In our model |
|---|---|---|---|
| R1, R2, C1 | 1 MΩ, 1 kΩ, 100 pF | Input, radio filter (1.6 MHz) | no, no effect on sound |
| C14, R3, IC1A | 100 nF, 1 MΩ, TL072 | Follower | yes, ideal op amp |
| C2, IC2D, R4 | 1 µF, CD4069UB, 470 kΩ | First amplifier | yes |
| C4, IC2E, R5, C3 | 100 nF, CD4069UB, 1 MΩ, 22 nF | Second amplifier, dulls the overtones | yes |
| C5, IC2F, R6 | 100 nF, CD4069UB, 470 kΩ | Third amplifier | yes |
| R7, IC3A | 10 kΩ, CD40106 | Switch with two thresholds: the square | yes |
| SQR, OSC, SUB | 100 kΩ linear | Levels | yes |
| C9 to C11, R15 to R17 | 1 µF, 10 kΩ | Into the mixer | yes |
| IC1B, R18, C12 | TL072, 10 kΩ, 470 pF | Mixer, cuts above 34 kHz | yes, clips at ±3.3 V |
| R19, C13, LVL | 1 kΩ, 1 µF, 100 kΩ log | Level | yes |

### Logic

| Part | Value | Function | In our model |
|---|---|---|---|
| IC4 | CD4024 | One and two octaves down for OSC ROOT | yes |
| IC7 | CD4046, phase comparator 2 | Compares the waves and pulls the control voltage up or down | yes |
| RATE | 500 kΩ log, as a variable resistor | How hard it pulls | yes |
| R13, C7 | 100 Ω, 2.2 µF | VIBRATO: nothing dampens the loop, so it swings around the goal | yes |
| R14, C8 | 10 kΩ, 2.2 µF | GLIDE: the loop is damped and settles | yes |
| C6, R10, R11 | 100 nF, 100 Ω, 10 MΩ | Range of the oscillator | R11 no, it only keeps a slow tick alive |
| R9, R12 | 1 MΩ, 47 kΩ | Around the oscillator | no |
| IC6 | CD4017 | Counts the oscillator: 1 to 8 | yes |
| IC5 | CD4017 | Counts for the sub: 2 to 9. Its output is high for one count, so the pulse gets narrower the lower the sub | yes |
| IC3B, IC3D | CD40106 | Turn both upside down | yes |

## 4. Controls

| Control | Default | Mapping | Origin |
|---|---|---|---|
| Square | 35 % | level | schematic |
| Sub | 50 % | level | schematic |
| Oscillator | 50 % | level | schematic |
| Level | 30 % | 100 kΩ log | schematic |
| Oscillator Interval | × 3 | see below | schematic |
| Sub Interval | ÷ 2 | see below | schematic |
| Rate | 80 % | 500 kΩ to 0, log pot. More is faster | schematic, direction derived from the drawing |
| Oscillator Root | Unison | ÷ 1, 2, 4 | schematic |
| Sub from Oscillator | off | what the sub counts | schematic |
| Vibrato | off | Vibrato or Glide | schematic |

Defaults are ours. They are about as loud as the clean signal.

| Position | Oscillator | Interval | Sub | Interval |
|---|---|---|---|---|
| 1 | × 1 | the root | ÷ 2 | 1 octave down |
| 2 | × 2 | 1 octave | ÷ 3 | 1 octave and a fifth |
| 3 | × 3 | 1 octave and a fifth | ÷ 4 | 2 octaves |
| 4 | × 4 | 2 octaves | ÷ 5 | 2 octaves and a major third |
| 5 | × 5 | 2 octaves and a major third | ÷ 6 | 2 octaves and a fifth |
| 6 | × 6 | 2 octaves and a fifth | ÷ 7 | 2 octaves and a minor seventh, 31 cents short |
| 7 | × 7 | 2 octaves and a minor seventh, 31 cents flat | ÷ 8 | 3 octaves |
| 8 | × 8 | 3 octaves | ÷ 9 | 3 octaves and a second |

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/enxame/Squarer.h` | The three amplifiers, as a circuit |
| `pedals/enxame/Voices.h` | The logic: square, oscillator, sub |
| `pedals/enxame/EnxameCircuit.h` | Both together, and the mixer |
| `pedals/enxame/Enxame.cpp` | Knobs, switches, layout |
| `core/dsp/Section.h` | `CmosInverter`, made for this pedal |
| `render/pedals/enxame.json` | The looks, measured on the photos |

- The logic goes from event to event. Moments lie between our steps, so notes stay in tune and do not jitter.
- The moment when the square switches is taken one amplifier earlier, where the voltage moves 20 times slower and can be read far better.
- Each voice is averaged over two steps, and the clipping of the mixer over one. That keeps overtones of the edges from folding back.
- 4× oversampling at 44.1 and 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| CD4069UB | 0.44 mA/V², threshold 1.7 V, 3 % more current per volt | derived from its data sheet [3], figure 3: 4.8 mA at the middle of 10 V, current between 1.9 and 8.4 V. The 3 % are ours, for a gain of about 20 |
| Thresholds of the CD40106 | 5.3 V and 3.25 V | derived from its data sheet [4] (2.3 V apart at 10 V, 0.9 V at 5 V), scaled to 9 V |
| Oscillator, frequency against voltage | square law, 0.5 mA/V² above 1.3 V, 0.7 µC for one wave | ours. R10 is a hundred times smaller than the data sheet of the CD4046 allows, so no curve applies |
| Highest frequency | 8 kHz | ours |
| Output resistance of the comparator | 400 Ω | ours |

| Control voltage | Oscillator |
|---|---|
| 1.75 V | 138 Hz |
| 2.0 V | 327 Hz |
| 2.5 V | 921 Hz |
| 3.0 V | 1774 Hz |
| 4.0 V | 4148 Hz |

### Differences in the looks

- Other names, in similar letters. The maze at the bottom is our own drawing in the manner of the original.
- The two white knobs click into the eight places of their tables, and Root points at its three lines, as on the original.
- The box is as high as all our pedals, and the camera leans 12 degrees towards the player.

## 6. Checks

`tests/TimePedalTests.cpp`, groups "Enxame", "Enxame circuit" and "Enxame cost". The amplifiers are compared with SPICE (`tests/spice/enxame.py`), the logic by what comes out.

| Case | Note, peak voltage | Difference to SPICE | Test limit | What the capacitances of the chip change |
|---|---|---|---|---|
| loud | 110 Hz, 0.4 V | -91.3 dB | -80 | -64.5 dB |
| soft | 329.6 Hz, 4 mV | -98.9 dB | -88 | -71.2 dB |
| tiny | 196 Hz, 0.2 mV | -124.9 dB | -110 | -83.9 dB |

| Check | Limit | Measured |
|---|---|---|
| All 8 oscillator and 8 sub positions, all roots | within 3 cents | passes |
| Oscillator follows 41 Hz to 1318 Hz | within 3 cents | passes |
| Glide of an octave | 0.04 to 0.5 s at Rate 30 %, below 0.03 s at 100 % | 0.06 s and 0.02 s |
| Vibrato at Rate 50 % after an octave | swings by more than 100 cents, below 10 in Glide | 298 and 3 cents, about 10 swings a second |
| Unwanted sound, mixer clipping, 110 / 440 / 1318.5 Hz | -58 / -50 / -45 dB | -62 / -54 / -49 dB |
| The same without clipping | -80 / -74 / -57 dB | -87 / -80 / -61 dB or better |
| CPU, stereo at 48 kHz | 9 % of one core | 2.7 % on Linux, 3.0 % on Windows, both with AVX2 |

## 7. Caveats

- Nobody has compared it with a real Data Corrupter, and nobody has judged it by ear yet.
- The curve of the oscillator is our estimate. It decides how long a glide takes and how fast the vibrato swings. If either feels wrong, change `beta` in `Voices::hertz()`: a smaller value makes both slower.
- In Vibrato with Rate fully right the loop never settles. The circuit asks for that, but we have no recording to compare.
- When a note ends the oscillator falls, and the next note pulls it up from below. This is how the loop works, and part of the glide.
- The noise of a real guitar cable makes the original sputter between notes. Ours only does that if the input has noise.

## 8. Sources

1. Madbean Pedals, Tone Virus build document, 2020: https://madbeanpedals.com/projects/_folders/FilterMod/pdf/ToneVirus.pdf
2. EarthQuaker Devices, Data Corrupter manual R4: https://www.earthquakerdevices.com/s/EQD-Data-Corrupter-Manual-R4-WEB.pdf
3. Texas Instruments, CD4069UB data sheet (SCHS054E): https://www.ti.com/lit/ds/symlink/cd4069ub.pdf
4. Texas Instruments, CD40106B data sheet: https://www.ti.com/lit/ds/symlink/cd40106b.pdf
5. Texas Instruments, CD4046B data sheet: https://www.ti.com/lit/ds/symlink/cd4046b.pdf
6. EarthQuaker Devices, Data Corrupter: https://www.earthquakerdevices.com/data-corrupter (photos from above, for the artwork)
