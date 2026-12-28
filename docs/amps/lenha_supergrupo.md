# Lenha Supergrupo

<img src="images/lenha_supergrupo.webp" alt="Lenha Supergrupo" width="720">

Guitar amp after the Laney Supergroup, 100 watts, 1969. Origins are explained in the [index](../README.md).

## How to use it

The sound of the first heavy metal records. It looks like a relative of [Marechal 1959](marechal_1959.md) on paper, but the bass input is darker, the supply is over 100 V higher and there is less feedback, so it is looser and louder. It has no master volume.

- **Place:** after treble booster, wah and fuzz, before delay and reverb. All amps and cabinets are one block in the row.
- **Gain One:** volume of the bass channel. Dark and thick. The classic way is a treble booster in front, Bass at 0 and everything else at 10.
- **Gain Two:** volume of the treble channel, which lets the highs pass around one resistor.
- **Inputs:** click a jack to move the cable there. Both jacks of a pair are loud, and the right one of Bass and the left one of Treble sound nearly like their neighbours.
- **Both channels at once:** click below Gain Two, between the pairs. A short cable then joins them, and both Gain knobs mix. The click on it, or on another jack, takes it out.
- **Bass, Middle, Treble:** after the distortion of the preamp and before that of the power tubes.
- **Presence:** treble of the power amp.
- **Level** (below the amp): loudness only. The sound stays the same.

| To get | Input | Gain One / Two | Bass / Middle / Treble | Presence | Factory preset |
|---|---|---|---|---|---|
| Heavy rock of 1970, with a treble booster in front | Bass 1 | 100 / 0 % | 0 / 100 / 100 % | 100 % | Steel Fellow |

## 1. Exact model

| | |
|---|---|
| Maker and model | Laney, Supergroup 100 Mk1, also called LA100BL |
| Circuit we follow | A drawing made from an amp of 1969, in three sheets [1], with the corrections of a second person who compared it with an original and called it right [2] |
| Tubes | Three ECC83 in the preamp and phase inverter, four EL34 |
| Looks | Drawn after photos of a head of 1969 [3] |
| Cabinet it is meant for | 16 ohms, [4x12 Greenback](../cabs/g12m_4x12.md) here |

No drawing by Laney itself is public. What speaks for this one: two people worked on it, and an owner of a third amp of 1969, in original condition, found the same bias resistor and nearly the same voltage [4].

### Where the sources disagree

| Part | Drawing [1] | Correction [2] | We use |
|---|---|---|---|
| R4, R5, R9, R10 at the inputs | 68 kΩ | 56 kΩ | 56 kΩ |
| C12, C13 | 270 pF | 250 pF | 250 pF |
| C17 at the phase inverter | 22 nF | 100 nF | 100 nF |
| R39 in the supply | 2.7 kΩ | 2.5 kΩ | 2.5 kΩ |
| Capacitor at the supply of the second tube | none | 15 µF | 15 µF |
| Supply, bias | 600 V, -54 V | 590 V, -53 V | 590 V, -53 V |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 100 W | "Laney 100 Watt" on its back [3] |
| Supply | 590 V, from a winding of 435 V | [2] |
| The same in another amp | 570 V at the anodes, with 230 V from the wall while it was set to 250 V | an owner [4] |
| Idle current of that amp | 14 mA per power tube, new ones | an owner [4] |
| Output transformer | Partridge TG9684 | photo [3], and a list of Partridge's numbers [5] |

## 3. Circuit

All values: drawing [1] with the corrections [2].

### Preamp

