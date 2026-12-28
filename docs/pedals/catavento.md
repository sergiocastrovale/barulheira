# Catavento

<img src="images/catavento.webp" alt="Catavento" height="360">

Fuzz, wah and volume pedal in one treadle, after the Fender Fuzz-Wah of the seventies. Origins are explained in the [index](../README.md).

## How to use it

Two footswitches stand on the treadle: the left one is the wah, the right one the fuzz. With the wah off, the treadle is a volume pedal.

- **Place:** first of all pedals. The fuzz wants the guitar itself.
- **Treadle:** drag it up for the toe, down for the heel. Click its toe to switch the whole pedal on and off.
- **Wheels:** Fuzz Level and Wah Level set how loud each effect is, Blend mixes the clean guitar into the fuzz.
- **Wah without fuzz** is sharp and narrow. With fuzz it sings, because the fuzz gives it more to filter.
- **Plugged into it** is in the menu of the pedal, see [birra.md](birra.md).

| To get | Fuzz | Wah | Fuzz Level | Wah Level | Blend | Pedal |
|---|---|---|---|---|---|---|
| Funk rhythm | off | on | - | 70% | - | in motion |
| Singing lead, treadle left standing | on | on | 60% | 60% | 100% | 80% |
| Bass that stays firm under the fuzz | on | off | 100% | - | 55% | 100% |
| Volume pedal | off | off | - | - | - | in motion |

## 1. Exact model

| | |
|---|---|
| Maker and model | Fender (CBS), Fuzz-Wah |
| Version | The later, adjustable one, with three thumbwheels and an op amp |
| Circuit we follow | The factory drawing, part 011747 revision A [1]. Part numbers are theirs |
| Why this one | It is the only one whose factory drawing we found |
| Looks | Drawn after photos of a worn one of bare aluminium, from above and from the side [2] |

The first version has a chrome box with the switches on both sides and no wheels. It is another circuit and is not modelled.

## 2. Published specs

Fender published none that we found. The parts list of September 1976 [1] confirms the values and names the dual pot of the treadle: 10 kΩ and 1 MΩ.

## 3. Circuit

Signal path: fuzz, then wah or volume. The switches decide who is in the way.

### Parts (all values: factory drawing)

| Part | Value | Function | In our model |
|---|---|---|---|
| C3, R4, R5 | 100 nF, 220 kΩ, 100 kΩ | Input of the fuzz | yes |
| Q1, R7, R8 | 2N3392 (2N3391 in the parts list), 10 kΩ twice | Gives the signal twice: turned over for the fuzz, as it is for Blend | yes |
| C6, R11 | 100 nF, 10 kΩ | Into the op amp | yes |
| A1, second half | CA3458T | Fuzz amplifier | yes, with its speed and its limits |
| R13, R16, C9 | 100 kΩ twice, 25 µF | Feedback for direct voltage only | yes |
| R15, C10 | 10 MΩ, 22 pF | Feedback for the signal | yes |
| R18, C15, CR1, CR2 | 56 kΩ, 10 µF, two diodes | Clipping | yes |
| R21 | 1 MΩ | Fuzz Level | yes |
| R22, C7 | 1 MΩ, 100 nF | Blend | yes |
| C1, R1, R6 | 22 nF, 820 kΩ, 120 kΩ | Input of the wah, takes 18 dB away | yes |
| A1, first half | CA3458T | Wah amplifier | yes |
| R9, R14, C8 | 100 kΩ, 120 kΩ, 220 pF | Feedback | yes |
| C11, C12, C13, R17 | 22 nF three times, 10 kΩ | Filter in the feedback | yes |
| R19 | 10 kΩ | Pot of the treadle: moves the peak | yes |
| C14, R20 | 1 µF, 1 MΩ | Wah Level | yes |
| R12 | 1 MΩ | Other half of that pot: volume | yes |
| R2, R3, C2, C4, C5 | 10 kΩ twice, 50 µF, 25 µF twice | Half of the supply | as a fixed 4.5 V |

### What the stages compute to (derived)

| Stage | Value |
|---|---|
| Load on the guitar with the fuzz on, R4 with R5 | below 69 kΩ |
| Load with the fuzz off | 485 kΩ with the wah, 1 MΩ as a volume pedal |
| Highs of the fuzz amplifier, R15 with C10 | 723 Hz upwards it falls, until the diodes hide that |

From our SPICE netlist, for a very quiet signal and Wah Level at 100 %:

| Treadle | Peak | Gain there |
|---|---|---|
| Heel | 401 Hz | 20 dB |
| 50 % | 476 Hz | 21 dB |
| 75 % | 600 Hz | 19 dB |
| 95 % | 1131 Hz | 17 dB |
| Toe | 2.0 kHz | 17 dB |

