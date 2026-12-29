# Dimensão

<img src="images/dimensao.webp" alt="Dimensão" height="360">

Stereo chorus after the Boss DC-2 Dimension C. Origins are explained in the [index](../README.md).

## How to use it

A chorus that does not wobble. It has two delays, and while one bends the pitch up, the other bends it down. The sound gets wide and deep but seems to stand still. The name is Portuguese for dimension.

- **Buttons 1 to 4** are all there is. 1 is the softest. 2 goes further at the same slow speed. 3 and 4 are faster.
- **Stereo:** a click on "OUTPUT B" plugs a cable in there. Then each side has its own delay, plus the treble of the other one turned around. This is where it is at its best.
- **Stereo needs the stereo button** at the bottom of the window. In mono it does nothing.
- **Place:** after the amp, or in front of two clean ones. It is subtle enough to stay on all the time.

| To get | Button | Stereo |
|---|---|---|
| Clean chords, wide, without a chorus being heard | 1 | on |
| Doubled lead | 2 | on |
| Eighties clean sound | 3 | on |
| As much as it can | 4 | on |
| A little life in mono | 2 | off |

## 1. Exact model

| | |
|---|---|
| Maker and model | Boss (Roland), DC-2 Dimension C, 1985 to 1989 |
| Circuit we follow | Boss's own drawing, board ET 7523052000 [1] |
| Second source | Aion Electronics, "Blueshift", a remake whose author also measured an original [2]. It agrees with Boss in every part we use but one: R47 is 4.7 kΩ at Boss and 5.6 kΩ there |
| Why Boss's R47 | It makes the two sides unequal, and an owner who measured a real one found them unequal [3] |
| Several buttons at once | Change nothing on a DC-2: each one releases the others. That trick belongs to the big rack unit |
| Looks | Drawn after a photo of an original [4] |

## 2. Published specs

Boss's figures could not be found. What owners measured:

| | Theirs | Ours |
|---|---|---|
| Speed of button 1 | 0.305 Hz [5] | 0.289 Hz |
| The two delays at rest | about 5.0 and 5.5 ms [3] | about 3.9 and 4.7 ms |
| Supply of the delay chips | about 6.8 V [2] | 6.6 V |

## 3. Circuit

Buffer, treble boost, compressor, filter, two delay chips side by side, a filter and an expander for each, two mixers that take the treble down again. One triangle moves both clocks, one of them upside down.

### Parts (numbers as in Boss's drawing [1])

| Part | Value | Function | In our model |
|---|---|---|---|
| R6, C4, R5 | 10 kΩ, 47 nF, 1 MΩ | Input | yes |
| IC1 | M5218 | Buffer and treble boost | yes |
| R7, C5, R8, R10, C8 | 47 kΩ, 4.7 nF, 10 kΩ, 33 kΩ, 100 pF | Treble boost | yes |
| R9, C7, Q1 | 100 kΩ, 1 µF | Makes the plain sound a little softer while the effect is on | yes, switched on |
| R12, C11, R11, Q2, R13 | 68 kΩ, 22 nF, 2.2 kΩ, 10 kΩ | The bass alone, for both mixers | yes |
| NE570, first half, C18 | 0.47 µF | Compressor, 2:1 | yes |
| C17, R16, R25 to R28, C20 to C22, Q5 | 1 µF, 100 kΩ, 470 pF, 1.8 nF, 220 pF | Filter in front of the chips, about 20 kHz | yes |
| IC9, IC3 | MN3207 | The two delays, 1024 stages each | yes |
| R17 to R21, R24, R64 to R70, Q4, Q10 | the same filter twice | Behind the chips | yes |
| NE570 | 0.47 µF each | Two expanders | yes |
| IC12, R71, R75, R92, R76, C50 to C53, R74, R77 | 33 kΩ, 47 kΩ, 47 pF, 4.7 nF, 10 kΩ | Two mixers that take the treble down | yes |
| C59, R82, C60, R85 | 18 nF, 47 kΩ | Delayed sound of each side | yes |
| R80, R81, R83, R84, C55 to C58 | 180 kΩ, 33 kΩ, 3.3 nF, 1.2 nF | The treble of the other side, turned around | yes |
| C62, R86, Q3 | 18 nF, 39 kΩ | The second delay into the first output, if output B is empty | yes |
| IC7, R33, R35, R36 to R39, C29, C30 | BA718, 510 kΩ, 180 kΩ, 330 kΩ, 82 kΩ, two times 10 µF | Triangle. The buttons add resistors | yes |
| IC5, IC6, Q7, Q8, MN3102 | 100 pF, 8.2 kΩ, 1.5 kΩ, 10 kΩ | Two clocks | as lines, from a simulation |
| Q6, Q9, R72, R79, D4, D5, C16 | | Followers, output resistors, protection of the compressor | no |

### What the buttons do (derived)

| Button | Speed | Delay of side A | Delay of side B |
|---|---|---|---|
| 1 | 0.289 Hz | 2.8 to 5.8 ms | 2.7 to 6.0 ms |
| 2 | 0.289 Hz | 2.0 to 6.5 ms | 1.4 to 6.5 ms |
| 3 | 0.597 Hz | between 1 and 2 | between 1 and 2 |
| 4 | 0.814 Hz | between 1 and 2 | between 1 and 2 |

