# Fenda Dupla

<img src="images/fenda_dupla.webp" alt="Fenda Dupla" width="720">

Guitar amp after the Fender Twin Reverb of the 1960s, 85 watts. Origins are explained in the [index](../README.md).

## How to use it

The reference for loud and clean: bright, wide, with a dip in the middle. It stays clean where other amps have long given up, so it is also the best amp here to put pedals in front of.

- **Place:** after all pedals, or before delay and reverb if you want them behind the amp.
- **Volume:** clean up to about 50 %. There is no master, so the only way to more distortion is more volume, and that comes late. Use the Level below the amp for loudness.
- **Middle:** the lowest settings are the typical Fender sound. Turned up it gets fuller and louder.
- **Bright:** more treble at low Volume. At 100 % it does nothing.
- **Reverb:** the springs of the amp itself, in front of the power tubes. 15 to 35 % is plenty.
- **Speed, Intensity:** the tremolo. Intensity at 0 % turns it off.

| To get | Volume | Treble / Middle / Bass | Bright | Reverb | Factory preset |
|---|---|---|---|---|---|
| Sparkling clean | 40 % | 60 / 50 / 45 % | on | 30 % | Glass Clean |
| A clean base for overdrives | 35 % | 50 / 60 / 40 % | off | 15 % | |
| One side of a wide clean, with Voz 30 on the other | 42 % | 60 / 50 / 45 % | off | 30 % | Bell And Glass |
| As dirty as it gets | 90 % | 50 / 80 / 20 % | off | 10 % | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Fender, Twin Reverb with the black panel |
| Years | 1964 to 1967. The first ones had the circuit AA763, then came AB763, which is ours. The ones with a silver panel, from 1968 on, are AC568, AA769 and AA270 [5] |
| Circuit we follow | Factory drawing "Twin Reverb-Amp AB763" [1] |
| Channel | Vibrato, the one with reverb and tremolo. The tubes of the Normal channel work, but have no jacks and knobs here |
| Tubes | 7025 and 12AX7 (both ECC83), two 12AT7 (ECC81), four 6L6GC |
| Looks | Drawn after a photo of the '65 Twin Reverb, Fender's reissue. We know it by its look, the photo says no year |
| Cabinet it is meant for | Its own, open at the back: [2x12 Open Oxford](../cabs/oxford_2x12.md) here |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Voltage at the anodes of the power tubes, screens, phase inverter, preamp | 460, 458, 450, 410 V, ±20 % | [1] |
| Bias | -52 V | [1] |
| Power | 85 W is the number usually given. Not on the drawing | others |
| Transformers | 125A29A for the speaker, 125A20B for the springs | [1] |

## 3. Circuit

All values: schematic [1], unless noted. The drawing has no part numbers.

### Preamp

| Part | Value | Function | In our model |
|---|---|---|---|
| Input 1 | 1 MΩ, two 68 kΩ side by side | In front of the first grid | yes |
| First tube | ECC83, 100 kΩ, 1.5 kΩ, 25 µF | | yes |
| Tone controls | 250 pF, 100 kΩ, 0.1 µF, 47 nF | | yes |
| Bright | 120 pF from the top to the wiper of Volume | | yes |
| Second tube | ECC83, 100 kΩ, 820 Ω and 25 µF shared with the second tube of the Normal channel | | yes, see below |
| Mixing | 20 nF, 3.3 MΩ with 10 pF across, 470 kΩ, 220 kΩ | Lowers the level, so that the springs can keep up | yes |
| Third tube | ECC83, 100 kΩ, 820 Ω and 25 µF shared with the tube behind the springs | | yes, see below |
| Reverb | 500 pF, 1 MΩ, 12AT7 with both halves side by side, 2.2 kΩ and 25 µF, transformer, springs, ECC83, 3 nF, 100 kΩ pot | | yes, see the [index](README.md) |
| Tremolo | ECC83 as oscillator, second half with a neon lamp, light dependent resistor, 50 kΩ pot | | yes, see the [index](README.md) |

### Power amp

