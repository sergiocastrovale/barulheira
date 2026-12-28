# Coro

<img src="images/coro.webp" alt="Coro" height="360">

Chorus after the Boss CE-2. Origins are explained in the [index](../README.md).

## How to use it

Plays everything a second time, about 5 ms later and slightly out of tune, up and down. One guitar sounds like two. The name is Portuguese for chorus.

- **Rate:** how fast the second one goes up and down, 0.3 to 3.6 times per second.
- **Depth:** how far. At zero only a fixed, slightly hollow sound is left.
- **Two amps, or more highs:** take [Maré](mare.md), its younger relative.
- **Place:** in front of a clean amp, as in the early 1980s. With distortion put it behind, or it turns to mush.
- **More Rate needs less Depth.** Both high make you seasick.

| To get | Rate | Depth | Factory preset |
|---|---|---|---|
| British indie, 1984 | 35 % | 60 % | Rainy Manchester |
| Wide, singing lead, 1980 | 12 % | 65 % | Comfortable Distance |
| Rotating speaker | 95 % | 40 % | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Boss (Roland), CE-2 Chorus |
| Version | Made in Japan, with the delay chip MN3007 |
| Circuit we follow | Drawing by Boss, with part numbers [1] |
| Second source | ElectroSmash [2]. All values agree |
| Data by Boss | Highest input, adjustment, types of the transistors [3] |
| Measured on a real one | Clock of the delay chip, speed of the oscillator [4] |
| Looks | Drawn after a photo of a Japanese one [5] |

The two copies of the drawing [1, 3] differ in one place: C26 and C27 are 470 pF in one and corrected to 220 pF by hand in the other. They belong to the foot switch.

## 2. Published specs

| | Theirs | Ours |
|---|---|---|
| Sweeps per second | 0.3 to 3.5, measured [4] | 0.32 to 3.56 |
| Clock with Depth at zero | 110 kHz, measured [4] | 110 kHz, set to that. The parts alone give 109 kHz |
| Clock with Depth in the middle | 100 to 128 kHz, measured [4] | 100 to 124 kHz |
| Input | 470 kΩ [3] | 470 kΩ, with the transistor behind it a little less |
| Highest input | 0 dBm at 100 Hz, -10 dBm at 1 kHz [3] | there the chip distorts by 1.7 % and 1.2 % |
| Adjustment | the chip clips at both ends with +3 dBm at 200 Hz [3] | it does, 8.6 % |
| Current | 9 mA [3] | not modelled |

## 3. Circuit

Input buffer, treble boost, filter, delay chip, the same filter, mixer with treble cut. The clean signal goes from the boost straight to the mixer, so the boost and the cut cancel for it exactly. For the delayed one they hide the noise of the chip.

### Parts

Numbers as in the drawing [1].

| Part | Value | Function | In our model |
|---|---|---|---|
| C1, R1, R2 | 47 nF, 1 kΩ, 470 kΩ | Input | yes |
| Q1, R3, C2 | 2SC732, 10 kΩ, 0.47 µF | Buffer | yes |
| IC1, R4, R5, C3, R6, C4 | uPC4558, 47 kΩ, 10 kΩ, 6.8 nF, 47 kΩ, 100 pF | Treble boost, 15 dB above 2.3 kHz | yes |
| C5, R8 | 33 nF, 100 kΩ | Lows of the delayed half | yes |
| R9 to R11, C6 to C8, Q2, R12 | 10 kΩ each, 3.3 nF, 8.2 nF, 470 pF, 2SC732, 10 kΩ | Filter, 6.6 kHz | yes |
| IC3 | MN3007, 1024 stages | Delay | yes, see below |
| R13, R14 | 4.7 kΩ, 56 kΩ | Into the chip, and its load | part of the chip |
| C10, R15 | 33 nF, 330 kΩ | Between chip and filter | yes |
| R16 to R18, C11 to C13, Q3, R19 | as in front of the chip | Filter | yes |
| C14, R20, R22 | 33 nF, 1 MΩ, 47 kΩ | Delayed half into the mixer | yes |
| Q9 | 2SK30A | Switches the delayed half | as 300 Ω |
| IC1, R21, R24, R23, C15, C16 | uPC4558, 47 kΩ, 47 kΩ, 10 kΩ, 6.8 nF, 100 pF | Mixer and treble cut | yes |
| R25, C17, R26 | 470 Ω, 1 µF, 100 kΩ | Output | yes |
| VR3, R27, R28 | 10 kΩ, 4.7 kΩ each | Bias, set for the least distortion | as 5.7 V, which the chip needs |
| IC2, R29 to R32, C19, VR1 | TL022, 33 kΩ, 47 kΩ, 10 kΩ, 1 MΩ, 100 nF, 100 kΩ | Triangle, and Rate | yes |
| VR2, R35, C21, Q4, R36, R37 | 100 kΩ, 220 kΩ, 10 nF, 2SC945, 4.7 kΩ each | Depth, and the voltage for the clock | yes |
| IC4, Q5, C22, R38 to R40, D1, D2 | MN3101, 2SC945, 47 pF, 150 kΩ, 33 kΩ, 2.7 kΩ | Clock | as a formula, see below |
| Q6 to Q8 | 2SC945 | Foot switch and light | no |

