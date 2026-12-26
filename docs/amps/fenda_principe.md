# Fenda Príncipe

<img src="images/fenda_principe.webp" alt="Fenda Príncipe" width="720">

Small guitar amp after the Fender Princeton Reverb of the 1960s, 12 watts. Origins are explained in the [index](../README.md).

## How to use it

The amp for a small room, and for recording: a Fender that distorts early, with little bass from its 10-inch speaker.

- **Place:** after all pedals, or before delay and reverb if you want them behind the amp.
- **Volume:** clean up to about 40 %, crunch from 65 %, a loose, compressed roar at 100 %. There is no master. Use the Level below the amp for loudness.
- **Bass:** keep it below 35 % when Volume is high, or low notes get flabby. The real one does the same.
- **Reverb:** the springs of the amp itself. 15 to 35 %.
- **Speed, Intensity:** the tremolo. It moves the bias of the power tubes, so it is soft, and the tone changes with it. Intensity at 0 % turns it off.

| To get | Volume | Treble / Bass | Reverb | Factory preset |
|---|---|---|---|---|
| Crunch on the edge | 75 % | 60 / 35 % | 20 % | Back Porch |
| Clean with springs | 40 % | 55 / 50 % | 35 % | |
| Everything it has | 100 % | 60 / 15 % | 10 % | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Fender, Princeton Reverb with the black panel |
| Years | 1964 to 1967. AA1164 is the first circuit, from before CBS bought Fender. AB1270 and AA764 followed. AA764 has a GZ34 instead of the 5U4, which sags less [6] |
| Circuit we follow | Factory drawing "Princeton Reverb-Amp AA1164", number 045427, revision A [1] |
| Tubes | 7025 and 12AX7 (both ECC83), 12AT7 (ECC81), two 6V6GT, 5U4GB |
| Looks | Drawn after photos of the '65 Princeton Reverb, Fender's reissue [7] |
| Cabinet it is meant for | Its own, open at the back: [1x10 Open C10R](../cabs/c10r_1x10.md) here |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Voltage at the supply, screens, phase inverter, preamp | 420, 400, 320, 240 V | [1] |
| Bias | -34 V | [1] |
| Power | 12 W is the number usually given. Not on the drawing | others |
| Output transformer | 125A10B | [1] |

## 3. Circuit

All values: schematic [1]. The drawing has no part numbers.

| Part | Value | Function | In our model |
|---|---|---|---|
| Input 1 | 1 MΩ, two 68 kΩ side by side | In front of the first grid | yes |
| First and second tube | ECC83, 100 kΩ, 1.5 kΩ, 25 µF each | | yes |
| Tone controls | 250 pF, 100 kΩ, 0.1 µF, 47 nF, 6.8 kΩ | The last one stands for a Middle knob | yes |
| Mixing | 20 nF, 3.3 MΩ with 10 pF across, 470 kΩ | Lowers the level, so that the springs can keep up | yes |
| Reverb | as in [Fenda Dupla](fenda_dupla.md), but 2 nF and 1.5 kΩ with 25 µF behind the springs | | yes, see the [index](README.md) |
| Third tube | ECC83, 100 kΩ, 1.5 kΩ, 25 µF, 47 Ω | Takes in the feedback, 2.7 kΩ | yes |
| Phase inverter | half an ECC83, 1 MΩ, 1 kΩ, 56 kΩ at the plate and at the cathode | One tube for both sides. It gives no gain | yes |
| To the power tubes | 0.1 µF, 220 kΩ | | yes |
| Power tubes | two 6V6GT | | yes |
| Tremolo | half an ECC83 as oscillator, 1 MΩ and 20 nF, 250 kΩ pot | Moves the bias | yes, see the [index](README.md) |
| Supply | 5U4GB, 20 µF, 1 kΩ, 20 µF, 18 kΩ, 20 µF, 18 kΩ, 20 µF | | yes, 5U4GB and mains transformer as 450 Ω |
| Hum of the mains | | | no |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Volume | 1 MΩ audio | 55 % | 15 % at half | schematic; the taper is ours |
| Treble | 250 kΩ audio | 55 % | 15 % at half | schematic; the taper is ours |
| Bass | 250 kΩ audio | 45 % | 15 % at half | schematic; the taper is ours |
| Reverb | 100 kΩ linear | 25 % | divider | schematic |
| Speed | 3 MΩ reverse audio | 45 % | 3.7 to 9.8 Hz | schematic; the taper is ours |
| Intensity | 250 kΩ linear | 0 % | how far the bias moves | schematic |
| Power | the red jewel | on | takes the amp and its cabinet out. The real switch is on the back | ours |

Defaults are ours.

The front follows photos of the '65 Princeton Reverb reissue [7], with its black panel and silver cloth, but shows it as a head without its speakers. The numbers from 1 to 10 are on the knobs and turn with them: the one at the white mark counts. The names are our own, in free fonts. The panel is higher than on the real amp, so that the knobs are large enough for a mouse. The two jacks are only painted.

