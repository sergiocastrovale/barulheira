# Joia

<img src="images/joia.webp" alt="Joia" height="360">

Wah after the GEM Wah-Wah, which JEN built in Italy around 1970. Origins are explained in the [index](../README.md).

## How to use it

A peak that a treadle moves through the mids, between 570 Hz and 3 kHz. That is a third further up than [Birra](birra.md), so it cuts more and growls less. The name is Portuguese for a jewel.

- **Move it:** drag the treadle up to bring the toe down. With an expression pedal: right-click the treadle, choose "Assign MIDI", and rock your pedal.
- **Switch it off:** click the metal at the toe. The switch of the real one lies below it.
- **Place:** in front of the distortion.
- **Plugged into it** is in the menu of the pedal, see [birra.md](birra.md).

| To get | Pedal |
|---|---|
| Sharp funk rhythm | rock it between 40% and 90% |
| Nasal lead | 50%, left there |
| Bright, quacking lead | 85%, left there |

## 1. Exact model

| | |
|---|---|
| Maker and model | JEN Elettronica, sold by GEM as "Wah-Wah" |
| Version | Black wrinkle paint, cut corners, "GEM" on a plate, jacks marked "Brevettato" (patented) |
| Circuit we follow | The Vox V846, which JEN also built, with the parts that differ in a traced wah from Italy of 1972 [2] |
| Why not its own drawing | We found none, neither from the factory nor traced |
| Looks | Drawn after photos of one, from above, from the side and of its inside [1] |

**How sure is this?** The photo of the inside shows the parts of a V846, and capacitors with colour bands instead of numbers. The person who traced the other Italian wah found the same kind of capacitors there and read them as 3900 pF. So the same maker and the same parts are likely, but not proven.

## 2. Published specs

None that we found.

## 3. Circuit

How it works is explained in [birra.md](birra.md). This table only has the values that differ from Birra, or that come from the trace.

| Part of the V846 | Birra | Joia | Origin | In our model |
|---|---|---|---|---|
| C1, input | 10 nF | 3.9 nF | trace [2] | yes |
| C2, makes the peak together with the coil | 10 nF | 3.9 nF | trace [2] | yes |
| C4, C5 | 220 nF | 220 nF | trace [2] | yes |
| C3 | 4 µF | 4.7 µF | trace [2] | yes |
| Coil | 0.51 H | 0.70 H | the middle of what owners measure in wahs by JEN, 0.6 to 0.8 H [3] | yes |
| Q1, Q2 | gain 420 | BC170B, gain 400 | trace [2] | yes |
| 10 µF | - | somewhere | trace [2]. Its text does not say where. Probably across the battery | no |
| All resistors, pot | - | as Birra | V846 | yes |

### Where the peak is

From our SPICE netlist, behind another pedal:

| Pedal | Birra | Joia | Gain of Joia there |
|---|---|---|---|
| 0 % (heel) | 429 Hz | 569 Hz | 16.8 dB |
| 25 % | 487 Hz | 650 Hz | 17.0 dB |
| 50 % | 579 Hz | 772 Hz | 17.3 dB |
| 75 % | 768 Hz | 1030 Hz | 17.6 dB |
| 90 % | 1097 Hz | 1480 Hz | 17.9 dB |
| 100 % (toe) | 2215 Hz | 3006 Hz | 18.1 dB |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Pedal | 100 kΩ | 60 % | linear | V846 |
| On | switch below the toe | off | passes the signal unchanged | ours. The real one still loads the guitar when it is off |
| Plugged Into It | not on the real one | Guitar | what is in front | ours |

## 5. How our code models it

| File | Role |
|---|---|
| `core/dsp/WahFilter.h` | The circuit, part by part, shared with Birra |
| `pedals/joia/JoiaCircuit.h` | The values of this one |
| `core/dsp/GuitarSource.h` | The pickup, cable and pots of the guitar, see [birra.md](birra.md) |
| `render/pedals/joia.json`, `render/bevelled.py` | The looks, measured on the photos |

The whole filter is one section with both transistors, solved together with the coil of the guitar.

### Differences in the looks

- Another name on the plate. It lies on top of the box, where one can see it. The real one has it on the front, turned towards the audience.
- The labels of the two jacks on the left side cannot be seen from above.
- The box is as high as all our pedals, and the camera leans 12 degrees towards the player.

## 6. Checks

`tests/MorePedalTests.cpp`, groups "Joia", "Joia circuit", "Joia cost" and "joia at rest". References from `tests/spice/joia.py`. All inputs are plucked notes.

| Case | Note, voltage | Setting | Output peak | Difference to SPICE | Test limit | What finer transistor models change |
|---|---|---|---|---|---|---|
| heel | 110 Hz, 0.20 V | 0 % | 0.306 V | -58.4 dB | -55 | -40 dB |
| middle | 196 Hz, 0.25 V | 50 % | 0.342 V | -69.0 dB | -50 | -50 dB |
| toe | 196 Hz, 0.25 V | 100 %, guitar at 6 | 0.048 V | -75.3 dB | -60 | -56 dB |
| quiet | 82 Hz, 2 mV | 30 % | 0.001 V | -71.0 dB | -55 | -52 dB |
| loud | 147 Hz, 0.80 V | 35 %, behind a pedal | 1.251 V | -61.4 dB | -50 | -43 dB |

| Check | Limit | Measured |
|---|---|---|
| Aliasing with the toe down, -12 dBFS tone at 440 / 1318.5 / 2637 Hz | -80 / -70 / -60 dB | -133 dB or better |
| Gain at 570 Hz with the heel down, at 3 kHz with the toe down | 15.5 to 17.5 dB, 16.5 to 19 dB | passes |
| Processing cost, stereo 48 kHz | 10 % of a core | 3.5 % |

## 7. Caveats and open questions

- **Never compared with a real one, and pieced together.** If you own a GEM, the values of the two banded capacitors and the coil would settle it.
- **Coil.** 0.7 H is the middle of a range. At 0.6 H all peaks are 8 % higher, at 0.8 H 6 % lower.
- **Pot.** Linear, as in Birra. Nobody has published the curve of the Italian ones.

## 8. Sources

1. [Effects Database, GEM Wah-Wah](https://www.effectsdatabase.com/model/gem/wahwah): photos of the outside and the inside, the model for the artwork.
2. [Jack Orman, Dallas Arbiter Fuzz-Wah Face, made in Italy in 1972](https://www.muzique.com/schem/fwf.htm): a traced circuit and a list of its parts.
3. [PedalPCB forum](https://forum.pedalpcb.com/goto/post?id=330620): coils of wahs by JEN from the seventies.
4. For the V846 see the sources of [birra.md](birra.md).
