# Pelo

<img src="images/pelo.webp" alt="Pelo" height="360">

Fuzz after the Electro-Harmonix Sovtek Deluxe Big Muff Pi. Origins are explained in the [index](../README.md).

## How to use it

Use it for long, thick fuzz on guitar, or for bass fuzz that keeps its low end.

- **Place:** after a compressor, before modulation, echo and reverb.
- **Blend:** the key to bass. In the middle, clean and fuzz are equally strong, and the clean half carries the lows. For guitar, leave it at 100%.
- **Mids:** this kind of fuzz has weak mids and can disappear in a band. Step on Mids and raise them between 700 and 1000 Hz to be heard.
- **Wicker:** brighter and rawer.
- **Gate:** silences the hiss between notes. Fully left is off.

| To get | Sustain | Tone | Blend | Mids | Factory preset |
|---|---|---|---|---|---|
| Wall of fuzz | 85% | 42% | 100% | off | Russian Wall |
| Raw and present | 45% | 55% | 100% | +4 dB at 900 Hz, Wicker on | Open Wicker |
| Bass fuzz | 50% | 40% | 50% | +5 dB at 750 Hz | Bass Grit |

## 1. Exact model

| | |
|---|---|
| Maker and model | Electro-Harmonix, Sovtek Deluxe Big Muff Pi |
| Version | The current pedal, as described on the maker's product page and in its manual |
| Fuzz circuit we follow | Kit Rae's traced schematic "Version 7B All Green Civil War / Version 7C Tall Font Green Russian". Part numbers below are his |
| Why this one | No schematic of the Deluxe is public. The maker says the pedal combines the "Civil War" / "Tall Font" Green Russian Big Muff with the controls of the Deluxe Big Muff Pi [1], and Kit Rae's schematic is that circuit |
| Looks | Drawn after the maker's own photos of the Sovtek Deluxe Big Muff Pi, cream and blue [1] |

So the pedal has two halves of very different quality: the **fuzz** is modelled part by part, and **gate, mids, blend and Wicker** follow the manual only.

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Input impedance | about 130 kΩ with the internal buffer switched off (factory setting), 1 MΩ with it on | manual [2] |
| Output impedance | 300 Ω | manual |
| Supply | 9 V, 22 mA, 12 V at most | manual |
| Blend | equal parts at noon | manual |
| Mids | ±10 dB, 310 Hz to 5 kHz, two widths, small volume lift when on | manual |
| High Q | a little louder than Low Q | manual |
| Gate | off when fully left | manual |
| Wicker | opens the high-frequency filters | manual, product page |
| Expression jack | 0 to 5 V, moves the Mids frequency | manual |
| Internal trimmers | three: High Q amount, High Q volume, volume with Mids on | manual |

## 3. Circuit

Signal path of the fuzz: input booster, Sustain, first clipping stage, second clipping stage, Tone, output stage, Volume.

### Parts of the fuzz (all values: schematic, Kit Rae)

| Part | Value | Function | In our model |
|---|---|---|---|
| R2 | 39 kΩ | Input series | yes |
| C1 | 0.1 µF | Input coupling | yes |
| Q4, R14, R9, R13, R22 | 100 kΩ, 470 kΩ, 12 kΩ, 390 Ω | Input booster: base to ground, feedback, collector, emitter | yes |
| C10A + C10B | 1 nF + 1 nF in series = 500 pF | Its treble cut | yes |
| C4 | 0.1 µF | Coupling | yes |
| R24 | 100 kΩ linear | SUSTAIN | yes |
| R23 | 1 kΩ | Smallest Sustain resistance | yes |
| C5, R19 | 0.1 µF, 10 kΩ | Coupling | yes |
| Q3, R20, R17, R18, R21 | 100 kΩ, 470 kΩ, 12 kΩ, 390 Ω | First clipping stage | yes |
| C12A + C12B | 500 pF | Its treble cut | yes |
| C6, D3, D4 | 47 nF, two silicon diodes | Its clipping, across the feedback | yes |
| C13, R12 | 0.1 µF, 10 kΩ | Coupling | yes |
| Q2, R16, R15, R11, R10 | 100 kΩ, 470 kΩ, 12 kΩ, 390 Ω | Second clipping stage | yes |
| C11A + C11B | 500 pF | Its treble cut | yes |
| C7, D1, D2 | 47 nF, two silicon diodes | Its clipping | yes |
| C9, R5 | 3.9 nF, 22 kΩ | Tone, bright side | yes |
| R8, C8 | 20 kΩ, 10 nF | Tone, dark side | yes |
| R25 | 100 kΩ linear | TONE | yes |
| C3 | 0.1 µF | Coupling | yes |
| Q1, R7, R3, R6, R4 | 470 kΩ, 100 kΩ, 10 kΩ, 2.7 kΩ | Output stage | yes |
| C2 | 0.1 µF | Output coupling | yes |
| R26 | 100 kΩ linear | VOLUME | as a load; the level itself is a digital gain |
| C14 | 20 µF on the drawing, 22 µF in the text | Supply filter | no |
| R1, LED | 1.5 kΩ | Status light | no |

