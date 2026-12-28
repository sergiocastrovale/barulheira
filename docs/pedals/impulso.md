# Impulso

<img src="images/impulso.webp" alt="Impulso" height="360">

Clean boost after the Seymour Duncan Pickup Booster, with a switch that makes a single coil sound more like a humbucker. Origins are explained in the [index](../README.md).

## How to use it

Use it to push an amp or an overdrive, or for a louder solo. With Gain at 0 dB it is only a buffer.

- **Place:** first of all pedals. The switch needs the pickup itself, so it does nothing behind another pedal.
- **Resonance:** for single coils. 0 leaves the pickup as it is. 1 moves its peak down to about 3 kHz, like an old humbucker. 2 moves it to about 1.7 kHz, like a strong one: thick mids, few highs.
- **Clean amp:** Gain up to 50% makes it louder. More drives the first tube.
- **Plugged into it** is in the menu of the pedal. "Guitar" is right if your recording comes straight from a guitar. "Another pedal" switches the effect of Resonance off, as in reality.

| To get | Gain | Resonance |
|---|---|---|
| A little more push for the amp | 25% | 0 |
| Single coils that sound like humbuckers | 40% | 1 |
| Thick lead from a thin guitar | 60% | 2 |
| Full push | 100% | 0 |

## 1. Exact model

| | |
|---|---|
| Maker and model | Seymour Duncan, Pickup Booster (SFX-01) |
| Version | The second one of 2015, with a range of 0 to 25 dB and an output stage of two transistors |
| Circuit we follow | The trace by Aion FX of a real unit, version 1.0 of 18 October 2019 [1]. Part numbers are theirs |
| Why this one | It is the one in the shops, and the trace comes from somebody who opened both versions and describes what differs |
| Looks | Drawn after a shop photo of the version of 2015 from above and the side [4] |

The first version of 2004 has a range of 6 to 25 dB, three transistors less in its signal path, and other capacitors at the switch (3.3 nF and 1 nF). It is not modelled.

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Gain | 0 dB fully left ("ultra clean, transparent buffer"), 25 dB fully right | manual [2] |
| Resonance 1, up | "A single coil pickup sounds like a vintage humbucker" | manual |
| Resonance 0, middle | "The tone of your pickup remains unaltered" | manual |
| Resonance 2, down | "A single coil pickup sounds like a high-output humbucker" | manual |
| Condition for it | The guitar plugged straight into the pedal, with passive pickups | manual |
| Supply | 9 to 18 V. More volts give more headroom, not more gain | manual |
| Bypass | True bypass | manual |

## 3. Circuit

Signal path: capacitor across the guitar, an amplifier of five transistors that works like an op amp, output. Two transistors compare the input with a share of the output, a third one amplifies the difference, and the last two bring the current for long cables.

### Parts (all values: schematic, Aion FX)

| Part | Value | Function | In our model |
|---|---|---|---|
| RPD | 1 MΩ | Input to ground | yes |
| R1, C1 | 4.7 MΩ, 3.3 nF | Resonance. The switch bridges the resistor | yes |
| R2, C2 | 4.7 MΩ, 820 pF | Resonance, the other position | yes |
| C3, R3 | 47 nF, 1 kΩ | Input coupling | yes |
| R4, C4 | 475 kΩ, 120 pF | Bias, radio filter | yes |
| R14, R15 | 182 kΩ, 162 kΩ | Bias voltage, 4.24 V | yes |
| C10 | 4.7 µF | Should smooth the bias, but the real board does not connect it to ground (others, [1]) | no |
| Q1, Q2 | 2N5089 | Input pair | yes, as emitter followers |
| R5, R9 | 30.1 kΩ each | Its current, and its load | yes |
| Q3, C8 | 2N5087, 120 pF | Amplifies | yes |
| R10, D2, D3 | 294 Ω, two 1N914 | Hold the output transistors a little open | yes |
| R11 | 3.83 kΩ | Current for Q3 | yes |
| Q4, Q5 | 2N3904, 2N3906 | Push-pull output | yes, as emitter followers |
| R12, R13 | 49.9 Ω each | Share the current | yes |
| BOOST | 10 kΩ, "C" taper | Gain | yes |
| R6, C6 | 549 Ω, 10 µF | Gain leg | yes |
| C5 | 47 pF | Stability | yes |
| R7, C7, R8 | 100 Ω, 1 µF, 100 kΩ | Output coupling | yes |
| Q6, R16, LED | 2N3904, 100 kΩ, red | Status light | no |

### What the stages compute to (derived)

| Stage | Value |
|---|---|
| Input high-pass C3, R4 | 6 Hz |
| Gain leg R6, C6 at full gain | 29 Hz |
| Largest gain, 1 + 10 kΩ / 549 Ω | 19.2 (25.7 dB) |
| Resonance of a Stratocaster pickup (2.2 H) with 3 m of cable (470 pF) | 4.9 kHz |
| The same with 820 pF, switch at 1 | 3.0 kHz |
| The same with 3.3 nF, switch at 2 | 1.7 kHz |

Between no and full gain the knob moves almost evenly in decibels, because its pot is logarithmic the other way round.

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Gain | 10 kΩ "C" | 25 % | `audioTaper(1 - knob)` below the wiper, the rest above it | schematic, ours for the exact curve |
| Resonance | switch with three positions | 0 | 820 pF, none or 3.3 nF across the guitar | schematic; which capacitor belongs to which number is derived, see section 7 |
| Plugged Into It | not on the real one | Guitar | what is in front: a guitar, its volume at 8 or 6, or another pedal | ours |

