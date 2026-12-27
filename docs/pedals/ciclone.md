# Ciclone

<img src="images/ciclone.webp" alt="Ciclone" height="360">

Flanger after the MXR 117, the big one with four knobs. Origins are explained in the [index](../README.md).

## How to use it

A copy of the sound, a few thousandths of a second late, is mixed with the sound itself. The delay goes up and down, and notches sweep through the overtones. [Turbina](turbina.md) is its small brother with two knobs. The name is Portuguese for cyclone.

- **Manual:** where the sweep is. Left is long and hollow, right short and thin. With Width at 0 the delay stands still, and Manual alone colours the sound like a fixed filter.
- **Width:** how far it sweeps. The further up, the less Manual does. All the way right only the sweep counts.
- **Speed:** one sweep in 11 s to eight in a second. Fast sweeps get shallower by themselves.
- **Regen:** how much of the delayed sound goes round again, from a soft swirl to a jet that almost whistles.
- **Place:** in front of the amp for the hard rock sound of the late 1970s, after it for a clearer sweep.

| To get | Manual | Width | Speed | Regen |
|---|---|---|---|---|
| Short jet over a riff | 40 % | 40 % | 40 % | 100 % |
| Slow and wide | 35 % | 55 % | 25 % | 60 % |
| Chorus-like shimmer | 10 % | 25 % | 40 % | 0 % |
| Warble | 50 % | 60 % | 85 % | 20 % |
| Fixed metal tube | 20 % | 0 % | | 90 % |

## 1. Exact model

| | |
|---|---|
| Maker and model | MXR Innovations, model 117 Flanger, 1970s |
| Delay chip | Reticon SAD1024, 1024 stages |
| Circuit we follow | The drawing of the Collosalus by Madbean Pedals [1], a remake that says it is based on the MXR 117. It has every value |
| What the remake changed | The delay chip is an MN3007, which has as many stages, and it runs on an external 18 V supply. The original has a power cord. There may be more that we do not know of |
| Second source | None. We found no drawing by MXR |
| Clock of the real one | "about 30-50 kHz min to around 1 MHz max", quoted in the building instructions [1] |
| Looks | Drawn after photos of a grey one from the 1970s with block logo and power cord [2] |

## 2. Published specs

| | Theirs | Ours |
|---|---|---|
| Slowest clock | 30 to 50 kHz [1] | 38 kHz |
| Fastest clock | around 1 MHz [1] | 1.03 MHz |
| Knobs | Manual, Width, Speed, Regen. [2] | the same |

MXR's own figures for the original could not be found.

## 3. Circuit

Signal path: input amplifier that lifts the treble, an adder with two diodes, delay chip, two filters, mixer that takes the treble down again. Regen takes the delayed sound alone back to the adder. A slow triangle oscillator moves the clock.

### Parts

Numbers and values as in the drawing of the remake [1].