### What the stages compute to (derived)

| Stage | Value |
|---|---|
| Booster and clipping stages, gain without load | 12 kΩ / 390 Ω, about 31 (30 dB) |
| Output stage | 10 kΩ / 2.7 kΩ, about 3.7 (11 dB) |
| Treble cut 470 kΩ, 500 pF | 677 Hz |
| Tone, dark side R8, C8 | 796 Hz low-pass |
| Tone, bright side C9, R5 | 1.86 kHz high-pass |
| Between the two | the mid scoop every Big Muff has |

### Values that were in doubt

| Value | Variants | Decision |
|---|---|---|
| Treble-cut capacitors | First Civil War edition 430 pF, second edition and all Tall Fonts 500 pF, later Bubble Font and Black Russian 470 pF [3] | 500 pF, as the drawing we follow. The corner moves from 677 to 721 Hz with 470 pF and 788 Hz with 430 pF |
| R2 | usually 39 kΩ, sometimes 43 kΩ | 39 kΩ |
| R8 | almost always 20 kΩ, sometimes 22 kΩ | 20 kΩ |
| Emitter resistor of Q3 | One layout page [4] shows 100 Ω, the trace 390 Ω | 390 Ω. Kit Rae names 390 Ω as a mark of this version |
| Transistors | unmarked, or Russian KT3102E. The page names 2N5089 or 2N5210 as near equivalents | 2N5089 |
| Diodes | Russian KD521A, KD521V or 2D510A. Drawn as 1N914 | 1N914 / 1N4148 |
| Pots | usually linear 100 kΩ, sometimes 150 kΩ | linear 100 kΩ |

### Gate, mids, blend, Wicker

No circuit is known. Wicker is modelled as the maker describes the same switch on the Big Muff with Tone Wicker [8]: it opens three high-frequency filters, which can only be the three 500 pF capacitors.

## 4. Controls

| Control | Range | Default | Mapping | Origin |
|---|---|---|---|---|
| Volume | 0 to 100 % | 25 % | digital gain, 0 to 1 | taper from the trace (linear) |
| Blend | 0 to 100 % | 100 % | clean to fuzz, equal parts at 50 % | manual |
| Tone | 0 to 100 % | 50 % | 100 kΩ linear | schematic |
| Sustain | 0 to 100 % | 60 % | 100 kΩ linear, plus R23 | schematic |
| Gate | 0 to 100 % | 0 % | off at 0, then -75 to -25 dBFS, linear in dB | off position from the manual, range ours |
| Mids | ±10 dB | 0 dB | linear in dB | manual |
| Freq | 310 Hz to 5 kHz | 1 kHz | | manual |
| Wicker | on/off | off | the three treble cuts fade out in 10 ms | product page; fade ours |
| High Q | on/off | off | Q 0.8 or 4.0 | the switch from the manual, the numbers ours |
| Mids On | on/off | off | 10 ms fade | manual; fade ours |

