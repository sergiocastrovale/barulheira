# Maré

<img src="images/mare.webp" alt="Maré" height="360">

Stereo chorus after the Boss CH-1 Super Chorus, in its first, analog version. Origins are explained in the [index](../README.md).

## How to use it

Like [Coro](coro.md) it plays everything a second time, a little later and slightly out of tune, up and down. It is clearer than Coro, and has two more knobs and a second output. The name is Portuguese for tide.

- **Effect Level:** how loud the second one is. At 100 % as loud as the guitar, at 0 % hardly there.
- **EQ:** the highs of the second one only. Left it is warm like an old chorus, right it glitters.
- **Rate and Depth:** how fast and how far it goes up and down. More Rate needs less Depth.
- **Stereo:** a click on "OUTPUT B" plugs a cable in there. Then the left side only has the second one and the right side only the guitar, and they meet in the air. This is how the real one works with two cables.
- **Stereo needs the stereo button** at the bottom of the window. In mono it does nothing.
- **Place:** in front of two amps in stereo, or behind the amp. In front of a distorted amp and in mono it turns to mush.

| To get | Effect Level | EQ | Rate | Depth | Stereo | Factory preset |
|---|---|---|---|---|---|---|
| Two loud Marshalls, one of them moving, 1991 | 80 % | 50 % | 60 % | 50 % | on | Done With Weeping |
| Clean chords, wide | 100 % | 70 % | 25 % | 60 % | on | |
| Just a little life | 40 % | 30 % | 30 % | 40 % | off | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Boss (Roland), CH-1 Super Chorus |
| Version | The first one, with the delay chip MN3007. Later ones are digital and not modelled |
| Circuit we follow | Service notes by Boss, April 1989: drawing, board and specifications [1] |
| Second source | None for the whole circuit. The parts around the delay chip are those of the [CE-2](coro.md), for which we have more |
| Looks | Drawn after Boss's photo of the current one [2] |

The drawing has two mistakes. We follow the board where they differ:

- **R46** is drawn at the input of the amplifier. On the board it lies between the pot Rate and C26. So it limits the highest speed to 4.7 sweeps per second.
- **Rate** has its MIN and MAX swapped. The manual says that it gets faster clockwise [3].

## 2. Published specs

| | Theirs | Ours |
|---|---|---|
| Input | 1 MΩ [1] | 1 MΩ |
| Highest level | -3 dBm at 100 Hz, -10 dBm at 1 kHz [1] | there the chip distorts by 1.3 % and 1.4 % |
| Residual noise | below -95 dBm [1] | none |
| Two outputs | "discrete wet and dry signals" [2] | the same |
| Supply, current | 9 V, 15 mA [1] | 9 V, current not modelled |

## 3. Circuit

Input buffer, treble boost, filter, delay chip, the same filter, EQ, Effect Level, mixer with treble cut. The plain signal goes from the boost straight to the mixer, so the boost and the cut cancel for it. For the delayed one they hide the noise of the chip.

### Parts (numbers as in the service notes [1])

