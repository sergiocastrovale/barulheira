# Fenda Luxo

<img src="images/fenda_luxo.webp" alt="Fenda Luxo" width="720">

Guitar amp after the Fender Deluxe Reverb of 1964, 22 watts. Origins are explained in the [index](../README.md).

## How to use it

The small brother of [Fenda Dupla](fenda_dupla.md), and the one that fits in most rooms and on most records. The same clear, scooped sound, but it starts to sing in the middle of the Volume knob, and its supply gives in with every loud note.

- **Place:** after all pedals, or before delay and reverb if you want them behind the amp.
- **Volume:** clean up to about 40 %, at the edge around 55 %, and warm distortion above. There is no master. Use the Level below the amp for loudness.
- **Treble, Bass:** with a loud Volume, turn Bass down. Below 30 % the low notes stay firm.
- **Reverb:** the springs of the amp itself. 20 to 35 %.
- **Speed, Intensity:** the tremolo. Intensity at 0 % turns it off.
- **Inputs:** click a jack to move the cable there. **Vibrato** has reverb and tremolo, and is brighter. **Normal** has its own three knobs, no effects, and less treble. Jack 1 is the loud one of each. Jack 2 takes half, for a cleaner sound.
- **Level** (below the amp): loudness only. The sound stays the same.

| To get | Input | Volume | Treble / Bass | Reverb | Speed / Intensity | Factory preset |
|---|---|---|---|---|---|---|
| Clean with slow tremolo and springs | Vibrato 1 | 40 % | 62 / 42 % | 32 % | 42 / 45 % | Porch Light |
| Blues lead that sings | Vibrato 1 | 72 % | 58 / 22 % | 22 % | off | Last Bus Home |
| Dry rhythm guitar | Normal 1 | 62 % | 66 / 28 % | none | none | The Dry Channel |

## 1. Exact model

| | |
|---|---|
| Maker and model | Fender, Deluxe Reverb-Amp |
| Circuit we follow | Factory schematic "Deluxe Reverb-Amp AB763" with the mark "C-FD" [1] |
| Tubes | 7025 and 12AX7 (both ECC83), two 12AT7 (ECC81), two 6V6GT, one GZ34 as rectifier |
| Looks | Drawn after photos of an amp of 1966 [4] |
| Cabinet it is meant for | Its own, open at the back, with one 12-inch speaker of 8 Ω [3]. Here [2x12 Open Oxford](../cabs/oxford_2x12.md), from a larger Fender. [1x12 Open P12R](../cabs/p12r_1x12.md) has one speaker, an older one |

**Schematic and layout disagree.** Fender drew both for the AB763, and five values differ. We follow the schematic, which others also call the standard [2] [3]:

| Part | Schematic, used here | Layout |
|---|---|---|
| Middle capacitor of the tone controls | 47 nF | 33 nF |
| In front of the mixing tube | 3.3 MΩ | 4.7 MΩ |
| Tail of the phase inverter | 22 kΩ | 27 kΩ |
| Anodes of the phase inverter | 82 kΩ and 100 kΩ | 100 kΩ twice |
| Cathode of the tube that lights the tremolo lamp | 100 kΩ | 56 kΩ |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Voltages at the anodes of the power tubes, screens, phase inverter | 420, 415, 325 V, ±20 % | [1] |
| Bias | -35 V | [1] |
| Anodes in the preamp | 170 V in the Vibrato channel, 180 V in Normal, 1.3 V at the cathodes | [1] |
| Winding for the rectifier | 2 x 330 V | [1] |
| Phase inverter | 170 and 180 V, 77 V at the cathodes | [1] |
| Power | "about 22 clean watts" | [3]. Not on the drawing |
| Output transformer | 125A1A [1], 6.6 kΩ to 8 Ω [3] | |

## 3. Circuit

All values: schematic [1], unless noted. The drawing has no part numbers. Only what differs from [Fenda Dupla](fenda_dupla.md) is listed.

| Part | Fenda Dupla | Fenda Luxo | In our model |
|---|---|---|---|
| Channels | only Vibrato | both, with all their knobs and jacks | yes |
| Jacks | first one | 68 kΩ each, 1 MΩ to ground. Jack 1: 34 kΩ. Jack 2: a divider by two | yes |
| Middle | 10 kΩ knob | 6.8 kΩ, no knob | yes |
| Bright | switch with 120 pF | no switch. 47 pF are always there in the Vibrato channel, none in Normal | yes |
| Feedback | 820 Ω to 100 Ω | 820 Ω to 47 Ω | yes |
| Bias | -52 V | -35 V | yes |
| Power tubes | four 6L6GC | two 6V6GT, 1.5 kΩ at each grid, 470 Ω at each screen | yes |
| Supply | silicon diodes, 35 µF | GZ34, two 16 µF side by side | yes |
| Behind it | choke, 20 µF, 1 kΩ, 20 µF, 4.7 kΩ, 20 µF | choke, 16 µF, 10 kΩ, 16 µF, 10 kΩ, 16 µF. So phase inverter and preamp get much less voltage | yes, choke 4 H and 100 Ω |

