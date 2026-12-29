# Amor

<img src="images/amor.webp" alt="Amor" height="360">

Flanger after the Electro-Harmonix Electric Mistress, in its second version of 1976. Origins are explained in the [index](../README.md).

## How to use it

A copy of the sound, a few thousandths of a second late, is mixed with the sound itself, and notches sweep through the overtones. It is softer and more watery than [Ciclone](ciclone.md): the copy is a little quieter than the guitar, so the notches are deep but the peaks are not sharp. The name is Portuguese for mistress.

- **Rate:** one sweep in 13 s to nine in a second. The upper third is a fast warble.
- **Range:** how far it sweeps. All the way right it goes from 1.2 to 11.7 ms, which is close to a chorus at its long end.
- **Color:** how much of the delayed sound goes round again. Left: a soft swirl. Right: hollow and metallic. It never howls.
- **Filter Matrix:** a switch at the top edge. The sweep stops, and Range chooses by hand where the notches stand. With Color up, single notes ring like bells.
- **Place:** in front of a clean amp for shimmer, after a fuzz for the big sweep.

| To get | Rate | Range | Color | Filter Matrix |
|---|---|---|---|---|
| Slow shimmer over clean arpeggios | 20 % | 70 % | 60 % | off |
| Almost a chorus | 45 % | 100 % | 0 % | off |
| Fuzz solo that turns inside out | 10 % | 100 % | 90 % | off |
| Warble | 80 % | 30 % | 30 % | off |
| Bells | | 25 % | 100 % | on |

## 1. Exact model

| | |
|---|---|
| Maker and model | Electro-Harmonix, Electric Mistress, version 2, 1976 to 1977 |
| Circuit we follow | The drawing that Ralf Metzger made from his own unit of 1977 [1] |
| Delay chip | Reticon SAD1024, both halves in turn, 512 samples |
| Second source | None for this version. He measured his unit: voltages, waveforms, clock and frequency response [2]. Our model meets those |
| Other versions | There are at least five, and later ones sound different. Drawings of clones on the web mix them, so we did not use any |
| Looks | Drawn after photos of two units of the second version [1] |

## 2. Published specs

Electro-Harmonix published none that we could find. These are Ralf Metzger's measurements of his unit [2]:

| | His unit | Ours |
|---|---|---|
| Slowest sweep | 0.067 Hz | 0.075 Hz, which is what the parts on the drawing give |
| Triangle at the oscillator | 0.60 to 10.64 V | the same |
| Notches, without Color | about -28 dB | -25 to -30 dB |
| Peaks | -8 to -3 dB | -6 to -1 dB |

## 3. Circuit

Signal path: buffer, treble boost, delay chip, mixer that takes the treble down again. Color takes the delayed sound back to the boost. A triangle oscillator with one op amp and two comparators moves the clock.

### Parts

The drawing has no part numbers. They are counted from the input here.

| Part | Value | Function | In our model |
|---|---|---|---|
| Input | 0.1 µF, 5.6 kΩ, 100 kΩ | Coupling and bias | yes |
| IC1a | ½ 4558 | Buffer | yes |
| Boost | 470 Ω, 4.7 kΩ with 47 nF, 6.8 kΩ | From a gain of 1.3 for the bass to 14 for the treble | yes |
| IC1b | ½ 4558 | Boost, and Color comes in at its other input | yes |
| Delay chip | 1 kΩ at its output, 10 kΩ, 3.3 nF | Delay | yes |
| Trimmer VR2 | 7.5 kΩ in series | Limits Color | 12 kΩ |
| COLOR | 10 kΩ, linear, 4.7 nF, 100 kΩ | Way back | yes |
| Mixer | 47 nF and 13 kΩ, 10 kΩ, 470 Ω with 47 nF | Adds both and takes the treble down | yes |
| Oscillator | ½ 4558, 2.25 µF, 0.22 µF, 33 kΩ, 10 kΩ, two LM339, CD4013 | Triangle | as a formula, checked with ngspice |
| RATE | 1 MΩ, reverse audio | | yes |
| RANGE | 100 kΩ, linear, 4.7 kΩ, 0.1 µF | From the triangle, or from a steady voltage in Filter Matrix | yes |
| Clock | LM339, 470 pF, a constant current, CD4013 | | as a curve |

### What the stages compute to (derived)

