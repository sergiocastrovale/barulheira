# Fábrica

<img src="images/fabrica.webp" alt="Fábrica" height="360">

Fuzz after the ZVEX Fuzz Factory. Origins are explained in the [index](../README.md).

## How to use it

Three transistors and five knobs, four of which change the voltages that the transistors rest at. So every knob changes what the others do, and with some settings the pedal squeals on its own.

- **Place:** first of all pedals. The guitar is a part of the circuit.
- **Start** with the defaults and turn one knob at a time.
- **Gate:** to the right it closes between notes, to the left it opens.
- **Comp:** adds attack to the left, squashes to the right.
- **Drive:** more fuzz to the right, for most settings of Comp.
- **Stab:** fully right is a normal fuzz. Turned back, it starves the circuit, and the pedal squeals. The tone falls the further you turn it.
- **Careful:** when it squeals, it plays without a guitar, until you switch it off or turn Stab up.

One choice is in the menu of the pedal, which a right click opens: **Plugged into it**, the same as in [Careta](careta.md).

The settings of the maker's manual [6], where 7:00 is fully left and 5:00 fully right:

| To get | Gate | Comp | Drive | Stab |
|---|---|---|---|---|
| Compression, our default | 80 % | 20 % | 100 % | 100 % |
| Velcro: torn, silent between notes | 0 % | 100 % | 100 % | 70 % |
| Octave | 75 % | 0 % | 0 % | 100 % |
| Smooth | 0 % | 80 % | 100 % | 100 % |
| Radio: squeals, tuned with Stab | 0 % | 30 % | 50 % | 60 to 90 % |

For all of them the manual sets Volume to 30 %, which is 8 to 15 dB louder than the guitar. At 10 % it is a little louder than the guitar alone.

## 1. Exact model

| | |
|---|---|
| Maker and model | ZVEX Effects, Fuzz Factory |
| Version | The one with two AC128, hand painted |
| Circuit we follow | Drawing by M. Chittum, revision 1.1 of 2008 [1] |
| Second source | Layouts by Tagboard Effects [2] and Effects Layouts [3], which others built, and Aion FX's "Flare" [4]. All four have the same parts |
| Looks | Drawn after the maker's photo of a hand painted one [5], with a picture of our own in the same manner |

The maker has not published a drawing.

### Where the sources disagree

| Part | Sources | We use |
|---|---|---|
| Stab | 5 kΩ [1, 2, 3], 10 kΩ [4] | 5 kΩ. With 10 kΩ only the left half would differ |
| Capacitor between the first two transistors | 100 nF [1, 2, 3], in [4] 100 nF in the text and 10 nF in the parts list | 100 nF |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Current, switched on | less than 3 mA | manual [6] |
| Supply | 9 V | manual [6] |

## 3. Circuit

Signal path: silicon transistor as a booster, two germanium transistors that set each other's voltages, Volume.

### Parts (all values: schematic. The drawings do not number them)

| Part | Value | Function | In our model |
|---|---|---|---|
| Input capacitor | 10 µF | Input | yes |
| Q1 | 2N3904 | Booster | yes |
| Its resistors | 220 kΩ, 10 kΩ | Rest voltage, load | yes |
| Capacitor behind it | 100 nF | Into the second transistor | yes |
| Q2, Q3 | AC128, germanium | Fuzz | yes, with their charge |
| Resistor from Q3 back to Q2 | 47 kΩ | Holds both together | yes |
| GATE | 10 kΩ linear, 470 Ω in front | Load of Q2 | yes |
| COMP | 10 kΩ linear | From the supply to Q3 | yes |
| DRIVE | 10 kΩ linear, 10 µF at its wiper | How much of the signal is held back at Q3 | yes |
| Load of Q3 | 5.1 kΩ and VOLUME, 5 kΩ linear | Output is taken from Volume | yes |
| Output | 10 µF, 220 kΩ | | yes, with the input of the next pedal behind it, 0.1 µF and 1 MΩ |
| STAB | 5 kΩ linear | Between battery and circuit | yes |

There is no capacitor across the supply behind Stab. So the current of the transistors changes their own supply, and that is what makes it squeal.

### What it computes to (derived)

Resting voltages against ground, with 9 V:

| Setting | Collector of Q1 | Collector of Q2 | Emitter of Q3 | Collector of Q3 |
|---|---|---|---|---|
| Compression | 1.33 V | 7.19 V | 7.27 V | 4.25 V |
| Smooth | 1.33 V | 8.42 V | 8.49 V | 3.15 V |
| Octave | 1.33 V | 7.43 V | 7.50 V | 3.30 V |

The circuit takes 1.2 to 2 mA with Gate to the left, in line with the manual. Gate at 80 % takes 4 mA, and 100 % takes 10 mA.

The squeal, with Gate 0 %, Comp 30 %, Drive 50 % and no guitar:

| Stab | Tone |
|---|---|
| 100 % | silent |
| 90 % | 1270 Hz |
| 85 % | 930 Hz |
| 80 % | 755 Hz |
| 70 % | 565 Hz |
| 60 % | 470 Hz |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Volume | 5 kΩ linear | 10 % | linear | schematic |
| Gate | 10 kΩ linear | 80 % | 470 Ω + 10 kΩ × (1 - knob) | schematic |
| Comp | 10 kΩ linear | 20 % | 10 kΩ × (1 - knob) | schematic |
| Drive | 10 kΩ linear | 100 % | position of the wiper | schematic |
| Stab | 5 kΩ linear | 100 % | 5 kΩ × (1 - knob) | schematic |
| Plugged into it | in the menu | Guitar | | ours |

The defaults are the first setting of the manual, with less Volume. Which way each knob turns follows from the wiring in the layouts and from those settings.

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/fabrica/FabricaCircuit.h` | The circuit, part by part |
| `core/dsp/SlowTransistor.h` | A germanium transistor with the charge that it stores |
| `core/dsp/GuitarSource.h` | The guitar behind the input. Shared with other pedals that load it |
| `pedals/fabrica/Fabrica.cpp` | Knobs, choice, defaults, layout |
| `render/pedals/fabrica.json`, `works()` in `render/ornaments.py` | The looks, measured on the photo |

- One section for everything, because everything in it depends on everything. It uses `FineSection`, which divides the steps where edges are steep. 8× oversampling at 44.1 and 48 kHz.
- It never rests, unlike most of our pedals, because it can play on its own.

| Constant | Value | Origin |
|---|---|---|
| AC128 | the one of [Careta](careta.md), after Mullard's data | |
| Gain of Q2 and Q3 | 80 and 120 | ours, within the 70 to 100 and 100 to 150 that the page of the layout recommends [2] |
| Leakage of both | about 1 µA | ours: good ones |
| 2N3904 | gain 250, 6.7e-15 A | typical for the type |

The input of the next pedal is in the model because the output capacitor holds a voltage for seconds after a turn of Volume. Every real input blocks that, and so does ours.

Left out: supply sag of an old battery, the temperature, noise.

### Differences in the looks

- Another name and another picture: a factory by night that smokes, in the manner of the hand painted ones, whose pictures all differ.
- One color for all letters of the name.

## 6. Checks

`tests/RigPedalTests.cpp`, groups "Fabrica", "Fabrica circuit" and "Fabrica cost". References from `tests/spice/fabrica.py`. All inputs are plucked notes.

| Case | Note, peak voltage | Volume / Gate / Comp / Drive / Stab | Output peak | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| compression | 196 Hz, 0.25 V | 30 / 80 / 20 / 100 / 100 | 0.629 V | -45.7 dB | -43 |
| smooth | 110 Hz, 0.2 V | 30 / 0 / 80 / 100 / 100 | 0.798 V | -48.8 dB | -46 |
| octave | 329.6 Hz, 0.15 V | 30 / 75 / 0 / 0 / 100 | 0.781 V | -36.9 dB | -34 |

Settings that squeal are compared by their tone and level, because two oscillators never stay in step. Of six such settings, all had the same tone as in SPICE within 5 Hz and the same level within 0.1 %.

| Check | Limit | Measured |
|---|---|---|
| Tone of the squeal with Stab at 85 % / 60 % | 932 ± 20 / 472 ± 15 Hz, the numbers of SPICE | 934 / 471 Hz |
| Silent after a note with Stab at 100 % | -50 dBFS | -67 dBFS |
| Aliasing, -12 dBFS tone at 440 / 1318.5 / 2637 Hz | -60 / -58 / -55 dB | -64 to -71 / -62 to -66 / -59 to -62 dB |
| Processing cost, stereo 48 kHz | 20 % of a core | 13.2 % |

## 7. Caveats and open questions

- **Never compared with a real Fuzz Factory.**
- **No drawing by the maker.** Four independent ones agree, two of them built by many people.
- **The transistors decide a lot.** Real AC128 have gains from 50 to 200 and leak more when they are warm. Two real pedals squeal at different settings and tones. Ours is one pedal with good transistors.

## 8. Sources

1. [M. Chittum, ZVEX Fuzz Factory, revision 1.1](http://solgrind.files.wordpress.com/2008/02/zvex-fuzzfactory-rev1-1.gif): the drawing.
2. [Tagboard Effects, ZVEX Fuzz Factory](https://tagboardeffects.blogspot.com/2012/10/zvex-fuzz-factory-compact-layout.html): layout with values, and reports of those who built it.
3. [Effects Layouts, ZVEX Fuzz Factory](https://effectslayouts.blogspot.com/2014/11/zvex-fuzz-factory.html): layout with values.
4. [Aion FX, Flare Fuzz Machine](https://aionfx.com/app/files/docs/flare_documentation.pdf): drawing with added controls, and notes on the transistors.
5. [ZVEX, Fuzz Factory](https://www.zvex.com/guitar-pedals/fuzz-factory-guitar-effects-pedal): the photo for the artwork.
6. [ZVEX, Fuzz Factory instructions](https://www.zvex.com/s/FuzzFactory2020Instructions.pdf): settings, what the knobs do, current.