### Tubes that share a cathode resistor

The second tubes of both channels stand on one resistor of 820 Ω with 25 µF, and so do the tube behind the springs and the one where everything comes together. What one of them does moves the other a little:

- A loud note in one channel changes the bias of the other one's tube.
- The Reverb knob lets a little of the dry signal through as well. In SPICE, the sound without its springs changes by -27 dB at 25 % and by -16 dB at 100 %.

Both are in the model.

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Volume, for each channel | 1 MΩ audio | 45 % | 15 % at half | schematic; the taper is ours |
| Treble, for each channel | 250 kΩ audio | 60 % | 15 % at half | schematic; the taper is ours |
| Bass, for each channel | 250 kΩ audio | 40 % | 15 % at half | schematic; the taper is ours |
| Reverb | 100 kΩ linear | 25 % | divider | schematic |
| Speed | 3 MΩ reverse audio | 40 % | 3.7 to 11.2 Hz | schematic; the taper is ours |
| Intensity | 50 kΩ reverse audio | 0 % | how much of the signal the light dependent resistor can take away | schematic; the taper is ours |
| Input | four jacks | Vibrato 1 | one at a time | schematic |
| Power | the red jewel | on | takes the amp and its cabinet out. The real switch is on the back | ours |

Defaults are ours.

The front follows photos of an amp of 1966 [4]: black panel with white frames around both channels, their order of jacks and knobs, the white marks above the knobs, silver cloth that has turned golden with age, and the name on the cloth. The names are our own, in free fonts. The numbers from 1 to 10 are on the knobs and turn with them: the one at the white mark counts. The panel is higher than on the real amp, so that the knobs are large enough for a mouse, and only a strip of the cloth is shown. Handle and metal corners are left out.

Level in dB for very quiet notes, through the 2x12 with its microphone as preset. Vibrato channel, jack 1, every knob at 50 %, Reverb and Intensity at 0 %:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| As above | -14.0 | 11.1 | 9.1 | 0.2 | -2.1 | 2.1 | 7.4 | -4.6 |
| Volume 25 / 100 % | -24.5 / 2.6 | 0.5 / 27.5 | -1.5 / 25.5 | -10.3 / 16.7 | -12.6 / 14.3 | -8.1 / 18.1 | -1.8 / 22.6 | -12.0 / 9.3 |
| Treble 0 / 100 % | -13.6 / -15.4 | 11.4 / 9.2 | 9.6 / 6.6 | 1.1 / 1.1 | -2.3 / 6.1 | -1.9 / 13.1 | 0.9 / 19.2 | -12.1 / 7.4 |
| Bass 0 / 100 % | -25.7 / -8.1 | 0.6 / 13.6 | 1.3 / 9.2 | -3.0 / -0.7 | -2.1 / -2.6 | 2.4 / 2.0 | 7.6 / 7.4 | -4.6 / -4.6 |
| Jack 2 | -20.0 | 5.0 | 3.1 | -5.8 | -8.1 | -4.0 | 1.4 | -10.6 |
| Normal channel instead | -17.1 | 6.8 | 4.4 | -4.5 | -7.0 | -3.6 | -0.6 | -17.3 |

## 5. How our code models it