| | |
|---|---|
| Delay at full Range | 1.25 to 11.7 ms |
| Delay at half Range | 0.95 to 7.0 ms |
| Filter Matrix, Range from left to right | 1.13 to 10.7 ms |
| Howling would start | with the trimmer below about 10 kΩ. Ours is at 12 kΩ |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Rate | 1 MΩ, reverse audio | 30 % | 0.075 to 9.5 Hz | [1], 15 % at half a turn is ours |
| Range | 100 kΩ, linear | 70 % | see above | [1] |
| Color | 10 kΩ, linear | 60 % | | [1] |
| Filter Matrix | switch at the back | off | stops the sweep | [1] |

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/amor/AmorCircuit.h` | The circuit, part by part, and the sweep |
| `pedals/amor/Amor.cpp` | Knobs, defaults, layout |
| `core/dsp/BucketBrigade.h` | The delay chip, shared with the other modulation pedals |
| `render/pedals/amor.json` | The looks, measured on the photos |

- Runs at about 192 kHz.
- **One network** for all of the sound, because Color and the mixer load each other.
- **Delay chip:** 512 samples, taken at the moments of its own clock and held until the next, so aliasing and pitch bend come out by themselves.
- **Sweep:** calculated 12,000 times per second. In between, the clock moves in a straight line.
- **At rest:** the sweep always starts at the same point, so a project renders the same every time.

| Constant | Value | Origin |
|---|---|---|
| Delay for a voltage V at Range | 0.50 + 1.27 V - 0.0205 V² ms | fitted to the clock that Metzger measured. The parts alone give 1.24 ms per volt |
| Ends of the triangle | 0.60 and 10.64 V | measured by him |
| Trimmer VR2 | 12 kΩ | ours: as much as possible without howling at any delay |
| Bias of the chip | 6.0 V | ours. The real one has a trimmer |
| Clean range of the chip | bends towards 1.9 V, gain 1 | ours, the same as in Ciclone |
| Op amps | 3 MHz, bending 1.5 V before 0 and 13 V | typical for a 4558 |

Left out: noise, the bypass switch, the power supply.

### Differences in the looks

- The city of the maker below its name is left out.
- Other names, in letters of the same kind that we drew ourselves.
- Filter Matrix is a switch in the back wall. Ours sits at the top edge of the front, where the real one only has its name.
- The camera leans 12 degrees towards the player. The power cord is not drawn.

## 6. Checks

`tests/TimePedalTests.cpp`, groups "Amor", "Amor circuit" and "Amor cost".

**Oscillator, against ngspice** (`tests/spice/amor_sweep.py`). Limit 3 %. With less than about 20 kΩ at Rate the simulation gives up, so the fast end is not covered:

| Rate | ngspice | Plugin |
|---|---|---|
| 0 % | 0.0754 Hz | 0.0748 Hz |
| 50 % | 0.481 Hz | 0.478 Hz |

**Sound, against ngspice** (`tests/spice/amor.py`). The clock stands still there, and the chip is an ideal delay. Plucked notes:

| Case | Delay, Color | Note, peak voltage | Output peak | Difference | Test limit |
|---|---|---|---|---|---|
| guitar | 2.5 ms, 60 % | 196 Hz, 0.15 V | 0.10 V | -47.1 dB | -42 dB |
| full | 1.2 ms, 100 % | 110 Hz, 0.10 V | 0.11 V | -53.0 dB | -48 dB |
| hot | 5.5 ms, 50 % | 329.6 Hz, 0.60 V | 0.44 V | -38.0 dB | -35 dB |
| quiet | 0.7 ms, 80 % | 659.3 Hz, 4 mV | 3 mV | -32.5 dB | -30 dB |
| bass | 10.5 ms, none | 41.2 Hz, 0.50 V | 0.32 V | -62.6 dB | -57 dB |

Finer device models change the reference by less than -160 dB. Most of the difference is the chip: ours takes samples and holds them, the one in ngspice does not.

| Check | Limit | Measured |
|---|---|---|
| Color full, four delays from 0.6 to 11.5 ms | dies away by 26 dB within two seconds | it does |
| Cost of one core, stereo, 48 kHz | 5 % | 0.8 % |

## 7. Caveats and open questions

- **One drawing.** It is by the owner of the unit, not by the maker. What speaks for it: the voltages and curves that he measured on the same unit fit it.
- **Rate at its slowest** is 11 % faster than his unit. The parts on the drawing give our value, and capacitors of that age often have grown.
- **The delay chip:** how loud it is, how much treble it loses and where it starts to distort is not in our sources.
- **Trimmers:** the real one has some for the chip and for Color, set by ear. Two originals differ audibly.

## 8. Sources

1. [Ralf Metzger, Electric Mistress](http://www.metzgerralf.de/elekt/stomp/mistress/index.shtml): drawing of the second version, photos of his unit and of another one, history of the versions.
2. The pages on measuring and aligning in the same place: voltages, waveforms, clock, frequency response.
