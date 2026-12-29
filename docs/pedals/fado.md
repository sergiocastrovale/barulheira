# Fado

<img src="images/fado.webp" alt="Fado" height="360">

Overdrive after the Boss BD-2 Blues Driver. Origins are explained in the [index](../README.md).

## How to use it

Use it for overdrive that follows your hands: play softly and it cleans up, dig in and it breaks up.

- **Place:** after compressor and boost, before modulation and echo.
- **Gain:** adjust it while playing at the loudness you want to be the edge. The volume knob of the guitar does the rest.
- **With a boost in front:** Quimera or the boost of Aperto adds gain without touching Fado.

| To get | Gain | Tone | Level | Factory preset |
|---|---|---|---|---|
| Just breaking up | 30% | 55% | 36% | Edge of Fado |
| Overdrive, about as loud as the clean signal | 45% | 50% | 32% | |
| Behind Quimera | 45% | 50% | 21% | Gold Pushes Fado |

## 1. Exact model

| | |
|---|---|
| Maker and model | Boss (Roland), BD-2 Blues Driver |
| On sale since | 1995 (others [2]) |
| Circuit we follow | Boss's own factory drawing "BD-2 MT BOARD", assembly number 70567645 [1] |
| Date of the drawing | Not readable in the scan we have |
| Why this one | It is the maker's document, not a trace. Part numbers below are Boss's |
| Looks | Drawn after Boss's own photo of the standard BD-2 as sold today [6] |

Not followed and not looked at: the Waza Craft BD-2W, and any later revision of the BD-2.

## 2. Published specs

| Item | Value | Origin |
|---|---|---|
| Controls | Level, Tone, Gain | schematic |
| Input impedance | 1 MΩ (R15) | schematic, and manual [6] |
| Nominal input and output level | -20 dBu each | manual [6] |
| Output impedance, recommended load | 1 kΩ, 10 kΩ or more | manual [6] |
| Supply, current draw | 9 V, 20 mA | manual [6] |
| Internal supply | about 8 V behind a transistor filter, with a 4 V reference | schematic |
| Circuit idea | Two amplifiers built like small op amps from two FETs and a transistor each | schematic, explained in [2] |

The levels, the load and the current are those of the BD-2 as sold today. Nothing in the model depends on them.

## 3. Circuit

Signal path: input buffer, first amplifier, fixed tone stack with diodes, second amplifier, tone, level, bass lift, output buffer.

### Parts (all values: schematic)

**Input buffer**

| Part | Value | Function | In our model |
|---|---|---|---|
| R18 | 10 kΩ | Input series | yes |
| C14 | 47 nF | Input coupling | yes |
| R15 | 1 MΩ | Bias to 4 V | yes |
| Q3 | 2SK184-GR | Source follower | yes |
| R19 | 10 kΩ | Source resistor | yes |
| C15 | 10 µF | Coupling | yes |
| R17, R22 | 100 kΩ each | Bias to 4 V on both sides of the switch | yes, as 50 kΩ |
| Q6, D5 | 2SK118-Y, 1SS133 | Bypass switch | no, always closed |
| C18 | 0.1 µF | Coupling | yes |
| R23 | 220 kΩ | Bias to 4 V | yes |

**First amplifier**

| Part | Value | Function |
|---|---|---|
| Q10, Q11 | 2SK184-GR | FET pair: input and feedback |
| R28 | 2.2 kΩ | Drain resistor |
| R30 | 4.7 kΩ | Shared source resistor |
| Q9 | 2SA1335-GR | Output transistor |
| R32 | 2.2 kΩ | Its load |
| C21 | 47 pF | Stability |
| C23 | 47 pF | Treble cut across the feedback |
| R29 | 22 kΩ | Smallest feedback resistance |
| VR1A | 250 kΩ audio | GAIN, first half |
| R31 | 1.5 kΩ | Gain leg |
| C22 | 0.15 µF | Gain leg |

