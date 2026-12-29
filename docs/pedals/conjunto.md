# Conjunto

<img src="images/conjunto.webp" alt="Conjunto" height="360">

Chorus and vibrato in a heavy box, after the Boss CE-1 Chorus Ensemble. Origins are explained in the [index](../README.md).

## How to use it

It has a preamp, and that one is always in the way of the signal. Many players keep it on for that alone.

- **Place:** last of the pedals, in front of the amp or between two amps.
- **Normal / effect:** the left footswitch takes the effect out, but not the preamp.
- **Vibrato / chorus:** the right footswitch. Chorus has one knob, Vibrato two.
- **Level:** turn it up until the left light blinks at the loudest notes. Beyond that the delay chip clips.
- **High:** the slide switch for weak signals like a microphone. A guitar is dull there, because this input has only 4.7 kΩ.
- **Output:** in the menu of the pedal. Mono is one cable. Stereo sends the plain signal to the left and the effect to the right, and the chorus only happens in the room between the speakers.
- **Plugged into it** is in the same menu, see [birra.md](birra.md). The low input loads a guitar with 50 kΩ, which takes some of its highs.

| To get | Mode | Chorus Intensity | Vibrato Depth | Vibrato Rate |
|---|---|---|---|---|
| Wide, slow chorus | chorus | 20% | - | - |
| Rotating speaker | chorus | 90% | - | - |
| Gentle vibrato | vibrato | - | 35% | 40% |
| Seasick | vibrato | - | 100% | 0% |

## 1. Exact model

| | |
|---|---|
| Maker and model | Boss (Roland), CE-1 Chorus Ensemble, the first Boss pedal |
| Version | Board ET-10D, with the delay chip MN3002 |
| Circuit we follow | Roland's service notes of 10 December 1976 [1]. Part numbers are theirs |
| Why this one | It is the only one with service notes that we know of, and they also print waveforms to compare with |
| Looks | Drawn after a photo from above [3] |

## 2. Published specs

| Spec | Value [2] | In our model |
|---|---|---|
| Delay in the middle | 3 ms, from the service notes [1] | 3.0 ms |
| One step of the clock | 5 to 16 µs [1] | 5.3 to 17.7 µs, simulated |
| Power | mains | - |

## 3. Circuit

Signal path: input, amplifier, and then two ways: straight to the mixer, and through a filter, the delay chip and a second filter.

### Parts (all values: service notes)

| Part | Value | Function | In our model |
|---|---|---|---|
| R01, C02, R02, Q1, R06, R03, R05, R07 | 4.7 kΩ, 1 µF, 1.5 kΩ, 2SC900, 330 kΩ, 56 kΩ, 680 Ω, 10 kΩ | High input | yes |
| VR11 | 50 kΩ "A" | Level, and the load on the guitar | yes |
| IC1, R11, R12, C07 | TA7504, 470 kΩ, 10 kΩ, 0.47 µF | Amplifier, 34 dB | yes, with its speed and its limits |
| R13, C08, R15 | 22 kΩ, 6.8 nF, 10 kΩ | Lifts the highs in front of the chip | yes |
| R14, C12, R16, C11, Q2 | 10 kΩ, 4.7 nF, 10 kΩ, 1 nF | Keeps what is too high for the chip away from it | yes |
| IC2 | MN3002, 512 stages | Delay | yes, step by step |
| Q7, R41 to R44, C26 to C29, Q10 | 22 kΩ, 6.8 kΩ, 15 kΩ twice; 4.7 nF, 1 nF twice, 470 pF | Takes the steps of the clock away | yes |
| C30, R48, R50, R90, Q13, R54 | 0.47 µF, 2.2 kΩ, 100 kΩ, 2.2 kΩ, FET, 4.7 kΩ | Effect to the output | yes |
| R47, C31, R49, R52, R51 | 12 kΩ, 0.47 µF, 1.5 kΩ, 3.3 kΩ, 4.7 kΩ | Plain signal to the output | yes |
| R53, Q11 | 3.3 kΩ, FET | Plain signal to the second jack in "normal" | yes |
| IC4, R80, R81, R82, VR12, R65, R57, C43 | CA1458, 180 kΩ, 220 kΩ, 100 kΩ, 10 kΩ, 1.5 kΩ, 100 kΩ, 82 nF | Triangle for the chorus | yes |
| IC4, C34, C35, R64, R76, R77, R89, VR14, D6, D7 | 10 µF, 4.7 µF, 3.9 kΩ, 18 kΩ, 2.2 kΩ, 220 kΩ, 100 kΩ | Almost a sine for the vibrato | yes |
| R78, R79, VR13, R63, R35, C22 | 8.2 kΩ, 4.7 kΩ, 50 kΩ, 4.7 kΩ, 1 kΩ, 1 µF | Voltage for the clock, Vibrato Depth | yes |
| Clock generator around C18 and C19 | | Charged as far as that voltage allows | as a formula, see section 5 |
| IC3, Q12 | | Noise gate at the output of the effect | no |

### What it does (from our simulation)

| | Lowest | Highest |
|---|---|---|
| Chorus, sweeps per second | 0.49 Hz | 3.5 Hz |
| Vibrato, sweeps per second | 3.7 Hz | 13.4 Hz |
| Delay in the chorus | 1.5 ms | 4.5 ms |

