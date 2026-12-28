# Dezena

<img src="images/dezena.webp" alt="Dezena" height="360">

Equalizer with ten bands after the MXR Ten Band EQ. Origins are explained in the [index](../README.md).

## How to use it

Use it to change the tone where the knobs of an amp or a distortion do not reach, or as a boost.

- **Place:** before a distortion it changes what gets distorted. After it, or behind the amp, it changes the finished tone. Both are useful, and you can drag it to either side.
- **Sliders:** 0 in the middle, up is more, down is less. A band also moves its neighbours: two of them next to each other add up.
- **Gain** comes before the sliders and **Volume** after them. With many sliders up, turn Volume down instead of Gain up.
- **Start with less:** taking away what is too much usually sounds more natural than adding the rest.

| To get | 31 | 62 | 125 | 250 | 500 | 1K | 2K | 4K | 8K | 16K | Volume | Gain |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Solo boost, before the amp | -12 | -6 | 0 | 0 | 3 | 5 | 4 | 0 | -3 | -6 | 3 | 3 |
| Tight metal rhythm, before the amp | -12 | -12 | -6 | -2 | 0 | 3 | 4 | 2 | 0 | -6 | 0 | 0 |
| Scooped rhythm, behind the amp | 0 | 3 | 3 | 0 | -5 | -6 | -3 | 2 | 3 | 0 | 2 | 0 |
| Less boom, more voice, behind the amp | -6 | -3 | -2 | -4 | 0 | 0 | 2 | 2 | 0 | 0 | 0 | 0 |
| Bass that cuts through | 0 | 2 | 3 | -4 | -2 | 3 | 4 | 2 | -3 | -6 | 0 | 0 |

The factory preset Lunatic Express has it between a distortion and the amp: -2, 0, 3, 7, 10, 6, 3, -2, 0, 3 dB, a hill in the mids.

## 1. Exact model

| | |
|---|---|
| Maker and model | MXR (Dunlop), Ten Band EQ M108S, with the circuit of the older M-108 |
| Circuit we follow | M-108 of 1977, mains powered, circuit board 108-3001-103. It has no Volume and no Gain |
| Controls, layout and levels | today's M108S (Dunlop), which has Volume and Gain and runs from 18 V |
| Source of the circuit | trace by George Giblet, revision 1.0 of 2021 [1] |
| Why the mix | No drawing of the M108S is public. Both have the same ten bands and the same range, and players know the controls of the M108S |
| Looks | Drawn after the maker's own photos of the M108S in silver [5, 6] |

## 2. Published specs

All from the manual of the M108S [2].

| Item | Value | Dezena |
|---|---|---|
| Bands | 31.25, 62.5, 125, 250, 500, 1K, 2K, 4K, 8K, 16K | the same |
| Range of a band | ±12 dB, and a ±12 dB shelf at 16 kHz | the same, 16 kHz reaches ±10.8 dB there and ±11.7 dB at 20 kHz |
| Volume, Gain | ±12 dB | the same |
| Frequency response | ±1 dB from 20 Hz to 20 kHz | -0.9 to +0.1 dB |
| Largest level | +14 dBV at 1 kHz, all sliders at 0 | the same |
| Input, output impedance | 470 kΩ, 5 kΩ | not modelled. The trace has 1 MΩ and 470 Ω |
| Noise | -101.4 dBV | none |
| Bypass | true bypass | yes |

## 3. Circuit

Signal path: coupling, treble lift, one op amp with all ten bands around it, treble drop, output buffer.

All sliders sit side by side between the two inputs of one op amp. The wiper of each leads through a resonant circuit to ground. Moved up, it takes away feedback at this frequency, so there is more of it. Moved down, it takes away signal in front of the op amp. The coils are op amps with a capacitor that behave like one.

### Parts (schematic, "?" as in the trace)

| Part | Value | Function | In our model |
|---|---|---|---|
| C2, R1 | 47 nF, 1 MΩ | Input coupling, 3.4 Hz | yes |
| R2 | 470 Ω ? | Before the first op amp | no, no current flows there |
| U6A, R4, R3, C3 | 4.7 kΩ, 470 Ω ?, 10 nF | Lifts the treble from 3.1 kHz | yes |
| R5, R6 | 2.4 kΩ | Around the op amp of the bands | yes |
| U5A | RC4558 | Op amp of the bands | yes |
| RV1 to RV10 | 50 kΩ linear | Sliders | yes |
| R7, C5 | 4.7 kΩ, 10 nF | Drops the treble from 3.4 kHz, so hiss gets less | yes |
| U4A, R8, C6, R9 | 470 Ω ?, 10 µF, 10 kΩ | Output buffer | yes |
| C1, C4, C26, C27 | not readable | Supply and radio filters | no |

