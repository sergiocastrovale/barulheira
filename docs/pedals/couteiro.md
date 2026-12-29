# Couteiro

<img src="images/couteiro.webp" alt="Couteiro" height="300">

Treble booster after the Dallas Rangemaster. Origins are explained in the [index](../README.md).

## How to use it

One transistor and one knob, from 1965. In front of a dark British amp that is already loud it adds bite and a lot of drive, while the low strings stay firm. Rory Gallagher and Brian May built their sounds on one, or on a relative of it.

- **Place:** first of all pedals. It loads the guitar, and that is a part of its sound.
- **Boost:** made to stay at or near the top. The volume of the guitar does the rest.
- **Amp:** an old one without a master volume, turned up, at its dark input. Into a bright, clean amp it is shrill.

A right click opens the menu of the pedal, with a choice that the real one does not have:

| Choice | Options | What it does |
|---|---|---|
| **Plugged into it** | Guitar (default) | The recorded guitar with a Stratocaster pickup behind it |
| | Guitar, volume at 8 or at 6 | The same with its volume knob turned down. Cleaner, and flatter in the highs |
| | Another pedal | Much more above 3 kHz |

| To get | Boost | Plugged into it | Factory preset |
|---|---|---|---|
| Heavy rock of 1970 | 100 % | Guitar | Steel Fellow |

## 1. Exact model

| | |
|---|---|
| Maker and model | Dallas, Rangemaster Treble Booster |
| Version | 1965 to about 1967, in the grey-blue box, with an OC44 |
| Circuit we follow | Fuzz Central [1] |
| Second source | ElectroSmash [2], the same value for every part |
| Third source | Photos of the inside of an original of 1965 [3]. The colours of its resistors read 470 kΩ, 68 kΩ and 3.9 kΩ, the print on the input capacitor .005 µF, and the one on the pot 10 kΩ |
| Looks | Drawn after photos of the same unit [3] |

### Where the sources disagree

| Part | Sources | We use |
|---|---|---|
| Transistor | OC44 [1] [2], OC71 in the unit on the photos [3] | OC44, which the two drawings name |
| Pot | 10 kΩ, sometimes 20 kΩ [2] | 10 kΩ, also on the photos |

## 2. Published specs

No data by the maker is known. Calculated or recommended by others:

| Item | Value | Source |
|---|---|---|
| Collector at rest | -7 V is held to be the best. The right transistor has a gain of 75 to 100 | ElectroSmash [2] |
| Gain | 38 dB | ElectroSmash [2] |
| Input impedance | 12 kΩ | ElectroSmash [2] |
| Lows leave below | 2.6 kHz | ElectroSmash [2] |

## 3. Circuit

Signal path: a very small input capacitor, one transistor, the pot as its load, and the output from the wiper. Plus is ground.

### Parts

| Part | Value | Function | In our model |
|---|---|---|---|
| C1 | 5 nF | Input. With the 12 kΩ behind it, it takes the lows out | yes |
| R1, R2 | 470 kΩ, 68 kΩ | Voltage of the base | yes |
| Q1 | OC44 | The transistor | yes |
| R3, C3 | 3.9 kΩ, 47 µF | Hold its current steady, but let the signal have all of the gain | yes |
| BOOST | 10 kΩ log | Load of the transistor, and volume | yes |
| C2 | 10 nF | Output | yes |
| C4 | 47 µF | Beside the battery | no, our battery does not give in |
| Battery | -9 V | | yes |

### The guitar

As with [Careta](careta.md), pickup, volume knob and cable are a part of the circuit: 5.8 kΩ and 2.2 H, 470 pF, pots of 250 kΩ.

### What the stage computes to (derived)

At rest: -6.6 V at the collector, -1.04 V at the base, -0.94 V at the emitter. The published best is -7 V.

Gain for very small signals in dB:

| | 50 Hz | 100 | 200 | 400 | 1 kHz | 2 kHz | 3 kHz | 5 kHz | 10 kHz |
|---|---|---|---|---|---|---|---|---|---|
| Boost 100 %, guitar | 2.3 | 8.7 | 14.8 | 21.1 | 30.4 | 30.4 | 24.4 | 16.9 | 23.0 |
| Boost 60 %, guitar | -10.6 | -4.2 | 1.9 | 8.2 | 17.5 | 17.5 | 11.6 | 4.1 | 10.1 |
| Boost 100 %, guitar at 6 | -10.9 | -4.6 | 1.1 | 6.0 | 9.7 | 10.3 | 9.6 | 7.2 | 9.4 |
| Boost 100 %, another pedal | 2.3 | 8.6 | 14.7 | 20.6 | 28.1 | 32.6 | 34.4 | 35.7 | 36.3 |