Most of the way lies in the last quarter of the treadle. That follows from the drawing, if the pot is linear.

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Pedal | 10 kΩ and 1 MΩ | 60 % | linear, up to 98 % of the pot | drawing, taper and end ours |
| Fuzz Level | 1 MΩ | 60 % | `audioTaper` | drawing, taper ours |
| Wah Level | 1 MΩ | 60 % | `audioTaper` | drawing, taper ours |
| Blend | 1 MΩ | 100 % | linear, 0 = clean | drawing, taper ours |
| Fuzz, Wah | S1, S2 | on | they reroute the signal | drawing |
| On | not on the real one | off | passes the signal unchanged | ours |
| Plugged Into It | not on the real one | Guitar | what is in front | ours |

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/catavento/CataventoCircuit.h` | The circuit, part by part |
| `pedals/catavento/Catavento.cpp` | Knobs, switches, defaults, layout |
| `core/dsp/GuitarSource.h` | The pickup, cable and pots of the guitar, see [birra.md](birra.md) |
| `core/CircuitStage.h` | Oversampling, knob smoothing |
| `render/pedals/catavento.json`, `render/casting.py` | The looks, measured on the photos |

- Three sections: fuzz, the same place without fuzz, and wah. Only those in the way of the signal are calculated.
- The wah and the volume pot load what stands before them, so the front has that load built in.

| Constant | Value | Origin |
|---|---|---|
| Op amp | 1 MHz, 0.5 V/µs, stops about 1 V before the supply | data sheets of the 1458 family |
| Gain of Q1 | 400 | the middle of the 2N3391 |
| Diodes | like a 1N4148 | ours, the drawing names no type |

Simplifications: in the wah the op amp has no limit to its speed, because it never needs it there. Left out: noise and the click of the switches.

### Differences in the looks

- No name on it, like on the photo.
- The treadle is shorter than on the real one, so that the three wheels and their words can be larger.
- Jacks stand on both sides, so that one sees where the cables go.
- The box is as high as all our pedals, and the camera leans 12 degrees towards the player.

## 6. Checks

`tests/MorePedalTests.cpp`, groups "Catavento", "Catavento circuit", "Catavento cost" and "catavento at rest". References from `tests/spice/catavento.py`. All inputs are plucked notes.

| Case | Note, voltage | Setting | Output peak | Difference to SPICE | Test limit | What finer device models change |
|---|---|---|---|---|---|---|
| fuzz | 147 Hz, 0.25 V | fuzz 50 %, toe | 0.078 V | -67.8 dB | -50 | -57 dB |
| blend | 220 Hz, 0.10 V | fuzz 70 %, Blend 40 %, volume 60 %, guitar at 8 | 0.026 V | -67.7 dB | -50 | -57 dB |
| heel | 110 Hz, 0.40 V | wah 100 %, pedal 5 % | 0.665 V | -71.5 dB | -50 | nothing |
| toe | 196 Hz, 0.40 V | wah 80 %, pedal 95 %, behind a pedal | 0.310 V | -80.7 dB | -50 | nothing |
| both | 82 Hz, 0.60 V | everything 100 %, pedal 50 % | 1.013 V | -62.0 dB | -45 | -66 dB |

| Check | Limit | Measured |
|---|---|---|
| Aliasing with everything at 100 %, -12 dBFS tone at 440 / 1318.5 / 2637 Hz | -80 / -70 / -60 dB | -82 / -87 / -77 dB |
| Gain of the wah at 400 Hz and 2 kHz, heel down | 16 to 22 dB, -18 to -11 dB | passes |
| The same, toe down | -6 to -1 dB, 14 to 18 dB | passes |
| Volume pedal at toe, middle and heel | -1.5 to 0 dB, -10 to -6 dB, below -80 dB | passes |
| Fuzz for a quiet note of 300 Hz | 34 to 40 dB | passes |
| Blend at 0 is clean | -3 to 1 dB | passes |
| Processing cost, stereo 48 kHz | 14 % of a core | 4.3 % typical, 4.4 % at its loudest |

## 7. Caveats and open questions

- **Never compared with a real Fuzz-Wah.** The checks prove that the code solves this drawing.
- **Pots of the treadle.** Neither drawing nor parts list gives their taper, nor how far the treadle turns them. We take linear ones that stop at 98 %, which puts the highest peak at 2 kHz, where other wahs have it.
- **Direction.** The drawing marks "C.W." on both halves. It puts loud and high at the same end, which we take for the toe.
- **Diodes.** Only drawn, without type. Germanium ones would make the fuzz softer and quieter.

## 8. Sources

1. [Fender, Fuzz-Wah schematic 011747 and parts price list of September 1976](https://archive.org/details/fender_FUZZ-WAH_SCHEMATICS), Internet Archive: all part values.
2. [Effects Database, Fender Fuzz-Wah](https://www.effectsdatabase.com/model/fender/fuzzwah/2): photos of the later version, the model for the artwork. The [first one](https://www.effectsdatabase.com/model/fender/fuzzwah) for comparison.
