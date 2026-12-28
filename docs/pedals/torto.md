# Torto

<img src="images/torto.webp" alt="Torto" height="360">

Fuzz after the Sola Sound Tone Bender Professional MkII. Origins are explained in the [index](../README.md).

## How to use it

The fuzz of the first Led Zeppelin records. More gain than a Fuzz Face, less bass, and it sputters when notes die away.

- **Place:** first of all pedals, like a Fuzz Face, because it loads the guitar.
- **Attack:** how much fuzz. Even at the left end it is far from clean.
- **Clean sounds:** turn down the volume of the guitar, not Attack. "Plugged into it" does that here.
- **Amp:** one with some crunch of its own.

One choice is in the menu of the pedal, which a right click opens. The real pedal does not have it on its front either.

| Choice | Options | What it does |
|---|---|---|
| **Plugged into it** | Guitar (default) | The recorded guitar with a Stratocaster pickup behind it |
| | Guitar, volume at 8 or at 6 | The same with its volume knob turned down, much cleaner |
| | Another pedal | Brighter and harsher |

| To get | Level | Attack | Plugged into it | Factory preset |
|---|---|---|---|---|
| Hard rock in 1969 | 80% | 75% | Guitar | First Airship |
| A guitar played with a violin bow | 75% | 100% | Guitar | Bow On Strings |

## 1. Exact model

| | |
|---|---|
| Maker and model | Sola Sound, Tone Bender Professional MkII |
| Version | 1966 to 1967, "large board", with three OC75 |
| Circuit we follow | Table of values measured in old units, Vero P2P [1] |
| Second source | Drawings of Fuzz Central [2] and Colorsound [3], for the later version with OC81D |
| Looks | Drawn after a photo of a unit from 1966 or 1967 [4], and photos of an exact remake [5] |

### Where the sources disagree

| Part | Sources | We use |
|---|---|---|
| R1, at the first base | 10 kΩ with OC75 [1], 100 kΩ with OC81D [2, 3] | 10 kΩ, from the version in the photo |
| R3, load of the second transistor | 47 kΩ [1, 6], 100 kΩ with OC81D [2, 3] | 47 kΩ |
| C1, from the input to ground | 10 nF [1, 2], none [3], others remember 5 nF [1] | 10 nF |
| R4, output tap | 470 Ω [1, 2, 3], 1 kΩ [6] | 470 Ω. Fuzz Central calls the larger one a modification |

## 2. Published specs

No data by the maker is known. Voltages measured by others on a real unit, with a battery of 9.67 V [1]:

| Point | Measured | Ours with 9.67 V |
|---|---|---|
| Q1 base | -0.03 V | -0.04 V |
| Q1 collector | -9.02 V | -9.10 V |
| Q2 base | -0.08 V | -0.08 V |
| Q2 collector | -0.17 V | -0.18 V |
| Q3 emitter | -0.11 V | -0.12 V |
| Q3 collector | -8.44 V | -8.61 V |

## 3. Circuit

Signal path: input capacitor, first transistor, a small capacitor that takes lows away, second and third transistor as in a Fuzz Face, a tap in the last load, Level.

### Parts

| Part | Value | Function | In our model |
|---|---|---|---|
| C1 | 10 nF | From the input to ground, takes highs from the pickup | yes |
| C2 | 5 µF | Input | yes |
| R1 | 10 kΩ | From the first base to ground | yes |
| Q1 | OC75 | First transistor | yes |
| R2 | 10 kΩ | Its load | yes |
| C3 | 100 nF | To the second transistor | yes |
| Q2 | OC75 | Second transistor | yes |
| R3 | 47 kΩ | Its load | yes |
| Q3 | OC75 | Third transistor | yes |
| R4 | 470 Ω | Upper part of its load, the output is taken from here | yes |
| R5 | 8.2 kΩ | Lower part | yes |
| R6 | 100 kΩ | From Q3 back to Q2 | yes |
| ATTACK | 1 kΩ linear | How much of the signal is held back at Q3 | yes |
| C4 | 5 µF | At the wiper of ATTACK | yes |
| C5 | 10 nF | Output | yes |
| LEVEL | 100 kΩ log | Volume | yes |
| C6 | 25 to 50 µF, if there | Across the battery | no, the battery is ideal |