| Part | Value | Function | In our model |
|---|---|---|---|
| R4, R5, R9, R10 | 56 kΩ each | At the jacks. First jack: one of them. Second jack: two side by side, 28 kΩ | yes |
| R6, R11 | 1 MΩ | All that holds the grid of an empty channel | yes |
| U1, R7, R8, C7 | ECC83, 100 kΩ, 1.5 kΩ, 25 µF | Treble channel. Full gain down to the lowest string | yes |
| U1, R12, R13, C8 | ECC83, 100 kΩ, 1.5 kΩ, 25 µF | Bass channel, the same | yes |
| C10, C11 | 22 nF each | Into the two Gain knobs | yes |
| Gain One, Gain Two | 1 MΩ | | yes |
| R15, R16, C12 | 470 kΩ, 470 kΩ, 250 pF across R15 | Mix the channels. C12 is the only difference between them | yes |
| U2, R17, R18 | ECC83, 100 kΩ, 820 Ω | Second gain stage, with less gain than in a Marshall: nothing bridges R18 | yes |
| U2, R19 | ECC83, 100 kΩ | Follower, drives the tone controls | yes |
| C13, R20, C14, C15 | 250 pF, 56 kΩ, 22 nF, 22 nF | Tone controls | yes |
| Treble, Bass, Middle | 250 kΩ, 1 MΩ, 22 kΩ | | yes |

### Power amp

| Part | Value | Function | In our model |
|---|---|---|---|
| U3, R29, R30 | ECC83, 82 kΩ, 100 kΩ | Phase inverter | yes |
| R28, R22, R26, R27, C17 | 470 Ω, 10 kΩ, 1 MΩ, 1 MΩ, 0.1 µF | Its bias | yes |
| R21, Presence, C18 | 100 kΩ, 3.3 kΩ, 0.1 µF | Feedback from the 16 ohm winding. Presence takes treble out of it | yes |
| C16, C20, C21, C19 | 22 nF, 100 nF, 100 nF, 47 pF | To the power tubes | yes |
| R31, R32, R33 to R36 | 220 kΩ, 10 kΩ each | Grids of the power tubes | yes |
| U4 to U7, screens | EL34, 470 Ω each | Power tubes and their screens | yes, two and two as one |
| T2 | Partridge | Output transformer | assumed, see below |

### Supply

| Part | Value | Function | In our model |
|---|---|---|---|
| T1, eight diodes | 435 V | | yes, without the hum |
| C1 to C4 | 33 µF in all | Anodes | yes |
| Choke, C24, C25 | 20 H, 16.5 µF | Screens. So little that they swing at about 9 Hz | yes |
| R39, C22, C23 | 2.5 kΩ, 16.5 µF | U3 | yes |
| R38 | 22 kΩ, 15 µF | U2 | yes |
| R14, C9 | 10 kΩ, 15 µF | U1 | yes |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Presence | 3.3 kΩ | 50 % | how much of the pot C18 bridges | drawing |
| Bass | 1 MΩ | 30 % | 15 % of the resistance at half | drawing; the taper is ours |
| Middle | 22 kΩ | 70 % | divider | drawing |
| Treble | 250 kΩ | 60 % | divider | drawing |
| Gain One | 1 MΩ | 60 % | 15 % at half | drawing; the taper is ours |
| Gain Two | 1 MΩ | 40 % | 15 % at half | drawing; the taper is ours |
| Input | four jacks | Bass 1 | one jack, or both channels with a cable from Treble to Bass | drawing; the cable is a habit of players |
| Power | switch and lamp | on | takes the amp and its cabinet out | ours |

Defaults are ours.

The front follows the photos [3]: black vinyl, cream piping around a dark cloth with rows of pale knots, the badge at the upper left, a white panel at the lower edge, the same order from ON to TREBLE, knobs with a wide aluminium skirt whose numbers turn past a dot. Its name is our own, in a free font. The panel is higher and wider than on the real amp, so that the knobs are large enough for a mouse, and handle and feet are left out. The Standby switch is only painted.

