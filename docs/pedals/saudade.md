# Saudade

<img src="images/saudade.webp" alt="Saudade" height="360">

Analog delay after the Electro-Harmonix Memory Toy. Origins are explained in the [index](../README.md).

## How to use it

Use it for a warm echo that stays behind your playing, a short doubling, or repeats that run away.

- **Place:** after distortion and before reverb. In front of distortion the repeats melt together.
- **Blend:** 25 to 40% keeps the echo behind you. 100% is echo only.
- **Feedback:** near the end it feeds itself and grows louder. Turn it back down, or play the Delay knob: it bends the pitch.
- **Mod:** adds a slow chorus to the repeats.
- **Sync:** makes the delay the closest note length at the tempo of the song, so the repeats fall into the rhythm. In the app that is the tempo in the bottom row.
- **Switched off**, the repeats ring on, except with Feedback above 85%, where they would not end: then they fade within 2 seconds. [More](../live.md#echoes-ring-on)

| To get | Delay | Blend | Feedback | Mod | Factory preset |
|---|---|---|---|---|---|
| Warm echo | 350 ms | 38% | 58% | on | Old Echo |
| Doubling | 80 ms | 40% | 0% | off | |
| Runaway repeats | to taste | 50% | near 100% | to taste | |
| Dotted eighths at 120 BPM | 375 ms, Sync on | 45% | 40% | off | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Electro-Harmonix, EH Memory Toy, analog delay with modulation |
| Version | Any. The circuit board has at least two versions: early units lack one trimmer (others [4]) |
| Circuit we follow | The Electro-Harmonix Deluxe Memory Man in its big enclosure, as traced and rebuilt by madbeanpedals in "Total Recall" (first published 2015, document © 2024, updated 10 March 2025). Part numbers below are madbean's |
| Why this one | No schematic of the Memory Toy is public. Its manual says it is based on the Deluxe Memory Man circuit [1], and that circuit is well documented |
| Looks | Drawn after the maker's own photo of the Memory Toy [6], not of the Deluxe Memory Man |

What we take from where:

| From the Memory Toy | From the Deluxe Memory Man |
|---|---|
| Delay range, controls, number of delay stages, speed and kind of modulation, true bypass | Filters, compander, feedback path, mixing of the clean signal |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Delay time | 30 to 550 ms | manual [1] |
| Blend | 100 % clean to 100 % delayed | manual |
| Feedback | oscillates by itself at high settings | manual |
| Mod switch | slow modulation of the delay time, like the chorus of the Deluxe Memory Man | manual |
| Input impedance | 1 MΩ | manual |
| Bypass | true bypass | manual |

Figures of related pedals:

| Item | Value | Source |
|---|---|---|
| Delay chips of the Memory Boy, the Toy's sibling | four BL3208A, 2048 stages each | repair log [5] |
| Its other chips | SA571 compander, TL074, LM324, 4558, LM13700, HEF4011 | repair log |
| Its clock | about 5 to 100 kHz, about 800 to 40 ms | measured in the repair log |
| Deluxe Memory Man clock, madbean's build | 8.35 to 76.97 kHz | measured by madbean [2] |

## 3. Circuit

Signal path of the Deluxe Memory Man: input amplifier, mixer with the feedback, compressor, low-pass filter, delay chips, low-pass filters, expander, output amplifier, Blend.

### Parts (all values: schematic, Total Recall)

**Input and mixer**

| Part | Value | Function |
|---|---|---|
| R1, C1, R2 | 2.2 MΩ, 100 nF, 100 kΩ | Input |
| IC1A, R3, LEVEL, C2 | ½ 4558, 22 kΩ, 1 MΩ audio, 27 pF | Input amplifier |
| C3, R4 | 47 µF, 47 kΩ | Clean signal to Blend |
| R6, C4 | 100 kΩ, 1.2 nF | Signal into the mixer, with treble boost |
| R46, C33 | 100 kΩ, 22 nF | Feedback into the mixer |
| IC1B, R7, R8, C5 | ½ 4558, 200 kΩ, 200 kΩ, 1 µF | Mixer amplifier, × 2 |

**Compressor and filter before the chips**

| Part | Value | Function |
|---|---|---|
| C6 | 220 nF | Coupling |
| IC2A | ½ NE570 | Compressor |
| R9 | 68 kΩ | In parallel with an internal resistor |
| R10, R11, C7 | 68 kΩ, 68 kΩ, 10 µF | Resting voltage |
| C8 | 1 µF | Averages the level |
| C9, C10 | 100 nF, 4.7 µF | Coupling and stability |
| R12, R13 | 24 kΩ, 51 kΩ | Divider |
| IC3A, R14, C11, C12, R15, R16 | ½ 4558, 16 kΩ, 2.7 nF, 2.7 nF, 33 kΩ, 33 kΩ | Low-pass filter |
| R17, C13 | 1 kΩ, 33 nF | One more pole |

**Delay chips**

| Part | Value | Function |
|---|---|---|
| IC8, IC9 | MN3005, 4096 stages each | Delay |
| C14, R18, R19, BIAS1 | 1 µF, 6.8 kΩ, 82 kΩ, 100 kΩ trimmer | Bias of the first chip |
| R20, R21, R22 | 2.4 kΩ, 2.4 kΩ, 100 kΩ | Its output |
| IC4B, C15, R23, R24, R25, GAIN1, BIAS2 | ½ 4558, 1 µF, 100 kΩ, 6.8 kΩ, 39 kΩ, two 100 kΩ trimmers | Amplifier between the chips, × 0.39 to 1.39 |
| BAL, R26 | 5 kΩ trimmer, 100 kΩ | Cancels the clock at the second chip's output |
| IC4A, C16, R27, R28, GAIN2 | ½ 4558, 220 nF, 680 kΩ, 100 kΩ, 100 kΩ trimmer | Amplifier after the chips, × 0.15 to 0.29 |

**Filters after the chips and expander**

| Part | Value | Function |
|---|---|---|
| IC3B, R29, R30, C17, C18, R31, R32 | ½ 4558, 16 kΩ, 16 kΩ, 2.7 nF, 2.7 nF, 33.2 kΩ, 24.3 kΩ | Low-pass filter with a peak |
| R33, C20 | 470 Ω, 47 nF | One more pole |
| IC5A, R34, R35, C21, C22, R36, R37 | ½ 4558, 15 kΩ, 16 kΩ, 2.7 nF, 2.7 nF, 15 kΩ, 39 kΩ | Low-pass filter |
| C24 | 1 µF | Coupling |
| IC2B, R40, C25, R39, R38, C26 | ½ NE570, 7.5 kΩ, 1 µF, 1.5 MΩ, 11 kΩ, 3.9 nF | Expander |

**Output and feedback**

| Part | Value | Function |
|---|---|---|
| IC5B, R42, R43, C28, R44, C29 | ½ 4558, 240 kΩ, 180 kΩ, 150 pF, 330 kΩ, 120 pF | Output amplifier with treble cut |
| C30, BLEND | 10 µF, 10 kΩ linear | Blend |
| R5 | 150 Ω | Output |
| C31, R45, C32 | 470 nF, 1 kΩ, 47 nF | Feedback coupling and treble cut |
| FDBK | 10 kΩ audio | Feedback |

**Clock, modulation, supply**

| Part | Value | Function |
|---|---|---|
| IC7, C40, DELAY | CD4047, 240 pF, 100 kΩ linear | Clock oscillator |
| R56 | 8.2 kΩ | Smallest clock resistance |
| IC6 with R49 to R52, C35, C36 | 4558, 13 kΩ, 910 kΩ, 910 kΩ, 120 kΩ, 2.2 µF, 470 nF | Slow oscillator: chorus with C35, vibrato with C36 |
| MOD, R53, C37 | 100 kΩ linear, 7.5 kΩ, 2.2 µF | Modulation depth |
| D4, R54, R55, C38, C39 | 1N4001, 27 kΩ, 27 kΩ, 1 nF, 1 nF | Diode used as a variable capacitor on the clock |
| D1, D2, 79L15 | 1N5817, 20 V Zener, -15 V regulator | Supply |
| Q1 | 2N5087 | Overload light |

### What the stages compute to (derived)

| Stage | Value |
|---|---|
| Input amplifier | × 0.22 to 10.2 (-13 to +20 dB) |
| Treble boost of the mixer | from 1.33 to 2.65 kHz |
| Filter before the chips | gain × 1.36, 3.65 kHz with Q 1.01, then 4.8 kHz |
| First filter after the chips | gain × 2.37, 3.68 kHz with Q 1.58, then 7.2 kHz |
| Second filter after the chips | gain × 1.38, 3.80 kHz with Q 0.61 |
| Output amplifier | × 0.75 |
| Feedback treble cut R45, C32 | 3.4 kHz |
| Slow oscillator | 0.95 Hz (chorus), 4.4 Hz (vibrato) |
| Compander unity level | 0.775 V, averaged with 10 ms |

Delay = stages / (2 × clock):

| | Stages | Clock | Delay |
|---|---|---|---|
| Deluxe Memory Man, measured clock | 8192 | 8.35 to 76.97 kHz | 491 to 53 ms |
| Memory Toy, from its delay range | 8192 | 7.45 to 136.5 kHz | 550 to 30 ms |

At 550 ms the chips take only 7450 samples per second, so everything above 3.7 kHz folds back. The filters are only partly closed there. That is why long repeats sound grainy, on the original too.

### Calibration of the original

Howard Davis wrote a calibration procedure for the Deluxe Memory Man in 1978. David Morrin edited and published it [3], and madbean prints that version [2]. We use its figures as targets.

| Point | Figure |
|---|---|
| Input of the first chip, frequency response | flat to about 900 Hz, up to about 2.5 dB more near 2.5 kHz, back to the start near 3.8 kHz, then falling steeply |
| Output of the chips | at least 3.8 V peak to peak before clipping |
| Whole delay path, longest delay | no peaks, flat to 2.5 kHz, -3 dB near 3.2 kHz, slight aliasing |
| Whole delay path, shortest delay | about 3 dB up at 2.5 kHz, falling steeply above 3.5 kHz |
| Compander | same level at NE570 pin 7 and at pins 14 and 15 |
| Expander | 1.0 V peak to peak at pins 14 and 15 (250 Hz) gives 0.6 to 0.8 V at pin 10 |
| Feedback fully up | runs away |
| Blend at the middle | clean and delayed signal cancel in a comb pattern |

## 4. Controls

| Control | Original | Mapping | Origin |
|---|---|---|---|
| Delay | 30 to 550 ms | time grows evenly with the knob | range from the manual; the even spread follows from the CD4047 clock with a linear pot |
| Blend | clean to delayed | linear crossfade | manual; 10 kΩ linear in the Deluxe Memory Man |
| Feedback | none to self-oscillation | 10 kΩ audio | manual; pot from the Deluxe Memory Man |
| Mod | on/off | fixed speed and depth | manual |
| Sync | none | Delay jumps to the closest note, dotted ones included, that is between 30 and 550 ms | ours: the Memory Toy has no tempo |

Internal trimmers of the Memory Toy, as worked out by owners [4]:

| Trimmer | Function |
|---|---|
| 1, 2, 3, 5 | Bias of delay chips 1 to 4 |
| 4 | Loop gain of the feedback |
| 6 | Cancels the clock |
| 7 | Overall gain. Missing on early units |
| 8 | Modulation depth, marked "Mod Depth" on the board |

The Toy has no input level knob and no choice between chorus and vibrato.

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/saudade/SaudadeCircuit.h` | The circuit, part by part |
| `pedals/saudade/Saudade.cpp` | Knobs, defaults, layout |
| `core/NoteLength.h` | The closest note for Sync |
| `core/dsp/BucketBrigade.h` | The delay chips |
| `core/CircuitStage.h`, `core/dsp/Netlist.h`, `core/dsp/Section.h` | Oversampling and the equations of the circuit |
| `render/pedals/saudade.json` | The looks, measured on the photos |

- Runs at about 192 kHz: 4× below 60 kHz, 2× at 88 and 96 kHz, 1× above.
- **Five networks** in a row: mixer with the feedback pot (C31, R45, C32, FDBK, C33, R46, R6, C4), coupling of the compressor (C6), filter before the chips, filters after them, output amplifier (R42 to R44, C28, C29). Op amps count as perfect, the signals are far inside their limits.
- **Compander:** gain cells controlled by the average of the rectified signal, as in the data sheet of the NE570. The compressor's output level is the square root of its input level, the expander undoes that. This gives the soft swell and the breathing of the repeats.
- **Delay chips:** 4096 samples (8192 stages). They sample at the moments of their own clock, 7450 times per second at the longest delay, so the grain of long repeats comes out by itself.
- **Clean signal:** does not pass the circuit, only Blend and the output gain.

| Constant | Value | Origin |
|---|---|---|
| Delay | 30 + 520 × knob ms | manual for the range, derived for the even spread |
| NE570 | 20 kΩ parallel to 68 kΩ at the compressor's input and the expander's gain cell, plus R40; unity level 1.4 V average; averaging 10 ms | schematic and data sheet |
| Lowest level the compressor follows | 1 mV | ours |
| Taken from the expander's control by R39 | 6 mV | derived: makes the end of a repeat drop a little faster |
| Limit of the NE570 | 4 V | ours |
| Limit of the chips | bends towards 1.3 V | ours, for a supply of 9 V instead of 15 V |
| Charge left behind in the chips | 0.14 | fitted to the calibration sheet: -3 dB at 3.2 kHz at the longest delay |
| Trimmers before and after the chips | cancel the gain of the filters | the calibration sheet: same level on both sides of the compander |
| Output gain | × 1.41 | ours: as loud as bypass with Blend at half |
| Modulation | triangle, 0.5 Hz, ±2 % of the delay | speed: measured on a Memory Boy [5]. Depth: ours |

Left out on purpose: hiss, clock whine. The echo is in phase with the clean signal; the calibration sheet's comb pattern depends on where the output is taken.

### Differences in the looks

- Other names, in similar letters.
- A second lever for Sync, beside the one for Mod. The original has no tempo.
- The box is as high as all our pedals, and the camera leans 12 degrees towards the player.

## 6. Checks

`tests/TimePedalTests.cpp`, groups "Saudade", "Saudade circuit" and "Saudade cost".

**Against the calibration sheet of 1978**, at the pins it names (NE570 pins 14 and 15), compared with 700 Hz:

| Point | Sheet | Test accepts |
|---|---|---|
| Longest delay, 2.5 kHz | flat | -2.5 to +1 dB |
| Longest delay, 3.2 kHz | -3 dB | -6 to -2 dB |
| Shortest delay, 2.5 kHz | about +3 dB | +1 to +4 dB |
| Shortest delay, 4.5 kHz | steep fall above 3.5 kHz | below -8 dB |
| Feedback fully up | runs away | oscillates, bounded |

Before the chips the sheet asks for a flat response to 900 Hz, about +2.5 dB at 2.5 kHz and 0 dB at 3.8 kHz. The filter alone gives +0.1, +0.3 and -2.4 dB. The treble boost of the mixer adds 0.6, 1.9 and 2.4 dB, because the compressor halves it in dB. Together: +0.7, +2.2 and 0 dB (derived).

**Against ngspice** (`tests/spice/saudade.py`): all filters part by part, the NE570 as equations, the chips as an ideal delay, modulation off. Plucked notes:

| Case | Note, peak voltage | Delay / Blend / Feedback | Difference to SPICE | Test limit |
|---|---|---|---|---|
| guitar | 196 Hz, 0.25 V | 0 / 50 / 60 | -47.5 dB | -44 |
| wet | 330 Hz, 0.10 V | 2 / 100 / 80 | -33.7 dB | -31 |
| hot | 110 Hz, 1.0 V | 0 / 100 / 30 | -50.3 dB | -46 |
| quiet | 440 Hz, 10 mV | 1 / 70 / 0 | -36.8 dB | -34 |

**Measured in the plugin:**

| | Result |
|---|---|
| Delay at 0 / 50 / 100 % | 30 / 290 / 550 ms, within 1.5 ms |
| Delay with Sync | on the note, within 1.5 ms. Without a tempo as without Sync |
| Feedback at half | dies away |
| Feedback where it starts to oscillate | about 91 % (at 186 ms) |
| Everything that is neither the note nor a harmonic, 300 Hz to 1 kHz at 0.8 V | -74 dB |
| Modulation at the longest delay | between 20 and 60 cents each way |
| Cost, stereo 48 kHz | 1.0 % of a core |

Also checked: silence, clicks, left and right apart, broken input, block sizes, four sample rates.

## 7. Caveats and open questions

- **The circuit is a relative's.** Every part value above is from the Deluxe Memory Man, which runs its audio circuit on 15 V and uses different delay chips. How far the Toy's filters differ is unknown.
- **Four BL3208 in the Toy** is a conclusion. The Memory Boy has them, David Morrin writes that the Toy came out with the new Shanghai Belling (BL) chips [3], owners describe test points BBD1 to BBD4, and 8192 stages fit the delay range.
- **Modulation speed.** About 0.5 Hz, taken from the Memory Boy's chorus setting [5]. The Deluxe Memory Man runs at 0.95 Hz. Nobody has published a measurement of the Toy.
- **Modulation depth is unknown.** It is a trimmer, and owners complain that it is set too deep at long delays. Whatever the code uses is our choice.
- **Units vary widely.** Owners report factory trimmers far from their best settings: some oscillate at full feedback, some do not; some whine at long delays.
- **Hiss and clock whine** belong to the original at long delays. We leave them out on purpose.
- **Owners disagree on the trimmers.** One forum post gives 1 to 4 for the delay chips, 5 for the output and 6 for the balance. We follow the procedure with an oscilloscope.
- **The repair log is about the Memory Boy**, not the Toy.

## 8. Sources

1. [Memory Toy manual, Electro-Harmonix](https://www.ehx.com/wp-content/uploads/2023/03/ehx-memory-toy.pdf): ranges, controls, the statement about the Deluxe Memory Man.
2. [madbeanpedals, Total Recall](https://madbeanpedals.com/projects/_folders/Delay/pdf/TotalRecall24.pdf): every part value, clock measurements, the calibration figures.
3. [David Morrin, Electro-Harmonix Memory Man](https://sites.google.com/site/davidmorrinoldsite/home/trouble/troubleeffects/electro-harmonix-memory-man): history of the pedals and chips, link to Howard Davis's calibration figures.
4. Trimmers: [calibration procedure by atomiumamps](https://www.tumblr.com/atomiumamps/97652543611/eh-memory-toy-calibration-procedure-this-is-my), and the Electro-Harmonix forum: [Memory Toy trims](https://www.ehx.com/topic/memory-toy-trims/), [page 2](https://www.ehx.com/topic/memory-toy-trims/page/2/), [messed-up trims](https://www.ehx.com/topic/memory-toy-with-messed-up-trims/), [modulation doesn't work](https://www.ehx.com/topic/memory-toy-modulation-doesnt-work/).
5. [False Electronics, Memory Boy repair](https://falseelectronics.blogspot.com/2016/04/electro-harmonix-memory-boy-1.html): chips, clock range, modulation speed.
6. [Electro-Harmonix, Memory Toy](https://www.ehx.com/products/memory-toy/): photo, for the artwork.