**The delay chip.** Its samples follow its own clock, not ours, so the pitch bends as in the real one. It runs from 9 V here and not from 15 V, which makes it distort earlier. The curves in its data sheet say how much [6]: 2.5 % at 0.91 V and 1 % at half of that, with 0.4 dB of loss. Our curve is fitted to these numbers. Treble reaches the chip boosted, so bright, loud chords distort in the delayed half first.

**The clock.** C22 charges through R38 until IC4 turns over, and Q5 empties it. Where it starts to charge depends on the triangle. We simulated these parts in SPICE (`tests/spice/coro_clock.py`). This formula meets the result within 31 ns:

    half a period = 7.18 µs × ln((8.9 V - control + 0.81 V) / 4.45 V) + 0.46 µs

The simulation gives 109 kHz with Depth at zero. The real one has 110 kHz, so we use 0.406 µs for the last number.

### What the stages compute to (derived)

| | 50 Hz | 100 Hz | 200 Hz | 500 Hz | 1 kHz | 2 kHz | 3 kHz | 5 kHz | 6.6 kHz | 8 kHz | 10 kHz |
|---|---|---|---|---|---|---|---|---|---|---|---|
| Treble boost, dB | 0.1 | 0.2 | 0.9 | 3.8 | 7.7 | 11.5 | 13.1 | 14.2 | 14.5 | 14.5 | 14.5 |
| Delayed half compared to the clean one, dB | -11.1 | -4.8 | -1.8 | -0.7 | -0.5 | -0.5 | -0.7 | -1.9 | -5.7 | -11.5 | -21.1 |

| Depth | Delay | Clock |
|---|---|---|
| 0 % | 4.64 ms | 110 kHz |
| 25 % | 4.4 to 4.9 ms | 105 to 116 kHz |
| 50 % | 4.1 to 5.1 ms | 100 to 124 kHz |
| 75 % | 3.9 to 5.3 ms | 96 to 132 kHz |
| 100 % | 3.6 to 5.6 ms | 92 to 143 kHz |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Rate | 100 kΩ, linear | 30 % | 0.32 Hz, 1.1 Hz at a quarter, 1.9 Hz in the middle, 3.6 Hz | [1] |
| Depth | 100 kΩ, linear | 60 % | see above | [1] |