| Part | Value | Function | In our model |
|---|---|---|---|
| R1, C1, R2 | 1 kΩ, 47 nF, 1 MΩ | Input | yes |
| IC1, first half | M5218 | Buffer | yes |
| C33, R61 | 1 µF, 100 kΩ | Output B: straight from the buffer | yes |
| IC1, second half, C32, R3, R4, C31, R5, C30 | M5218, 0.47 µF, 47 kΩ, 10 kΩ, 6.8 nF, 47 kΩ, 100 pF | Treble boost, 15 dB above 2.3 kHz | yes |
| D3, D4 | RD3.0EB1, back to back | Limit what goes into the chip | yes, see below |
| C29, R10 | 33 nF, 100 kΩ | Lows of the delayed half | yes |
| R7 to R9, C2, C4, C5, Q3, R12 | 10 kΩ each, 470 pF, 1.8 nF, 220 pF, NPN transistor, 10 kΩ | Filter, 22 kHz | yes |
| R13, R14 | 4.7 kΩ, 100 kΩ | Into the chip | yes |
| MN3007 | 1024 stages | Delay | yes, see below |
| C21, R38 | 33 nF, 330 kΩ | Between chip and filter | yes |
| R32 to R34, C18 to C20, Q10, R37 | as in front of the chip | Filter | yes |
| R59, VR2, C35 | 1 kΩ, 250 kΩ "C", 1.2 nF | EQ | yes |
| C39, R55, IC5, first half | 33 nF, 1 MΩ, M5218 | Buffer | yes |
| VR1, C40, R49, R50 | 250 kΩ "C", 10 µF, 1 MΩ, 39 kΩ | Effect Level, and into the mixer | yes |
| C28, R52, R53 | 10 µF, 1 MΩ, 47 kΩ | Plain half into the mixer | yes |
| Q2 | FET | Switches the delayed half with the foot switch | as 300 Ω |
| Q1, Q4, D2 | FET, NPN transistor, diode | Takes the plain half out of output A when a plug is in output B | as a switch that glides |
| IC5, second half, R56, R57, C38, C37 | M5218, 47 kΩ, 10 kΩ, 6.8 nF, 100 pF | Mixer and treble cut | yes |
| C36, R54 | 1 µF, 100 kΩ | Output A | yes |
| IC4, R45, R43, R46, VR3, C26, C27 | M5223, 33 kΩ, 47 kΩ, 15 kΩ, 250 kΩ "C", 10 µF each, in a row | Triangle, and Rate | yes |
| VR4, R18, C9, Q5, R19, R20 | 100 kΩ linear, 220 kΩ, 10 nF, NPN transistor, 4.7 kΩ each | Depth, and the voltage for the clock | yes |
| IC3, Q6, C10, R22, D6 | as in the CE-2 | Clock | as a formula, see below |
| Q7 | | 8 V for the chip and its clock | only as a voltage |
| Other transistors | | Foot switch and lamp | no |

**Two cables.** A plug in output B connects D2 to ground. That switches Q1 off, so output A loses the plain half and only has the effect. Output B always has the plain signal, straight from the input buffer.

**The two Zener diodes** do not break through at one voltage. NEC's curve for this type [5] together with the diode that conducts forwards gives a current of 1 mA × (V / 2.72 V)⁹, within 0.06 V from 2 µA to 10 mA. We use that. They begin to bend loud highs at about 1.3 V behind the boost.

**The delay chip** runs from 8 V. The curves in its data sheet say how it distorts there [4]: 2.5 % at 0.76 V and 1 % at half of that, with 0.7 dB of loss. Our curve is fitted to these numbers. The rest is the same as in [Coro](coro.md).

**The clock.** The same parts as in a CE-2, on 8 V instead of 8.9 V. We simulated them in SPICE (`tests/spice/coro_clock.py`). This formula meets the result within 32 ns:

    half a period = 6.85 µs × ln((8.0 V - control + 0.34 V) / 4 V) + 1.085 µs

### What the stages compute to (derived)

The delayed half compared to the plain one, at Effect Level 100 %, in dB:

| EQ | 50 Hz | 100 Hz | 200 Hz | 500 Hz | 1 kHz | 2 kHz | 3 kHz | 5 kHz | 8 kHz | 10 kHz |
|---|---|---|---|---|---|---|---|---|---|---|
| 0 % | -4.7 | -2.5 | -2.1 | -3.4 | -6.6 | -11.4 | -14.6 | -18.5 | -21.8 | -23.3 |
| 25 % | -3.6 | -1.4 | -0.7 | -0.9 | -2.0 | -4.9 | -7.4 | -10.9 | -14.1 | -15.5 |
| 50 % | -3.1 | -0.8 | -0.1 | 0.1 | -0.1 | -0.9 | -1.9 | -4.0 | -6.3 | -7.5 |
| 75 % | -2.8 | -0.6 | 0.1 | 0.4 | 0.4 | 0.4 | 0.3 | 0.2 | -0.1 | -0.4 |
| 100 % | -2.7 | -0.5 | 0.2 | 0.5 | 0.5 | 0.6 | 0.7 | 1.1 | 1.8 | 2.2 |