Chorus Intensity only changes the speed. The triangle always swings equally far, so the pitch bends more when it is faster.

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Level | 50 kΩ "A" | 80 % | `audioTaper` | drawing, ours for the exact curve |
| Chorus Intensity | 10 kΩ "B" | 40 % | linear | drawing |
| Vibrato Depth | 50 kΩ "B" | 50 % | linear | drawing |
| Vibrato Rate | 100 kΩ | 50 % | `audioTaper`, backwards | drawing, ours for the exact curve |
| High Input | slide switch | off | in or out | drawing |
| Effect, Vibrato | footswitches | effect, chorus | two FETs, and which oscillator runs | drawing |
| On | power switch | off | passes the signal unchanged | the real one gives no sound without power |
| Output | second jack | Mono | a plug there takes the two signals apart | drawing |
| Plugged Into It | not on the real one | Another pedal | what is in front | ours |

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/conjunto/ConjuntoCircuit.h` | The circuit, part by part |
| `pedals/conjunto/Conjunto.cpp` | Knobs, switches, lights, layout |
| `core/dsp/BucketBrigade.h` | The delay chip |
| `core/dsp/GuitarSource.h` | The pickup, cable and pots of the guitar, see [birra.md](birra.md) |
| `render/pedals/conjunto.json`, `render/console.py` | The looks, measured on the photo |

- Four sections: input, amplifier, filter, and everything behind the chip together.
- Both oscillators are calculated once per 16 samples, in eight steps. The clock moves in a straight line in between.
- **Clock.** `tests/spice/conjunto_clock.py` simulates the clock generator at 17 voltages. The period follows 22.59 µs · ln((V + 13.52) / 12) + 1.09 µs, at most 12 ns off. The generator also pushes current back into C22, and that is in the model too.
- **Left light:** the peaks at the chip, from 1.1 V. **Right light:** steady in "normal", and with the effect it blinks with the oscillator.

| Constant | Value | Origin |
|---|---|---|
| Gain of the 2SC900 | 300 | ours, inside its data sheet |
| Chip | -5.8 dB, clips softly at 3.2 V | ours, so that the waveforms of the notes come out |
| How far the oscillator amplifiers get | 13.4 V of 14 V | the notes: 27 V from end to end |
| Closed switch | 300 Ω | ours, typical for a small FET |

### Compared with the waveforms of the service notes

Volts from peak to peak, with the input that Roland prescribes.

| Point | Notes | Ours |
|---|---|---|
| C | 4.0 | 4.2 |
| D | 4 | 3.9 |
| E | 2 | 1.9 |
| F | 0.75 | 0.74 |
| M | 0.24 | 0.25 |
| N | 0.35 | 0.39 |
| I, the oscillator for the clock | 11 | 10.8 |

### Differences in the looks

- The emblem of the maker is larger and stands between the footswitches, not beside the first knob.
- Another name, below the knobs for the vibrato, and another emblem.
- The mains cable is left out.
- The box is as high as all our pedals, and the camera leans 12 degrees towards the player.

## 6. Checks

`tests/MorePedalTests.cpp`, groups "Conjunto", "Conjunto circuit" and "Conjunto cost". References from `tests/spice/conjunto.py`. In the first five the clock stands still, because ngspice cannot follow a moving one.

| Case | Note, voltage | Setting | Output peak | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| middle | 196 Hz, 0.15 V | level 50 %, 3 ms | 0.055 V | -57.8 dB | -50 |
| mic | 330 Hz, 10 mV | high input, level 60 %, 2 ms | 0.019 V | -61.1 dB | -50 |
| loud | 147 Hz, 0.60 V | level 100 %, 4 ms, behind a pedal | 0.579 V | -56.4 dB | -40 |
| stereo | 659 Hz, 0.20 V | second jack, 2.5 ms | 0.147 V | -50.5 dB | -45 |
| normal | 110 Hz, 0.30 V | without effect, level 70 % | 0.359 V | -68.4 dB | -50 |
| chorus | silence, 1.2 s | intensity 60 %, voltage of the clock | 11.3 V | -71.0 dB | -25 |
| vibrato | silence, 1.0 s | depth 80 %, rate 70 %, voltage of the clock | 7.5 V | -25.4 dB | -25 |

| Check | Limit | Measured |
|---|---|---|
| What is not a harmonic of a steady note of 0.25 V, with the clock standing still | -70 dB | -85 dB |
| Speeds of both oscillators at both ends | 5 to 10 % around the values of section 3 | passes |
| Middle of the chorus | 2.7 to 3.3 ms | 3.0 ms |
| 5 kHz against 400 Hz in "normal" | -1.5 to 1.5 dB | passes |
| Processing cost, stereo 48 kHz | 10 % of a core | 2.4 % |

## 7. Caveats and open questions

- **Never compared with a real CE-1.** The checks prove that the code solves this drawing, and the waveforms of the notes come out within 12 %.
- **Noise gate.** The real one mutes the effect when nobody plays. We make no noise, so ours needs none.
- **Vibrato in mono.** The plain signal stays in the output, as the drawing has it. For vibrato alone take Stereo and listen to the right side.
- **Transistors and FETs.** Their data are ordinary ones for their types.

## 8. Sources

1. [Roland, CE-1 service notes of 10 December 1976](https://www.synthxl.com/wp-content/uploads/2019/05/Boss-ce-1-schematics.pdf), on synthxl.com: all part values and the waveforms.
2. [Roland, CE-1 technical specifications](https://support.roland.com/hc/en-us/articles/201927539-CE-1-Technical-Specifications): specs.
3. [RockBoard PedalPedia, Boss CE-1](https://www.rockboard.de/en/pedalPedia/BOSS/CE-1-Chorus-Ensemble/285081611/): photo from above, the model for the artwork.