| File | Role |
|---|---|
| `amps/shared/Blackfaces.*` | The values of this amp, of Fenda Dupla and of Fenda Vibrante |
| `amps/shared/BlackfaceCircuit.*`, `amps/shared/FenderPreamp.*` | The circuit they share |
| `amps/shared/Tremolo.*`, `core/dsp/Springs.*` | Tremolo and reverb, see the [index](README.md) |
| `amps/fenda_luxo/FendaLuxo.cpp` | Knobs, jacks, layout |
| `render/amps/fenda_luxo.json` | The front |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h` | As for [Marechal 800-2203](marechal_800_2203.md) |

- The amp is cut in front of every tube but the first. Every part includes the grid of the next tube.
- Tubes that share a cathode resistor sit in different parts. Each has its half of the resistor and of the capacitor, and 8 Ω join the halves, one step late.
- The rectifier is calculated without its hum, as in [Fenda Baixista](fenda_baixista.md).
- 192 kHz inside, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| ECC83, ECC81 | As in [Fenda Dupla](fenda_dupla.md) | others, manual |
| 6V6GT | As in [Fenda Príncipe](fenda_principe.md) | manual |
| GZ34 | 46 V at one ampere, as in [Fenda Baixista](fenda_baixista.md) | manual |
| Winding in front of it | 2 x 351 V without load, 84 Ω: 56 of its own and 28 from the primary | manual: Hammond 290BX [5], made to replace the one of this amp |
| Output transformer | 6600 Ω to 8 Ω, 21.4 H, leakage 13.54 mH, wire 428 Ω and 0.410 Ω | manual: Hammond 1750H [6], sold as a replacement for the 125A1A. The original may differ |
| Its capacitance | 0.5 nF | ours, an estimate |
| Choke | 4 H, 100 Ω | ours, usual for this part |

At rest the model has 433, 431, 340 and 286 V at the four supplies, 192 and 197 V at the anodes of the preamp with 1.46 V at the cathodes, 182 and 173 V at those of the phase inverter with 81 V below, and 36 mA in each power tube. The supplies are 3 to 5 % above the drawing, and the preamp 9 to 13 %. Fender allows 20 %.

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "FendaLuxo", "FendaLuxo circuit", "FendaLuxo cost", "Springs" and "Tremolos". References from `tests/spice/fenda_luxo.py`, where ngspice solves the whole amp at once with both channels, the shared cathode resistors, real windings and the rectifier, without reverb and tremolo, plucked notes.

| Case | Note, peak voltage | Input | Volume / Treble / Bass | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| clean | 196 Hz, 50 mV | Vibrato 1 | 30 / 60 / 40 | -44.1 dB | -42.5 |
| crunch | 110 Hz, 0.2 V | Vibrato 1 | 60 / 60 / 30 | -45.1 dB | -43.5 |
| normal | 146.8 Hz, 0.2 V | Normal 1 | 55 / 70 / 40 | -49.3 dB | -47.5 |
| quiet | 440 Hz, 10 mV | Vibrato 2 | 50 / 0 / 0 | -41.6 dB | -40 |
| full | 82.4 Hz, 0.5 V | Vibrato 1 | 100 / 100 / 100 in both channels | -28.4 dB | -27 |

| Check | Limit | Measured |
|---|---|---|
| Power into a resistor at 1 kHz, below 12 % distortion | 22 to 45 W | 38 W |
| Power at most | below 60 W | 48 W |
| At rest | the four supplies within 3 %, 36 mA per tube | passes |
| Unwanted sound, Volume 70 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz | -75 / -55 / -36 dB | -82 / -60 / -41 dB |
| Speed of the tremolo | 3.7 and 11.1 Hz within 10 % | passes |
| Moving the cable between the jacks | -60 dB | passes |
| Every knob does what its name says | 2 dB | passes |
| CPU, stereo at 48 kHz, one amp with its cabinet | 25 % of one core | 10 % on Linux with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- Nobody has compared it with a real Deluxe Reverb, and nobody has judged it by ear yet.
- **It makes more power than the 22 W people quote:** 38 W before 12 % distortion. The same tubes agree with both push-pull examples in the data sheet of General Electric [7]: 10.4 W against 10, and 14.7 W against 14. But those are for 250 and 285 V. This amp gives them 430 V, which no sheet describes, and small transformers lose more than ours. Expect a real one to give up sooner.
- The real amp has one speaker in a small box. The cabinet it picks here is that of a Twin Reverb, with two. We have no recordings of the small one.
- High notes at full volume contain sound that is not harmonic, a side effect of calculating in steps: around -41 dB at 2.6 kHz.
- The tremolo's lamp and light dependent resistor have no data sheet. Their values are estimates.
- Many of these amps were changed later. The one in the photos has reverb on both channels, which the drawing does not.
- The amp hums a little in reality, and this one does not.

## 8. Sources

1. Fender, schematic and layout of the Deluxe Reverb AB763: https://schematicheaven.net/fenderamps/deluxe_reverb_ab763_schem.pdf
2. Rob Robinette, modifications of the AB763, with the standard values: https://robrobinette.com/AB763_Modifications.htm
3. Rob Robinette, differences between the AB763 models: https://robrobinette.com/AB763_Model_Differences.htm
4. Photos of an amp of 1966: https://www.chicagomusicexchange.com/products/fender-deluxe-reverb-1966-2720077
5. Hammond 290BX, drawing: https://www.hammfg.com/files/parts/pdf/290BX.pdf
6. Hammond 1750H, data sheet: https://www.hammfg.com/files/parts/pdf/1750H.pdf
7. General Electric, 6V6GT data sheet: https://frank.pocnet.net/sheets/093/6/6V6GT.pdf