Level in dB for very quiet notes, through the 4x12 Greenback with its microphone as preset. Input Bass 1 with every knob at 50 % and Presence at 0 %:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| Every knob at 50 % | -12.6 | 11.6 | 10.0 | -0.4 | -6.5 | -5.4 | -0.7 | -20.4 |
| Bass 0 / 100 % | -23.5 / -9.4 | 2.8 / 13.1 | 4.3 / 10.1 | -1.7 / -1.0 | -4.7 / -6.9 | -4.5 / -5.4 | -0.5 / -0.7 | -20.3 / -20.4 |
| Middle 0 / 100 % | -12.9 / -12.3 | 11.4 / 11.9 | 9.6 / 10.7 | -2.4 / 1.6 | -15.4 / -3.1 | -9.4 / -3.2 | -2.8 / 0.7 | -22.1 / -19.3 |
| Treble 0 / 100 % | -12.4 / -12.7 | 11.7 / 11.5 | 10.4 / 9.5 | 0.6 / -1.3 | -6.2 / -4.8 | -9.6 / -1.7 | -8.3 / 3.4 | -29.5 / -16.4 |
| Presence 100 % | -12.7 | 11.6 | 10.9 | 1.3 | -2.9 | 0.8 | 9.0 | -7.3 |
| Gain One at 25 / 100 % | -22.5 / 4.4 | 1.7 / 28.7 | 0.1 / 27.2 | -10.3 / 16.8 | -16.3 / 10.8 | -15.0 / 12.1 | -10.2 / 17.0 | -29.7 / -2.5 |
| Second jack of Bass | -12.1 | 12.1 | 10.4 | 0.0 | -6.0 | -4.9 | -0.1 | -19.6 |
| Treble 1 instead, Gain Two at 50 % | -12.6 | 11.6 | 10.1 | -0.1 | -5.2 | -1.9 | 6.5 | -9.7 |
| Both, Gain One and Two at 50 % | -7.6 | 16.6 | 15.0 | 4.7 | -1.0 | 0.9 | 7.5 | -10.4 |
| Bass 0, everything else at 100 % | -4.7 | 21.8 | 24.2 | 19.5 | 19.4 | 23.2 | 30.6 | 13.9 |

## 5. How our code models it

| File | Role |
|---|---|
| `amps/shared/FourInputCircuit.*` | The circuit. It is shared with [Marechal 1959](marechal_1959.md) and [Marechal 1987](marechal_1987.md): each amp is a list of parts |
| `amps/lenha_supergrupo/LenhaSupergrupoCircuit.*` | The parts of this one |
| `amps/shared/FourJacks.h` | The inputs |
| `amps/lenha_supergrupo/LenhaSupergrupo.cpp` | Knobs, jacks, layout |
| `render/amps/lenha_supergrupo.json` | The front |

- The amp is cut in four: both halves of U1 with the inputs and the Gain knobs, U2 with the tone controls, U3, and the power tubes with transformer and speaker. Every part includes the grid of the next tube.
- The feedback arrives one step late, 5.2 µs, and `fromSpeaker` predicts most of it. This transformer reaches high, so with less prediction the amp whistled with some cabinets. The value was chosen over all cabinets, with some room to spare.
- 192 kHz inside, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| ECC83, EL34 | As in [Marechal 800-2203](marechal_800_2203.md) | others, and derived from the data sheet |
| Output transformer, ohms | 3000 Ω | derived: Philips wants 4 kΩ for two EL34 at 500 V, and 11 kΩ at 800 V [6]. That makes about 6 kΩ at 590 V, and half of it for four |
| Its coils, wire and capacitance | 66.3 H, leakage 8.52 mH, 48 Ω and 0.256 Ω, 1 nF | those of the Partridge transformer in [Altivo 103](altivo_103.md), scaled to 3000 Ω |
| Mains transformer and diodes | 435 V, 29 Ω | [2]; the ohms are those of Altivo 103, and make 584 V |
| Choke | 20 H, 300 Ω | drawing; the ohms are an estimate |
| Capacitance from grid to plate | 2.3 pF: 1.6 pF in the tube, the rest wiring | manual; the wiring is ours |