With a guitar it is less a treble boost than one of the upper middle: the coil of the pickup and the small input capacitor resonate between 1 and 2 kHz, and what lies above has a hard way through the coil. Simple models that skip the guitar are 10 to 19 dB too bright from 3 to 5 kHz.

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Boost | 10 kΩ log | 60 % | `audioTaper()` | [2], ours for the exact curve |
| Plugged into it | in the menu | Guitar | | ours |

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/couteiro/CouteiroCircuit.h` | The circuit, part by part |
| `core/dsp/GuitarSource.h` | The guitar behind the input. Shared with Careta |
| `core/dsp/SlowTransistor.h` | A transistor with the charge that it stores |
| `pedals/couteiro/Couteiro.cpp` | Knob, choice, default, layout |
| `render/pedals/couteiro.json` | The looks, measured on the photos |

- One section with eight memories, solved in one go.
- It uses `FineSection` (`core/dsp/Section.h`), which divides the steps where edges are steep. 8× oversampling at 44.1 and 48 kHz.
- It is calculated upside down, with plus on top, and turned back at both ends.

| Constant | Value | Origin |
|---|---|---|
| OC44, speed | 15 MHz | Mullard, average [4] |
| OC44, gain | 100 | ours, from what ElectroSmash recommends |
| OC44, saturation current, leakage, charge | 4 µA, 0.5 µA, 42 pF at 0 V | ours, estimates: we have no full data sheet |
| Voltage that the junction has built in | 0.35 V | usual for germanium |
| What comes next | 1 MΩ | ours |

Left out: resistances inside the transistor, temperature, noise, the battery running down.

### Differences in the looks

- The name stands in the middle.
- Another name and maker. The notes and the clef are left out, and so are the four screws.
- It is the front of the box, seen straight on. On the real one the output is a cable that leaves through the back.
- ON is down, as on the real one.

## 6. Checks

`tests/RigPedalTests.cpp`, groups "Couteiro", "Couteiro circuit" and "Couteiro cost". References from `tests/spice/couteiro.py`.

| Case | Note, peak voltage | Boost | Plugged into it | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| guitar | 196 Hz, 0.25 V | 100 % | Guitar | -76.1 dB | -74 |
| hard | 82.4 Hz, 0.8 V | 100 % | Guitar | -79.5 dB | -77 |
| half | 329.6 Hz, 0.2 V | 50 % | Guitar | -75.3 dB | -73 |
| clean | 196 Hz, 0.25 V | 100 % | Volume at 6 | -77.8 dB | -75 |
| quiet | 440 Hz, 2 mV | 90 % | Guitar | -73.3 dB | -71 |
| pedal | 110 Hz, 0.1 V | 80 % | Another pedal | -78.4 dB | -76 |

| Check | Limit | Measured |
|---|---|---|
| Unwanted sound with Boost at 100 %, at 440 / 1318.5 / 2637 Hz, 48 kHz | -120 / -105 / -95 dB | -136 / -119 / -107 dB |
| 2.5 kHz over 160 Hz behind another pedal | 18 to 25 dB | passes |
| CPU, stereo at 48 kHz | 8 % of one core | 2.8 % |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- Nobody has compared it with a real one, and nobody has judged it by ear yet.
- No two real ones sound the same: gain and leakage of old germanium transistors differ a lot, also with the temperature of the room. Ours is one good one.
- Famous ones were modified by technicians, and nobody says how. Ours is the standard circuit.
- Pickups with fewer turns or more, like P-90s and humbuckers, move the peak. The model knows only one pickup.
- Humming louder than the guitar, as real ones do near a transformer, is left out.

## 8. Sources

1. Fuzz Central, drawing of the Rangemaster: http://fuzzcentral.ssguitar.com/rangemaster.php
2. ElectroSmash, Dallas Rangemaster analysis: https://web.archive.org/web/2023/https://www.electrosmash.com/dallas-rangemaster
3. Photos of an original of 1965, inside and outside: https://vintageandrare.com/product/Dallas-Rangemaster-Treble-Booster-1965-58119
4. Mullard, Transistor radios, circuitry and servicing, 1962, page 17 of the text: https://www.worldradiohistory.com/UK/Miscellaneous/Mullard-Transistor-radios-circuitry-and-servicing-1962.pdf
