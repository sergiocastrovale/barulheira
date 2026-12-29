# Dado 250

<img src="images/dado.webp" alt="Dado 250" height="360">

Overdrive after the DOD Overdrive Preamp 250, the grey one. Origins are explained in the [index](../README.md).

## How to use it

One op amp and two silicon diodes, no tone control. It is the circuit of [Demais](demais.md) with diodes that clip later, so it is more than twice as loud and stays open for longer. Its place is in front of a tube amp that already breaks up.

- **Place:** in front of the amp, after wah and compressor.
- **Gain:** the first half goes from a boost to a light overdrive. The last quarter has most of the gain and loses the bass.
- **Level:** the diodes hold the signal at about 0.55 V. Level at 100 % is far louder than the guitar, which is how most players use it.
- **To push an amp:** Level 100 %, Gain below 30 %.
- **Off** is off: nothing stays in the way.

| To get | Level | Gain |
|---|---|---|
| As loud as the guitar alone | 62 % | 50 % |
| A push for a tube amp | 100 % | 20 % |
| Tight lead sound into a loud Marshall | 85 % | 80 % |

## 1. Exact model

| | |
|---|---|
| Maker and model | DOD Electronics, Overdrive Preamp 250 |
| Version | Grey, 1979, with an LM741 and two 1N4148 |
| Circuit we follow | Trace by Aion FX, "Aphelion" of 2024 [1], with the parts it gives for the grey 250 of 1979 |
| Second source | The older version of that document [2], whose table compares six kinds of 250 and two of the Distortion+ part by part |
| Looks | Drawn after a photo of a grey one with the yellow frame [3] |

DOD made many versions. The first ones had germanium diodes, later ones other op amps. This is only the one above.

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Controls | Gain, Level | the pedal itself |
| Supply | 9 V, battery or adapter | the pedal itself |

We know of no other numbers by the maker for the old one.

## 3. Circuit

Signal path: input capacitor, 741 with the Gain pot in the leg of its feedback, 10 kΩ, two diodes to ground, Level.

### Parts (numbers as in the trace, all values: schematic)

| Part | Value | Function | In our model |
|---|---|---|---|
| C2, R1, R2 | 10 nF, 10 kΩ, 470 kΩ | Input, bass cut at 33 Hz | yes |
| IC1 | LM741 | Amplifier | yes, with its speed and its limits |
| R3 | 1 MΩ | Feedback | yes |
| C3, R4, GAIN | 47 nF, 4.7 kΩ, 500 kΩ reverse audio | Leg of the feedback: gain, and a bass cut that rises with it | yes |
| C5, R5 | 4.7 µF, 10 kΩ | Into the diodes | yes |
| C6 | 1 nF | Treble cut, 16 kHz | yes |
| D1, D2 | 1N4148, silicon | Clip | yes |
| VOLUME | 100 kΩ audio | Output | yes |
| R7, R8, C8 | 22 kΩ twice, 10 µF | Half of the supply | as a fixed 4.5 V |
| R6 | 100 Ω | In the supply | no: the current of the 741 through it is less than 0.3 V |

The treble capacitor at the input and the one in the feedback, which other versions have, are not in this one [2].

### What it computes to (derived)

Gain for very quiet notes with Level at 100 %, in dB:

| Gain | 82 Hz | 250 Hz | 720 Hz | 3 kHz | 10 kHz |
|---|---|---|---|---|---|
| 0 % | 7.8 | 8.4 | 8.5 | 8.3 | 7.2 |
| 25 % | 13.5 | 14.3 | 14.3 | 14.2 | 13.1 |
| 50 % | 19.9 | 21.4 | 21.6 | 21.5 | 20.3 |
| 75 % | 24.7 | 29.6 | 30.5 | 30.5 | 28.8 |
| 100 % | 26.0 | 36.0 | 43.2 | 44.8 | 37.0 |

At 100 % the 741 is at the end of its bandwidth: 1 MHz divided by a gain of 214 leaves 4.7 kHz.

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Level | 100 kΩ audio | 62 % | divider behind the diodes | schematic |
| Gain | 500 kΩ reverse audio | 50 % | 4.7 kΩ + 500 kΩ × `audioTaper (1 - knob)` | schematic |

The defaults are ours. Level 62 % is as loud as the guitar alone, measured with plucked notes.

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/dado/DadoCircuit.h` | The parts that differ from Demais |
| `pedals/demais/DemaisCircuit.h` | The circuit that both share |
| `pedals/dado/Dado.cpp` | Knobs, defaults, layout |
| `render/pedals/dado.json` | The looks, measured on the photo |

- One section for the whole circuit, solved at once.
- 8× oversampling at 44.1 and 48 kHz. Knobs glide over 30 ms.
- The LM741 is the one of [Demais](demais.md), with its bandwidth of 1 MHz, its speed of 0.5 V/µs and its limits.

| Constant | Value | Origin |
|---|---|---|
| Diodes | the shared model of a 1N4148 | see the index |

Left out: the load of the next pedal, supply sag, noise.

### Differences in the looks

- The light sits higher, between the knobs, with the name in the middle below it. On the real one the name is beside it.
- Another name in the place of the logo, in other letters.
- "PWR." and the socket for the adapter are left out.
- The camera looks from above.

## 6. Checks

`tests/RigPedalTests.cpp`, groups "Dado", "Dado circuit" and "Dado cost". References from `tests/spice/dado.py`. All inputs are plucked notes.

| Case | Note, peak voltage | Level / Gain | Output peak | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| guitar | 196 Hz, 0.25 V | 80 / 50 | 0.256 V | -66.6 dB | -62 |
| full | 82.4 Hz, 0.5 V | 100 / 100 | 0.532 V | -60.7 dB | -57 |
| boost | 329.6 Hz, 0.15 V | 100 / 0 | 0.410 V | -72.5 dB | -68 |
| quiet | 110 Hz, 3 mV | 60 / 80 | 0.042 V | -84.5 dB | -80 |
| bass | 41.2 Hz, 0.4 V | 70 / 40 | 0.176 V | -64.5 dB | -60 |

| Check | Limit | Measured |
|---|---|---|
| Aliasing at full gain, -12 dBFS tone at 440 / 1318.5 / 2637 Hz | -85 / -70 / -60 dB | -92 to -99 / -74 to -77 / -65 to -69 dB |
| Louder than Demais when both clip | 4 to 9 dB | inside |
| Mids over lows at Gain 100 %: 720 Hz over 82 Hz | 15 to 20 dB | inside |
| Processing cost, stereo 48 kHz | 9 % of a core | 3.0 % |

## 7. Caveats and open questions

- **Never compared with a real 250.**
- **One maker of drawings.** Both documents are by Aion FX. The second one names the units it looked into, and other drawings of the 250 show the same circuit with parts of other years.
- **The 741** has typical values. Real ones differ by a factor of two in speed, which changes the top at high gain.

## 8. Sources

1. [Aion FX, Aphelion Vintage Distortion](https://aionfx.com/app/files/docs/aphelion_documentation.pdf): drawing, all part values, notes on the versions.
2. [Aion FX, Aphelion, older document](https://aionfx.com/app/files/docs/aphelion_legacy_documentation.pdf): table of versions.
3. [Found Sound, DOD 250 Overdrive Preamp](https://foundsound.com.au/products/32952): the photo for the artwork.