At rest the model has 584 V at the anodes of the power tubes, 583 V at their screens, and 551, 407 and 382 V at the supplies of U3, U2 and U1. Each power tube draws 30 mA with its screen.

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "LenhaSupergrupo", "LenhaSupergrupo circuit" and "LenhaSupergrupo cost". References from `tests/spice/lenha_supergrupo.py`, where ngspice solves the whole amp at once, plucked notes.

| Case | Note, peak voltage | Input | Gain One / Two / Bass / Middle / Treble / Presence | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| clean | 196 Hz, 30 mV | Bass 1 | 30 / 0 / 50 / 50 / 50 / 50 | -42.9 dB | -40 |
| crunch | 110 Hz, 0.2 V | Treble 2 | 0 / 50 / 30 / 70 / 60 / 40 | -41.1 dB | -39 |
| both | 146.8 Hz, 0.2 V | Both | 40 / 60 / 40 / 60 / 60 / 30 | -32.8 dB | -31 |
| record | 82.4 Hz, 0.3 V | Bass 1 | 100 / 0 / 0 / 100 / 100 / 100 | -34.1 dB | -32 |
| full | 82.4 Hz, 0.6 V | Both | 100 / 100 / 100 / 100 / 100 / 100 | -29.7 dB | -28 |

| Check | Limit | Measured |
|---|---|---|
| Power into a 16 Ω resistor at 1 kHz, below 12 % distortion | 90 to 200 W | 181 W, and about 150 W at 10 % |
| Power at most | below 270 W | 259 W |
| At rest | the voltages above, 29.8 mA per tube | passes |
| Unwanted sound with every knob at 100 %, at 440 / 1318.5 / 2637 Hz, 48 kHz | -72 / -54 / -45 dB | -80 / -62 / -53 dB |
| After a loud note with every cabinet at eight settings, movement from step to step | below 50 mV | 0.09 mV |
| Moving the cable to the other jack of a pair | -50 dB | -54 dB |
| Moving it to the other channel | -18 dB | -21 dB |
| Every knob does what its name says | 2 dB | passes |
| CPU, stereo at 48 kHz, one amp with its cabinet | 25 % of one core | 9 % on Linux with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- Nobody has compared it with a real Supergroup, and nobody has judged it by ear yet.
- **No drawing by Laney is public.** Ours was traced from real amps by their owners, and in six places two of them disagree, see above.
- The transformer is the weakest point. Its maker and number are known, its ohms are not.
- 150 W and more is a lot for an amp sold with 100 W. With 590 V that is no surprise, but the real transformers may lose more than ours.
- Our tubes draw 30 mA at rest where an owner measured 14 mA with new ones, at 20 V less. Tubes of one type differ that much.
- Moving the cable to the other channel thumps. The grid of an empty channel hangs on 1 MΩ and rests at another voltage, so a real amp does the same.
- The amp does not know the volume in a room. This one was famous for being played far too loud.

## 8. Sources

1. Drawing of a Supergroup 100 Mk1 built in 1969, by "vddj", in three sheets: https://www.drtube.com/laney/
2. Corrections and voltages by "jaxx", September 2009: https://www.freestompboxes.org/viewtopic.php?t=7287
3. Photos of a head of 1969, front, back and transformers: https://www.vintageandrare.com/product/Laney-Supergroup-MK1-100-Watt-1969-44998
4. Measurements by the owner of an amp of 1969: https://music-electronics-forum.com/forum/amplification/guitar-amps/maintenance-troubleshooting-repair/910048-picked-up-a-1969-laney-supergroup-100w-some-questions
5. Numbers of Partridge's transformers by amp: https://www.dalmura.com.au/static/Partridge%20information.pdf
6. Philips, EL34, January 1969, page 3: https://frank.pocnet.net/sheets/010/e/EL34.pdf