**Fixed tone stack and diodes**

| Part | Value | Function |
|---|---|---|
| C26 | 220 pF | Treble path |
| R37 | 330 kΩ | In the place of the treble pot |
| R36 | 100 kΩ | Slope resistor |
| C34 | 0.1 µF | Bass path |
| C35 | 0.047 µF | Mid path |
| R50 | 1 MΩ | In the place of the bass pot |
| R51 | 15 kΩ | In the place of the mid pot |
| D7 + D8, D9 + D10 | 1SS133 | Clipping to ground, two in series each way |
| C27 | 2.2 nF | Coupling |
| R35 | 1 MΩ | Bias to 4 V |

**Second amplifier**

| Part | Value | Function |
|---|---|---|
| Q14, Q13 | 2SK184-GR | FET pair |
| R33 | 2.2 kΩ | Drain resistor |
| R38 | 4.7 kΩ | Shared source resistor |
| Q12 | 2SA1335-GR | Output transistor |
| R25 | 2.2 kΩ | Its load |
| C20 | 100 pF | Stability |
| C25 | 100 pF | Treble cut across the feedback |
| R27 | 33 kΩ | Smallest feedback resistance |
| VR1B | 250 kΩ audio | GAIN, second half |
| R34 | 2.2 kΩ | Gain leg |
| C24 | 1 µF | Gain leg |

**Tone and level**

| Part | Value | Function |
|---|---|---|
| R26, C17 | 5.6 kΩ, 6.8 nF in parallel | Series path with treble lift |
| C19 | 5.6 nF | Treble cut |
| C100 | 18 nF | Bright end of the tone pot |
| VR2 | 10 kΩ linear | TONE |
| C101 | 18 nF | Dark end of the tone pot, to ground |
| VR3 | 100 kΩ audio | LEVEL |
| C10 | 47 nF | Coupling |

**Bass lift**

| Part | Value | Function |
|---|---|---|
| R13 | 470 kΩ | Bias to 4 V |
| D1, D3 | 1SS133 | Protect the op amp's inputs |
| IC1B | ½ M5218AL | Amplifier |
| R9 | 6.8 kΩ | Feedback |
| C8 | 2.2 nF | Treble cut |
| C9 | 0.056 µF | Resonates with the simulated coil |
| C16, R10, R21, Q7, R20 | 0.056 µF, 470 kΩ, 1.2 kΩ, 2SC2459-GR, 10 kΩ | Simulated coil (gyrator) |

**Output, bypass and supply**

| Part | Value | Function | In our model |
|---|---|---|---|
| C7 | 10 µF | Coupling | yes |
| R11, R8, R7 | 100 kΩ each | Loads | yes, as 33.3 kΩ |
| Q4, D4 | 2SK118-Y, 1SS133 | Bypass switch | no |
| Q1, C6, R2, C1, R3, R1 | 2SC2459, 10 µF, 10 kΩ, 10 µF, 100 kΩ, 1 kΩ | Output buffer | no |
| Q5, Q8, C12, C13, R12, R14, R16, D6 | | Dry path while bypassed | no |
| Q15, Q16 and parts around them | | Footswitch memory | no |
| Q2, R6, C3, C4, C5 | 2SC2459, 2.2 kΩ, 100 / 47 / 100 µF | Supply filter | as a fixed 8 V |
| IC1A, R4, R5, C2, C11 | ½ M5218AL, 10 kΩ, 10 kΩ, 47 µF, 47 µF | 4 V reference | as a fixed 4 V |
| D2 | | Reverse polarity protection | no |

### What the stages compute to (derived)