| Part | Value | Function | In our model |
|---|---|---|---|
| Phase inverter | ECC81, 82 kΩ, 100 kΩ, 470 Ω, 22 kΩ, two 1 MΩ, 1 nF, 0.1 µF | | yes |
| Feedback | 820 Ω to 100 Ω, from the speaker | | yes |
| To the power tubes | 0.1 µF, 220 kΩ, 1.5 kΩ each | | yes |
| Power tubes | four 6L6GC, 470 Ω at each screen | | yes, two and two as one |
| Output transformer | not specified | | from a data sheet, see below |

### Supply

| Part | Value | Function | In our model |
|---|---|---|---|
| First capacitors | 70 µF twice in a row | Anodes | yes, 35 µF |
| Choke, 20 µF | not specified | Screens and driver of the springs | yes, choke 4 H and 100 Ω |
| 1 kΩ, 20 µF, 4.7 kΩ, 20 µF | | Phase inverter, then preamp | yes |
| Mains transformer, silicon diodes | | Voltage falls while the amp plays loud | as 100 Ω in front of the first capacitors |
| Hum of the mains | | | no |

### Tubes that share a cathode resistor

The second tubes of both channels stand on one resistor of 820 Ω with 25 µF, and so do the tube behind the springs and the one where everything comes together. What one of them does moves the other a little, so the Reverb knob also changes the dry sound slightly. How we calculate it is in [Fenda Luxo](fenda_luxo.md).

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Volume | 1 MΩ audio | 40 % | 15 % at half | schematic; the taper is ours |
| Treble | 250 kΩ audio | 60 % | 15 % at half | schematic; the taper is ours |
| Middle | 10 kΩ audio | 50 % | 15 % at half | schematic; the taper is ours |
| Bass | 250 kΩ audio | 45 % | 15 % at half | schematic; the taper is ours |
| Reverb | 100 kΩ linear | 25 % | divider | schematic |
| Speed | 3 MΩ reverse audio | 45 % | 3.7 to 11.1 Hz | schematic; the taper is ours |
| Intensity | 50 kΩ reverse audio | 0 % | how much of the signal the light dependent resistor can take away | schematic; the taper is ours |
| Bright | switch | off | | schematic |
| Power | the red jewel | on | takes the amp and its cabinet out. The real switch is on the back | ours |

Defaults are ours.

The front follows a photo of the '65 Twin Reverb reissue, with its black panel and silver cloth, but shows it as a head without its speakers. The numbers from 1 to 10 are on the knobs and turn with them: the one at the white mark counts. The names are our own, in free fonts. The panel is higher than on the real amp, so that the knobs are large enough for a mouse. The knobs of the Normal channel are left out, and the two jacks are only painted.

Level in dB for very quiet notes, through the 2x12 with its microphone as preset. Every other knob at 50 %, Reverb and Intensity at 0 %, Bright off:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | -26.7 | -0.0 | 1.5 | -9.5 | -15.1 | -8.9 | -3.8 | -18.1 |
| Bass 0 / 100 % | -49.4 / -19.6 | -20.9 / 3.8 | -14.8 / 2.9 | -16.7 / -9.9 | -13.3 / -16.4 | -7.7 / -9.0 | -3.4 / -3.8 | -18.0 / -18.1 |
| Middle 0 / 100 % | -27.1 / -24.7 | -0.4 / 2.1 | 1.0 / 4.3 | -10.6 / -4.1 | -18.8 / -6.1 | -10.5 / -2.9 | -4.9 / 0.7 | -19.1 / -14.1 |
| Treble 0 / 100 % | -26.3 / -28.3 | 0.4 / -2.1 | 2.3 / -2.1 | -7.5 / -7.6 | -13.3 / -0.8 | -16.5 / 6.2 | -17.8 / 11.3 | -34.7 / -2.8 |
| Bright | -26.7 | -0.0 | 1.6 | -9.3 | -14.2 | -6.1 | 2.3 | -8.6 |
| Volume 100 % | -10.1 | 16.4 | 18.0 | 6.9 | 1.4 | 7.7 | 13.4 | 0.3 |

## 5. How our code models it

