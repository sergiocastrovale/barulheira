# Quimera

<img src="images/quimera.webp" alt="Quimera" height="360">

Overdrive and clean boost after the Klon Centaur. Origins are explained in the [index](../README.md).

## How to use it

Use it as a clean boost, as a light overdrive that keeps your clean sound underneath, or in front of another overdrive.

- **Place:** before the pedal it should push.
- **Gain:** adds drive and takes the clean signal away at the same time. At 0% only the clean boost is left. Low settings keep the most of your own sound.
- **Output:** 11% is about as loud as the clean signal. Everything above that is boost.

| To get | Gain | Treble | Output | Factory preset |
|---|---|---|---|---|
| Clean boost | 0% | 50% | from 11% up | |
| Always on, a little warmer | 22% | 55% | 14% | Golden Touch |
| Push into Fado | 15% | 58% | 40% | Gold Pushes Fado |

## 1. Exact model

| | |
|---|---|
| Maker and model | Klon, Centaur "Professional Overdrive", 1994 to 2009, nearly 8,000 units [6] |
| Unit | Number S698, silver |
| Circuit we follow | Trace of that unit by Martin Chittum, drawing of 15 April 2009, "a corrected revision of the earlier May 2008 schematic" [1]. The unit belonged to the freestompboxes.org community |
| Second source | Aion FX "Refractor", document 2.0.1 of 16 July 2026 [2]: same circuit, same value for every part that the sound goes through |
| Gold or silver | The same circuit. Only the box differs [6] |
| KTR (2012) | "Identical to the original Centaur circuit except for two components" [6]: R2 is 2 MΩ, with another 2 MΩ in parallel for its true bypass switch |
| Looks | Drawn after photos of two silver ones, one with the drawing of the centaur [8] and one without [9]. Ours has a drawing, and the gold of the earlier ones [8] |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Gain | "At minimum gain, the gain stage is out of the circuit entirely. [...] At 100%, the gain is at maximum and the clean signal is fully out of the mix" | [2] |
| Supply | 9 V. The second chip runs from about +18 and -9 V, made by a charge pump | [2] |
| Diodes | Germanium, "approximately 0.35 V" | [1] |
| Diodes, how measured | 0.35 V on a Peak Atlas DCA55, which tests with 5 mA. "At least in #S698" | [2][6] |
| Diode type | 1N34A according to the designer, from one certain maker. He says that others do not sound the same | [6] |

## 3. Circuit

Three signals meet in front of the third amplifier:

1. **Driven:** an amplifier, then two germanium diodes to ground.
2. **Clean:** fades out as GAIN goes up, because both halves of the pot turn together.
3. **Bass of the clean signal:** always there.

All values: schematic [1].

### Input and drive

| Part | Value | Function | In our model |
|---|---|---|---|
| R1, C1, R2 | 10 kΩ, 100 nF, 1 MΩ | Input. "In some units, R1 is a zero ohm jumper" | yes |
| U1A | TL072 | Follower | yes, ideal |
| C3, R7, C16, R19 | 100 nF, 1.5 kΩ, 1 µF, 15 kΩ | Bass that always passes, cut above 106 Hz | yes |
| R6, C5, GAIN | 10 kΩ, 68 nF, 100 kΩ linear | Level into the amplifier | yes |
| U1B, R10, R11, C7, R12, C8 | TL072 at 9 V, 2 kΩ, 15 kΩ, 82 nF, 422 kΩ, 390 pF | Amplifier, loudest near 1 kHz | yes, with a real input stage and soft limits |
| C9, R13, D2, D3 | 1 µF, 1 kΩ, 1N34A | Clipping | yes |
| C10, R16, C11, R15 | 1 µF, 47 kΩ, 2.2 nF, 22 kΩ | Into the sum | yes |

### Clean

| Part | Value | Function | In our model |
|---|---|---|---|
| R5, C4, R8, C6, R9 | 5.1 kΩ, 68 nF, 1.5 kΩ, 390 nF, 1 kΩ | Tone of the clean signal | yes |
| GAIN, second half | 100 kΩ linear | Fades it out | yes |
| R17, C12, R18 | 27 kΩ, 27 nF, 12 kΩ | Into the sum | yes |

### Sum, treble and output

