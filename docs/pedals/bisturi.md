# Bisturi

<img src="images/bisturi.webp" alt="Bisturi" height="360">

Parametric equalizer and preamp after the Furman PQ-3. Origins are explained in the [index](../README.md).

## How to use it

Three bands. For each you choose where, how wide, and how much. So it can take out one ringing tone, or bend the whole sound.

- **Place:** in front of the amp it changes what gets distorted, and Input Level pushes the amp as well. That is how metal players used it. Behind the amp it changes the finished sound.
- **Find a tone:** turn Bandwidth left and Equalization up, then sweep Frequency until the tone jumps out. Then turn Equalization down.
- **Equalization** is flat in the middle. Right goes up to +20 dB, left down to nothing at all.
- **Bandwidth:** most of the change is in the first fifth of the way, like on the original. At the left a third of an octave, at 1 one and a half, at 5 nearly four.
- **Input Level:** 2.6 is as loud as switched off. At 10 it adds 26 dB. When the lamp Overload lights up, turn it down, or enjoy it.

| To get | Input Level | Bass | Midrange | Treble |
|---|---|---|---|---|
| Groove metal, in front of the amp [6] | 6 | 40 Hz, broad, -15 dB | 900 Hz, 3.5, +3 dB | 10 kHz, 5, +6 dB |
| Solo boost, in front of the amp | 4 | 100 Hz, 2, -6 dB | 900 Hz, 1, +6 dB | 4 kHz, 1, +3 dB |
| Less boom of the cabinet, behind the amp | 2.6 | 130 Hz, 0.5, -6 dB | flat | flat |
| Deeper V, behind the amp | 2.6 | 90 Hz, 2, +4 dB | 700 Hz, 1, -6 dB | 5 kHz, 3, +4 dB |

Factory presets: Lord of Marionettes, Lord of Marionettes Solo.

## 1. Exact model

| | |
|---|---|
| Maker and model | Furman Sound, PQ-3 parametric equalizer and preamp, a unit for the rack. Built from 1976 on, again from 1998 on [5] |
| Circuit we follow | Furman's drawing PQ-401 of 30 June 1982, for units from serial number A 3496 on [1]. The PQ-6 is two of them |
| Values | The drawing has none. They are from two traces of an older unit [2, 3]. The colour codes on photos of a board [1] agree with those in the bands |
| Input | Low Level, for a guitar |
| Output | High Level |
| Looks | Drawn after a photo of a black unit with dark red knobs [4]. The first ones, and those of 1998, are dark green |

It stands on the board for a second reason: records of the eighties used parametric equalizers whose circuits are not public, like the Aphex EQF-2. Bisturi takes their place in our [classic presets](../classic-presets.md).

## 2. Published specs

From the owner's manual, as quoted by an owner [7].

| Item | Value | Bisturi |
|---|---|---|
| Bass | 25 to 500 Hz | 32 to 547 Hz |
| Midrange | 150 to 2500 Hz on the panel | 147 to 2524 Hz |
| Treble | 600 to 10000 Hz | 691 to 11840 Hz |
| Equalization | +20 dB to nothing | +21.6 dB to nothing |
| Bandwidth | less than 1/10 octave for a cut, over 4 octaves for a boost | 0.4 to 4.4 octaves, see below |
| Q | 0.2 to 3.8 | 0.22 to 3.9 |
| Gain with all bands flat | 26 dB | 26.7 dB |
| Distortion | 0.025 % | below that until the first amplifier nears its limit |

The width of a cut looks smaller when one measures where it is deep. Ours gives the width of the filter itself, which is the same for both.

## 3. Circuit

Signal path: first amplifier, Input Level, second amplifier, bass, midrange, treble together with the output amplifier. The numbers of the parts are those of the bass band. In the other two they begin with 2 and 3.

### Parts (numbers from the drawing, values from the traces)

