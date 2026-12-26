# Bruto

<img src="images/bruto.webp" alt="Bruto" height="360">

High-gain distortion after the Friedman BE-OD. Origins are explained in the [index](../README.md).

## How to use it

Use it as the distorted channel of an amp: tight riffs, or solos with a lot of gain.

- **Place:** after overdrive and boost, before modulation, echo and reverb.
- **Tight:** takes lows away before the distortion. Turn it up for fast palm mutes and low tunings, down for a bigger, looser sound.
- **Bass:** adds lows again after the distortion, so Tight and Bass together give a sound that is both firm and full.
- **Trim:** a second gain control. Leave it in the middle until Gain alone is not enough.
- **Hiss:** at this much gain, switch on the Gate at the top of the window.

| To get | Gain | Tight | Bass | Volume | Factory preset |
|---|---|---|---|---|---|
| Rhythm | 60% | 65% | 55% | 27% | Brute Riff |
| Lead, with Crista in front | 50% | 55% | 50% | 27% | Stacked Lead |

## 1. Exact model

| | |
|---|---|
| Maker and model | Friedman Amplification, BE-OD |
| Version | The original single pedal, popular since 2016 (others [6]). Not the BE-OD Deluxe |
| Circuit we follow | PedalPCB "Thermionic Distortion", © 2017, revision 10.25.19, a trace of the BE-OD. Part numbers below are PedalPCB's, not Friedman's |
| Why this one | Friedman has published no schematic. This trace has the clearest numbering, and three other documents have the same resistors and capacitors |
| Looks | Drawn after Friedman's own photos of the single BE-OD [9] |

The original is built with surface-mount parts. The community traced it on the FreeStompBoxes forum [6][7], and all four documents we read appear to go back to that work.

| Document | Version |
|---|---|
| PedalPCB, Thermionic Distortion | © 2017, revision 10.25.19 |
| GuitarPCB, Best Ever OD | no date in the file |
| PCB Guitar Mania, Freeman | v1.1v, 10 August 2021 |
| Music Circuits, Fried Egg | v1.1, 1 June 2022 |

## 2. Published specs

| Item | Value | Origin |
|---|---|---|
| Controls | Volume, Tight, Bass, Treble, Presence, Gain, plus a gain trimmer inside | schematic |
| Input impedance | about 320 kΩ (R1 in parallel with R2) | derived |
| Supply | 9 V | schematic |

No manual or data sheet from Friedman was found, and no published factory position of the trimmer.

## 3. Circuit

Signal path: input amplifier, Tight filter, gain stage with LEDs, second stage with silicon diodes, trimmer stage, Presence with LEDs to ground, Treble, Bass, Volume.

### Parts (all values: schematic, PedalPCB)

| Part | Value | Function | In our model |
|---|---|---|---|
| R1 | 1 MΩ | Input to ground | no, our source has no impedance |
| C1 | 22 nF | Input coupling | yes |
| R2 | 470 kΩ | Bias | yes |
| R3, C2 | 10 kΩ, 47 pF | Radio filter | yes |
| IC1.1, R4, R5 | ½ TL072, 22 kΩ, 39 kΩ | Input amplifier | yes |
| C3 | 10 nF | Coupling, sets the Tight filter | yes |
| R7 | 4.7 kΩ | Tight, smallest resistance | yes |
| TIGHT | 100 kΩ reverse audio | Tight | yes |
| R8, C4 | 10 kΩ, 1 nF | Treble cut | yes |
| IC1.2 | ½ TL072 | Gain stage | yes |
| R9, C8 | 22 kΩ, 100 nF | Gain leg | yes |
| C9 | 47 pF | Treble cut across the feedback | yes |
| R10 | 22 kΩ | Feedback, outside the LEDs | yes |
| GAIN | 1 MΩ linear | Feedback | yes |
| LED1, LED2 | red, one each way | Clipping across GAIN | yes |
| C11, R11 | 47 nF, 22 kΩ | Input of the second stage | yes |
| IC2.1, R13 | ½ TL072, 220 kΩ | Second stage | yes |
| R12 | 22 kΩ | Softens the diodes | yes |
| D2 to D5 | 1N4148, two in series each way | Clipping | yes |
| C12 | 120 pF | Treble cut across the diodes | yes |
| IC2.2, R14, R15 | ½ TL072, 10 kΩ, 10 kΩ | Trimmer stage | yes |
| TRIM | 100 kΩ linear | Gain trimmer | yes, as the Trim knob |
| C13 | 100 pF | Treble cut across the trimmer | yes |
| PRES | 10 kΩ reverse audio | Presence | yes |
| R18, C14 | 2.2 kΩ, 10 nF | Presence filter | yes |
| LED3, LED4 | red, one each way | Clipping to the reference voltage | yes |
| TREBLE, C15 | 100 kΩ linear, 4.7 nF | Treble | yes |
| IC3.1 | ½ TL072 | Bass stage | yes |
| R19, R20, C16 | 33 kΩ, 33 kΩ, 22 nF | Its feedback | yes |
| C17, BASS | 220 nF, 100 kΩ reverse audio | Bass | yes |
| C18 | 220 nF | Coupling | yes |
| R21 | 10 kΩ | In series with Volume | yes |
| VOLUME | 50 kΩ audio | Volume | yes |
| D1, R30, C20 | 1N5817, 10 Ω, 100 µF | Supply | as a voltage |
| C6, C7, C10 | 100 nF | At the op amps' supply pins | no |
| R32, R33, C25, C5, R34, IC3.2 | 10 kΩ, 10 kΩ, 22 µF, 100 nF, 2.2 kΩ, ½ TL072 | Buffered reference | as a fixed voltage |
| R31, LED5 | 4.7 kΩ | Status light | no |