| Part | Value | Function | In our model |
|---|---|---|---|
| C1, R2, R3, IC1A | 33 nF, 1 kΩ, 470 kΩ | Input | yes |
| IC2A, C3, R4 to R6, C4 | 10 kΩ, 1 kΩ, 33 nF | Lifts the treble, from 440 Hz to 4.8 kHz, up to eleven times | yes |
| IC2B, R7, R15, C7 | 150 kΩ, 100 kΩ, 100 pF | Adder | yes |
| D1, D2, R16 | two 1N914, 27 kΩ | Bend loud sounds before they reach the chip | yes |
| R17, C8, C9, R18 | 1 kΩ, 10 nF, 100 nF, 100 kΩ | Into the chip | yes |
| IC3 | 1024 stages | Delay | yes |
| Q1, LVL | 20 kΩ trimmer | Loudness of the delayed sound | as a number |
| IC4B, C12, R21 to R23, C13, C14 | 30 kΩ, 5.1 kΩ, 30 kΩ, 6.8 nF, 150 pF | Filter, 12.7 kHz | yes |
| IC4A, R25, R26, C15, C16 | 7.5 kΩ, 2.4 kΩ, 6.8 nF, 3.3 nF | Filter, 7.9 kHz | yes |
| REGEN, C17, C18, R28 | 50 kΩ, 100 nF, 15 nF, 120 kΩ | Way back to the adder | yes |
| IC1B, R8, R27, R10, R11, C5 | 150 kΩ, 82 kΩ, 100 kΩ, 10 kΩ, 3.3 nF | Mixer, takes the treble down by as much as it went up | yes |
| C6, R12, R13 | 1 µF, 10 kΩ, 1 kΩ | Output | yes |
| IC5, C19 to C21, R29 to R33, R37, RATE | 500 kΩ reverse taper, two times 15 µF in series | Triangle between 3 and 13 V | yes |
| MANUAL, R34 to R36, IC6B | 50 kΩ, 470 kΩ, 100 kΩ, 470 kΩ | A steady voltage, 2.2 to 12.8 V | yes |
| WIDTH | 50 kΩ | Mixes the two | yes |
| R38 to R40, C22, CLOCK, Q2, Q4 | 1 MΩ, 22 kΩ, 470 kΩ, 10 µF, trimmer 500 kΩ | Turn the voltage into a current. Equal steps multiply it by equal factors | yes |
| C23, IC7, IC8, Q3, Q5 | 62 pF, flip-flop | Clock | as a formula |

### What the stages compute to (derived)

| | |
|---|---|
| Dry and delayed sound in the mixer | 0.67 and 0.98 |
| Highest peaks and deepest notches, delay 1 ms | +4 and -11 dB without Regen, +7 and -42 dB at half, +27 and -15 dB at full |
| Howling would start | with the trimmer at 1.24. Ours is at 1.2 |

