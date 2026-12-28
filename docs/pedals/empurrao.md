# Empurrão

<img src="images/empurrao.webp" alt="Empurrão" height="300">

Booster and overdrive after the Colorsound Power Boost. Origins are explained in the [index](../README.md).

## How to use it

Three transistors on 18 volts and two strong tone controls, from about 1970. It was made to push amps that stay clean for too long. David Gilmour and Jeff Beck used one, or its successor for 9 volts.

- **Volume:** gain, not loudness. Up to 80 % it is a clean, loud boost. In the last tenth it turns into fuzz.
- **Bass and Treble:** flat in the middle. They reach much further than those of most amps, so small steps are enough.
- **Loudness:** it has no control for that, as the real one. At the lowest setting it is already four times as loud as the guitar. Turn the amp down, or the guitar.
- **Place:** first, or behind other pedals.

A right click opens the menu of the pedal, with a choice that the real one does not have:

| Choice | Options | What it does |
|---|---|---|
| **Plugged into it** | Guitar (default) | The recorded guitar with a Stratocaster pickup behind it |
| | Guitar, volume at 8 or at 6 | The same with its volume knob turned down |
| | Another pedal | A little brighter |

| To get | Volume | Treble | Bass |
|---|---|---|---|
| A louder guitar, else the same | 0 % | 50 % | 50 % |
| A British amp that sings | 65 % | 20 % | 50 % |
| Fuzz | 100 % | 60 % | 60 % |

## 1. Exact model

| | |
|---|---|
| Maker and model | Sola Sound, Colorsound Power Boost |
| Version | About 1970, 18 volts, the later one of two |
| Circuit we follow | Aion FX, Nucleus [1], a copy of it with a full drawing |
| Second source | madbeanpedals, MeatQlaw [2], another copy. All resistors are the same |
| Third source | The maker's own drawing of the successor for 9 volts, of June 1971 [3]. The same circuit with other values |
| Looks | Drawn after photos of units of 1968 and 1969 [4] |

### Where the sources disagree

| Part | Sources | We use |
|---|---|---|
| C4 | 10 µF [1], 4.7 µF in the early version [1], 1 µF [2] | 10 µF. With 1 µF the lows below 200 Hz would be 1 dB weaker |
| C5 | Across R6 [1]. From the emitter to ground [2], as in the 9 volt version [3] | Across R6, as the drawing we follow. The other way makes less than 0.5 dB of difference up to a Volume of 65 %, but 5 to 8 dB more fuzz at 100 % |
| C11, 100 pF at the third transistor | [1] only | left out. It takes 0.2 dB at 8 kHz |
| Volume | 10 kΩ linear in old ones, other curves in the copies [1] [2] | linear |
| Transistors | BC109, BC169C, BC184 | BC184 |

## 2. Published specs

No data by the maker is known. Measured or described by others:

| Item | Value | Source |
|---|---|---|
| At rest, with some 17 volts: collectors | 6.2, 10.9 and 10.1 V | madbeanpedals [2] |
| Bases | 3.7, 6.2 and 2.6 V | madbeanpedals [2] |
| Gain with Volume at its lowest | 8 to 10 dB, a guess by ear | madbeanpedals [2] |
| Travel of Volume | Very slow until about the last 10 %, then it jumps into fuzz | madbeanpedals [2] |

## 3. Circuit

Signal path: two transistors with feedback around both, whose Volume pot takes the feedback away, then a third one inside a tone control after Baxandall.

### Parts

| Part | Value | Function | In our model |
|---|---|---|---|
| C1 | 220 nF | Input | yes |
| R2 | 150 kΩ | Base current of Q1, from the emitter of Q2. It holds both at rest | yes |
| Q1, R1, R3 | BC184, 120 kΩ, 4.7 kΩ | First transistor | yes |
| Q2, R4, R5, R6 | BC184, 1.8 kΩ, 470 Ω, 1.2 kΩ | Second transistor | yes |
| C3 | 220 pF | Takes the top octave and radio away | yes |
| C5 | 22 µF | See above | yes |
| R7 | 12 kΩ | Feedback from Q2 to Q1 | yes |
| VOLUME, C2 | 10 kΩ linear, 22 µF | Short to ground for the feedback | yes |
| C4 | 10 µF | Into the tone control | yes |
| BASS, R8, R9, R10, C6 | 100 kΩ linear, 4.7 kΩ, 4.7 kΩ, 39 kΩ, 100 nF | Lows | yes |
| TREBLE, R11, C7, C8 | 100 kΩ linear, 5.6 kΩ, 10 nF, 10 nF | Highs | yes |
| Q3, R12 to R15, C9, C12 | BC184, 180 kΩ, 33 kΩ, 3.9 kΩ, 1 kΩ, 100 nF, 10 µF | Third transistor | yes |
| C10 | 22 µF | From its collector back into the tone control | yes |
| C13 | 220 nF | Output | yes |
| Batteries | 2 × 9 V | | yes, they do not give in |

### What the stages compute to (derived)

