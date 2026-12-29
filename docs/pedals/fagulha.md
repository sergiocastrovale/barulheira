# Fagulha

<img src="images/fagulha.webp" alt="Fagulha" height="360">

Overdrive after the Boss OD-1 Over Drive. Origins are explained in the [index](../README.md).

## How to use it

The father of [Faísca](faisca.md): the same three diodes and the same gain, but no Tone knob. It takes away more bass, and its highs are always as dark as Faísca's with Tone near the middle.

- **Place:** in front of the amp, after wah and compressor.
- **To push an amp:** Over Drive low, Level high. In front of a Marshall that already distorts it makes solos sing.
- **Too thin alone:** that is how it is. The amp has to add the body.
- **On bass:** use [Quimera](quimera.md) instead.

| To get | Over Drive | Level | Factory preset |
|---|---|---|---|
| A bit of dirt, as loud as the guitar alone | 40 % | 42 % | |
| Solos into a loud Marshall | 55 % | 62 % | First Clause, switched off |
| Only a push with less bass | 0 % | 90 % | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Boss (Roland), OD-1 Over Drive. Made from 1977 to 1985 [4] |
| Version | With the small chip of two amplifiers, a 4558. The first ones had a chip of four, see below |
| Circuit we follow | Drawing ET-23D by Boss, with part numbers [1] |
| Second source | A trace of the first version [2], and a layout after it [3] |
| Looks | Drawn after Tonehome's photos of one with a silver screw at the battery [5] |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Controls | Level, Over Drive | the pedal itself |
| Clipping | asymmetrical | Analog Man [4], and the drawing |
| Supply | 9 V | drawing [1] |

## 3. Circuit

Signal path: transistor as input buffer, amplifier with three diodes in its feedback, amplifier that takes highs away, Level, transistor as output buffer.

### Parts (numbers as in the drawing, all values: schematic)

| Part | Value | Function | In our model |
|---|---|---|---|
| R1, C1, R2 | 1 kΩ, 47 nF, 470 kΩ | Input | yes |
| Q6, R3 | NPN transistor, 10 kΩ | Input buffer | yes |
| C2, R4 | 4.7 nF, 100 kΩ | First bass cut, 340 Hz | yes |
| IC, first half | 4558 | Amplifier | yes |
| "R6", C3 | 4.7 kΩ, 47 nF | Gain leg, second bass cut, 720 Hz. The drawing has two parts named R6 | yes |
| R5, VR1 | 33 kΩ, 1 MΩ linear | Feedback, Over Drive | yes |
| D5 | silicon diode | Clips one half of the wave | yes |
| D6, D7 | silicon diodes, in a row | Clip the other half at twice the voltage | yes |
| IC, second half, R7, R8 | 4558, 10 kΩ each | Turns the signal around, without gain | yes |
| C4 | 18 nF | Treble cut, 880 Hz | yes |
| R9 | 10 kΩ | From the amplifier to half the supply | no, hardly any current flows in it |
| C5, R10 | 1 µF, 4.7 kΩ | Coupling | yes |
| VR2 | 10 kΩ linear | Level | yes |
| Q1 | FET | Switches the effect | as 300 Ω |
| C7, R12 | 47 nF, 1 MΩ | Into the output buffer | yes |
| Q7, R13 | NPN transistor, 10 kΩ | Output buffer | yes |
| R14, C8, R15 | 1 kΩ, 1 µF, 100 kΩ | Output | yes |
| Other FETs and transistors, D1 to D4, D8 to D11 | | Bypass, foot switch, lamp, supply | no |

### The first version

| | First [2] | Ours [1] |
|---|---|---|
| Chip | RC3403, four amplifiers | 4558, two amplifiers |
| Buffers | two of the four amplifiers | transistors |
| Input | 100 nF into 220 kΩ, 7 Hz | 47 nF into 470 kΩ, 7 Hz |
| First bass cut | 47 nF, 10 kΩ, 340 Hz | 4.7 nF, 100 kΩ, 340 Hz |
| Over Drive | 1 MΩ, "A" | 1 MΩ, "B", linear |
| Diodes, gain, treble cut, Level | the same | the same |

Smaller capacitors, but larger resistors behind them, so on paper both cut at the same places. What is left are the chip and the taper of Over Drive. Analog Man hears less bass in the later one [4]. The two drawings do not explain that.

### What the stages compute to (derived)

Gain for small signals, in dB, from the input to Level:

| Over Drive | 100 Hz | 500 Hz | 720 Hz | 1 kHz | 3 kHz | 10 kHz |
|---|---|---|---|---|---|---|
| 0 % | -7.6 | 10.5 | 12.1 | 12.3 | 6.8 | -3.0 |
| 25 % | 7.5 | 28.0 | 29.6 | 29.9 | 24.5 | 14.6 |
| 50 % | 12.9 | 33.4 | 35.1 | 35.3 | 29.9 | 20.0 |
| 75 % | 16.2 | 36.8 | 38.4 | 38.6 | 33.2 | 23.4 |
| 100 % | 18.6 | 39.2 | 40.8 | 41.0 | 35.6 | 25.7 |

A hump around 850 Hz. Over Drive is linear, so most of the gain comes in the first quarter of the way.

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Over Drive | 1 MΩ linear | 40 % | 33 kΩ + 1 MΩ × knob | schematic |
| Level | 10 kΩ linear | 42 % | divider after 4.7 kΩ | schematic |

Defaults are ours. Measured with a guitar riff, Level 42 % is as loud as the guitar alone. At 70 % it is 5 dB louder.

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/fagulha/FagulhaCircuit.h` | The circuit, part by part |
| `pedals/fagulha/Fagulha.cpp` | Knobs, defaults, layout |
| `render/pedals/fagulha.json` | The looks, measured on the photo |

- Four sections, split where nothing flows back: input buffer, amplifier with diodes, treble cut, Level with output buffer.
- 8× oversampling at 44.1 and 48 kHz. Knobs glide over 30 ms.

| Constant | Value | Origin |
|---|---|---|
| Bandwidth of the 4558 | 3 MHz | its data sheet, typical |
| Its output | up to about 1.2 V from ground and supply | ours, a common value at 9 V |
| Transistors | gain 300, 2e-14 A | ours, an ordinary small type |
| Diodes | shared silicon model, one one way and two the other way | see the index. The drawing does not name them, Analog Man buys 1S2473 for it |

Left out: the speed limit of the op amp, the load of the next pedal, supply sag, noise. Switched off, the real one still sends the guitar through both buffers. Ours is gone when it is off.

### Differences in the looks

- Another maker, in similar letters, and "FAGULHA" instead of the type.
- The camera looks from above, so the jacks at the sides can be seen.

## 6. Checks

`tests/RigPedalTests.cpp`, groups "Fagulha", "Fagulha circuit" and "Fagulha cost". References from `tests/spice/fagulha.py`. All inputs are plucked notes.

| Case | Note, peak voltage | Over Drive / Level | Output peak | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| guitar | 196 Hz, 0.25 V | 50 / 50 | 0.339 V | -65.0 dB | -60 |
| full | 82.4 Hz, 0.5 V | 100 / 80 | 0.504 V | -65.5 dB | -58 |
| boost | 329.6 Hz, 0.15 V | 0 / 100 | 0.512 V | -74.2 dB | -65 |
| quiet | 110 Hz, 3 mV | 80 / 50 | 0.042 V | -69.6 dB | -65 |
| bass | 41.2 Hz, 0.4 V | 60 / 60 | 0.284 V | -67.8 dB | -60 |

| Check | Limit | Measured |
|---|---|---|
| Aliasing at full gain, -12 dBFS tone at 440 / 1318.5 / 2637 Hz | -110 / -80 / -63 dB | -123 to -131 / -82 to -86 / -65 to -68 dB |
| Processing cost, stereo 48 kHz | 9 % of a core | 4.1 % |

## 7. Caveats and open questions

- **Never compared with a real OD-1.**
- **The first version** is wanted by collectors. We follow the later one, because Boss's own drawing shows that one.

## 8. Sources

1. [Hobby-Hour, Boss OD-1 OverDrive](https://www.hobby-hour.com/electronics/s/od1-overdrive.php): drawing ET-23D by Boss, all part values.
2. [fffworks, Boss OD-1 052-261A](http://eu11.stripper.jp/pulcino/blog/images/Od-1A.gif): trace of the first version.
3. [Effects Layouts, Boss OD-1](https://effectslayouts.blogspot.com/2019/07/boss-od-1.html): layout of the first version.
4. [Analog Man, Boss OD-1](https://www.analogman.com/od1.htm): years, both chips, what differs, the diodes.
5. [Tonehome, OD-1 OverDrive](https://www.tonehome.de/boss/od-1-overdrive/): photos for the artwork, and of the board of a first one.