### What the stages compute to (derived)

| Stage | Value |
|---|---|
| Input high-pass C1, R2 | 15.4 Hz |
| Input amplifier | × 2.77 (8.9 dB) |
| Treble cut R8, C4 | 15.9 kHz |
| Gain leg R9, C8 | 72 Hz |
| Gain stage before its LEDs conduct | × 2 (6 dB) at 0 %, × 24.7 (27.9 dB) at 50 %, × 47.5 (33.5 dB) at 100 % |
| Treble cut of C9 | 154 kHz, 6.5 kHz, 3.3 kHz at the same positions |
| Second stage input C11, R11 | 154 Hz |
| Second stage | × 10 (20 dB), × 0.91 once its diodes conduct fully |
| Trimmer stage | × 1, × 6, × 11 (0, 15.6, 20.8 dB) at 0, 50, 100 % |
| Treble cut of C13 at full trimmer | 15.9 kHz |
| Treble C15 with the full pot | 339 Hz |
| Coupling C18 into Volume | 12 Hz |
| Loss of R21 at full volume | 1.6 dB |
| Supply and reference | 8.67 V and 4.335 V |

| Knob | 0 % | 40 % | 50 % | 100 % |
|---|---|---|---|---|
| Tight, high-pass corner | 152 Hz | 584 Hz | 808 Hz | 3.39 kHz |
| Presence, treble cut | 1.31 kHz | | 4.30 kHz | 7.23 kHz |

### Values that were in doubt

| Value | Conflict | Decision |
|---|---|---|
| Clipping diodes D2 to D5 | PedalPCB's parts list says 1N4148, but its own schematic prints 5817 (a Schottky diode with a much lower voltage). GuitarPCB, PCB Guitar Mania and Music Circuits show 1N4148 or 1N914 | Silicon. A builder's comment says the original uses BAV99 [8], and another article gives a pair of BAV99 or four 1N4148 [6]. Both are ordinary silicon |
| Trimmer | GuitarPCB fits 30 kΩ and mentions 50 kΩ or 100 kΩ as options. The other three have 100 kΩ | 100 kΩ. 30 kΩ would end at × 4 (12 dB), our 30 % position |
| Status light resistor | GuitarPCB 1.8 kΩ, others 4.7 kΩ | Irrelevant for the sound |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Volume | 50 kΩ audio | 30 % | divider, `audioTaper()` | schematic; curve ours |
| Bass | 100 kΩ reverse audio | 50 % | 100 kΩ × `audioTaper (1 - knob)` | schematic; curve ours |
| Treble | 100 kΩ linear | 50 % | divider | schematic |
| Presence | 10 kΩ reverse audio | 50 % | 2.2 kΩ + 10 kΩ × `audioTaper (1 - knob)` | schematic; curve ours |
| Tight | 100 kΩ reverse audio | 40 % | 4.7 kΩ + 100 kΩ × `audioTaper (1 - knob)` | schematic; curve ours |
| Gain | 1 MΩ linear | 50 % | 1 MΩ × knob | schematic |
| Trim | 100 kΩ linear | 50 % | 100 kΩ × knob | schematic for the part. Making it a knob, and its default, are ours |

