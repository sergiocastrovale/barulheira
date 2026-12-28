# Demais

<img src="images/demais.webp" alt="Demais" height="360">

Distortion after the MXR Distortion+. Origins are explained in the [index](../README.md).

## How to use it

One op amp and two germanium diodes, no tone control. More Distortion also takes away bass, so chords stay tight. Alone it is thin and a little fuzzy. Its place is in front of an amp that already distorts.

- **Place:** in front of the amp, after wah and compressor. An equalizer behind it, as in the preset below, gives the mids back.
- **Distortion:** the first half goes from a boost to a soft overdrive. The last quarter has most of the gain and loses the bass.
- **Output:** the diodes hold the signal at about 0.3 V, so Output at 100 % is as loud as a hard pluck, but all the time.
- **To push an amp:** Output 100 %, Distortion below 40 %.
- **Off** is off: nothing stays in the way.

| To get | Output | Distortion | Factory preset |
|---|---|---|---|
| As loud as the guitar alone | 72 % | 50 % | |
| Metal of 1980, into a loud Marshall | 100 % | 40 % | Lunatic Express |
| Buzzing fuzz | 60 % | 100 % | |

## 1. Exact model

| | |
|---|---|
| Maker and model | MXR Innovations, Distortion+ (MX-104), sold since the early seventies |
| Version | Late seventies, with an LM741 and 1N270 diodes |
| Circuit we follow | Trace by Aion FX, "Aphelion" of 2024 [1], with the parts it gives for the Distortion+ |
| Second source | The older version of that document [2], which looked into two old units, one of the middle seventies and one of 1980, and compares them with six kinds of DOD 250 |
| Looks | Drawn after photos of one of 1979 with the block logo [3] |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Controls | Output, Distortion | the pedal itself |
| Supply | 9 V, one battery | [1] |

We know of no other numbers by the maker for the old one.

## 3. Circuit

Signal path: input capacitor, 741 with the Distortion pot in the leg of its feedback, 10 kΩ, two diodes to ground, Output.

### Parts (numbers as in the trace, all values: schematic)

| Part | Value | Function | In our model |
|---|---|---|---|
| C1 | 1 nF | Treble cut at the input, together with the guitar | no: our input has no resistance, so it would do nothing |
| C4, R1, R2 | 10 nF, 10 kΩ, 1 MΩ | Input, bass cut at 16 Hz | yes |
| IC1 | LM741 | Amplifier | yes, with its speed and its limits |
| R3 | 1 MΩ | Feedback | yes |
| C6, R4, DISTORTION | 47 nF, 4.7 kΩ, 500 kΩ reverse audio | Leg of the feedback: gain, and a bass cut that rises with it | yes |
| C5 | 10 pF | Not in the old ones [1] | no |
| C7, R5 | 1 µF, 10 kΩ | Into the diodes | yes |
| C8 | 1 nF | Treble cut, 16 kHz | yes |
| D2, D3 | 1N270, germanium | Clip | yes |
| VOLUME | 50 kΩ audio | Output | yes |
| R6, R7, C9 | 1 MΩ twice, 47 µF, here 1 µF in old ones [2] | Half of the supply | as a fixed 4.5 V |

### What it computes to (derived)

Gain for very quiet notes with Output at 100 %, in dB:

| Distortion | 82 Hz | 250 Hz | 720 Hz | 3 kHz | 10 kHz |
|---|---|---|---|---|---|
| 0 % | 7.6 | 7.8 | 7.8 | 7.7 | 6.7 |
| 25 % | 13.4 | 13.6 | 13.7 | 13.6 | 12.6 |
| 50 % | 19.8 | 20.8 | 20.9 | 20.8 | 19.8 |
| 75 % | 24.5 | 29.0 | 29.9 | 29.8 | 28.3 |
| 100 % | 25.8 | 35.4 | 42.6 | 44.2 | 36.6 |

At 100 % the 741 is at the end of its bandwidth: 1 MHz divided by a gain of 214 leaves 4.7 kHz. That is why the top is soft in spite of the hard diodes.

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Output | 50 kΩ audio | 72 % | divider behind the diodes | schematic |
| Distortion | 500 kΩ reverse audio | 50 % | 4.7 kΩ + 500 kΩ × `audioTaper (1 - knob)` | schematic |

