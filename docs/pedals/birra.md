# Birra

<img src="images/birra.webp" alt="Birra" height="360">

Wah after the Vox V846, and after the Cry Baby. Origins are explained in the [index](../README.md).

## How to use it

A peak that a treadle moves through the mids, between 430 Hz and 2.2 kHz. The name is Portuguese for a tantrum.

- **Move it:** drag the treadle up to bring the toe down. With an expression pedal: right-click the treadle, choose "Assign MIDI", and rock your pedal. See [foot switches](../live.md#foot-switches-and-expression-pedals).
- **Switch it off:** click the metal in front of the toe. That is where the switch is on the real one.
- **Leave it:** somewhere in the middle it is a filter that makes solos nasal, the "cocked wah".
- **Place:** in front of the distortion, as nearly everybody did. Between a guitar and a fuzz it changes how both behave.

Two choices are in the menu of the pedal, which a right click opens. The real pedal does not have them on its front either.

| Choice | Options | What it does |
|---|---|---|
| **Circuit** | 1967 (default) | The Vox V846. Loads the guitar and takes some highs |
| | 1991, with buffer | The Cry Baby GCB-95 as sold until today. Sharper peak, the guitar keeps its highs. Its treadle does most in the middle of its travel |
| **Plugged into it** | Guitar (default) | The recorded guitar with a Stratocaster pickup behind it |
| | Guitar, volume at 8 or at 6 | The same with its volume knob turned down |
| | Another pedal | Nothing is lost at the input |

| To get | Pedal | Circuit | Factory preset |
|---|---|---|---|
| A nasal lead in 1985 | 40%, left there | 1967 | Music Television |
| Funk in 1971 | rock it with the sixteenths | 1967 | Private Detective |

## 1. Exact model

| | |
|---|---|
| Maker and model | Vox V846, built for Thomas Organ. Second circuit: Dunlop Cry Baby GCB-95 |
| Version | V846 from 1967 on. GCB-95 from the middle of 1991 on, which has the buffer |
| Circuit we follow | Thomas Organ, "Vox 846 Wah, Preliminary Schematic", April 1967 [1]. For the Cry Baby: ElectroSmash [2] |
| Second source | Fuzz Central, Clyde McCoy wah [3], and measurements on a V846 of 1968 [4] |
| Looks | Drawn after photos of a V846 [5] |

### Where the sources disagree

| Part | Sources | We use |
|---|---|---|
| Resistor across the coil | 33 kΩ [1, 2], in some old units 100 kΩ [3] | 33 kΩ |
| Coil | 500 mH [1], 510 mH measured on two old ones [4] | 510 mH in the V846, 500 mH in the Cry Baby |
| Taper of the pot | Old ones are marked "100k lin" [4]. An S shape is often told, and may come from wear [4] | Linear in the V846 |
| Transistors | Not named [1], BC109 or 2N3900A [3] | BC109 |

## 2. Published specs

Vox and Dunlop published none. Measured by others on real units, or calculated by them:

| | Theirs | Ours |
|---|---|---|
| V846, peak with the heel down | 433 Hz [4] | 430 Hz |
| V846, peak with the toe down | 2.22 kHz [4] | 2.22 kHz |
| V846, sharpness with the heel down, and with the toe down | Q about 10 and 2.5 [4] | 12 and 2.6 |
| Cry Baby, peak with the heel down | 410 Hz, 22 dB [2] | 407 Hz, 22 dB |
| Cry Baby, voltage at the collector and the emitter of Q1 | 4.9 V, 0.06 V [2] | 4.4 V, 0.08 V |
| Cry Baby, voltage at the base of Q2 | 4.3 V [2] | 4.2 V |

## 3. Circuit

The coil and C4 make a peak. Q2 sends the output back to C4, as much of it as the treadle allows. C4 then takes up to 27 times the current that it would take alone, so for the coil it is up to 27 times as large, and the peak moves down.

### Parts

Numbers as in the Vox drawing [1].

| Part | V846 | Cry Baby | Function | In our model |
|---|---|---|---|---|
| Buffer | none | MPSA13 with 10 nF, 2.2 MΩ, 1.8 MΩ, 22 pF, 1 kΩ, 10 kΩ | Keeps the rest away from the guitar | yes |
| C1 | 10 nF | 10 nF | Input | yes |
| R2 | 68 kΩ | 68 kΩ | Input. With the coil it divides the signal | yes |
| R3 | 1.5 kΩ | 1.5 kΩ | Lets a little of everything through | yes |
| L | 500 mH | 500 mH | The coil | yes, 510 mH and 500 mH |
| R12 | 33 kΩ | 33 kΩ | Makes the peak less sharp | yes |
| C2 | 4 µF | 4.7 µF | Holds the lower end of the coil still | yes |
| R1 | 100 kΩ | 82 kΩ | Voltages at rest | yes |
| R4 | 470 kΩ | 470 kΩ | Voltages at rest | yes |
| Q1 | BC109 | MPSA18 | Amplifier | yes |
| R5 | 470 Ω | 390 Ω | Sets its gain | yes |
| R6 | 22 kΩ | 22 kΩ | Its load | yes |
| C3 | 220 nF | 220 nF | Output | yes |
| R8 | 100 kΩ | 100 kΩ | The pot that the treadle turns | yes |
| C5 | 220 nF | 220 nF | From its wiper to Q2 | yes |
| R7 | 470 kΩ | 470 kΩ | Voltages at rest | yes |
| Q2 | BC109 | MPSA18 | Follower | yes |
| R9, R10 | 1 kΩ, 10 kΩ | 1 kΩ, 10 kΩ | Around it | yes |
| C4 | 10 nF | 10 nF | Back to the coil | yes |

- **The guitar is a part**, as in [Careta](careta.md#the-guitar). The V846 loads it with less than 70 kΩ.
- **The coil stays linear here.** People love the harmonics of certain coils. R. G. Keen measured them [6], but only when he drove a coil much harder than a guitar does. In this circuit Q1 clips when about 0.1 V stands across the coil. In a ferrite pot core with 500 turns that is 3 to 4 mT, a hundredth of what fills it.

### What the stages compute to (derived)

Gain for very small signals from another pedal, in dB:

| | 100 Hz | 200 Hz | 300 Hz | 400 Hz | 600 Hz | 800 Hz | 1 kHz | 1.5 kHz | 2 kHz | 3 kHz | 5 kHz | 10 kHz |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1967, 0 % | -12.0 | -5.8 | 0.3 | 12.1 | -0.9 | -7.2 | -10.5 | -15.4 | -18.2 | -21.9 | -25.9 | -30.0 |
| 1967, 25 % | -12.0 | -6.1 | -1.3 | 5.7 | 4.4 | -3.8 | -7.6 | -12.8 | -15.8 | -19.5 | -23.5 | -27.6 |
| 1967, 50 % | -12.0 | -6.5 | -2.5 | 2.0 | 15.8 | 1.5 | -3.5 | -9.4 | -12.5 | -16.4 | -20.4 | -24.5 |
| 1967, 75 % | -12.1 | -7.0 | -3.8 | -0.8 | 6.8 | 16.2 | 5.5 | -3.1 | -6.9 | -11.1 | -15.4 | -19.5 |
| 1967, 100 % | -12.2 | -7.5 | -5.0 | -3.2 | -0.4 | 2.1 | 4.4 | 10.3 | 16.5 | 12.2 | 4.5 | -0.8 |
| With buffer, 0 % | -11.3 | -4.6 | 2.2 | 21.1 | -1.8 | -7.6 | -10.8 | -15.5 | -18.3 | -21.9 | -26.0 | -30.1 |
| With buffer, 50 % | -11.4 | -6.0 | -2.4 | 1.1 | 13.1 | 8.9 | 1.7 | -5.3 | -8.7 | -12.7 | -16.9 | -21.0 |
| With buffer, 100 % | -11.6 | -6.7 | -4.2 | -2.4 | 0.5 | 3.0 | 5.3 | 11.2 | 17.7 | 13.5 | 5.6 | 0.2 |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Pedal | 100 kΩ | 60 % | 1967: linear, the whole pot. 1991: S-shaped, with 31 % of the pot left in the middle of the travel | Marked on old pots [4]. The other is ours, from the 750 Hz that ElectroSmash gives for the middle [2] and descriptions of today's pots [4] |
| Circuit | in the menu | 1967 | | ours |
| Plugged into it | in the menu | Guitar | | ours |

There is no volume. Measured with a real guitar recording, the pedal is up to 1.4 dB quieter than the guitar alone with the heel down, and up to 9 dB louder in the middle, where the peak meets the loudest partials.

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/birra/BirraCircuit.h` | Both versions, and the buffer |
| `core/dsp/WahFilter.h` | The filter, part by part, shared with [Joia](joia.md) |
| `core/dsp/GuitarSource.h` | The guitar behind the input |
| `pedals/birra/Birra.cpp` | Treadle, choices, defaults, layout |
| `ui/Controls.h`, `Treadle` and `TreadleArt` | The treadle, which is rendered in 13 positions |
| `render/pedals/birra.json`, `render/treadle.py` | The looks, measured on the photo |

The filter with its two transistors is one section, solved in one go. The buffer of the Cry Baby is a second one in front of it, with about the load of the filter behind it. 8× oversampling at 44.1 and 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| Losses of the coil | 45 Ω in the V846 | Resistance of old ones: 15 Ω and more [4], often 40 to 75 Ω [6]. This value brings the sharpness close to the measured one |
| | 15 Ω in the Cry Baby | [2] |
| BC109 | gain 420, saturation 0.05 pA | usual for group C |
| MPSA18 | gain 900, saturation 0.08 pA | data sheet: more than 500, 0.6 V at 1 mA |
| MPSA13 | two transistors with a gain of 100 each | data sheet: 5000 and more |
| What comes next | 1 MΩ | ours |

Left out: what the capacitances of the transistors do above 20 kHz, magnetic distortion of the coil, scratching of worn pots, noise. Switched off, the V846 stays connected to the guitar and takes highs from it. Ours is gone when it is off.

### Differences in the looks

- Another maker, in similar letters, and Portuguese words at the sides.
- Less wear.
- The camera leans 12 degrees towards the player. In the photo it stands close above the toe, which makes that end look wider.

## 6. Checks

`tests/ClassicPedalTests.cpp`, groups "Birra", "Birra circuit" and "Birra cost". References from `tests/spice/birra.py`. All inputs are plucked notes.

| Case | Circuit | Plugged into it | Note, peak voltage | Pedal | Output peak | Difference to SPICE | Test limit | What finer device models change |
|---|---|---|---|---|---|---|---|---|
| heel | 1967 | Guitar | 110 Hz, 0.2 V | 0 % | 0.23 V | -66.9 dB | -62 dB | -46.8 dB |
| middle | 1967 | Guitar | 196 Hz, 0.25 V | 50 % | 0.81 V | -57.4 dB | -53 dB | -37.7 dB |
| toe | 1967 | Guitar at 6 | 196 Hz, 0.25 V | 100 % | 0.050 V | -75.5 dB | -70 dB | -55.8 dB |
| quiet | 1967 | Guitar | 82.4 Hz, 2 mV | 30 % | 1.8 mV | -66.8 dB | -62 dB | -46.6 dB |
| loud | 1967 | Another pedal | 146.8 Hz, 0.8 V | 35 % | 1.57 V | -65.6 dB | -61 dB | -45.5 dB |
| buffered | With buffer | Guitar | 196 Hz, 0.25 V | 40 % | 0.81 V | -56.7 dB | -52 dB | -39.8 dB |
| buffered_loud | With buffer | Another pedal | 329.6 Hz, 0.8 V | 70 % | 2.67 V | -65.0 dB | -60 dB | -47.8 dB |

| Check | Limit | Measured |
|---|---|---|
| 1967, peak with the heel down is at 433 Hz, and its height | 16.5 to 19.5 dB | 17.9 dB |
| 1967, peak with the toe down is at 2.22 kHz | 16 to 19 dB | 17.7 dB |
| With buffer, peak with the heel down is at 408 Hz | 19 to 23.5 dB | 22 dB |
| With buffer, peak in the middle is at 670 Hz | 18.5 to 21.5 dB | 20 dB |
| Highs that the guitar loses, 3 kHz | 3 to 12 dB | 3.2 dB |
| Folded tones at everything full, 48 kHz | -90 dB | below -134 dB |
| Cost of one core, stereo, 48 kHz | 6 %, with buffer 9 % | 3.9 %, with buffer 4.7 % |

## 7. Caveats and open questions

- **Never compared with a real wah.** The peaks are those that somebody measured on one.
- **Coils differ.** Vox used two kinds of the round "halo" coil, which are said to sound different, and others from 1968 on.
- **The curve of today's pot** is a guess that fits two descriptions.
- **Your guitar:** the model has the impedance of a Stratocaster, whatever you play.

## 8. Sources

1. [Thomas Organ, Vox 846 Wah, Preliminary Schematic, April 1967](https://schematicheaven.net/effects/vox_v846_wah_1967.pdf): factory drawing.
2. [ElectroSmash, Dunlop Cry Baby GCB-95 Analysis](https://web.archive.org/web/2023/https://www.electrosmash.com/crybaby-gcb-95): drawing, voltages, frequency response, history of the buffer.
3. [Fuzz Central, Clyde McCoy Wah](http://fuzzcentral.ssguitar.com/mccoy.php): values and variations of old units.
4. [Music Electronics Forum, "A Vox Wah project, some circuit analysis and measuring results"](https://music-electronics-forum.com/forum/effectification/guitar-effects/923600-a-%E2%80%9Evox-wah%E2%80%9C-project-some-circuit-analysis-and-measuring-results): peaks, coils and pots of real V846 wahs of 1968 to 1970, measured by Helmholtz.
5. [Soundgas, Vox V846 Wah](https://soundgas.com/products/vox-v846-wah): photos from above, from the side, and of the inside. The model for the artwork.
6. [R. G. Keen, The Technology of Wah Pedals](http://www.geofex.com/Article_Folders/wahpedl/wahped.htm): how it works, coils, pots.
