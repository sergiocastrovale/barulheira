# Mofo

<img src="images/mofo.webp" alt="Mofo" height="360">

Fuzz after the Electro-Harmonix Big Muff of 1978, the one with op amps instead of transistors. Origins are explained in the [index](../README.md).

## How to use it

A wall of fuzz for chords. It is harder and denser than our [Pelo](pelo.md), and hardly gets cleaner when you play softly. A filter before the clipping has a hump at 1 kHz and lets little treble through, so it does not fizz.

- **Place:** in front of a clean or a barely distorted amp. A distorted one makes mud of it.
- **Sustain:** never clean. At 0 % the low strings still distort, because the pot does not end at ground.
- **Tone:** lows on the left, highs on the right, a dip at 500 Hz in the middle. From 60 % on it cuts through a band.
- **Volume:** a linear pot, so most of it happens early. Above 50 % it pushes the amp hard.
- **For solos:** a distortion in front, like [Demais](demais.md) with little Distortion and full Output.

| To get | Volume | Tone | Sustain | Factory preset |
|---|---|---|---|---|
| As loud as the guitar alone | 22 % | 50 % | 60 % | |
| Wall of guitars of 1993, into the low input of a Marshall | 53 % | 60 % | 100 % | Seraph Rock |
| Thick and dark, for single notes | 30 % | 20 % | 80 % | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Electro-Harmonix, Big Muff π, made in New York |
| Version | "V4" of about 1978, with an RC4558 and a 741, without the tone bypass switch of the "V5" |
| Circuit we follow | Trace by Aion FX, "Corvus" [1], which gives the same values for V4 and V5 |
| Second source | Kit Rae's history of the Big Muff [2]: chips, pots and boards of many old units |
| Looks | Drawn after a photo of a worn one of 1978 from straight above, without its scratches |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Controls | Volume, Tone, Sustain | the pedal itself |
| Supply | 9 V, one battery or an adaptor | [2] |
| Size | 174 × 138 mm | [2] |

## 3. Circuit

Signal path: inverting amplifier, filter with gain, Sustain, inverting amplifier with diodes, tone control, Volume.

### Parts (numbers as in the trace, all values: schematic)

| Part | Value | Function | In our model |
|---|---|---|---|
| C1, R1, R2, IC1A | 150 nF, 56 kΩ, 330 kΩ, half an RC4558 | First amplifier: 15 dB, bass cut at 19 Hz | yes, with its speed and its limits |
| R3, R4, C2, C3, IC1B | 10 kΩ, 47 kΩ, 10 nF, 4.7 nF | Low-pass filter at 1.07 kHz, 12 dB per octave | yes |
| R5, R6, C4 | 560 kΩ, 62 kΩ, 10 µF | Gain of the filter: 20 dB. It also lifts the corner | yes |
| SUSTAIN, R7 | 10 kΩ linear, 47 Ω | How much reaches the diodes. Its foot is at C4, not at ground | yes |
| C5, R8, R9, IC2 | 1 µF, 8.2 kΩ, 470 kΩ, a 741 | Second amplifier: 35 dB | yes, with its speed |
| D2 to D7 | 1N914 | Clip at three diodes in a row, each way | yes |
| C6 | 330 pF | Treble cut from 1 kHz, while the diodes are quiet | yes |
| C8, R11 | 100 nF, 1.2 kΩ | High side of Tone, from 1.3 kHz | yes |
| C7, R10, C9 | 1 µF, 5.6 kΩ, 120 nF | Low side of Tone, up to 240 Hz | yes |
| TONE | 10 kΩ linear | Blends the two | yes |
| VOLUME | 100 kΩ, linear in most old units [2] | Output | yes, linear |
| R14 | 100 kΩ | Output to ground | yes |
| R16 to R19, C13, C14 | 220 kΩ twice, 820 kΩ, 1 MΩ | 4.5 V and 4.95 V | as fixed voltages |
| C10, R12, R13 | 150 nF, 47 kΩ twice | Tone bypass of the V5 | no |

### What it computes to (derived)

Gain for very quiet notes with Volume at 100 %, in dB:

| Sustain | Tone | 82 Hz | 250 Hz | 500 Hz | 1 kHz | 2 kHz | 4 kHz |
|---|---|---|---|---|---|---|---|
| 0 % | 50 % | 25.5 | 16.5 | 11.0 | 9.6 | -1.5 | -18.2 |
| 50 % | 0 % | 56.8 | 56.0 | 53.7 | 48.2 | 29.4 | 6.2 |
| 50 % | 50 % | 51.5 | 50.3 | 47.6 | 47.4 | 36.6 | 20.1 |
| 50 % | 100 % | 39.7 | 45.1 | 51.0 | 54.3 | 43.3 | 26.6 |
| 100 % | 50 % | 59.6 | 58.5 | 55.8 | 55.6 | 44.8 | 28.3 |