| Part | Value | Function | In our model |
|---|---|---|---|
| R101, R102 | 2.2 kΩ, 100 kΩ | Input | yes |
| A101a, R104, R103 | 2.2 kΩ, 220 Ω | First amplifier, × 11 | yes |
| D101, D102 | silicon | Protect its input, do nothing else | no |
| R111 | 10 kΩ audio | Input Level | yes |
| A102b, R112, R113 | 11 kΩ, 22 kΩ | Second amplifier, × 2 | yes |
| A103a, R116, R117, R118, R122 | 11 kΩ each | Adds up what goes into the filter | yes |
| R123, R124 | 220 Ω, 100 kΩ audio | Bandwidth | yes, with 100 Ω left at the end of the pot |
| A103b, A104b, R119, R121 | 6.2 kΩ each | Two integrators, the heart of the filter | yes |
| R120 | two of 100 kΩ, reverse audio | Frequency | yes |
| C119, C121 | 10 nF, 220 nF | Bass | yes |
| C219, C221 | 2.2 nF, 47 nF | Midrange | yes |
| C319, C321 | 470 pF, 10 nF | Treble | yes |
| A104a, R125, R126 | 2.2 kΩ, 20 kΩ | Takes more or less of the band | yes |
| R129 | 10 kΩ audio | Equalization | yes |
| R127, R128 | trimmers | Set "nothing left" and "flat" exactly | yes, set exactly |
| A107a, R131, R130, R132 | 11 kΩ, 9.1 kΩ, 11 kΩ | Adds the band to the guitar | yes |
| A110a, R331, R330, C330, R332 | 11 kΩ, 9.1 kΩ, 33 µF, 11 kΩ | The same for the last band, and the output amplifier | yes |
| C334, R335, R336 | 47 µF, 6.2 kΩ together | Output | yes |
| A101b, D104 to D233 | | Overload: watches the first two amplifiers and those behind bass and midrange | the same places |
| C104, C112, C115, C123, C125, C126, C332 | not known | Coupling, and against radio | no |

### What the stages compute to (derived)

| | |
|---|---|
| Middle of a band | 1 / (2π × (6.2 kΩ + pot) × √(C119 × C121)) |
| What the filter gives there | exactly the guitar, turned around, whatever Bandwidth says |
| Width | Q = √(C119 / C121) / share, where share is what R123 and R124 leave of the band at A103a |
| Change in the middle of the band | 12 × the share of R129 that is in the way: nothing at 0, flat at 0.083, +21.6 dB at 1 |
| First amplifier | × 10.8 with the input resistors, 20.6 dB |
| Input Level as loud as switched off | 26.5 % |

That the change does not depend on the width, and "nothing left" is really nothing, is what this circuit was built for.

## 4. Controls

| Control | Original | Mapping | Origin |
|---|---|---|---|
| Input Level | 10 kΩ audio, 0 to 10 | audio taper, 15 % at half | drawing. The taper is the usual one |
| Frequency | two of 100 kΩ, reverse audio | the numbers on the panel: we measured their angles on the photo and calculated the pot from them | panel, within 9 % |
| Bandwidth | 100 kΩ audio, crescent from narrow to broad | audio taper, shown in octaves | drawing. The taper is the usual one |
| Equalization | 10 kΩ audio, -∞ to +20 | the decibels on the panel. Between -15 and nothing evenly | panel, within 0.15 dB |
| EQ In/Out | past the bands, both amplifiers stay | On: past everything | ours |