The defaults are ours. Output 72 % is as loud as the guitar alone, measured with our test guitar.

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/demais/DemaisCircuit.h` | The circuit, part by part |
| `pedals/demais/Demais.cpp` | Knobs, defaults, layout |
| `render/pedals/demais.json` | The looks, measured on the photos |

- One section for the whole circuit, solved at once.
- 8× oversampling at 44.1 and 48 kHz. Knobs glide over 30 ms.

| Constant | Value | Origin |
|---|---|---|
| Bandwidth of the LM741 | 1 MHz | ours, between the least and the typical one of its data sheet, 0.44 and 1.5 MHz [4] |
| Its speed | 0.5 V/µs, both ways | data sheet, typical [4] |
| Its gain without feedback | 200 000 | data sheet, typical [4] |
| Its output | up to about 1 V from ground and supply | data sheet, typical at ±15 V and 10 kΩ [4] |
| Its output resistance | 75 Ω | ours, the usual number for a 741 |
| Diodes | the shared germanium model, 0.23 V at 0.1 mA | see the index. We found no curve of an old 1N270 at such small currents |

Left out: the load of the next pedal, supply sag, noise, and what the input does to the highs of a guitar when it is switched on.

### Differences in the looks

- Another maker in the frame, and "demais +" instead of "distortion +", in similar letters.
- The knobs are the ones of our [Ciclone](ciclone.md). Those on the photos have a white dot at the edge of the skirt, ours a line on the top only.
- The camera looks from above, and no shadow of a flash is seen.

## 6. Checks

`tests/RigPedalTests.cpp`, groups "Demais", "Demais circuit" and "Demais cost". References from `tests/spice/demais.py`. All inputs are plucked notes.

| Case | Note, peak voltage | Output / Distortion | Output peak | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| guitar | 196 Hz, 0.25 V | 80 / 50 | 0.132 V | -66.4 dB | -62 |
| full | 82.4 Hz, 0.5 V | 100 / 100 | 0.283 V | -63.2 dB | -59 |
| boost | 329.6 Hz, 0.15 V | 100 / 0 | 0.193 V | -68.3 dB | -64 |
| quiet | 110 Hz, 3 mV | 60 / 80 | 0.027 V | -74.9 dB | -70 |
| bass | 41.2 Hz, 0.4 V | 70 / 40 | 0.092 V | -66.2 dB | -62 |

| Check | Limit | Measured |
|---|---|---|
| Aliasing at full gain, -12 dBFS tone at 440 / 1318.5 / 2637 Hz | -88 / -72 / -61 dB | -93 to -103 / -75 to -81 / -65 to -69 dB |
| Mids over lows at Distortion 100 %: 720 Hz over 82 Hz | 15 to 20 dB | inside |
| Processing cost, stereo 48 kHz | 9 % of a core | 3.3 % |

## 7. Caveats and open questions

- **Never compared with a real Distortion+.**
- **The Distortion pot.** Many drawings on the internet show 1 MΩ. The trace found 500 kΩ in both old units it looked at [2]. With 1 MΩ only the lowest quarter would have less gain.
- **The diodes** differ a lot from one to the next, and with the temperature. They set the loudness, and how early it clips.
- **Your guitar:** the real input takes some highs from a guitar with a long cable. Ours does not.

## 8. Sources

1. [Aion FX, Aphelion Vintage Distortion](https://aionfx.com/app/files/docs/aphelion_documentation.pdf): drawing, all part values, notes on the versions.
2. [Aion FX, Aphelion, older document](https://aionfx.com/app/files/docs/aphelion_legacy_documentation.pdf): table of versions, and the pots of two old units.
3. [Hendrix Guitars, MXR Distortion + of 1979](https://www.hendrixguitars.com/Ef17.htm): the photos for the artwork, and the box and manual.
4. [Texas Instruments, LM741](https://www.ti.com/lit/ds/symlink/lm741.pdf): data sheet.