| Band | In series | Capacitor of the coil | Resistor of the coil | Coil (derived) | Resonance (derived) | Largest change (derived) |
|---|---|---|---|---|---|---|
| 31.25 Hz | 4.7 µF | 100 nF | 100 kΩ | 4.70 H | 33.9 Hz | 13.6 dB |
| 62.5 Hz | 2.2 µF | 47 nF | 120 kΩ | 2.65 H | 65.9 Hz | 13.2 dB |
| 125 Hz | 1 µF | 33 nF | 100 kΩ | 1.55 H | 128 Hz | 12.8 dB |
| 250 Hz | 680 nF | 15 nF | 91 kΩ | 0.64 H | 241 Hz | 12.5 dB |
| 500 Hz | 330 nF | 10 nF | 68 kΩ | 0.32 H | 490 Hz | 12.3 dB |
| 1 kHz | 150 nF | 6.8 nF | 51 kΩ | 163 mH | 1018 Hz | 12.1 dB |
| 2 kHz | 68 nF | 4.7 nF | 43 kΩ | 95 mH | 1980 Hz | 12.1 dB |
| 4 kHz | 33 nF | 3.3 nF | 33 kΩ | 51 mH | 3873 Hz | 12.2 dB |
| 8 kHz | 22 nF | 1.5 nF | 27 kΩ | 19 mH | 7777 Hz | 12.7 dB |
| 16 kHz | 22 nF | none | none | a resistor of 470 Ω instead | none, a shelf | 11.7 dB at 20 kHz |

Every coil has 470 Ω in series, which sets how wide the band is.

The trace was checked by this calculation: nine resonances land within 9 % of the printed numbers, and the largest change is the ±12 dB of the manual. A misread value would stand out.

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Volume | not known | 0 dB | ideal gain, -12 to +12 dB, before the output buffer | manual for the range, ours for the place |
| 31 Hz to 16 kHz | 50 kΩ linear | 0 dB | decibels, even along the way | see below |
| Gain | not known | 0 dB | ideal gain, -12 to +12 dB, before the first op amp | manual: "before the EQ circuitry" [3] |

**Where we differ from the drawing.** With linear sliders in this circuit nearly everything happens at the ends of the way:

| Change at 1 kHz | 1 dB | 3 dB | 6 dB | 9 dB | 12 dB |
|---|---|---|---|---|---|
| Place of a linear slider (50 % is the middle) | 82.5 % | 94.4 % | 98.1 % | 99.4 % | 99.98 % |

The M108S has marks at +12, +6, 0, -6 and -12 with even distances, so ours follow the marks. For every decibel the code looks up where the slider of the circuit has to stand. The circuit behind it stays as drawn, also the way bands change each other:

| Sliders | Result |
|---|---|
| 1 kHz at +12, others at 0 | +12 dB at 1 kHz |
| 500 Hz and 1 kHz at +12 | +13.0 dB at 500 Hz, +13.1 dB at 1 kHz, +9.4 dB between them |
| All at +12 | +15.7 to +17.0 dB from 31 Hz to 8 kHz |

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/dezena/DezenaCircuit.h` | The circuit, part by part, with its own solver |
| `pedals/dezena/Dezena.cpp` | Sliders, defaults, layout |
| `render/pedals/dezena.json` | The looks, measured on the photos |

- The shared solver would need a matrix with 30 unknowns. Here everything between two samples is known except the voltage at the op amp of the bands, so one division solves all ten at once.
- Op amps are ideal up to a hard limit of ±7.45 V. That is the published +14 dBV, times the 5 % that the first op amp adds at 1 kHz. The op amps of the coils have the same limit, so a strong low note with 31 Hz up distorts as it would in the pedal.
- 4× oversampling at 44.1 and 48 kHz. Sliders glide over 30 ms.

Left out: bandwidth and slew rate of the RC4558, noise, supply, the load of the next pedal.

### Differences in the looks

- Other names, in similar letters.
- The sliders are the ivory ones of our [Micróbio](microbio.md). On the original they are black, with a blue light in each that shows whether the pedal is on. Here the row at the bottom of the window shows it.
- The box is as high as all our pedals, and the camera leans 12 degrees towards the player.

## 6. Checks

`tests/CircuitPedalTests.cpp`, groups "Dezena", "Dezena circuit" and "Dezena cost", and "Editor" for the sliders. References from `tests/spice/dezena.py`. All inputs are plucked notes. Settings are in dB, the bands from 31 Hz to 16 kHz.

| Case | Note, peak voltage | Bands | Gain / Volume | Output peak | Difference to SPICE | Test limit | What finer device models change |
|---|---|---|---|---|---|---|---|
| flat | 196 Hz, 0.25 V | all 0 | 0 / 0 | 0.346 V | -100.0 dB | -90 | -66.8 dB |
| scoop | 82.4 Hz, 0.3 V | 2, 6, 5, -3, -9, -10, -4, 5, 6, 3 | 0 / 3 | 0.961 V | -94.8 dB | -85 | -71.9 dB |
| solo | 329.6 Hz, 0.2 V | -12, -8, -3, 0, 3, 7, 6, 2, -4, -8 | 6 / 4 | 2.655 V | -80.4 dB | -74 | -47.5 dB |
| wild | 110 Hz, 0.15 V | 12, -12 and so on | 0 / 0 | 0.326 V | -86.2 dB | -78 | -60.5 dB |
| coils | 41.2 Hz, 1 V | 31 Hz at 12, others 0 | 12 / -12 | 1.839 V | -71.2 dB | -66 | -31.9 dB |
| full | 82.4 Hz, 0.6 V | all 12 | 12 / 12 | 7.381 V | -72.8 dB | -66 | -39.8 dB |

"Coils" and "full" clip. ngspice needs a softer op amp for them, which explains the smaller agreement. The finer models have the 3 MHz and 1.7 V/µs of an RC4558. They matter when the pedal clips, and slightly at strong treble.

| Check | Limit | Measured |
|---|---|---|
| Every band at -12, -6, 3 and 12 dB, at its own resonance | 0.25 dB, 16 kHz 1.6 dB at full way | passes |
| All sliders at 0, 30 Hz to 16 kHz | -1.0 to +0.6 dB | passes |
| Third harmonic just below and above +14 dBV | below -90 dB, above -60 dB | passes |
| Aliasing with everything at 12 dB, -12 dBFS tone at 440 / 1318.5 / 2637 Hz | -70 / -55 / -45 dB | -80 to -82 / -68 to -70 / -60 to -62 dB |
| Processing cost, stereo 48 kHz | 8 % of a core | about 3 % |

## 7. Caveats and open questions

- **Never compared with a real unit.**
- **Two generations in one.** The bands are those of 1977. Whether the M108S has the same parts is not known. Its published range fits.
- **Three resistors are uncertain** in the trace: R2, R3 and R8. R2 does nothing, R8 changes the level by 0.4 dB, and R3 only the treble above 10 kHz by a fraction of a decibel.
- **Where the limit is.** We only know the largest level at 1 kHz with flat sliders. How the M108S sounds beyond it is a guess.
- **Even marks** instead of the linear sliders of the drawing, see above.

## 8. Sources

1. [Changing up op-amps, gr33nonline](https://gr33nonline.wordpress.com/2018/07/23/changing-up-op-amps/): shows the drawing "MXR M108 Ten Band Graphic Equalizer" by George Giblet, revision 1.0, 8 October 2021. All part values.
2. [Dunlop, M108S Ten Band EQ, manual](https://www.jimdunlop.com/content/manuals/M108S.pdf): controls, marks, specs.
3. Dunlop, manual of the M108: place and range of Gain, seen in a search result.
4. [freestompboxes.org, MXR Ten Band EQ](https://www.freestompboxes.org/viewtopic.php?t=18445): 470 Ω sets width and strength of a band, seen in a search result.
5. [Dunlop, MXR Ten Band EQ](https://www.jimdunlop.com/mxr-ten-band-eq/): photos from above and from the sides, for the artwork.
6. [Vintage King, MXR M108S](https://vintageking.com/products/mxr-m108s-ten-band-eq-pedal): the same photo from above, without the empty border.