One of the traces has 10 kΩ for Frequency. Then each band would only span 1.4 octaves. The panel, the text on the redrawn schematic and an owner who measured 98 to 138 kΩ all say 100 kΩ.

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/bisturi/BisturiCircuit.h` | The circuit, part by part, with the numbers of the panel |
| `pedals/bisturi/Bisturi.cpp` | Knobs, defaults, layout |
| `core/dsp/Limit.h` | Amplifiers at the end of their supply |
| `core/CircuitStage.h`, `core/dsp/Netlist.h`, `core/dsp/Section.h` | Oversampling and the equations of the circuit |
| `render/pedals/bisturi.json` | The looks, measured on the photo |

- Runs at about 384 kHz: 8× at 44.1 and 48 kHz, 4× at 88 and 96 kHz, 2× at 192 kHz. The filters need less, but up to eight amplifiers in a row can clip.
- **Five networks:** one filter for each band, the output amplifier, and its coupling. Op amps count as perfect until they reach their supply.
- **Limits:** every amplifier that can reach ± 13.5 V bends there, those that boost a band as well.
- **Overload:** glows from 3 dB below that limit on. It sees the same amplifiers as the original, so a treble band that clips stays dark.

Left out: bandwidth and hiss of the op amps, the balanced input and output, the Low Level output.

### Differences in the looks

- Other name, in similar letters.
- The original is a strip for a rack, 48 cm wide, with everything in one row. Ours has the three bands below each other.
- The button EQ is our foot switch, so it is larger than on the original. Both lamps and the button stand below Input Level.
- The box is as high as all our pedals.

## 6. Checks

`tests/CircuitPedalTests.cpp`, groups "Bisturi", "Bisturi circuit" and "Bisturi cost".

**Against what Furman printed:**

| Point | Printed | Test accepts |
|---|---|---|
| 13 numbers around the three Frequency knobs | 50 Hz to 8 kHz | 9 % |
| Both ends of Frequency | | 5 % less to 30 % more |
| Equalization at 7 places of each band, narrow and broad | -15 to +18 dB, the end 21.6 | 0.15 dB |
| Equalization at the left | nothing left | below -45 dB |
| Everything flat, 30 Hz to 16 kHz | | ± 0.15 dB |
| Input Level at 10 | 26 dB | 0.8 dB |
| Third harmonic below the limit | 0.025 %, -72 dB | below -72 dB |

**Against ngspice** (`tests/spice/bisturi.py`): the whole circuit part by part. Plucked notes:

| Case | Note, peak voltage | Input Level | Bands | Difference to SPICE | Test limit | What op amps with 3 MHz change |
|---|---|---|---|---|---|---|
| guitar | 110 Hz, 0.25 V | 30 % | -15, +3, +6 dB | -98.4 dB | -70 | -50.0 dB |
| narrow | 329.6 Hz, 0.1 V | 26.5 % | +12 dB, nothing, +18 dB, all at the narrowest | -66.5 dB | -50 | -36.9 dB |
| broad | 196 Hz, 0.1 V | 40 % | -12, +21.6, -9 dB, all at the broadest | -78.3 dB | -60 | -45.9 dB |
| loud | 110 Hz, 1 V | 80 % | +6, +12, -6 dB | -103.7 dB | -50 | -51.8 dB |

**Measured in the plugin:**

| | Result |
|---|---|
| Aliasing with everything at the right end, -12 dBFS at 440 / 1318.5 / 2637 Hz | -71 to -73 / -60 to -62 / -42 to -45 dB |
| Cost, stereo 48 kHz | 3.3 % of a core |

Also checked: silence, rest, clicks, left and right apart, broken input, block sizes, four sample rates.

## 7. Caveats and open questions

- **Not compared with a real one.** Everything is from drawings, photos and published figures.
- **Two generations in one.** The drawing is of 1982, the values are from an older unit. The bands are the same in both. The older output has two transistors, ours is the op amp of the drawing.
- **Which op amps.** The traces say RC4558, a photo shows LF353. They only differ where we count them as perfect.
- **How they clip** is ours. Both clip hard, so it should be close.
- **The size of the Bandwidth pot.** The number on the redrawn schematic is hard to read. Only about 100 kΩ gives the published Q of 0.2.
- **Coupling capacitors** are not in the traces. They only count far below the lowest note.

## 8. Sources

1. [Music Electronics Forum, Furman Parametric EQ distorted](https://music-electronics-forum.com/forum/amplification/guitar-amps/maintenance-troubleshooting-repair/44872-furman-parametric-eq-distorted): Furman's drawing PQ-401, photos of a board, measurements of a Frequency pot.
2. [MARKTHERENCE, LiveSPICE circuits](https://github.com/MARKTHERENCE/LiveSPICE-MK-Circuits), folder pedals_fx/Furman PQ-3: a trace with all values. Its Frequency pots are too small by ten.
3. [Redrawn schematic](https://www.pinterest.com/pin/746612444494122743/): the same values, with the kinds of the pots.
4. [Tone3000, Furman PQ-3](https://www.tone3000.com/tones/furman-pq3-parametric-equalizer-54687): photo of the front, for the artwork and the scales.
5. [Furman history](http://furmanhistory.com/), and [Gear Vault, Furman PQ-3](http://gear-vault.com/dimebag-furman-pq-3-pantera-tone/): years, versions, players.
6. The same page as 4: settings of its owner for the tone of a metal band of the nineties.
7. [KVR forum](https://www.kvraudio.com/forum/viewtopic.php?t=491032): specs from the owner's manual.