- **The leak is a part.** Nothing gives the first transistor a current but what leaks through it. It rests almost closed, and cuts off one half of the notes.
- **The guitar is a part**, as in [Careta](careta.md#the-guitar).

### What the stages compute to (derived)

Gain for very small signals, Level at 100 %, in dB:

| | 50 Hz | 100 Hz | 200 Hz | 400 Hz | 1 kHz | 2 kHz | 3 kHz | 5 kHz | 10 kHz |
|---|---|---|---|---|---|---|---|---|---|
| Attack 0 % | 9.3 | 19.3 | 26.1 | 28.8 | 27.4 | 20.3 | 13.0 | 2.6 | 3.3 |
| Attack 50 % | 10.7 | 22.4 | 30.5 | 33.8 | 32.6 | 25.5 | 18.1 | 7.6 | 8.0 |
| Attack 100 % | 14.6 | 29.5 | 41.3 | 47.6 | 47.8 | 40.4 | 32.3 | 20.1 | 17.9 |
| the same, another pedal | 18.2 | 33.1 | 44.9 | 51.5 | 54.2 | 54.0 | 53.0 | 50.6 | 44.8 |
| the same, guitar at 6 | -10.2 | 4.7 | 16.5 | 23.0 | 25.0 | 22.6 | 19.0 | 11.1 | 3.9 |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Level | 100 kΩ log | 80 % | `audioTaper()` | schematic, ours for the exact curve |
| Attack | 1 kΩ linear | 80 % | linear | schematic |
| Plugged into it | in the menu | Guitar | | ours |

Measured with a real guitar recording: with Attack at 80 % the pedal is as loud as the guitar alone when Level is at 82 %.

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/torto/TortoCircuit.h` | The circuit, part by part |
| `core/dsp/GuitarSource.h` | The guitar behind the input |
| `core/dsp/SlowTransistor.h` | A transistor with the charge that it stores |
| `pedals/torto/Torto.cpp` | Knobs, choice, defaults, layout |
| `render/pedals/torto.json`, `render/wedge.py` | The looks, measured on the photo |

One section with sixteen memories and nine curves, solved in one go. It uses `FineSection` (`core/dsp/Section.h`), which divides the steps where edges are steep. 8× oversampling at 44.1 and 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| OC75, gain | 70, 70 and 100 | Mullard: 90 at 3 mA [7], less at the small currents here. Fuzz Central recommends the same three |
| OC75, leakage | 4.5 µA in Q1, 2.5 µA in the others | Mullard: 4.5 µA typical [7]. The others so that the voltages at rest are the measured ones |
| OC75, saturation | 10 µA | derived from the measured voltages |
| OC75, speed | 0.72 MHz | data book: 8 kHz times a gain of 90 [8] |
| OC75, collector capacitance | 156 pF at 0 V, 40 pF at 5 V | ours, usual for small audio types of the time |
| What comes next | 1 MΩ | ours |

Left out: resistances inside the transistors, the battery running down, temperature, noise.

### Differences in the looks

- Another name, in similar letters and in one line. The line with the maker is left out.
- Fewer scratches, and no traces of a star-shaped sticker.
- The camera leans 12 degrees towards the player.

## 6. Checks

`tests/ClassicPedalTests.cpp`, groups "Torto", "Torto circuit" and "Torto cost". References from `tests/spice/torto.py`. All inputs are plucked notes.

| Case | Plugged into it | Note, peak voltage | Level / Attack | Output peak | Difference to SPICE | Test limit | What finer device models change |
|---|---|---|---|---|---|---|---|
| full | Guitar | 196 Hz, 0.25 V | 100 / 100 % | 0.46 V | -45.5 dB | -42 dB | -30.4 dB |
| half | Guitar | 110 Hz, 0.2 V | 60 / 50 % | 0.095 V | -50.3 dB | -47 dB | -30.9 dB |
| clean | Guitar at 6 | 196 Hz, 0.25 V | 100 / 0 % | 0.32 V | -62.3 dB | -58 dB | -36.9 dB |
| quiet | Guitar | 82.4 Hz, 2 mV | 80 / 90 % | 0.059 V | -59.8 dB | -56 dB | -33.9 dB |
| pedal | Another pedal | 329.6 Hz, 0.1 V | 70 / 80 % | 0.14 V | -48.5 dB | -45 dB | -25.5 dB |

With steps a quarter as long all differences are between -58.6 and -66.1 dB, so what is left is only where exactly the steep edges stand.

ngspice does not use a true exponential for a junction that is blocked by more than 0.08 V. In nearly all circuits nobody can tell. Here the second transistor rests with 0.1 V, and its gain came out 3 % wrong. The reference adds what is missing. Before that the quiet case differed by -38.8 dB, now by -59.7 dB.

| Check | Limit | Measured |
|---|---|---|
| Another pedal in front, 3 kHz | 18 to 24 dB more | 20.7 dB |
| Volume of the guitar from 10 to 6, 400 Hz | 21 to 28 dB less | 24.6 dB |
| Attack from 0 to 100 %, 1 kHz | 18 to 23 dB more | 20.4 dB |
| Folded tones at everything full, 48 kHz: 440 / 1318.5 / 2637 Hz | -80 / -75 / -70 dB | -92.1 / -88.3 / -88.1 dB |
| Cost of one core, stereo, 48 kHz | 18 % | 13 % |

## 7. Caveats and open questions

- **Never compared with a real Tone Bender.**
- **No two old ones sound alike.** Leakage differs by a factor of ten between parts of the same type, and with the temperature.
- **Collector capacitance of the OC75** is not from its data sheet. It sets how dark the pedal is above 3 kHz.
- **Your guitar:** the model has the impedance of a Stratocaster, whatever you play.

## 8. Sources

1. [Vero P2P, Tone Bender MkII component values table](https://vero-p2p.blogspot.com/2022/10/tone-bender-mkii-component-values-table.html): values of old units by version, voltages measured on a real one.
2. [Fuzz Central, Sola Sound ToneBender Professional MkII](http://fuzzcentral.ssguitar.com/mkII.php): drawings of three versions, photo of an old board.
3. [Colorsound Tone Bender MkII Professional](https://schematicheaven.net/effects/colorsound_tonebender_mkII_pro.pdf): drawing with OC81D.
4. [fuzzboxes.org, Sola Sound Tone Bender Professional MkII](https://fuzzboxes.org/tonebendermkii): history, photos of old units outside and inside. The model for the artwork is the "large board" one.
5. [Chicago Music Exchange, Sola Sound Professional MkII](https://www.chicagomusicexchange.com/products/sola-sound-professional-mkii-tone-bender-2543650): photos of a remake by D*A*M, used for the shape of the knobs and the slope of the box.
6. [General Guitar Gadgets, Tone Bender Mark II Professional](https://schematicheaven.net/effects/ggg_colorsound_tonebenderpro_mkII_pnp.pdf): another drawing.
7. [Mullard Data Book 1965-66](https://www.worldradiohistory.com/Archive-Catalogs/Suppliers/MNO/Mullard-Data-book-1965-1966-47-pages.pdf): data of the OC75.
8. [KyteLabs InfoBase, germanium transistors](https://www.qsl.net/d/dl7avf/charts/semi/gektdyn.html): cut-off frequency of the OC75.