There is no volume. Measured with a real guitar recording, the pedal is about 1 dB louder than the guitar alone.

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/coro/CoroCircuit.h` | The circuit, part by part, the triangle and the clock |
| `core/dsp/BucketBrigade.h` | The delay chip |
| `pedals/coro/Coro.cpp` | Knobs, defaults, layout |
| `render/pedals/coro.json` | The looks, measured on the photo |

Three sections: up to the treble boost, the filter in front of the chip, and everything behind it. The triangle is calculated for every 16th sample, and the clock moves in a straight line between two of them. 4× oversampling at 44.1 and 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| Transistors | gain 300, saturation 0.02 pA, Early voltage 100 V | data sheet: 200 to 400 |
| uPC4558 | 3 MHz, ends 1.2 V from both ends of the supply | data sheet |
| TL022 | ends 1.2 V from both ends of the supply | ours, between its data sheet and the measured clock |
| Supply of chip and clock | 8.9 V | R52 takes the rest |
| Charge that stays behind in the chip | 6.8 % | fitted to the frequency response in its data sheet [6] |

Left out: noise of the chip, clock that leaks into the sound at 100 kHz, differences between chips. Switched off, the real one still sends the guitar through the buffer, the boost and the cut. Ours is gone when it is off.

### Differences in the looks

- Another maker, in similar letters, and "CORO" instead of the type, without a number.
- The dots above the knobs can be seen. In the photo the knobs hide them.
- The jacks at the sides can be seen. In the photo the pedal hides them.
- Less wear.
- INPUT and OUTPUT are small and run up the sides, without arrows. So the lid is 1 cm shorter, with the jacks further down, and the knobs have more room.

## 6. Checks

`tests/ClassicPedalTests.cpp`, groups "Coro", "Coro circuit" and "Coro cost". References from `tests/spice/coro.py`. In SPICE the clock stands still, because its delay line cannot move. All inputs are plucked notes.

| Case | Delay | Note, peak voltage | Output peak | Difference to SPICE | Test limit | What finer device models change |
|---|---|---|---|---|---|---|
| middle | 4.65 ms | 196 Hz, 0.2 V | 0.43 V | -63.2 dB | -58 dB | -75.5 dB |
| short | 3.5 ms | 110 Hz, 0.3 V | 0.49 V | -71.0 dB | -65 dB | -76.5 dB |
| long | 5.7 ms | 659.3 Hz, 0.2 V | 0.36 V | -49.2 dB | -45 dB | -63.4 dB |
| quiet | 4 ms | 329.6 Hz, 2 mV | 3.7 mV | -58.5 dB | -53 dB | -69.4 dB |
| loud | 5 ms | 146.8 Hz, 1 V | 1.14 V | -60.8 dB | -55 dB | -73.4 dB |
| sweep | moving | the voltage that sets the clock, Rate 90 %, Depth 100 % | | -48.4 dB | -40 dB | -58.1 dB |

The rest comes from the chip: ours samples and leaves a little charge behind, the delay line in SPICE does not.

| Check | Limit | Measured |
|---|---|---|
| Clock with Depth at zero | 109 to 111 kHz | 110 kHz |
| Clock with Depth in the middle, against a real one [4] | 4 and 6 kHz | 0.1 and 4.3 kHz off |
| Sweeps per second, slowest and fastest | 0.28 to 0.34, 3.35 to 3.65 | 0.32, 3.56 |
| Distortion of the chip at 0.91 V, and at 0.46 V | 2.3 to 2.7 %, 0.87 to 1.07 % | 2.5 %, 0.97 % |
| Highs pass unchanged, 16 kHz | 1.5 dB | within it |
| Folded tones, clock held | -80 dB | -87.6 dB, by the chip itself |
| Cost of one core, stereo, 48 kHz | 6 % | 2.9 % |

## 7. Caveats and open questions

- **Never compared with a real CE-2 by us.** The numbers of the clock were measured by somebody on one unit. We know them from [4], which quotes a forum.
- **Full Depth:** nobody published the clock there. Ours follows from the parts.
- **Which way the chip bends** a signal is not in its data sheet. We chose one. It changes the sign of a harmonic at 1 %.
- **Later ones** have the chip MN3207 and another clock. They are not modelled.

## 8. Sources

1. [Boss CE-2 Chorus, schematic](https://schematicheaven.net/effects/boss_ce2_chorus.pdf): drawing by Boss.
2. [ElectroSmash, Boss CE-2 Analysis](https://web.archive.org/web/2023/https://www.electrosmash.com/boss-ce-2-analysis): how it works, versions.
3. [Hobby-Hour, Boss CE-2 chorus effect pedal schematic](https://www.hobby-hour.com/electronics/s/boss-ce2-chorus-schematic.php): the same drawing, specifications, types of all semiconductors, and the adjustment from the service notes.
4. [Coral Ensemble](https://github.com/dataforte-audio/coral-ensemble): another emulation, whose notes quote measurements of a real CE-2.
5. [Soundgas, Boss CE-2, MN3007, Black Label](https://soundgas.com/products/boss-ce-2-mn3007-mij-black-label): photos from above and from the sides. The model for the artwork.
6. [Panasonic, MN3007 data sheet](https://www.experimentalistsanonymous.com/diy/Datasheets/MN3007.pdf): curves for distortion, gain and bias at every supply voltage.
7. [Panasonic, MN3101 data sheet](https://www.experimentalistsanonymous.com/diy/Datasheets/MN3101.pdf): the clock generator, which divides by two.