| Effect Level | 0 % | 25 % | 50 % | 70 % | 80 % | 100 % |
|---|---|---|---|---|---|---|
| Delayed half compared to the plain one, dB | -16.8 | -10.5 | -5.3 | -2.2 | -1.1 | 0.5 |

| Depth | Delay | Clock |
|---|---|---|
| 0 % | 4.55 ms | 112 kHz |
| 25 % | 4.2 to 4.8 ms | 106 to 121 kHz |
| 50 % | 3.9 to 5.1 ms | 100 to 132 kHz |
| 75 % | 3.5 to 5.4 ms | 96 to 147 kHz |
| 100 % | 3.1 to 5.6 ms | 92 to 167 kHz |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Effect Level, "E. LEVEL" | 250 kΩ "C" | 70 % | 250 kΩ × `audioTaper(1 - knob)`, in a row with 39 kΩ | schematic, ours for the exact curve |
| EQ | 250 kΩ "C" | 50 % | 1 kΩ + 250 kΩ × `audioTaper(1 - knob)`, with 1.2 nF: treble cut from 530 Hz over 3.4 kHz to none | the same |
| Rate | 250 kΩ "C" | 35 % | 0.27 Hz, 0.6 Hz at a quarter, 1.3 Hz in the middle, 2.7 Hz at three quarters, 4.7 Hz | the same |
| Depth | 100 kΩ linear | 50 % | see above | schematic |
| Stereo | a plug in output B | off | left: only the effect, right: only the guitar | schematic |

