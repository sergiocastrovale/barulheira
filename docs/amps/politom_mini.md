# Politom Mini

<img src="images/politom_mini.webp" alt="Politom Mini" width="720">

Small transistor combo after the Polytone Mini-Brute II, about 60 watts into 8 ohms: a warm, round clean, loved by jazz players, and a distortion beside it. Origins are explained in the [index](../README.md).

## How to use it

Warm and clean up to high volumes. It has no tubes and does not try to sound like some.

- **Bass and Mid, Volume and Distortion:** two knobs in one place each. The wide ring is Bass or Volume, the narrow knob on top is Mid or Distortion.
- **Tone switch:** Dark for a hollow body guitar with flat strings, Brite for funk, the middle for all else.
- **Distortion:** at 0 it is off. Above 0 it plays instead of the clean sound: this knob then sets the loudness, and Volume does nothing.
- **Gain:** how much it distorts. Only for Distortion.
- **Reverb:** springs, for both sounds.

| To get | Volume | Bass / Mid / Treble | More | Factory preset |
|---|---|---|---|---|
| Warm jazz | 50 % | 60 / 50 / 35 % | Dark, Reverb 15 % | |
| Funk and soul | 45 % | 45 / 50 / 65 % | Brite | |
| Acoustic guitar | 40 % | 45 / 35 / 60 % | Brite, input Lo | |
| Fuzzy lead | | 50 / 65 / 45 % | Distortion 40, Gain 70 % | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Polytone, Mini-Brute II. Preamp drawing "for models Mini-Brutes I, II, III, IV, Mega Brute" and power amp PA378B [1] |
| Years | The date on the preamp drawing reads 7-8-98. An older preamp from 1977 has other op amps and no diodes in its distortion [2] |
| Transistors | 4558 and TL071 op amps, 301 for the springs, MJ802 and MJ4502 at the output |
| Looks | Drawn after photos of one with the cloth with gold squiggles [3] |
| Cabinet it is meant for | A closed one with a 12 inch speaker. It gets the [1x12 EVM12L](../cabs/evm12l_1x12.md) |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 80, 100 or 110 W, depending on who sells it, never with the ohms | [4] [5] |
| Supplies of the op amps | 15 V up and down | [1] |
| Supply of the power amp | not on the drawings. 33.5 V measured in an amp with the same output transistors | [6] |
| Speaker | 12 inches | [4] |

## 3. Circuit

All values: factory drawings [1].

| Part | Values | In our model |
|---|---|---|
| Inputs | 330 kΩ each, side by side in Hi, 4.7 nF, 680 kΩ | both |
| First op amp | 100 kΩ with 33 pF, 47 kΩ | yes |
| Tone switch | 10 nF and 10 kΩ. Brite puts them to ground, Dark connects them to the output through 47 kΩ | yes |
| Bass | 100 kΩ, twice 10 kΩ, twice 39 nF | yes |
| Mid | 100 kΩ, twice 4.7 kΩ, twice 10 nF | yes |
| Treble | 100 kΩ, 4.7 nF, 10 kΩ | yes |
| Volume | 10 kΩ | yes |
| Distortion | an op amp with 4.7 kΩ and 1 MΩ, 1.5 kΩ, 1 nF, and three diodes in a row across it, all in the same direction | yes |
| Behind it | 22 kΩ with 10 nF, 680 Ω, an op amp with 82 kΩ and 1 nF, 10 kΩ | yes |
| Photo resistors that switch | not named on the drawing | 300 Ω with light, 100 MΩ without |
| Reverb | an op amp with two transistors drives the springs with a current, another op amp brings them back | yes, the driver as one op amp |
| Power amp | eight transistors, 10 kΩ, 470 Ω, and 0.15 Ω below the speaker | in SPICE each one. In the plugin an op amp with the same gain, limits and supply |
| Send, return, headphones | | no |