Level in dB for very quiet notes, through the 1x10 with its microphone as preset. Every other knob at 50 %, Reverb and Intensity at 0 %:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | -13.9 | 5.9 | 5.9 | -3.3 | -6.1 | -3.1 | 0.2 | -14.4 |
| Bass 0 / 100 % | -25.5 / -8.0 | -4.6 / 8.5 | -1.9 / 6.0 | -6.5 / -4.2 | -6.1 / -6.6 | -2.8 / -3.2 | 0.3 / 0.2 | -14.3 / -14.4 |
| Treble 0 / 100 % | -13.6 / -15.5 | 6.3 / 4.0 | 6.4 / 3.3 | -2.4 / -2.5 | -6.3 / 2.1 | -7.1 / 8.1 | -6.4 / 12.4 | -21.9 / -1.6 |
| Volume 100 % | 2.6 | 22.5 | 22.3 | 13.2 | 10.4 | 13.4 | 17.2 | 3.8 |

A note of 0.2 V at the default settings peaks at -14.0 dBFS.

## 5. How our code models it

| File | Role |
|---|---|
| `amps/fenda_principe/FendaPrincipeCircuit.*` | The circuit from the third tube on |
| `amps/shared/FenderPreamp.*` | The preamp, shared with Fenda Dupla and Fenda Vibrante |
| `amps/shared/Tremolo.*`, `core/dsp/Springs.*` | Tremolo and reverb |
| `amps/fenda_principe/FendaPrincipe.cpp` | Knobs, layout |
| `render/amps/fenda_principe.json` | The front |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h` | As for [Marechal 800-2203](marechal_800_2203.md) |

- The third tube and the phase inverter are solved together, with the grids of both power tubes. The rest is cut as in [Fenda Dupla](fenda_dupla.md).

| Constant | Value | Origin |
|---|---|---|
| 6V6GT | Fitted to the curves of General Electric | derived from the data sheet [2]; errors of a few percent |
| Output transformer | 8500 Ω, 24 H, wire 300 Ω and 0.450 Ω | manual: Hammond 1750E, sold as a replacement for the 125A10B [3]. The original may differ |
| Its leakage | 17.4 mH | derived from the sister model 1750H [4], because the sheet of the 1750E contradicts itself |
| Its capacitance | 0.5 nF | ours, an estimate |
| Mains transformer and 5U4GB | 450 Ω | ours, an estimate |

At rest the model has 420, 406.9, 330.5 and 254.1 V, against 420, 400, 320 and 240 V on the drawing, and 30.2 mA in each power tube.

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "FendaPrincipe", "FendaPrincipe circuit", "FendaPrincipe cost", "Springs" and "Tremolos". References from `tests/spice/fenda_principe.py`, where ngspice solves the whole amp at once without reverb and tremolo, with real windings, plucked notes.

| Case | Note, peak voltage | Volume / Treble / Bass | Difference to SPICE |
|---|---|---|---|
| clean | 196 Hz, 50 mV | 30 / 60 / 40 | -60.3 dB |
| loud | 110 Hz, 0.2 V | 50 / 50 / 30 | -57.1 dB |
| full | 82.4 Hz, 0.5 V | 100 / 100 / 100 | -37.7 dB |

| Check | Limit | Measured |
|---|---|---|
| Power at 1 kHz, below 12 % distortion | 12 to 36 W | 31 W |
| Power at most | below 50 W | 41 W |
| Unwanted sound, Volume 80 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz | -75 / -57 / -45 dB | -82 / -62 / -49 dB |
| Every knob does what its name says | 2 dB | passes |
| Added latency at 48 kHz | below 0.5 ms | 4 samples, 0.08 ms |
| CPU, stereo at 48 kHz, without a cabinet | 25 % of one core | 8 % on Linux, 9 % on Windows, both with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- Nobody has compared it with a real Princeton Reverb, and nobody has judged it by ear yet.
- **It makes far more power than 12 W:** 31 W before 12 % distortion. With the voltages of the drawing, two 6V6GT and an ideal supply that is what comes out. A real one has a weaker mains transformer and a small output transformer that gives up in the bass. Neither is in a data sheet, so neither is in the model. Expect a real one to compress sooner.
- High notes at high Volume contain sound that is not harmonic, a side effect of calculating in steps: about -49 dB at 2.6 kHz.
- Tubes, transformers and pots differ from amp to amp.

## 8. Sources

1. Fender, factory drawing of the Princeton Reverb AA1164: https://schematicheaven.net/fenderamps/princeton_reverb_aa1164_schem.pdf
2. General Electric, 6V6GT data sheet: https://frank.pocnet.net/sheets/093/6/6V6GT.pdf
3. Hammond 1750E, data sheet: https://www.hammfg.com/files/parts/pdf/1750E.pdf
4. Hammond 1750H, data sheet: https://www.hammfg.com/files/parts/pdf/1750H.pdf
5. Other tubes: see [Fenda Dupla](fenda_dupla.md)
6. Fenderguru, circuits of the Princeton Reverb by year: https://fenderguru.com/amps/princeton-reverb/
7. Photos of the reissue: https://www.thomannmusic.com/fender_65_princeton_reverb.htm