| Stage | Value |
|---|---|
| Input high-pass C14, R15 | 3.4 Hz |
| C18, R23 | 7.2 Hz |
| First amplifier, gain leg C22, R31 | 707 Hz |
| Second amplifier, gain leg C24, R34 | 72 Hz |
| Coupling C27, R35 | 72 Hz |
| Coupling C10, R13 | 7.2 Hz |
| Diode limit after the tone stack | about ±1 V |
| Simulated coil | R21 × R10 × C16 = 31.6 H |
| Its resonance with C9 | 120 Hz |
| Highest bass lift | 1 + 6.8 / 1.2 = 6.7 (16.5 dB), before losses |
| Treble cut R9, C8 | 10.6 kHz |

| Gain knob | First amplifier | its treble cut (C23) | Second amplifier | its treble cut (C25) |
|---|---|---|---|---|
| 0 % | 15.7 (23.9 dB) | 154 kHz | 16 (24.1 dB) | 48 kHz |
| 50 % | 40.7 (32.2 dB) | 57 kHz | 33 (30.4 dB) | 22.6 kHz |
| 100 % | 182 (45.2 dB) | 12.5 kHz | 130 (42.3 dB) | 5.6 kHz |

These are the gains the resistors ask for. The real amplifiers have limited gain of their own and stay below them: a simulation of the first stage reaches about 42 dB, the second about 40 dB.

### Values that were in doubt

| Value | Problem | Decision |
|---|---|---|
| C9, C16 | The print is blurred. We read 0.056 µF for both, but the redrawn schematic in [2] has 5.6 nF for C16, which puts the peak at 378 Hz | 56 nF for both. Two readers in the comments of [2] checked: one looked inside a BD-2 and found 56 nF, giving a peak at 119 Hz; the other names the Boss part numbers and confirms them |
| R38 | The part number is blurred, 36 or 38 | 38, because R36 is the 100 kΩ of the tone stack. The value 4.7 kΩ is clear |
| R36 | Blurred | 100 kΩ, confirmed by an article on BD-2 modifications that names it as the slope resistor [3] |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Level | 100 kΩ audio | 32 % | divider, `audioTaper()` | schematic; curve ours |
| Tone | 10 kΩ linear | 50 % | divider between C100 and C101 | schematic |
| Gain | 2 × 250 kΩ audio | 45 % | 22 kΩ and 33 kΩ + 250 kΩ × `audioTaper()`, both halves together | schematic; curve ours |