| Manual, Width at 0 | 0 % | 20 % | 40 % | 60 % | 80 % | 100 % |
|---|---|---|---|---|---|---|
| Delay | 13.6 ms | 2.8 ms | 1.15 ms | 0.74 ms | 0.58 ms | 0.50 ms |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Manual | 50 kΩ, linear | 35 % | see above | [1] |
| Width | 50 kΩ, linear | 55 % | | [1] |
| Speed | 500 kΩ, reverse taper | 25 % | 0.09 to 8.4 Hz | [1], 15 % at half a turn is ours |
| Regen | 50 kΩ, linear | 60 % | | [1] |

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/ciclone/CicloneCircuit.h` | The circuit, part by part, and the sweep |
| `pedals/ciclone/Ciclone.cpp` | Knobs, defaults, layout |
| `core/dsp/BucketBrigade.h` | The delay chip, shared with the other modulation pedals |
| `render/pedals/ciclone.json` | The looks, measured on the photo |

- Runs at about 192 kHz.
- **Three networks:** up to the chip, the two filters behind it, and the mixer. Only op amp outputs lie between them, so nothing is lost by cutting there.
- **Delay chip:** 512 samples, taken at the moments of its own clock and held until the next, so aliasing and pitch bend come out by themselves.
- **Sweep:** triangle, both transistors and C22 are calculated 12,000 times per second. In between, the clock moves in a straight line.
- **At rest:** the sweep always starts at the same point, so a project renders the same every time.

| Constant | Value | Origin |
|---|---|---|
| Clock period | 55 pF × 8.1 V / current + 0.3 µs, then divided by two | ours: 47 pF and strays, because builders with the original chip take 33 to 62 pF, and a refill time that gives 1 MHz |
| CLOCK trimmer | a third of a turn | ours, near the "about ¼ up" of the instructions [1] |
| LVL trimmer | as loud as possible without howling | as the instructions say [1] |
| Clean range of the chip | bends towards 1.9 V | ours, the same as in Turbina |
| Op amps | 3 MHz, bending 1.5 V before 0 and 15 V | typical for a 4558 |
| IC5 | swings from 1 to 14 V | ours |

Left out: noise, the switch, the parts of the supply, C2, R1.

### Differences in the looks

- Other names, in similar letters.
- The box is as high as all our pedals, and the camera leans 12 degrees towards the player.
- The power cord is not drawn.

## 6. Checks

`tests/TimePedalTests.cpp`, groups "Ciclone", "Ciclone circuit" and "Ciclone cost".

**Sweep, against ngspice** (`tests/spice/ciclone_sweep.py`, which simulates the oscillator, all three knobs and both transistors). Limit 4 % for the delays and 3 % for the speed:

| Manual, Width, Speed | ngspice | Plugin |
|---|---|---|
| 0, 0, 50 % | 13.65 ms | 13.61 ms |
| 50, 0, 50 % | 0.892 ms | 0.891 ms |
| 100, 0, 50 % | 0.498 ms | 0.498 ms |
| 40, 40, 40 % | 0.374 Hz, 0.709 to 1.80 ms | 0.374 Hz, 0.700 to 1.75 ms |
| 0, 50, 0 % | 0.088 Hz, 0.911 to 9.17 ms | 0.088 Hz, 0.896 to 8.84 ms |
| 0, 100, 0 % | 0.088 Hz, 0.497 to 6.15 ms | 0.088 Hz, 0.498 to 6.00 ms |
| 0, 100, 50 % | 0.550 Hz, 0.502 to 3.57 ms | 0.550 Hz, 0.503 to 3.50 ms |
| 0, 100, 100 % | 8.39 Hz, 0.687 to 1.02 ms | 8.40 Hz, 0.687 to 1.01 ms |

**Sound, against ngspice** (`tests/spice/ciclone.py`). The clock stands still there, and the chip is an ideal delay. Plucked notes:

| Case | Delay, Regen | Note, peak voltage | Output peak | Difference | Test limit | What finer device models change |
|---|---|---|---|---|---|---|
| guitar | 1.5 ms, 60 % | 196 Hz, 0.22 V | 0.24 V | -44.2 dB | -40 dB | -54.7 dB |
| full | 0.7 ms, 100 % | 110 Hz, 0.14 V | 0.35 V | -38.4 dB | -36 dB | -49.1 dB |
| hot | 3.5 ms, 50 % | 329.6 Hz, 0.87 V | 0.85 V | -44.3 dB | -40 dB | -58.0 dB |
| quiet | 0.6 ms, 80 % | 659.3 Hz, 5.8 mV | 4.9 mV | -31.0 dB | -28 dB | -41.5 dB |
| bass | 10 ms, none | 41.2 Hz, 0.68 V | 0.74 V | -60.0 dB | -55 dB | -72.4 dB |

Most of the difference is the chip: ours takes samples and holds them, the one in ngspice does not.

| Check | Limit | Measured |
|---|---|---|
| Regen full, four delays from 0.5 to 13.6 ms | dies away by 26 dB within two seconds | it does |
| Turned knobs arrive at the same sound | -40 dB | they do |
| Cost of one core, stereo, 48 kHz | 5 % | 2.0 % |

## 7. Caveats and open questions

- **Never compared with a real MXR 117 by us.** The circuit is that of a remake. Whether every value is MXR's, we cannot tell.
- **The delay chip** of the original is a SAD1024. How loud it is, how much treble it loses and where it starts to distort is not in our sources.
- **Clock:** the range is a figure that the building instructions quote without a source. The unit of their author reached 24 to 600 kHz.
- **Trimmers:** every real one is set by ear, so two originals differ audibly.

## 8. Sources

1. [Madbean Pedals, Collosalus 2022](https://madbeanpedals.com/projects/_folders/FilterMod/pdf/Collosalus2022.pdf): drawing, values, voltages, how to set the trimmers, clock.
2. [Carter Vintage, MXR Flanger M-117, 1970s, gray with block logo](https://cartervintage.com/shop/mxr-flanger-m-117-1970s-gray-with-block-logo/2vlmfWNPZlQEOyVC86ZirXKusy6): photo. The model for the artwork.
