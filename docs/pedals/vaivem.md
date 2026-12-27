# Vaivém

<img src="images/vaivem.webp" alt="Vaivém" height="360">

Tape echo after the Maestro Echoplex EP-3. Origins are explained in the [index](../README.md).

## How to use it

A loop of tape runs past a recording head and a playback head, always at the same speed. The recording head sits on a slide, and its distance is the time until the echo. The name is Portuguese for going back and forth.

- **Echo Delay:** the slider, 60 to 600 ms. Move it while you play: what is recorded meanwhile comes back higher or lower.
- **Echo Sustain:** how many echoes. From about 5.5 on the dial they grow by themselves until the tape is full. Turn it back, or play the slider.
- **Echo Volume:** a balance. All the way left is the guitar alone, all the way right the echo alone. The echo is as loud as the guitar at about 1.6, and much louder from the middle on.
- **Record Level:** the small screw between the two knobs. Up to three quarters it changes little. Further up the echoes get fuller.
- **For the preamp alone,** switch it on and turn Echo Volume all the way left. Many players leave the real one in their chain for this: about as loud as without it, a little less treble, and it rounds off hard playing.
- **Right-click, "Echo delay in time with the song":** the closest note length that the slider can reach.
- **Switched off**, the echoes ring on, except when they would not end: then they fade within 2 seconds. [More](../live.md#echoes-ring-on)
- **Place:** in front of the amp, as on the records of the 1970s, or after it for clear echoes.

| To get | Delay | Sustain | Volume |
|---|---|---|---|
| Preamp alone | | | 0 % |
| Short slap | 10 % | 0 % | 15 % |
| Solo with some room | 55 % | 25 % | 10 % |
| Runaway effects | play it | 60 % | 30 % |

## 1. Exact model

| | |
|---|---|
| Maker and model | Maestro Echoplex EP-3, solid state, made by Market Electronics |
| Version | Serial numbers 12961 to 28591 |
| Circuit we follow | The drawing in the service manual, with voltages and the notes for adjusting it [1] |
| Second source | The drawing for serial numbers 9451 to 12960 [2]. All values we use are the same |
| Scale, knobs and what they do | Print on the front and in the lid of one from the 1970s [3] |
| Speed of the tape, and that the recording head moves | Papers about this machine [4][5] |
| Looks | Drawn after photos of an EP-3 [3][6] |

## 2. Published specs

| | Theirs | Ours |
|---|---|---|
| Speed of the tape | 8 inches per second, which is 20.3 cm/s [4] | 20.3 cm/s |
| Shortest and longest echo | 60 to 600 ms [4]. Others write 60 to 650 or 80 to 800 | 60 to 600 ms |
| Echoes grow by themselves | "Somewhere above 5" [3] | from 5.5 |
| Echo, Sustain at 1 and Volume at 9, -20 dB at 1 kHz | "20 dB output" [1] | 15 dB louder than what goes in |

The last line can be read in two ways: 20 dB of gain, or -20 dB with the minus sign lost, which would be an echo as loud as the guitar. With so soft an echo, this circuit could never run away, not even with Sustain at its end. So we follow the lid and the first reading.

| Voltage without a signal | Drawing [1] | Ours |
|---|---|---|
| Q5, source and drain | 1.1 and 14.4 V | 1.1 and 14.0 V |
| Q3, base, emitter and collector | 1.0, 0.4 and 12.2 V | 1.0, 0.4 and 12.1 V |
| Q4, base and collector | 2.2 and 14.3 V | 2.7 and 12.9 V |
| Q1, base, emitter and collector | 1.2, 0.6 and 3 V | 1.3, 0.6 and 3.3 V |
| Q2, emitter and collector | 2.4 and 15 V | 2.6 and 14.1 V |

The drawing allows 20 %. Only the base of Q4 is slightly past that. It hangs on a resistor of 4.7 MΩ, so it depends on how much that one transistor amplifies.

## 3. Circuit

A field effect transistor amplifies the guitar. From there one way goes to the output and one through two transistors to the recording head. What the playback head feels is straightened and amplified by two more, and goes to the output and through Echo Sustain back to the recording amplifier.

### Parts

The drawing has no numbers for resistors and capacitors.

| Part | Value | Function | In our model |
|---|---|---|---|
| Input | 47 nF, 100 kΩ, 100 pF, 1 MΩ | | yes |
| Q5 | TIS58, 3.3 kΩ, 22 kΩ | Preamp | yes, as a typical one: 4 mA, and the 1.1 V of the drawing |
| Record Level | 500 kΩ, 47 kΩ, 2 nF past it | Into the tape | yes |
| Q3, Q4 | TIS98, 470 kΩ, 47 kΩ, 22 kΩ, 2 nF, 0.33 µF, 10 kΩ | Recording amplifier | yes |
| At the emitter of Q4 | 2.2 kΩ, 3 nF, 18 mH, 3.3 kΩ | More treble onto the tape | yes |
| Bias trap | 18 mH, 90 to 400 pF | Keeps the bias out of the amplifier | the coil |
| Q6, Q7 and their transformer | | Bias and erase head | only as the straight tape it makes |
| Recording head | 70 Ω | | yes, with 47 mH, which is ours |
| Playback head | 395 Ω, G1HT2K | | yes, with 0.32 H, which is ours, from the 2 kΩ in its name |
| Q1, Q2 | TIS98, 470 kΩ, 22 kΩ, 10 kΩ, 3 nF and 18 kΩ of feedback | Playback amplifier | yes |
| Trimmer for sound on sound | 220 kΩ | | as a resistor |
| Echo Sustain | 500 kΩ, 100 pF, 1.5 nF, 470 kΩ | Back onto the tape, with less bass each time | yes, linear |
| Echo Volume | 500 kΩ, wiper at ground, 220 kΩ, 100 kΩ, 470 pF, three times 100 kΩ | Balance and output | yes, logarithmic |
| Supply | 22 V, and 1 kΩ with 35 µF for Q3 and Q5 | | as steady voltages |

**The tape** is the one of [Órbita](orbita.md): it lies there by place, not by time, in cells of 1 µm. When the slider moves towards shorter echoes, the recording head runs after the tape and writes shorter waves. They sound higher once they reach the playback head.

| | Value | Origin |
|---|---|---|
| Distance between the heads | 12.2 to 121.9 mm | from speed and delay [4] |
| Curve | that of particles whose thresholds are spread like a bell | textbook |
| Full tape | peaks of 0.6 mA in the head | ours |
| Loudness of the playback head | so that the echoes run away from 5.5 | ours, from the lid [3] |
| Loss in the tape | 13.3 µm, the usual 70 µs at 19 cm/s | standard for such tape |
| Loss from gap and distance | 8 µm | ours |
| Unsteady speed | 0.12 % once per turn of the roller, 0.08 % once per turn of the shaft, 0.15 % at random | ours, 0.6 % peak in all |
| Slider | at most 0.16 m/s, about 0.7 s from end to end | ours |

### What the stages compute to (derived)

In dB, compared to 1 kHz. The last line is what each further echo loses, with Sustain at 5:

| | 50 Hz | 100 Hz | 200 Hz | 500 Hz | 2 kHz | 3 kHz | 5 kHz | 8 kHz | 10 kHz | 13 kHz |
|---|---|---|---|---|---|---|---|---|---|---|
| Preamp | -0.7 | -0.1 | 0.1 | 0.1 | -0.5 | -1.4 | -3.4 | -6.6 | -8.5 | -11.0 |
| First echo | -10.0 | -5.5 | -3.2 | -1.7 | 2.8 | 4.3 | 4.9 | 3.1 | 1.4 | -1.1 |
| From echo to echo | -18.7 | -9.9 | -4.2 | -1.4 | -1.3 | -1.7 | -2.6 | -4.1 | -4.9 | -5.6 |

| Echo Volume | 0 % | 12 % | 25 % | 37 % | 50 % | 75 % | 100 % |
|---|---|---|---|---|---|---|---|
| Guitar | -0.3 dB | 0.0 dB | 0.4 dB | 0.8 dB | 1.0 dB | 0.9 dB | none |
| Echo of a soft tone | none | 3.5 dB | 10.1 dB | 14.0 dB | 16.6 dB | 19.3 dB | 15.9 dB |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Echo Sustain | 500 kΩ, linear | 30 % | dial 1 to 9 | value [1], linear is ours |
| Record Level | 500 kΩ, linear | 95 % | | value [1], linear is ours |
| Echo Volume | 500 kΩ, logarithmic | 15 % | dial 1 to 9 | value [1], logarithmic is ours |
| Echo Delay | slider, 0 to 35 | 50 % | 60 to 600 ms, evenly | [3][4] |
| ECHO / OFF | switch | off | | the real lever chooses between echo and sound on sound |
| Echo delay in time with the song | in the menu | off | the closest note length that the slider can reach | ours |

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/vaivem/VaivemCircuit.h` | The circuit, part by part, the motor and the slide |
| `core/dsp/Tape.h` | The tape, shared with Órbita |
| `pedals/vaivem/Vaivem.cpp` | Knobs, defaults, time with the song, layout |
| `render/pedals/vaivem.json` | The looks, measured on the photos |

Two sections: preamp with recording amplifier, and playback amplifier with the output. The second one pulls back on the first through two large resistors. What it does there is continued from its last two steps. 192 kHz inside, at 48 kHz.

Left out: sound on sound, playback without erasing, hiss, hum, the splice of the tape, worn heads, and the wavering of the supply.

### Differences in the looks

- Another name, and rings that are our own.
- The lever says OFF instead of SOUND ON SOUND, because it switches the pedal.
- The slider is a black block on a rail in front of the cover. The real one is a lever that sticks out above the scale.
- The front is higher than the real one, so that the cover plate can be seen as well.

## 6. Checks

`tests/TimePedalTests.cpp`, groups "Vaivem", "Vaivem circuit" and "Vaivem cost". References from `tests/spice/vaivem.py`. In SPICE the tape is a formula and runs without drift, with the slider at 0. All inputs are plucked notes.

| Case | What it covers | Note, peak voltage | Output peak | Difference to SPICE | Test limit | What finer device models change |
|---|---|---|---|---|---|---|
| one | the echo alone | 196 Hz, 0.14 V | 0.76 V | -75.4 dB | -70 dB | -55.1 dB |
| repeats | Sustain 40 % | 293.7 Hz, 0.17 V | 1.0 V | -54.2 dB | -50 dB | -42.9 dB |
| direct | the preamp alone, played hard | 110 Hz, 0.85 V | 0.98 V | -91.0 dB | -80 dB | -97.3 dB |
| loud | Record Level full, tape full | 110 Hz, 0.85 V | 1.7 V | -70.3 dB | -65 dB | -56.1 dB |
| quiet | a very soft note | 329.6 Hz, 2.9 mV | 23 mV | -67.6 dB | -62 dB | -50.3 dB |

| Check | Limit | Measured |
|---|---|---|
| Delay at both ends and in the middle | 1 % and 1 ms | within it |
| Delays in time with the song | 1 % and 1 ms | within it |
| Echoes at Sustain 40 % are gone after 7 s, at 75 % they stay | | they do |
| Pitch while the slider rests, before and after it moves | 6 Hz of 500 | within it |
| Pitch rises when the slider goes to shorter echoes | above 600 Hz | it does |
| Speed off by | 0.2 to 0.9 % | 0.57 % |
| Tones that do not belong there, 2.6 kHz played, 0.1 V | -75 dB | -80.4 dB |
| The same at 0.25 V, which overloads the recording amplifier | -55 dB | -58.3 dB |
| Cost of one core, stereo, 48 kHz | 20 % | 3.5 % |

## 7. Caveats and open questions

- **Never compared with a real EP-3 by us.** The electronics follow the drawing. How loud the tape plays, how dark it is, how much it distorts and how unsteady it runs is calculated or chosen, and changes in a real one with the age of its tape and heads.
- **The heads** are known by their resistance only. How much they resist treble is our estimate.
- **The kind of the pots** is not in the drawing. With a linear Echo Volume, the echo would be at full loudness after an eighth of a turn, so we took a logarithmic one.
- **One slider position and its time:** the ends are published, the scale from 0 to 35 is even in ours.
- **A fast jerk of the slider** bends notes by more than an octave. How fast a hand moves the real one is our guess.

## 8. Sources

1. [Echoplex EP-3, drawing for serial numbers 12961 to 28591](https://music-electronics-forum.com/filedata/fetch?id=912886), page 27 of the service manual: values, voltages, notes for adjusting.
2. [Echoplex EP-3, drawing for serial numbers 9451 to 12960](https://music-electronics-forum.com/filedata/fetch?id=870659).
3. [Carter Vintage, Maestro Echoplex EP-3](https://cartervintage.com/shop/maestro-echoplex-ep-3-solid-state-1970s-black/2V4xZRXXDmy2xgUcnmCdZy7U8C2): photos of the front and of the print in the lid.
4. [DAFX: Digital Audio Effects, second edition](https://www.oreilly.com/library/view/dafx-digital-audio/9780470665992/c12_level1_5.xhtml), chapter 12.5: speed, delays, fixed playback head and moving recording head.
5. [Arnardottir, Abel and Smith, A Digital Model of the Echoplex Tape Delay](https://aes.org/e-lib/browse.cfm?elib=14800), AES, 2008.
6. [Guitar World, Maestro Echoplex EP-3](https://www.guitarworld.com/features/maestro-echoplex-ep3): photo and history. The model for the artwork.
