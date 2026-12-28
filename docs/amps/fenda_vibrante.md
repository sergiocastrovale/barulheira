# Fenda Vibrante

<img src="images/fenda_vibrante.webp" alt="Fenda Vibrante" width="720">

Guitar amp after the Fender Vibroverb of 1964, 40 watts. Origins are explained in the [index](../README.md).

## How to use it

The blues amp: the same preamp as [Fenda Dupla](fenda_dupla.md), but half the power tubes and one large speaker. It breaks up earlier, and softer.

- **Place:** after all pedals, or before delay and reverb if you want them behind the amp.
- **Volume:** clean up to about 40 %. From 60 % on the notes compress and sing. There is no master. Use the Level below the amp for loudness.
- **Bright:** more treble at low Volume. At 100 % it does nothing.
- **Reverb:** the springs of the amp itself. 20 to 40 %.
- **Speed, Intensity:** the tremolo. Intensity at 0 % turns it off.
- There is no Middle knob. The original has a resistor in its place, which stands for about 90 % on the Middle knob of Fenda Dupla.

| To get | Volume | Treble / Bass | Reverb | Speed / Intensity | Factory preset |
|---|---|---|---|---|---|
| Slow tremolo with springs | 48 % | 55 / 45 % | 35 % | 30 / 60 % | Slow Tide |
| Blues lead, just breaking up | 65 % | 50 / 30 % | 25 % | off | |
| Texas blues of 1983 | 60 % | 55 / 40 % | 0 % | off | Proud and Merry |
| Loud and ragged, bass kept short | 90 % | 55 / 15 % | 10 % | off | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Fender, Vibroverb with the black panel and one 15-inch speaker, 1964 [4]. The first Vibroverb of February 1963 is another amp, with two 10-inch speakers |
| Circuit we follow | Factory drawing "Vibroverb Amp AA763" [1] |
| Channel | Vibrato, the one with reverb and tremolo. The tubes of the Normal channel work, but have no jacks and knobs here |
| Tubes | 7025 and 12AX7 (both ECC83), two 12AT7 (ECC81), two 6L6GC, GZ34 |
| Looks | Drawn after a photo of a worn original with "Fender Elect. Inst. Co." on its panel |
| Cabinet it is meant for | Its own, open at the back: [1x15 Open C15N](../cabs/c15n_1x15.md) here |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Voltage at the anodes of the power tubes, screens, phase inverter, preamp | 460, 460, 450, 410 V, ±20 % | [1] |
| Bias | -55 V | [1] |
| Power | 40 W is the number usually given. Not on the drawing | others |
| Output transformer | 125A7A | [1] |

## 3. Circuit

All values: schematic [1]. The drawing has no part numbers. Only what differs from [Fenda Dupla](fenda_dupla.md) is listed.

| Part | Fenda Dupla | Fenda Vibrante | In our model |
|---|---|---|---|
| Middle | 10 kΩ knob, 47 nF | 6.8 kΩ, 33 nF | yes |
| Mixing | 3.3 MΩ | 4.7 MΩ | yes |
| Phase inverter | 82 kΩ and 100 kΩ, 22 kΩ | 100 kΩ twice, 27 kΩ | yes |
| Feedback | 820 Ω to 100 Ω | 820 Ω to 47 Ω | yes |
| To the power tubes | 1.5 kΩ each | nothing | yes |
| Power tubes | four | two | yes |
| Tremolo, cathode of the second half | 100 kΩ | 56 kΩ | as in Fenda Dupla |
| Supply | silicon diodes, 35 µF | GZ34, two 20 µF side by side | yes, GZ34 and mains transformer as 250 Ω |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Volume | 1 MΩ audio | 50 % | 15 % at half | schematic; the taper is ours |
| Treble | 250 kΩ audio | 55 % | 15 % at half | schematic; the taper is ours |
| Bass | 250 kΩ audio | 45 % | 15 % at half | schematic; the taper is ours |
| Reverb | 100 kΩ linear | 25 % | divider | schematic |
| Speed | 3 MΩ reverse audio | 40 % | 3.7 to 11.1 Hz | schematic; the taper is ours |
| Intensity | 50 kΩ reverse audio | 0 % | how much of the signal the light dependent resistor can take away | schematic; the taper is ours |
| Bright | switch | off | 120 pF across Volume | schematic |
| Power | the red jewel | on | takes the amp and its cabinet out. The real switch is on the back | ours |

Defaults are ours.