Builders report trimmer positions from 9 o'clock to the centre. One build with a larger C12 squealed above 70 % (others [8]); the plugin cannot squeal, because nothing in the model picks up its own output.

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/bruto/BrutoCircuit.h` | The circuit, part by part |
| `pedals/bruto/Bruto.cpp` | Knobs, defaults, layout |
| `core/CircuitStage.h` | Oversampling, knob smoothing |
| `core/dsp/Netlist.h`, `core/dsp/Section.h` | Turn the parts into equations and solve them |
| `render/pedals/bruto.json` | The looks, measured on the photos |

- Six sections, cut at the op amp outputs: input, first, second, trimmer, third (Presence and Treble), output.
- All voltages are measured from the reference, so the supply is ±4.335 V in the code.
- Runs at 8× below 60 kHz, 4× below 120 kHz, 2× above. Knobs glide over 30 ms.

| Constant | Value | Origin |
|---|---|---|
| TL072 bandwidth | 3 MHz | typical data sheet figure, source not recorded |
| Output limits | ±4.335 V, bending 1.66 V before them | ours: 9 V less a Schottky diode and 10 Ω |
| LED capacitance | 30 pF per pair (15 pF each) | ours |
| Silicon capacitance | 1.5 pF, added to C12 | ours |

In section "third", 30 pF of LED capacitance is added to C14. Left out: R1, supply ripple and sag, noise, slew rate limit (the SPICE reference has 13 V/µs).

### Differences in the looks

- Other names, in similar letters. The plate and the torn gold edge are our own drawing in the manner of the original.
- Trim is a small screw on the front. In the original it is inside of the box.
- The box is as high as all our pedals, and the camera leans 12 degrees towards the player.

## 6. Checks

`tests/CircuitPedalTests.cpp`, groups "Bruto", "Bruto circuit" and "Bruto cost". References from `tests/spice/bruto.py`. That file uses GuitarPCB's part numbers, not PedalPCB's. All inputs are plucked notes.

| Case | Note, peak voltage | Gain / Tight / Bass / Treble / Presence / Volume / Trim |
|---|---|---|
| guitar | 196 Hz, 0.25 V | 60 / 50 / 50 / 50 / 50 / 50 / 50 |
| full | 82.4 Hz, 0.6 V | 100 / 0 / 100 / 100 / 100 / 100 / 100 |
| tight | 329.6 Hz, 0.15 V | 80 / 100 / 20 / 70 / 80 / 70 / 30 |
| quiet | 110 Hz, 4 mV | 0 / 30 / 0 / 0 / 0 / 50 / 20 |
| bass | 41.2 Hz, 0.4 V | 30 / 0 / 70 / 30 / 30 / 60 / 50 |

| Case | Output peak | Difference to SPICE | Test limit | What finer device models change |
|---|---|---|---|---|
| guitar | 0.310 V | -49.3 dB | -46 | -33.5 dB |
| full | 2.603 V | -41.3 dB | -38 | -37.3 dB |
| tight | 0.520 V | -47.1 dB | -44 | -27.0 dB |
| quiet | 0.034 V | -82.4 dB | -75 | -108.9 dB |
| bass | 0.662 V | -51.8 dB | -48 | -52.3 dB |

| Check | Limit | Measured |
|---|---|---|
| Aliasing at full gain, -12 dBFS tone at 440 / 1318.5 / 2637 Hz | -64 / -46 / -50 dB | about -66 to -70 / -51 to -56 / -53 to -57 dB |
| Processing cost, stereo 48 kHz | 16 % of a core | 6.4 % typical, 6.8 % at its loudest, with AVX2 |

## 7. Caveats and open questions

- **Never compared with a real BE-OD.**
- **Four documents, probably one source.** They agree because they appear to descend from the same forum trace. A mistake in that trace would be in all of them.
- **Trimmer position.** The factory setting is unknown, and it changes the gain by up to 20.8 dB. It is the largest unknown in how a stock pedal sounds.
- **Finer diode models matter most here:** -27 dB in the "tight" case, the largest of the circuit pedals. The LED model is our estimate (see the [index](README.md)).
- **Some builders use transistors as clipping diodes** and like the result. That is a modification, not the original.
- **Supply.** The model runs at 9 V only. A higher supply would raise the op amps' limits, and the LED stages would change little.
- **Taper curves** are ours, so knob positions can differ from an original while the range is right.

## 8. Sources

1. [PedalPCB, Thermionic Distortion](https://docs.pedalpcb.com/project/ThermionicDistortion.pdf): part values and numbering.
2. [GuitarPCB, Best Ever OD](https://guitarpcb.com/wp-content/uploads/2020/04/Best_Ever-OD-Build-Doc.pdf): second drawing, numbering of the SPICE deck, the 30 kΩ trimmer.
3. [PCB Guitar Mania, Freeman](https://pcbguitarmania.com/wp-content/uploads/2018/02/Freeman-BE-OD-Building-Docs-1.pdf): third drawing.
4. [Music Circuits, Fried Egg](https://music-circuits.com/buildinstructions/FRIEDMAN_BEO_OD__BUILD_DOC_V1.1.pdf): fourth drawing.
5. [Prentiss Effects, Thermionic Distortion](https://prentisseffects.blogspot.com/2018/01/thermionic-distortion-friedman-be-od.html): explanation of each stage.
6. [DIY Fever, Friedman BE-OD](http://diy-fever.com/effects/friedman-be-od/): history of the trace, year, BAV99 or four 1N4148.
7. [Guitar FX Layouts, Friedman BE-OD](https://tagboardeffects.blogspot.com/2017/05/friedman-be-od.html): history of the trace, trimmer reports.
8. [Dirtbox Layouts, Friedman BE-OD](https://dirtboxlayouts.blogspot.com/2019/07/friedman-be-od.html): BAV99 in the original, and a build that squealed above 70 % of the trimmer (both in the comments).
9. [Friedman Amplification, BE-OD](https://friedmanamplification.com/be-od): photos from above and from the side, for the artwork.