Defaults are ours. Level starts at 32 %, where the pedal is about as loud as the clean signal.

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/fado/FadoCircuit.h` | The circuit, part by part |
| `pedals/fado/Fado.cpp` | Knobs, defaults, layout |
| `core/CircuitStage.h` | Oversampling, knob smoothing |
| `core/dsp/Netlist.h`, `core/dsp/Section.h` | Turn the parts into equations and solve them |
| `render/pedals/fado.json` | The looks, measured on the photos |

- Five sections: buffer, first amplifier with tone stack and diodes, second amplifier, bass lift, output.
- Tone and level load the second amplifier, and the op amp's input diodes load tone and level. That network is therefore calculated twice: once as a load on the amplifier, once feeding the op amp.
- Runs at 8× below 60 kHz, 4× below 120 kHz, 2× above. Knobs glide over 30 ms.

| Constant | Value | Origin |
|---|---|---|
| FET (2SK184-GR) | square law, 13.6 mA/V², -0.55 V: 4.1 mA at 0 V, 15 mS | fitted to the typical 15 mS and the 2.6 to 6.5 mA range of the data sheet [4]. The exact current is ours |
| PNP (2SA1335) | IS 2e-14, gain 300, reverse gain 4, Early voltage 100 V | ours, an ordinary small transistor |
| NPN (2SC2459, Q7) | IS 2e-14, gain 300 | ours |
| Op amp (M5218) | 7 MHz | typical figure, source not recorded |
| Op amp output | 0 to 8 V, bending 1.16 V before the limit | ours |
| Diodes | see the [index](README.md) | |

Left out: bypass switch FETs, footswitch memory, dry path, output buffer, supply ripple and sag, noise, junction capacitances of the FETs and transistors. The op amp has no slew rate limit (SPICE reference: 2.2 V/µs).

### Differences in the looks

- Other names, in similar letters. The big word is only "Overdrive", without "Blues".
- The box is as high as all our pedals, and the camera leans 12 degrees towards the player.
- INPUT and OUTPUT are small and run up the sides, without arrows. So the lid is 1 cm shorter, with the jacks further down, and the knobs have more room.
- The name of the type has no number.

## 6. Checks

`tests/CircuitPedalTests.cpp`, groups "Fado", "Fado circuit" and "Fado cost". References from `tests/spice/fado.py`, which needs ngspice's gear method to converge. All inputs are plucked notes.

| Case | Note, peak voltage | Gain / Tone / Level | Output peak | Difference to SPICE | Test limit | What finer device models change |
|---|---|---|---|---|---|---|
| guitar | 196 Hz, 0.25 V | 50 / 50 / 50 | 0.398 V | -84.0 dB | -75 | -51.6 dB |
| full | 82.4 Hz, 0.5 V | 100 / 100 / 70 | 1.333 V | -54.4 dB | -49 | -38.0 dB |
| clean | 329.6 Hz, 0.15 V | 0 / 70 / 50 | 0.289 V | -83.6 dB | -75 | -57.4 dB |
| quiet | 110 Hz, 4 mV | 80 / 30 / 50 | 0.164 V | -81.9 dB | -72 | -43.8 dB |
| bass | 41.2 Hz, 0.4 V | 60 / 0 / 100 | 2.974 V | -40.9 dB | -38 | -44.3 dB |

| Check | Limit | Measured |
|---|---|---|
| Aliasing at full gain, -12 dBFS tone at 440 / 1318.5 / 2637 Hz | -68 / -54 / -48 dB | about -72 to -75 / -59 to -62 / -53 to -56 dB |
| Gain knob range | 25 to 70 dB | passes |
| Tone knob range | 8 to 40 dB | passes |
| 110 Hz against 700 Hz | -6 to +14 dB | passes |
| Processing cost, stereo 48 kHz | 25 % of a core | 7.8 % typical, 8.6 % at its loudest, with AVX2 |

Fado is the most expensive of the first five pedals. Each of its amplifiers has four or five transistor and diode currents that must be solved together.

## 7. Caveats and open questions

- **Never compared with a real BD-2.**
- **FET spread.** The data sheet allows 2.6 to 6.5 mA for the GR grade. We use one middle value for all five FETs. Real units differ in gain and in how unevenly they clip.
- **Which half of the wave clips first** depends on the resting voltages of the two amplifiers, which depend on that FET value. This is the first thing to look at if the character at high gain seems wrong.
- **Supply of 8 V.** Read from the drawing. It is lower with a weak battery, which would lower the clipping level.
- **Taper curves** are ours, so knob positions can differ from an original while the range is right.
- **Later production** may use other parts. The drawing covers one version only.

## 8. Sources

1. [Boss BD-2 factory drawing](http://www.experimentalistsanonymous.com/diy/Schematics/Distortion%20Boost%20and%20Overdrive/BOSS%20BD-2.gif): every part value and part number.
2. [Analog Is Not Dead, circuit analysis of the BD-2](https://www.analogisnotdead.com/article25/circuit-analysis-the-boss-bd2): how the stages work, release year, and the reader comments about 56 nF.
3. [Premier Guitar, Boss BD-2 mods](https://www.premierguitar.com/gear/boss-bd-2-mods): confirms R36.
4. [2SK184 data sheet](https://dtsheet.com/model/301406): FET figures, seen in a search result only.
5. [Guitar FX Layouts, Boss BD-2](https://tagboardeffects.blogspot.com/2013/03/boss-bd2-blues-driver.html): second opinion on part values.
6. [Boss, BD-2](https://www.boss.info/global/products/bd-2/): published specs, and photo straight from above, for the artwork.