- **Three tone controls around one op amp.** At 50 % they do nothing, and each lifts and cuts by about the same.
- **The distortion cuts only one half of the wave,** because all three diodes point in the same direction. The other half runs into the op amp's supply. So it sounds more like a fuzz than like a tube amp.
- **The power amp feels the speaker.** A part of the current through it goes into the feedback, so the low resonance of the cabinet comes out a little stronger.

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Volume | 10 kΩ | 50 % | 15 % at half | the curve is ours |
| Distortion | 10 kΩ with a switch | 0 % | 15 % at half; clean at 0 | schematic; the curve is ours |
| Gain | 1 MΩ | 50 % | 15 % at half | schematic. On the photos there is a small lever with "- GAIN +" in its place, so ours is a small knob there |
| Bass, Mid, Treble | 100 kΩ | 50 % | linear | the curve is ours |
| Reverb | 10 kΩ | 0 % | linear | the curve is ours |
| Tone switch | Dark, middle, Brite | middle | | schematic |
| Input | right click | Hi | Lo halves the signal | schematic |
| Power | switch | on | takes the amp and its cabinet out | ours |

Defaults are ours.

The front follows the photos [3]: the black panel with its red frame, which is on top of the real one, above a strip of the cloth with gold squiggles, which covers its whole front. The name is our own, in a free font. The real panel has no name on it.

Level in dB for very quiet notes, through the 1x12 EVM12L with its microphone as preset, every knob at 50 %, Reverb at 0:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| As above | -30.0 | -12.8 | -13.2 | -15.0 | -13.6 | -18.2 | -10.7 | -37.4 |
| Volume 25 / 100 % | -39.4 / -13.9 | -22.2 / 4.8 | -22.5 / 5.0 | -24.3 / 3.3 | -23.0 / 4.7 | -27.6 / 0.2 | -20.1 / 7.7 | -46.8 / -19.0 |
| Bass 0 / 100 % | -44.9 / -14.1 | -22.8 / -2.2 | -18.1 / -8.0 | -16.4 / -13.5 | -13.7 / -13.4 | -18.2 / -18.2 | -10.7 / -10.7 | -37.4 / -37.4 |
| Mid 0 / 100 % | -30.7 / -29.4 | -14.4 / -11.3 | -15.7 / -10.8 | -18.9 / -11.2 | -19.4 / -7.9 | -23.8 / -12.6 | -13.7 / -7.7 | -38.4 / -36.4 |
| Treble 0 / 100 % | -30.3 / -29.7 | -13.5 / -12.2 | -14.2 / -12.2 | -16.4 / -13.5 | -16.0 / -11.2 | -22.6 / -13.8 | -17.7 / -3.7 | -46.2 / -28.6 |
| Dark / Brite | -30.4 / -30.2 | -14.4 / -12.8 | -16.4 / -12.4 | -19.3 / -12.2 | -18.4 / -7.5 | -23.1 / -8.7 | -15.7 / 0.7 | -42.4 / -25.4 |
| Distortion 50 %, Gain 0 / 100 % | -38.5 / 4.6 | -20.1 / 22.0 | -19.9 / 19.7 | -20.9 / 14.3 | -17.7 / 12.0 | -19.6 / 4.2 | -10.2 / 7.6 | -36.5 / -24.5 |
| Input Lo | -36.0 | -18.8 | -19.2 | -21.0 | -19.6 | -24.2 | -16.7 | -43.4 |

## 5. How our code models it

| File | Role |
|---|---|
| `amps/politom_mini/PolitomMiniCircuit.*` | The circuit |
| `amps/politom_mini/PolitomMini.cpp` | Knobs, switches, layout |
| `render/amps/politom_mini.json` | The front |
| `core/dsp/Section.h` | Diodes and limits of the op amps |
| `core/dsp/Springs.*` | The springs |

- The speaker is part of the power amp's section, because the current through it decides what the amp does next.
- Without Distortion that part of the circuit rests and costs nothing.
- 192 kHz inside, at 48 kHz. The springs run at an eighth of it.