| Gain knob | Gain |
|---|---|
| 0 % | 0 dB |
| 25 % | 7.3 dB |
| 50 % | 14.2 dB |
| 75 % | 20.5 dB |
| 100 % | 25.7 dB |

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/impulso/ImpulsoCircuit.h` | The circuit, part by part |
| `pedals/impulso/Impulso.cpp` | Knob, switch, defaults, layout |
| `core/dsp/GuitarSource.h` | The pickup, cable and pots of the guitar, see [birra.md](birra.md) |
| `core/CircuitStage.h` | Oversampling, knob smoothing |
| `render/pedals/impulso.json` | The looks, measured on the photo |

- One section with everything, because the output goes back to the input pair.
- Your recording is the voltage of the pickup. What the pedal adds is what its capacitor does to the coil: exact for a Stratocaster pickup, close for others.
- Runs at about 176 to 192 kHz: 4× below 60 kHz, 2× below 120 kHz. It is clean most of the time, so it needs less than the overdrives.

| Constant | Value | Origin |
|---|---|---|
| Gain of the transistors | 600 (2N5089), 350 (2N5087), 200 (output) | ours, inside their data sheets |
| Saturation currents | 5.9e-15 and 6.7e-15 A | the usual SPICE models of these types |
| Supply | 9 V | manual |

Simplifications: Q1, Q2, Q4 and Q5 can only open and close, not saturate. In this circuit they never do. Left out: noise, the light and its transistor, bypass switching.

### Differences in the looks

- Other names, English words like on the original, and wings of three bars that are our own drawing.
- The sign at the bottom shows a pickup with six poles. It is ours.
- The box is as high as all our pedals, and the camera leans 12 degrees towards the player.

## 6. Checks

`tests/MorePedalTests.cpp`, groups "Impulso", "Impulso circuit", "Impulso cost" and "impulso at rest". References from `tests/spice/impulso.py`. All inputs are plucked notes.

| Case | Note, voltage | Gain, resonance, source | Output peak | Difference to SPICE | Test limit | What finer device models change |
|---|---|---|---|---|---|---|
| one | 196 Hz, 0.25 V | 50 %, 1, guitar | 1.89 V | -106.8 dB | -60 | -66 dB |
| two | 330 Hz, 0.25 V | 30 %, 2, guitar | 1.28 V | -72.6 dB | -60 | -71 dB |
| buffer | 110 Hz, 0.6 V | 0 %, 0, guitar with its volume at 6 | 0.17 V | -104.7 dB | -60 | -75 dB |
| quiet | 82 Hz, 2 mV | 100 %, 0, guitar | 0.06 V | -112.1 dB | -60 | -55 dB |
| loud | 147 Hz, 0.7 V | 100 %, 1, another pedal | 3.90 V | -76.5 dB | -50 | -55 dB |

| Check | Limit | Measured |
|---|---|---|
| Aliasing at full gain, -12 dBFS tone at 440 / 1318.5 / 2637 Hz | -90 / -90 / -80 dB | about -130 / -103 / -84 dB |
| Gain at both ends of the knob, 1 kHz | -0.5 to 0.1 dB, 24.5 to 26 dB | passes |
| Resonance 1 lifts 2.7 kHz, and takes 9 kHz | 3 to 12 dB, 6 to 14 dB | passes. Derived: 3.6 and 9.7 dB |
| Resonance 2 lifts 1.6 kHz, and takes 5 kHz | 4 to 14 dB, 10 to 30 dB | passes. Derived: 5.9 and 18.8 dB |
| Resonance behind another pedal | less than 0.2 dB | passes |
| Processing cost, stereo 48 kHz | 12 % of a core | 3.4 % typical, 3.7 % at its loudest |

## 7. Caveats and open questions

- **Never compared with a real Pickup Booster.** The checks prove that the code solves this drawing.
- **Which capacitor belongs to 1 and which to 2.** The drawing numbers the pins of the switch, not the print on the box. We take the small one for "vintage" and the large one for "high output", because a stronger pickup has its resonance lower. The manual fits that, but nobody confirms it.
- **The pickup.** It is Fender's data of a Stratocaster pickup of 1969. With humbuckers the switch does less, as the manual says, but the plugin does not know which guitar you play.
- **Taper of the pot.** "C" describes a family. The exact curve is ours.
- **Gain of the transistors.** It varies a lot between real ones. The feedback makes it almost inaudible: the finer models in SPICE change the sound by less than -54 dB.

## 8. Sources

1. [Aion FX, Tracing Journal: Seymour Duncan Pickup Booster](https://aionfx.com/news/tracing-journal-seymour-duncan-pickup-booster/): [schematic of the version of 2015](https://aionfx.com/app/files/schematics/sd-pickup-booster-trace-schematic.pdf), what differs from the first one, the capacitor without ground. All part values.
2. [Seymour Duncan, Pickup Booster user's guide](https://www.seymourduncan.com/images/User%20Guides/Pickup%20Booster%20Pedal%20User%20Manual%20by%20Seymour%20Duncan.pdf): gain range, switch, supply.
3. [Aion FX, schematic of the first version](https://aionfx.com/app/files/schematics/sd-pickup-booster-trace-schematic-v1.png): values of 2004, for comparison only.
4. [Aion FX, photo of the version of 2015](https://aionfx.com/app/files/images/seymour-duncan-pickup-booster-1200x1200.jpg), from above and the side: the model for the artwork.