The front follows a photo of an original Vibroverb with a black panel, but shows it as a head without its speakers. The numbers from 1 to 10 are on the knobs and turn with them: the one at the white mark counts. The names are our own, in free fonts. The panel is higher than on the real amp, so that the knobs are large enough for a mouse. The knobs of the Normal channel are left out, and the two jacks are only painted.

Level in dB for very quiet notes, through the 1x15 with its microphone as preset. Every other knob at 50 %, Reverb and Intensity at 0 %, Bright off:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | -23.3 | 4.7 | 2.9 | -6.3 | -9.7 | -5.8 | 0.0 | -12.8 |
| Bass 0 / 100 % | -35.7 / -16.5 | -6.9 / 8.5 | -6.5 / 4.0 | -11.3 / -7.0 | -10.3 / -10.5 | -5.3 / -5.9 | 0.2 / 0.0 | -12.8 / -12.8 |
| Treble 0 / 100 % | -23.0 / -24.8 | 5.0 / 2.9 | 3.4 / 0.6 | -5.4 / -7.1 | -9.4 / -2.4 | -9.2 / 5.4 | -6.4 / 12.3 | -20.3 / -0.1 |
| Bright | -23.3 | 4.7 | 3.0 | -6.0 | -8.8 | -3.0 | 6.1 | -3.3 |
| Volume 100 % | -6.8 | 21.2 | 19.4 | 10.2 | 6.9 | 10.8 | 17.1 | 5.5 |

## 5. How our code models it

`amps/fenda_vibrante/FendaVibrante.cpp` has the knobs and the layout, `render/amps/fenda_vibrante.json` the front. Everything else is shared with [Fenda Dupla](fenda_dupla.md), and described there.

| Constant | Value | Origin |
|---|---|---|
| Output transformer | 4000 Ω, 19.5 H, leakage 35.93 mH, wire 185 Ω and 0.502 Ω | manual: Hammond 1760J, sold as a replacement for the 125A7A [2]. The original may differ |
| Its capacitance | 1 nF | ours, an estimate |
| Mains transformer and GZ34 | 250 Ω | ours, an estimate |
| Choke | 4 H, 100 Ω | ours, usual for this part |

At rest the model has 460, 458, 445.7 and 407.4 V, against 460, 460, 450 and 410 V on the drawing, and 18.0 mA in each power tube.

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "FendaVibrante", "FendaVibrante circuit", "FendaVibrante cost", "Springs" and "Tremolos". References from `tests/spice/fenda_vibrante.py`, where ngspice solves the whole amp at once without reverb and tremolo, with real windings, plucked notes.

| Case | Note, peak voltage | Volume / Treble / Bass | Difference to SPICE |
|---|---|---|---|
| clean | 196 Hz, 50 mV | 30 / 60 / 40 | -46.7 dB |
| loud | 110 Hz, 0.2 V | 50 / 50 / 30 | -42.1 dB |
| full | 82.4 Hz, 0.5 V, Bright on | 100 / 100 / 100 | -37.0 dB |

| Check | Limit | Measured |
|---|---|---|
| Power at 1 kHz, below 12 % distortion | 35 to 60 W | 46 W |
| Power at most | below 80 W | 67 W |
| Unwanted sound, Volume 70 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz | -75 / -59 / -51 dB | -83 / -66 / -56 dB |
| Every knob does what its name says | 2 dB | passes |
| Added latency at 48 kHz | below 0.5 ms | 4 samples, 0.08 ms |
| CPU, stereo at 48 kHz, without a cabinet | 25 % of one core | 10 % on Linux with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- Nobody has compared it with a real Vibroverb, and nobody has judged it by ear yet.
- A GZ34 lets the voltage fall in its own way. Here it is a plain resistor, so the sag under loud notes is only roughly right.
- The tremolo's lamp and light dependent resistor have no data sheet. Their values are estimates, and the second half of the tremolo tube has the resistor of the Twin.
- The Vibroverbs that famous players used were often modified. This is the amp as it left the factory.
- The Normal channel cannot be played.
- Tubes, transformers and pots differ from amp to amp.

## 8. Sources

1. Fender, factory drawing of the Vibroverb AA763: https://schematicheaven.net/fenderamps/vibroverb_aa763_schem.pdf
2. Hammond 1760J, data sheet: https://www.hammfg.com/files/parts/pdf/1760J.pdf
3. Tubes: see [Fenda Dupla](fenda_dupla.md)
4. Premier Guitar, a Vibroverb of 1964: https://www.premierguitar.com/gear-of-the-month-1964-fender-vibroverb