| Constant | Value | Origin |
|---|---|---|
| Op amps | 3 MHz, stop 0.9 V below their supply. The TL071 has 3.3 kΩ in both its supplies and stops at 9.4 V | data sheets, SPICE |
| Diodes | 1N4002, three in a row | data sheet |
| Supply | 34 V, 2 Ω, 4000 µF for each half | the 33.5 V that somebody measured [6], and the smaller of the two capacitors on the drawing; the ohms are ours |
| Highest and lowest volts at the speaker | 1.85 V below the supply above, 0.75 V below | our SPICE model with every transistor |
| Springs | a medium pan with a first coil of 8 Ω | the drawing does not name it. Its driver is one for such a coil |

In SPICE the power amp gives 60 W into 8 Ω and 97 W into 4 Ω before it clips. That lies around the powers that the sellers name.

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "PolitomMini", "PolitomMini circuit" and "PolitomMini cost". References from `tests/spice/politom_mini.py`, where ngspice solves the whole amp at once with every transistor of the power amp, plucked notes.

| Case | Note, peak voltage | Volume, Bass / Mid / Treble | Difference to SPICE | Test limit |
|---|---|---|---|---|
| clean | 196 Hz, 0.1 V | 45, 60 / 50 / 40 | -53.5 dB | -46 |
| brite | 110 Hz, 0.1 V | 40, 40 / 70 / 70, Brite | -53.6 dB | -46 |
| dirty | 146.8 Hz, 0.1 V | Distortion 40, Gain 60, 50 / 60 / 50 | -43.6 dB | -42 |
| full | 82.4 Hz, 0.2 V | everything at 100, Dark | -30.7 dB | -29 |

| Check | Limit | Measured |
|---|---|---|
| Power into 8 Ω at 1 kHz, below 12 % distortion | 60 to 84 W | 71 W |
| Power at most | below 112 W | 96 W |
| At rest | the supply within 0.1 V | passes |
| Calm without a signal | with every cabinet, three settings | passes |
| Unwanted sound, everything at 100 %, Brite, Distortion on, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz | -46 / -35 / -27 dB | -70 / -71 / -63 dB |
| Every switch is quiet itself | -60 dB | passes |
| Every knob does what its name says | 2 dB | passes |
| CPU, stereo at 48 kHz, one amp with its cabinet | 25 % of one core | 2.5 % on Linux with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- Nobody has compared it with a real Mini-Brute II, and nobody has judged it by ear yet.
- The supply of the power amp comes from a forum, measured in a sister model [6]. A technician there names another transformer, which would give more. It decides how loud the amp gets before it clips, and hardly anything else.
- Polytone changed the inside often without a new name. Ours is the one of the drawing, not every Mini-Brute II.
- The pan, the photo resistors and the ohms of the speaker are not on the drawings.
- **The small knob for Gain is a compromise.** The drawing has a pot, the photos show a lever, and we do not know what the lever does inside. The curve of Distortion and its switch at 0 are ours.
- The date on the drawing is from 1998, the power amp's drawing has none, and nothing proves that both were sold together in one amp.
- In the plugin the power amp is an op amp with the limits of our SPICE model, not every transistor.

## 8. Sources

1. Polytone, factory drawings of the preamp for the Mini-Brutes and of the power amp PA378B: https://el34world.com/charts/Schematics/files/Polytone/Polytone_mini_brute.pdf
2. Polytone, preamp drawing of 1977: https://el34world.com/charts/Schematics/files/Polytone/Polytone_mini_brute_preamp_schematic.pdf
3. Bingham Tone, photos of a Mini-Brute II with gold squiggles: https://www.binghamtone.com/shop/Amplifiers/p/Polytone-Mini-Brute-II---Original-Gold-Squiggle-Grille-Cloth-Custom-Cabinet-x102942924.htm
4. The Twelfth Fret, a Mini-Brute II with 110 W: https://shop.12fret.com/products/polytone-mini-brute-2-guitar-amp-2005
5. Audiofanzine, reviews by owners: https://en.audiofanzine.com/solid-state-combo-guitar-amp/polytone/mini-brute-ii/user_reviews/
6. Music Electronics Forum, repair with measured voltages: https://music-electronics-forum.com/forum/amplification/guitar-amps/maintenance-troubleshooting-repair/1000788-polytone-mini-teeny-brute-distorted-output