## 4. Controls

| Control | Original | Default | Mapping | Origin |
|---|---|---|---|---|
| Mode | four buttons that release each other | 1 | the same | [1] |
| Stereo | a plug in output B | off | the same | [1] |

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/dimensao/DimensaoCircuit.h` | The circuit, part by part, and the sweep |
| `pedals/dimensao/Dimensao.cpp` | Buttons, layout |
| `core/dsp/BucketBrigade.h` | The delay chips |
| `core/dsp/Compander.h` | Half an NE570, shared with Saudade and Repete |
| `render/pedals/dimensao.json` | The looks, measured on the photo |

- Runs at about 192 kHz.
- **Five networks:** input, filter in front of the chips, one behind each of them, both mixers. Only op amps and transistors that follow lie between them.
- **Delay chips:** 512 samples each, taken at the moments of its own clock and held until the next, so aliasing and pitch bend come out by themselves.
- **At rest:** the triangle always starts in the middle, so a project renders the same every time.

| Constant | Value | Origin |
|---|---|---|
| Distortion of the chips | 1 % at 0.58 V, 2.7 % at 0.69 V | curves for 5 V in the data sheet [6], stretched to 6.6 V |
| Gain of the chips | +1 dB | ours, inside the range of the data sheet |
| Oscillator | swings from 0.6 to 5.1 V | ours: how close a BA718 gets to a supply of 6.6 V is not published |
| Clocks | straight lines, `tests/spice/dimensao_clock.py` | BA718 with 0.7 V/µs, from the data sheet of its family |

Left out: noise, the bypass, what the last table row of the parts names.

### Differences in the looks

- Other names, in similar letters.
- The box is as high as all our pedals, and the camera leans 12 degrees towards the player.

## 6. Checks

`tests/TimePedalTests.cpp`, groups "Dimensao", "Dimensao circuit" and "Dimensao cost".

**Sound, against ngspice** (`tests/spice/dimensao.py`). The clocks stand still there, and the chips are ideal delays. Plucked notes:

| Case | Delays A and B | Note, peak voltage | Output peak | Difference | Test limit | What finer device models change |
|---|---|---|---|---|---|---|
| mono | 3.9, 4.7 ms | 196 Hz, 0.15 V | 0.16 V | -53.4 dB | -48 dB | -68.8 dB |
| loud | 2.2, 6.1 ms | 329.6 Hz, 0.80 V | 1.18 V | -54.4 dB | -49 dB | -70.6 dB |
| quiet | 6.0, 2.5 ms | 659.3 Hz, 4 mV | 7 mV | -49.5 dB | -44 dB | -64.3 dB |
| left, two cables | 3.9, 4.7 ms | 110 Hz, 0.20 V | 0.24 V | -53.9 dB | -46 dB | -77.9 dB |
| right, two cables | 3.9, 4.7 ms | 82.4 Hz, 0.20 V | 0.26 V | -52.1 dB | -46 dB | -79.9 dB |

| Check | Limit | Measured |
|---|---|---|
| Speeds of the four buttons | 3 % | 0.289, 0.289, 0.597, 0.814 Hz |
| One delay gets longer while the other gets shorter | | it does |
| Changing the button in the middle of a tone | no click | none |
| Cost of one core, stereo, 48 kHz | 8 % | 5.3 % |

## 7. Caveats and open questions

- **Never compared with a real DC-2 by us.**
- **The delays** of the owner's unit are about 1 ms longer than ours. Ours come from the parts and a simulation of the clock, in which the slow op amp takes most of the time. How slow it is differs from chip to chip, and two trimmers and the supply of the chips move it too.
- **How far it sweeps** depends on how close the oscillator gets to its supply, which is our estimate.
- **Which way the chips bend** a signal is not in their data sheet. We chose one. It changes the sign of a harmonic at 1 %.

## 8. Sources

1. [Boss DC-2, circuit diagram](https://stompboxelectronics.com/wp-content/uploads/2023/01/BOSS-DC2_Schematic.pdf), board ET 7523052000: all part values.
2. [Aion Electronics, Blueshift Chorus](https://aionfx.com/app/files/docs/blueshift_documentation.pdf): drawing, what the buttons do, bias and supply measured on an original.
3. [Fractal Audio forum, Boss Dimension D](https://forum.fractalaudio.com/threads/boss-dimension-d.16883/page-2): delays of a real unit.
4. [Audiofanzine, Boss DC-2 Dimension C](https://en.audiofanzine.com/guitar-chorus/boss/dc-2/): photo, the model for the artwork, and the years.
5. [Fractal Audio forum, emulation of the DC-2](https://forum.fractalaudio.com/threads/mother-of-all-effect-emulation-boss-dc-2-dimension-c-chorus.61780/): speed of the first button, and what several buttons do on which unit.
6. [Panasonic, MN3207 data sheet](https://www.experimentalistsanonymous.com/diy/Datasheets/MN3207.pdf): curves for distortion and gain.