Defaults are ours. Measured with a real guitar recording, the pedal is about 1 dB louder than the guitar alone.

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/mare/MareCircuit.h` | The circuit, part by part, the triangle and the clock |
| `core/dsp/BucketBrigade.h` | The delay chip |
| `pedals/mare/Mare.cpp` | Knobs, defaults, layout |
| `render/pedals/mare.json` | The looks, measured on the photo |

Five sections: input buffer with output B, treble boost with the Zener diodes, the filter in front of the chip, everything from there to EQ, and the mixer. The triangle is calculated for every 16th sample, and the clock moves in a straight line between two of them. 4× oversampling at 44.1 and 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| Transistors | gain 300, saturation 0.02 pA, Early voltage 100 V | ours, as in Coro |
| M5218 | 7 MHz, ends 1.2 V from both ends of the supply | data sheet [6], the ends are ours |
| M5223, for the triangle | ends 0.65 V above ground and 1.3 V below the supply | ours, from its data sheet at 15 V [6] |
| Charge that stays behind in the chip | 6.8 % | as in Coro |

Left out: noise of the chip, clock that leaks into the sound at 100 kHz, differences between chips. Switched off, the real one still sends the guitar through the buffer, the boost and the cut. Ours is gone when it is off.

### Differences in the looks

- Another maker, in similar letters, and "MARÉ" instead of the type, without a number.
- The camera looks from above, so the jacks at the sides can be seen.
- With Stereo on there is a plug in the jack of output B.
- A little wear at the edges.
- INPUT, OUTPUT A and OUTPUT B are small and run up the sides, without arrows. So the lid is 1 cm shorter, with the jacks further down, and the knobs have more room.
- "(MONO)" is left out.

## 6. Checks

`tests/ClassicPedalTests.cpp`, groups "Mare", "Mare circuit" and "Mare cost". References from `tests/spice/mare.py`. In SPICE the clock stands still, because its delay line cannot move. All inputs are plucked notes.

| Case | Delay | Note, peak voltage | Effect Level / EQ | Output peak | Difference to SPICE | Test limit | What finer device models change |
|---|---|---|---|---|---|---|---|
| middle | 4.55 ms | 196 Hz, 0.2 V | 50 / 50 | 0.380 V | -66.3 dB | -62 dB | -79.2 dB |
| bright | 3.2 ms | 110 Hz, 0.3 V | 100 / 100 | 0.627 V | -68.9 dB | -65 dB | -76.5 dB |
| alone, two cables | 5.7 ms | 659.3 Hz, 0.2 V | 70 / 0 | 0.102 V | -47.9 dB | -45 dB | -63.9 dB |
| quiet | 4 ms | 329.6 Hz, 2 mV | 0 / 50 | 3 mV | -72.9 dB | -69 dB | -85.1 dB |
| loud | 5 ms | 146.8 Hz, 1 V | 80 / 70 | 1.18 V | -61.5 dB | -57 dB | -74.7 dB |
| sweep | moving | the voltage that sets the clock, Rate 90 %, Depth 100 % | | | -46.2 dB | -40 dB | -63.7 dB |

The rest comes from the chip: ours samples and leaves a little charge behind, the delay line in SPICE does not. In "alone" nothing hides it.

| Check | Limit | Measured |
|---|---|---|
| Delay with Depth at zero | 4.5 to 4.6 ms | 4.55 ms |
| Shortest and longest delay | 2.9 to 3.3, 5.4 to 5.8 ms | 3.07, 5.58 ms |
| Sweeps per second, slowest and fastest | 0.25 to 0.29, 4.5 to 4.9 | 0.27, 4.71 |
| Distortion of the chip at 0.76 V, and at 0.38 V | 2.3 to 2.7 %, 0.9 to 1.1 % | within it |
| Distortion of the chip at the highest levels that Boss names | 2.5 % | 1.3 %, 1.4 % |
| Two cables: output A before the delay is over | below 0.01 mV | nothing |
| Two cables: output B against the guitar, 0.1 V | 3 mV | 1 mV off |
| Folded tones, clock held | -80 dB | -91.7 dB |
| Cost of one core, stereo, 48 kHz | 6 % | 2.8 % |

## 7. Caveats and open questions

- **Never compared with a real CH-1.** Unlike for the CE-2, we found no measurement of its clock.
- **Which way the chip bends** a signal is not in its data sheet. We chose one. It changes the sign of a harmonic at 1 %.
- **How far the triangle goes** depends on how close its chip gets to the supply. Its data sheet only says that for 15 V. If it gets closer, Depth reaches a little further.
- **When it changed:** we do not know from when on it was digital. The photo for the artwork shows a current one. The front is the same.

## 8. Sources

1. [Boss CH-1 Super Chorus LFO problem](https://music-electronics-forum.com/forum/effectification/guitar-effects/977885-boss-ch-1-super-chorus-lfo-problem): a forum thread with the service notes of April 1989 attached. All part values, the board, specifications.
2. [Boss, CH-1 Super Chorus](https://www.boss.info/us/products/ch-1/): the two outputs, and the [photo](https://static.roland.com/assets/images/products/gallery/ch_1_gal.jpg) for the artwork.
3. [Boss, CH-1 owner's manual](https://static.roland.com/assets/media/pdf/CH-1_esp01_W.pdf), in Spanish: what each knob does.
4. [Panasonic, MN3007 data sheet](https://www.experimentalistsanonymous.com/diy/Datasheets/MN3007.pdf): curves for distortion, gain and bias at every supply voltage.
5. [NEC, RD2.0E to RD120E data sheet](https://renesas.com/en/document/dst/rd20e-rd120e-data-sheet-d10211ej6v1ds00): curves of the Zener diodes.
6. [Mitsubishi, General Purpose ICs, 1984](https://ftp.mirrorservice.org/sites/www.bitsavers.org/components/mitsubishi/_dataBooks/1984_Mitsubishi_General_Purpose_ICs.pdf): M5218 and M5223.