The clean signal is boosted by 4 before Volume, so it passes at its original level with Volume at 25 % (ours). Defaults are ours.

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/pelo/FuzzCore.h` | The fuzz circuit, part by part |
| `core/dsp/Circuit.h` | Solves the chain of networks and transistor stages |
| `pedals/pelo/MidsEq.h` | Mids section |
| `core/dsp/NoiseGate.h` | Gate, shared with the gate of the board |
| `pedals/pelo/Pelo.cpp` | Knobs, blend, order of the parts |
| `render/pedals/pelo.json` | The looks, measured on the photos |

- All four transistors are solved together, because each stage loads the one before it.
- Runs at 16× below 60 kHz, 8× below 120 kHz, 4× above: about 700 kHz. Normally one step covers four samples. With Wicker open, a step is split into four wherever a collector moves more than 0.15 V, because the edges are then up to 50 times faster.
- While left and right are identical, the circuit is solved once and copied.
- Output = Volume × gate × (blend of clean × 4 and fuzz after Mids). The clean path is delayed to match the fuzz.

| Constant | Value | Origin |
|---|---|---|
| Transistor 2N5089 | IS 5.911e-15, gain 1122, ISE 5.911e-15, NE 1.394, Early voltage 62.37 V, reverse gain 1.271, collector-base capacitance 2.5 pF | a published SPICE model of the 2N5089, reduced to these terms. The file it came from was not recorded |
| Diodes | IS 2.52 nA, N 1.752, 4 pF each | as in the [index](README.md) |
| Supply | 9 V | manual |
| Mids width | Q 0.8 (low), 4.0 (high) | ours |
| Mids volume lift | 0.8 dB (low), 1.5 dB (high) | ours; the manual only says it exists |
| Gate timing | opens 0.5 ms, holds 30 ms, closes 6 ms, level release 25 ms, 4 dB hysteresis | ours. A review of the plain Deluxe Big Muff [7] says its gate cuts off abruptly |

Left out: the input buffer switch, because an audio interface already buffers the guitar; the expression jack, because Freq can be automated; the internal trimmers; supply filter, noise.

### Differences in the looks

- Other names, in similar letters. The Russian word is the one of the original.
- The mark of the expression jack is left out, as is the jack.
- The box is as high as all our pedals, and the camera leans 12 degrees towards the player.
- The name is one word, with a spiral instead of the π.

## 6. Checks

`tests/PeloTests.cpp`. References from `tests/spice/pelo.py`, fuzz circuit only. All inputs are plucked notes.

| Case | Note, peak voltage | Sustain / Tone, Wicker | Output peak | Difference to SPICE | Test limit | What finer device models change |
|---|---|---|---|---|---|---|
| guitar | 196 Hz, 0.25 V | 70 / 50, closed | 1.379 V | -60.0 dB | -58 | -48.4 dB |
| bass | 41.2 Hz, 0.4 V | 100 / 30, closed | 4.012 V | -68.8 dB | -65 | -48.1 dB |
| wicker | 329.6 Hz, 0.15 V | 50 / 80, open | 1.136 V | -57.4 dB | -50 | -50.1 dB |
| quiet | 110 Hz, 4 mV | 0 / 50, closed | 0.062 V | -62.5 dB | -60 | -39.2 dB |
| hot | 82.4 Hz, 2 V | 100 / 100, open | 2.304 V | -63.5 dB | -60 | -49.6 dB |

| Check | Limit | Measured |
|---|---|---|
| Aliasing, -12 dBFS tone at 440 / 1318.5 / 2637 Hz, Wicker closed | -65 / -55 / -48 dB | about -103 to -125 / -73 to -79 / -70 to -75 dB |
| The same, Wicker open | the same | about -73 to -76 / -61 to -63 / -50 to -55 dB |
| Sustain: a note 30 dB quieter comes out | less than 10 dB quieter | passes |
| Tone tilts the spectrum | more than 25 dB | passes |
| Wicker opens 9.9 kHz | more than 6 dB | passes |
| Mids level at the set frequency | ±0.3 dB | passes |
| Gate silences hiss | below -120 dB | passes |
| Switches | no click above -60 dB | passes |
| Processing cost, stereo 48 kHz | 20 % of a core | 9.2 %, 9.5 % with Wicker open, both with AVX2 |

## 7. Caveats and open questions

- **Never compared with a real Sovtek Deluxe.** We rely on the maker's statement that the fuzz is the Green Russian circuit. The Deluxe may use other part values, transistors or an added buffer.
- **Gate and mids are guesses in detail.** Timing, thresholds, widths and lift were chosen by judgement within the ranges of the manual.
- **Position of gate and mids.** Neither the manual nor the reviews say where they sit. We put Mids after the fuzz, and let the gate listen to the input and act on the output.
- **Wicker.** That it removes the three 500 pF capacitors completely is a conclusion from a sentence about another pedal. The real switch may leave small capacitors in place.
- **Input impedance.** Our source has none. A guitar straight into 130 kΩ loses some treble; that is not modelled.
- **Units vary.** Kit Rae reports owning dozens and that all sound slightly different.

## 8. Sources

1. [Electro-Harmonix, Sovtek Deluxe Big Muff Pi](https://www.ehx.com/products/sovtek-deluxe-big-muff-pi/): which circuit is inside, features, and the photos for the artwork.
2. [Manual, hosted by Thomann](https://images.static-thomann.de/pics/atg/atgdata/document/manual/454336_en.pdf): impedances, ranges, switch behaviour, trimmers.
3. [Kit Rae, Big Muff Pi versions, part 3](http://www.bigmuffpage.com/Big_Muff_Pi_versions_schematics_part3.html): the schematic, variants, transistor and diode types. [Part 4](http://www.bigmuffpage.com/Big_Muff_Pi_versions_schematics_part4.html): later versions.
4. [Perf and PCB Effects Layouts, EHX Big Muff Green Russian](https://effectslayouts.blogspot.com/2015/01/ehx-big-muff-green-russian.html): second opinion on part values.
5. [Guitar FX Layouts, EHX Green Russian Big Muff](https://tagboardeffects.blogspot.com/2012/06/ehx-green-russian-big-muff.html): builders' comments, no values used.
6. [Coda Effects, Big Muff circuit analysis](https://www.coda-effects.com/p/big-muff-circuit-analysis.html): what each stage does.
7. [Audiofanzine, Deluxe Big Muff Pi review](https://en.audiofanzine.com/fuzz-pedal/electro-harmonix/deluxe-big-muff-pi/editorial/reviews/pi-in-your-face.html): the gate's abrupt cutoff, on the plain Deluxe.
8. [Electro-Harmonix, Big Muff Pi with Tone Wicker](https://www.ehx.com/products/big-muff-pi-with-tone-wicker/): what the Wicker switch does.