| File | Role |
|---|---|
| `amps/shared/Blackfaces.*` | The values of this amp, of Fenda Vibrante and of Fenda Luxo |
| `amps/shared/BlackfaceCircuit.*` | The circuit they share |
| `amps/shared/FenderPreamp.*` | Its preamp, which Fenda Príncipe has too |
| `amps/shared/Tremolo.*`, `core/dsp/Springs.*` | Tremolo and reverb |
| `amps/fenda_dupla/FendaDupla.cpp` | Knobs, layout |
| `render/amps/fenda_dupla.json` | The front |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h` | As for [Marechal 800-2203](marechal_800_2203.md) |

- The amp is cut in front of every tube but the first. Every part includes the grid of the next tube, as in Marechal 800-2203.
- 192 kHz inside, at 48 kHz. The springs run at a quarter of that, because they carry nothing above 4.5 kHz.

| Constant | Value | Origin |
|---|---|---|
| ECC83 | Model and constants of Dempwolf and Zölzer, "RSD-1" | others, see [Marechal 800-2203](marechal_800_2203.md) |
| ECC81 | The same model, fitted to the curves of Philips | derived from the data sheet [3] |
| 6L6GC | Fitted to the curves of General Electric | derived from the data sheet [2]; errors of a few percent |
| Output transformer | 2000 Ω, 2.5 H, leakage 1.31 mH, wire 22.8 Ω and 0.410 Ω | manual: Hammond 1750W, sold as a replacement for the 125A29A [4]. The original may differ |
| Its capacitance | 2 nF | ours, an estimate |
| Mains transformer and diodes | 100 Ω | ours, an estimate |
| Choke | 4 H, 100 Ω | ours, usual for this part |

At rest the model has 460, 457.6, 444.9 and 406.6 V, against 460, 458, 450 and 410 V on the drawing, and 24.7 mA in each power tube.

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "FendaDupla", "FendaDupla circuit", "FendaDupla cost", "Springs" and "Tremolos". References from `tests/spice/fenda_dupla.py`, where ngspice solves the whole amp at once without reverb and tremolo, with real windings, plucked notes.

| Case | Note, peak voltage | Volume / Treble / Middle / Bass | Difference to SPICE |
|---|---|---|---|
| clean | 196 Hz, 50 mV | 30 / 60 / 50 / 40 | -43.6 dB |
| loud | 110 Hz, 0.2 V | 50 / 50 / 70 / 30 | -40.0 dB |
| bright | 440 Hz, 20 mV, Bright on | 40 / 100 / 0 / 0 | -39.3 dB |
| full | 82.4 Hz, 0.5 V, Bright on | 100 / 100 / 100 / 100 | -32.8 dB |

| Check | Limit | Measured |
|---|---|---|
| Power at 1 kHz, below 12 % distortion | 80 to 120 W | 102 W |
| Power at most | below 150 W | 136 W |
| Unwanted sound, Volume 70 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz | -85 / -65 / -50 dB | -92 / -71 / -56 dB |
| Every knob does what its name says | 2 dB | passes |
| Added latency at 48 kHz | below 0.5 ms | 4 samples, 0.08 ms |
| CPU, stereo at 48 kHz, without a cabinet | 25 % of one core | 9 % on Linux with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- Nobody has compared it with a real Twin Reverb, and nobody has judged it by ear yet.
- It makes more power than the 85 W usually given: 102 W before 12 % distortion. Real transformers and supplies lose more than our estimates.
- The tremolo's lamp and light dependent resistor have no data sheet. Their values are estimates, so the shape of the tremolo may differ.
- The Normal channel cannot be played.
- Tubes, transformers and pots differ from amp to amp, and Fender changed the circuit over the years.

## 8. Sources

1. Fender, factory drawing of the Twin Reverb AB763: https://schematicheaven.net/fenderamps/twin_reverb_ab763_schem.pdf
2. General Electric, 6L6GC data sheet: https://frank.pocnet.net/sheets/093/6/6L6GC.pdf
3. Philips, ECC81 data sheet: https://frank.pocnet.net/sheets/010/e/ECC81.pdf
4. Hammond 1750W, data sheet: https://www.hammfg.com/files/parts/pdf/1750W.pdf
5. Fenderguru, circuits of the Twin Reverb by year: https://fenderguru.com/amps/twin-reverb/