| Part | Value | Function | In our model |
|---|---|---|---|
| U2A, R20, C13 | TL072, 392 kΩ, 820 pF | Adds everything, cuts above 495 Hz | yes |
| U2B, R21 to R24, C14, TREBLE | TL072, 1.8 kΩ, 100 kΩ, 4.7 kΩ, 100 kΩ, 3.9 nF, 10 kΩ linear | Treble shelf | yes |
| C15, R25, OUTPUT, R28 | 4.7 µF, 560 Ω, 10 kΩ linear, 100 kΩ | Output | yes |
| C2, R3, R4, R26 | 4.7 µF, 100 kΩ, 560 Ω, 68 kΩ | The buffered bypass. A little of the clean signal leaks through it, also in the original | yes |
| R27 | 68 kΩ | Shorted by the switch while the pedal is on | no |
| U3, D4 to D6, C17 to C22, R29, R30 | ICL7660S and parts | Supply | as fixed voltages: +16.4 V and -8.6 V |

### A disputed detail

The kit maker BYOC drew R21 and R23 the other way round. Chittum, the KTR [6] and the Electro-Harmonix Soul Food [7] have 1.8 kΩ on the input side. So do we.

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Gain | 2 × 100 kΩ linear | 40 % | both halves together | schematic |
| Treble | 10 kΩ linear | 50 % | -10 to +13 dB at 5 kHz | schematic |
| Output | 10 kΩ linear | 11 % | level | schematic |

Defaults are ours. Output 11 % is about as loud as the clean signal. A linear pot and 13 dB of clean gain put that point low, as on the original.

Level from input to output in dB, at Treble 50 % and Output 100 %, for quiet notes:

| Gain | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| 0 % | 13.3 | 13.7 | 13.8 | 13.5 | 13.5 | 14.2 | 13.7 | 11.2 |
| 25 % | 15.4 | 16.3 | 18.3 | 21.7 | 23.6 | 21.4 | 15.6 | 8.6 |
| 50 % | 17.0 | 18.3 | 21.0 | 24.7 | 26.4 | 24.1 | 17.7 | 9.3 |
| 75 % | 19.7 | 21.5 | 25.1 | 29.4 | 31.2 | 28.7 | 21.9 | 12.4 |
| 100 % | 26.2 | 29.0 | 35.1 | 43.0 | 47.9 | 45.9 | 37.7 | 26.7 |

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/quimera/QuimeraCircuit.h` | The circuit, in four sections: input, drive, sum, treble and output |
| `pedals/quimera/Quimera.cpp` | Knobs, layout |
| `render/pedals/quimera.json` | The looks, measured on the photos |

- Sections are cut where an op amp holds a voltage. The drive section also contains a copy of the path to the diodes, because that load pulls the op amp down when it clips.
- 384 kHz inside. With 192 kHz unwanted sound at full Gain would be 20 to 30 dB louder.

| Constant | Value | Origin |
|---|---|---|
| Diodes | IS 0.425 µA, N 1.3, 7 Ω | derived: IS puts them at 0.35 V with 5 mA [2]. N and the 7 Ω are ours, typical for a germanium diode of low resistance |
| TL072 | 3 MHz, 13 V/µs | data sheet, typical |
| Limits of the TL072 | begins to bend 1.5 V from the supply | ours |
| Voltages of the pump | +16.4 V, -8.6 V | ours: 9 V doubled less two diodes, both less the resistance of the pump |

### How much the diodes matter

Nobody has published a full curve of a diode from an original. We ran the circuit in SPICE with others. "Shape" is the difference left when both are equally loud.

| Diode | Voltage at 0.1 / 1 / 5 mA | Level at Gain 40 % / 100 % | Shape at Gain 100 % |
|---|---|---|---|
| Ours | 0.18 / 0.27 / 0.35 V | | |
| Other curves through 0.35 V at 5 mA | 0.15 to 0.20 / 0.23 to 0.29 / 0.35 V | -0.9 to +0.3 / -1.2 to +0.5 dB | -25 to -33 dB |
| D9E, 0.25 V (200 pieces measured by a builder [3]), if the meter used 1 mA | 0.17 / 0.25 / 0.33 V | -0.6 / -0.6 dB | -32 dB |
| The same, if it used 5 mA | 0.09 / 0.17 / 0.25 V | -4.1 / -3.6 dB | -14 dB |
| A 1N34A of high resistance [4] | 0.16 / 0.35 / 0.72 V | -1.3 / +2.3 dB | -16 dB |
| The one of ChowCentaur [5] | 0.05 / 0.11 / 0.15 V | -6.0 / -6.4 dB | -7 dB |
| Silicon | 0.48 / 0.58 / 0.66 V | +2.5 / +6.4 dB | -14 dB |

So the one measured point decides nearly everything, and a voltage without its current says little. The post in [3] does not name the current. Others found the D9E an exact match by ear [6], which fits the reading at 1 mA.

### Differences in the looks

- Another name, and a chimera of our own instead of the centaur: lion, goat and snake, which is what the name means.
- It is lower than our other pedals because the real one is much wider than deep.
- Its gold was chosen by eye, not measured.
- The camera leans 12 degrees towards the player.
- The drawing is smaller, with the name below it, and the foot switch stands where the name was. The knobs are further from the edges.

## 6. Checks

`tests/CircuitPedalTests.cpp`, groups "Quimera", "Quimera circuit" and "Quimera cost". References from `tests/spice/quimera.py`, plucked notes.

| Case | Note, peak voltage | Gain / Treble / Output | Output peak | Difference to SPICE | Test limit | What finer device models change |
|---|---|---|---|---|---|---|
| boost | 196 Hz, 0.25 V | 0 / 50 / 80 | 1.34 V | -72.5 dB | -66 | -161 dB |
| edge | 110 Hz, 0.2 V | 40 / 60 / 50 | 1.08 V | -72.1 dB | -66 | -110 dB |
| drive | 82.4 Hz, 0.5 V | 100 / 100 / 100 | 3.48 V | -65.0 dB | -58 | -105 dB |
| quiet | 329.6 Hz, 4 mV | 80 / 0 / 60 | 0.10 V | -68.1 dB | -62 | -104 dB |
| bass | 41.2 Hz, 1 V | 60 / 30 / 40 | 2.08 V | -74.3 dB | -68 | -119 dB |

| Check | Limit | Measured |
|---|---|---|
| Level at Gain 0 and 100 % | within 1 dB of the table above | passes |
| Treble at 5 kHz | -11 to -9 and 12 to 14 dB | -10.0 and +12.9 dB |
| Third harmonic of a -10 dBFS tone at Gain 0 | below -100 dB | -175 dB |
| Unwanted sound, all knobs up, -12 dBFS at 440 / 1318.5 / 2637 Hz | -110 / -78 / -65 dB | -120 / -84 / -72 dB or better |
| CPU, stereo at 48 kHz | 13 % of one core | 4.5 to 5.1 % on Linux, 5.0 to 5.7 % on Windows, both with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input | passes |

## 7. Caveats

- Nobody has compared it with a real Centaur, and nobody has judged it by ear yet.
- The diodes: one measured point, the rest of the curve is ours. See the table above. To try another one, change `germanium` and `diodeOhms` in `QuimeraCircuit.h`, and the same line in `tests/spice/quimera.py`.
- Part tolerances: most resistors of the original are 5 % types [1], so two originals differ from each other as well.
- Our bypass is a true bypass. The original keeps its buffer in the signal, which makes no difference behind an audio interface.
- Units before 1995, up to about number 300, do not have R11 [6]. Aion FX calls the difference "incredibly subtle". In SPICE it takes 1.4 dB off a low E of a bass at Gain 60 %, and changes the sound clearly at full Gain. Not built in.
- A common modification changes C14 to 6.8 or 8.2 nF for fuller treble [2]. Not built in.

## 8. Sources

1. Martin Chittum, Klon Centaur schematic, 15 April 2009: https://aionfx.com/app/files/schematics/klon-centaur-schematic.png
2. Aion FX, Refractor Professional Overdrive, document 2.0.1: https://aionfx.com/app/files/docs/refractor_documentation.pdf
3. Madbean forum, "Aion Electronics Refractor/Klon-Centaur", 2018, diode measurements of a builder: https://www.madbeanpedals.com/forum/index.php?topic=28382.0
4. MTM Scientific, measured curve of a 1N34A: https://www.mtmscientific.com/1n34a.html
5. Jatin Chowdhury, ChowCentaur: https://github.com/jatinchowdhury18/KlonCentaur
6. Aion FX, Klon Centaur circuit analysis and history: https://aionfx.com/project/refractor-professional-overdrive/
7. Manticore FX, "The Soul Food... WTF?", a look inside: https://manticorefx.wordpress.com/2014/09/05/the-soul-food-wtf/
8. MusicRadar, The FX files: Klon Centaur: https://www.musicradar.com/how-to/the-fx-files-klon-centaur (photo of a silver one straight from above, the main one for the artwork)
9. Guitar World, Klon Centaur explained: https://www.guitarworld.com/gear/effects-pedals/klon-centaur-explainer (photo of a silver one at an angle, for the steps of the box and the height of the knobs)