- The filter alone has a Q of 1.0 at 1.07 kHz, from the parts R3 to R6, C2 and C3.
- With Sustain at 0 %, C4 is all that shorts the signal: 194 Ω at 82 Hz. That is why the lows are 16 dB louder than 1 kHz there.

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Volume | 100 kΩ linear | 22 % | divider behind the tone control | history of old units [2]. The trace lists an audio pot |
| Tone | 10 kΩ linear | 50 % | between the high and the low side | schematic |
| Sustain | 10 kΩ linear | 60 % | divider between filter and second amplifier | schematic |

The defaults are ours. Volume 22 % is about as loud as the guitar alone, measured with our test guitar.

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/mofo/MofoCircuit.h` | The circuit, part by part |
| `pedals/mofo/Mofo.cpp` | Knobs, defaults, layout |
| `render/pedals/mofo.json` | The looks, measured on the photo |

- Three sections: first amplifier, filter with the 741, tone control. The foot of Sustain ties the filter to the 741, so those two are solved together.
- 8× oversampling at 44.1 and 48 kHz. Knobs glide over 30 ms.
- The speed of the 4558 matters: without it, the loud test cases differ from SPICE by 24 to 40 dB instead of 50 to 66 dB.

| Constant | Value | Origin |
|---|---|---|
| RC4558: bandwidth | 3 MHz | data sheet, typical [3] |
| RC4558: speed | 1.7 V/µs | ours, between the least and the typical one of its data sheet, 1.1 and 2.2 V/µs [3] |
| RC4558: output | up to about 1 V from ground and supply | ours, the same as in our other pedals with a 4558 |
| LM741: bandwidth, speed | 1 MHz, 0.5 V/µs | as in [Demais](demais.md) [4] |
| LM741: limits of its output | left out | the diodes keep it more than 1 V away from them |
| Diodes | the shared 1N914 model | see the index |

Left out: the load of the next pedal, supply sag, noise, and what the 56 kΩ at the input do to a guitar.

### Differences in the looks

- The four screws on the front are left out.
- Another name and another maker, in letters of our own. A spiral stands in the place of the π.
- No scratches. A small "FEITO EM LISBOA" stands where the city of the maker was.
- The words AMPLIFIER, AC, OFF, ON and INPUT belong to the sockets and the power switch at the back. They do nothing here.

## 6. Checks

`tests/RigPedalTests.cpp`, groups "Mofo", "Mofo circuit" and "Mofo cost". References from `tests/spice/mofo.py`. All inputs are plucked notes.

| Case | Note, peak voltage | Volume / Tone / Sustain | Output peak | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| guitar | 196 Hz, 0.25 V | 60 / 50 / 60 | 0.402 V | -61.0 dB | -57 |
| full | 82.4 Hz, 0.5 V | 100 / 100 / 100 | 2.715 V | -49.8 dB | -46 |
| clean | 329.6 Hz, 10 mV | 80 / 0 / 10 | 0.393 V | -64.4 dB | -60 |
| quiet | 110 Hz, 3 mV | 70 / 70 / 80 | 0.293 V | -61.7 dB | -57 |
| bass | 41.2 Hz, 0.4 V | 70 / 30 / 50 | 0.531 V | -65.6 dB | -61 |

| Check | Limit | Measured |
|---|---|---|
| Aliasing at full gain, -12 dBFS tone at 440 / 1318.5 / 2637 Hz | -78 / -77 / -82 dB | -83 to -89 / -83 to -87 / -87 to -92 dB |
| 1 kHz over 4 kHz with Tone at 100 % | 24 to 31 dB | 27.7 dB |
| Processing cost, stereo 48 kHz | 14 % of a core | 6.5 % |

## 7. Caveats and open questions

- **Never compared with a real one.**
- **The Volume pot.** Most old ones are linear, one with 50 kΩ is known [2], and the trace has an audio pot. It only changes where on the knob a loudness is.
- **Your guitar:** the real input has only 56 kΩ and takes highs from a guitar. Ours does not, so the real one is a little darker.
- **The chips.** The maker used several kinds of 741.

## 8. Sources

1. [Aion FX, Corvus Fuzz](https://aionfx.com/app/files/docs/corvus_legacy_documentation.pdf): drawing, all part values, V4 and V5.
2. [Kit Rae, history of the op-amp Big Muff](http://www.kitrae.net/music/big_muff_op_amp_history.html): versions, chips, pots, size, photos.
3. [Texas Instruments, RC4558](https://www.ti.com/lit/ds/symlink/rc4558.pdf): data sheet.
4. [Texas Instruments, LM741](https://www.ti.com/lit/ds/symlink/lm741.pdf): data sheet.