At rest, with 17.2 volts as in the measured one: collectors 5.9, 10.4 and 9.7 V, bases 3.8, 5.9 and 2.6 V. That is within 5 % of the measured ones.

Gain for very small signals in dB, Bass and Treble at 50 % unless the row says otherwise:

| | 50 Hz | 100 | 200 | 400 | 1 kHz | 2 kHz | 4 kHz | 8 kHz |
|---|---|---|---|---|---|---|---|---|
| Volume 0 %, another pedal | 11.2 | 12.1 | 12.2 | 12.3 | 12.3 | 12.3 | 12.3 | 12.2 |
| Volume 65 %, guitar | 14.3 | 15.1 | 15.3 | 15.3 | 15.2 | 14.7 | 12.0 | 13.5 |
| Volume 100 %, guitar | 31.9 | 40.1 | 46.3 | 50.4 | 52.0 | 51.0 | 44.9 | 42.3 |
| Volume 0 %, Bass 100 % | 27.5 | 19.7 | 14.6 | 12.9 | 12.4 | 12.4 | 12.4 | 12.2 |
| Volume 0 %, Bass 0 % | 1.3 | 6.4 | 10.3 | 11.9 | 12.3 | 12.4 | 12.3 | 12.2 |
| Volume 0 %, Treble 100 % | 10.4 | 10.7 | 12.3 | 16.2 | 23.2 | 28.7 | 33.3 | 35.9 |
| Volume 0 %, Treble 0 % | 12.0 | 13.5 | 12.4 | 8.6 | 1.4 | -4.2 | -9.4 | -13.2 |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Volume | 10 kΩ linear, as a resistor | 40 % | straight | [1] |
| Treble, Bass | 100 kΩ linear | 50 % | straight | [1] [2] |
| Plugged into it | in the menu | Guitar | | ours |

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/empurrao/EmpurraoCircuit.h` | The circuit, part by part |
| `core/dsp/GuitarSource.h` | The guitar behind the input. Shared with Careta and Couteiro |
| `pedals/empurrao/Empurrao.cpp` | Knobs, choice, defaults, layout |
| `render/pedals/empurrao.json` | The looks, measured on the photos |

- One section with fourteen memories, solved in one go.
- It uses `FineSection` (`core/dsp/Section.h`), which divides the steps where edges are steep. 4× oversampling at 44.1 and 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| BC184, gain | 450 | inside the range of the type |
| BC184, saturation current, Early voltage | 50 fA, 80 V | usual for this family |
| What comes next | 1 MΩ | ours |

Left out: resistances and charge inside the transistors, noise, batteries that run down.

### Differences in the looks

- Another name and maker, and other words in the star. Knobs, star and footswitch are lower, and the ribbon at the bottom is left out.
- The knobs have a white line. The real ones have none.

## 6. Checks

`tests/RigPedalTests.cpp`, groups "Empurrao", "Empurrao circuit" and "Empurrao cost". References from `tests/spice/empurrao.py`.

| Case | Note, peak voltage | Volume, Treble, Bass | Plugged into it | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| clean | 196 Hz, 0.1 V | 0, 50, 50 % | Guitar | -63.3 dB | -61 |
| boost | 110 Hz, 0.15 V | 65, 20, 50 % | Guitar | -65.0 dB | -62 |
| fuzz | 196 Hz, 0.25 V | 100, 70, 70 % | Guitar | -61.1 dB | -58 |
| full | 82.4 Hz, 0.8 V | 100, 100, 100 % | Guitar | -58.9 dB | -56 |
| cut | 329.6 Hz, 0.05 V | 80, 0, 0 % | Guitar | -62.5 dB | -60 |
| pedal | 146.8 Hz, 0.1 V | 90, 40, 30 % | Another pedal | -81.5 dB | -79 |

| Check | Limit | Measured |
|---|---|---|
| Unwanted sound with everything at 100 %, at 440 / 1318.5 / 2637 Hz, 48 kHz | -72 / -68 / -54 dB | -76 / -72 / -59 dB |
| CPU, stereo at 48 kHz | 12 % of one core | 2.9 %, and 9.2 % with everything at 100 % |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- Nobody has compared it with a real one, and nobody has judged it by ear yet.
- Transistors with charge and inner resistance would change the fuzz by -27 dB and clean sounds by less than -42 dB, says SPICE.
- It can put out almost 9 volts. What is plugged in behind it is driven as hard as by the real one.

## 8. Sources

1. Aion FX, Nucleus Vintage Boost, drawing, parts and history: https://aionfx.com/app/files/docs/nucleus_documentation.pdf
2. madbeanpedals, MeatQlaw, drawing and voltages: https://www.madbeanpedals.com/projects/_folders/DistBoostOD/pdf/MeatQlaw.pdf
3. Sola Sound, drawing of the Colorsound Overdriver, 14 June 1971, shown at: https://vero-p2p.blogspot.com/2025/08/colorsound-overdriver-vero-layout.html
4. Kit Rae, photos and history of the Power Boost and the Overdriver: http://www.kitrae.net/music/Music_mp3_Colorsound_Sound.html
