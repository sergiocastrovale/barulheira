# Gasóleo VH4

<img src="images/gasoleo_vh4.webp" alt="Gasóleo VH4" width="720">

Guitar amp after the Diezel VH4, 100 watts. Origins are explained in the [index](../README.md).

## How to use it

Four channels, each with five knobs of its own: clean, crunch, and two with very high gain. The two loud ones stay dense and even in the lows when others get loose or thin.

- **Place:** after overdrives and fuzz, before delay and reverb.
- **Channel:** the four red buttons, CH 1 to CH 4.
- **1:** clean, for pickups with low output up to 70 %. **2:** from edge of breakup to crunch. **3:** the well-known one, for heavy rhythm. **4:** one more tube, for leads.
- **Volume:** how loud a channel is. Match the four, then switch by automation. Channels 2 to 4 lose much more behind this knob than channel 1, so they need 70 to 85 % to be as loud. The Volume on the right is the master of all.
- **Presence and Deep:** treble and bass of the power amp, for all channels.
- **Bright:** for channels 1 and 2 only. It does less the further Gain is up.
- Low Cut of the cabinet at 70 to 90 Hz keeps low tunings clear.

| To get | Channel | Gain | Tone | Volume | Factory preset |
|---|---|---|---|---|---|
| Heavy rhythm | 3 | 45 % | Treble 50, Middle 45, Bass 50 % | 80 % | Frenzy |
| Lead | 4 | 45 % | Treble 50, Middle 60, Bass 45 % | 80 % | |
| Crunch | 2 | 60 % | Treble 50, Middle 60, Bass 45 % | 75 % | |
| Clean | 1 | 45 % | Treble 50, Middle 50, Bass 45 % | 45 % | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Diezel, Germany, VH4, 100 watt head with four EL34 or KT77 |
| Year | Unknown. The amp was sold with changes from 1994 on, and the maker writes on its own drawing of 2005 that the values differ from year to year [2] |
| Circuit we follow | A drawing that a builder traced from a real one in 2012, with the corrections of 2016 [1] |
| Tubes | Seven ECC83, four power tubes |
| Looks | Drawn after the maker's photo of the present one [3]: black vinyl with metal corners, a black sheet with holes like fins, a silver front with slanted rows of black knobs |
| Cabinet it is meant for | 16 ohms, [4x12 V30](../cabs/v30_4x12.md) here |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 100 W | maker [3] |
| Voltages at rest | 463, 460, 380 and 367 V | drawing [1] |
| Current of each power tube | 33 mA on the maker's drawing [2], 35 mA in its service manual [4], both at the cathode | maker |
| Presence, Deep | about 4 kHz and 90 Hz | maker [3] |

## 3. Circuit

All values: drawing [1], unless noted.

### Up to the third tube

| Part | Value | Function | In our model |
|---|---|---|---|
| R1, V1a, R3, R2, C2 | 1 MΩ, ECC83, 120 kΩ, 2.2 kΩ, 47 µF | First tube, for all channels | yes |
| C3, R4, C4, R7, R5, C5, R6, C6 | 220 nF, 470 kΩ, 2.2 nF, 220 kΩ, 470 kΩ, 220 pF, 470 kΩ, 220 pF | Channel 1 | yes |
| C7, Gain 1 | 68 pF, 250 kΩ | Bright 1, Gain | yes |
| C8, R8, R9, C9, Gain 2 | 10 nF, 220 kΩ, 3.3 MΩ, 680 pF, 250 kΩ | Channel 2 | yes |
| V2b, R11, R10, C10 | ECC83, 120 kΩ, 680 Ω, 1 µF | Its own tube | yes |
| C11, R12, C12, R13 | 4.7 nF, 470 kΩ, 470 pF, 1 MΩ | The way out, Bright 2 | yes |
| C13, R14, Gain 3 | 1 nF, 220 kΩ, 250 kΩ | Channel 3 | yes |
| C14, R15, R16, Gain 4 | 1 nF, 220 kΩ twice, 250 kΩ | Channel 4 | yes |
| V1b, R18, R17, C15 | ECC83, 120 kΩ, 3.3 kΩ, 1 µF | Its extra tube | yes |
| C16, R19, R20 | 2.2 nF, 470 kΩ, 220 kΩ | The way out | yes |
| R21, R22, V2a, R24, R23, C17, C18 | 47 kΩ, 3.3 MΩ, ECC83, 120 kΩ, 680 Ω, 1 µF, 4.7 nF | Second tube of channels 3 and 4 | yes |
| Relays |  | Channels | yes, fading within 10 ms, the resistors behind them within 30 |

### Behind them

| Part | Value | Function | In our model |
|---|---|---|---|
| R25, R26, V3a, R28, R27, C19 | 1 MΩ, 470 kΩ, ECC83, 120 kΩ, 680 Ω, 2.2 µF | Tube for all channels | yes |
| V3b, R29, C20, R30 | ECC83, 120 kΩ, 220 nF, 1 MΩ | Cathode follower | yes |
| C20b, R31 | 10 nF, 47 kΩ | Take away treble | yes, hard to read |
| Tone controls, one set for each channel | 10 kΩ, 560 pF, 220 kΩ, 39 kΩ, 22 nF twice, 1 MΩ, 22 kΩ | Treble, Bass, Middle | yes |
| 470 kΩ, 470 kΩ, 56 kΩ or 680 kΩ | | Volume, and the way to the next tube. Channel 1 has 56 kΩ | yes |
| V4 | ECC83, 120 kΩ, 640 Ω, 120 kΩ | Tube and cathode follower for the effects loop | yes |
| Loop | 220 nF, 100 kΩ, 4.7 kΩ, 47 nF, 1 MΩ | Send and return | yes, straight through |
| Volume parallel Loop | | A second effects loop next to the sound | no, as if at zero |
| V6a | ECC83, 120 kΩ, 680 Ω | Brings the signal back up | yes |
| Volume (master) | 100 nF, 220 kΩ twice, 1 MΩ | Master | yes |
| V7 | ECC83, 120 kΩ, 100 kΩ, 680 Ω, 10 kΩ, 1 MΩ twice | Phase inverter | yes |
| Feedback | 100 nF, 22 kΩ, 4.7 kΩ, from the 8 ohm winding | Less distortion, firm bass | yes |
| Presence | 100 nF, 680 Ω, 22 kΩ | Takes treble out of the feedback | yes. The drawing says 1 µF, see section 7 |
| Deep | 2.2 µF, 22 kΩ, 0.5 H | Takes bass out of the feedback | yes |
| To the power tubes | 22 nF, 220 kΩ, 5 kΩ each | Coupling, bias, grid resistors | yes |
| Power tubes | four EL34, 1 kΩ at each screen | | yes |
| Supply | 100 µF, 12 H, 100 µF, 4.7 kΩ, 100 µF, 1 kΩ, 100 µF | Anodes, choke, screens, inverter, preamp | yes |
| Mains transformer, diodes |  | Voltage falls while the amp plays loud | as 40 Ω |
| Hum of the mains |  |  | no |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Gain 1 to 4 | 250 kΩ | 50, 50, 45, 45 % | 15 % at half | drawing; the taper is ours |
| Volume 1 to 4 | 470 kΩ | 45, 75, 80, 80 % | 15 % at half | drawing; the taper is ours |
| Treble 1 to 4 | 220 kΩ linear | 50 % | divider | drawing |
| Middle 1 to 4 | 22 kΩ linear | 50, 50, 45, 60 % | resistance | drawing |
| Bass 1 to 4 | 1 MΩ | 45, 50, 50, 45 % | 15 % of the resistance at half | drawing; the taper is ours |
| Volume (master) | 1 MΩ | 65 % | 15 % at half | drawing; the taper is ours |
| Presence, Deep | 22 kΩ linear | 40 % | resistance | drawing |
| Bright 1, Bright 2 | switches | off | | drawing |
| Channel | four buttons with lights | 3 | | drawing |
| Power | switch | on | takes the amp and its cabinet out | ours |

Defaults are ours. With them the four channels are about equally loud. Painted, but without a function: Volume parallel Loop, Standby, Send 2, Store, Mute and Channel Insert.

Level in dB for very quiet notes, through the usual cabinet with its microphone as preset. Every other knob at 50 %, Presence and Deep at 0 %.

Channel 3:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | -14.2 | 8.5 | 16.4 | 15.0 | 14.9 | 19.5 | 14.2 | -13.9 |
| Bass 0 / 100 % | -27.2 / -10.9 | -2.2 / 10.0 | 9.0 / 16.5 | 12.5 / 14.4 | 15.5 / 14.5 | 19.9 / 19.4 | 14.3 / 14.2 | -13.9 / -13.9 |
| Middle 0 / 100 % | -14.9 / -13.6 | 8.0 / 9.0 | 15.8 / 17.0 | 12.8 / 16.9 | 8.8 / 17.5 | 15.8 / 21.3 | 11.4 / 15.7 | -16.5 / -12.6 |
| Treble 0 / 100 % | -13.4 / -14.9 | 9.4 / 7.7 | 17.5 / 15.3 | 16.6 / 14.0 | 14.3 / 16.9 | 15.0 / 23.2 | 7.6 / 18.5 | -21.2 / -9.5 |
| Gain 100 % | 1.7 | 24.1 | 30.9 | 28.2 | 27.0 | 30.8 | 24.6 | -5.0 |
| Presence 100 % | -14.8 | 7.7 | 16.5 | 16.5 | 18.6 | 26.2 | 23.8 | -2.4 |
| Deep 100 % | -15.4 | 17.8 | 30.3 | 23.3 | 18.9 | 20.4 | 13.8 | -14.5 |

The other channels:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| Channel 1 | -23.3 | -7.8 | -4.4 | -8.7 | -10.3 | -4.7 | -6.4 | -29.1 |
| Channel 1, Bright | -23.4 | -8.0 | -4.5 | -8.1 | -8.7 | -2.0 | -2.8 | -25.3 |
| Channel 2 | -20.9 | 0.6 | 8.3 | 7.7 | 9.5 | 17.3 | 15.9 | -8.5 |
| Channel 2, Bright | -21.1 | 0.4 | 8.1 | 8.0 | 10.9 | 21.0 | 22.2 | -0.7 |
| Channel 4 | -4.0 | 23.8 | 36.3 | 40.6 | 40.4 | 43.2 | 37.3 | 6.9 |

## 5. How our code models it

| File | Role |
|---|---|
| `amps/gasoleo_vh4/GasoleoVH4Circuit.*` | The circuit |
| `amps/gasoleo_vh4/GasoleoVH4.cpp` | Knobs, layout |
| `render/amps/gasoleo_vh4.json` | The front |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h` | As for [Marechal 800-2203](marechal_800_2203.md) |

- The circuit is cut in front of the grids, with two exceptions. V1b and V2a are one piece in channel 4, and the cut before V3a is in front of the 470 kΩ at its grid. These tubes can cross their whole range within one step, and cut at the grid they made 10 to 13 dB more sound that does not belong to the note. All four branches behind the first tube are one piece, because they load it at the same time.
- A channel that is off must not see the tubes behind its relay. When it did, the amp whistled at 10 to 14 kHz with all knobs up, which SPICE does not.
- The tone controls of the three channels that are off are drawn as one, with their knobs in the middle. They only load the tube in front a little.
- V1b, V2a and V2b rest while their channel is off. V2a is there twice, for channels 3 and 4, and one of the two always rests.
- The feedback from the speaker is predicted for the next step, as in [Marechal 1959](marechal_1959.md).
- 192 kHz inside, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| ECC83, EL34 | See [Marechal 800-2203](marechal_800_2203.md) | see there |
| Output transformer | 1700 Ω from anode to anode, coils and wire of a Hammond 1750U, 2 nF | ours, one that is sold for amps with four EL34 |
| Bias | -41 V | ours, gives 29 mA at the anode and about 33 mA at the cathode |

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "GasoleoVH4", "GasoleoVH4 circuit" and "GasoleoVH4 cost". References from `tests/spice/gasoleo_vh4.py`, where ngspice solves the whole amp at once with all four channels, plucked notes.

| Case | Note, peak voltage | Settings | Difference to SPICE |
|---|---|---|---|
| one | 196 Hz, 80 mV | Channel 1, Bright: Gain 60, Treble 60, master 60 | -32.1 dB |
| two | 110 Hz, 0.2 V | Channel 2: Gain 60, Bass 40, Middle 60, Volume 60, Presence 70 | -28.2 dB |
| three | 196 Hz, 50 mV | Channel 3: Deep 80 | -28.6 dB |
| four | 329.6 Hz, 50 mV | Channel 4: Middle 70, master 40 | -17.0 dB |
| full | 110 Hz, 0.2 V | Channel 3: Gain 100, Volume 100, master 100, Treble 70, Middle 80, Bass 60, Presence 90, Deep 70 | -20.0 dB |

Knobs that are not named are at 50 %.

| Voltage at rest | Drawing | Model |
|---|---|---|
| Anodes, screens, inverter, preamp | 463, 460, 380, 367 V | 463, 459, 383, 369 V |

| Check | Limit | Measured |
|---|---|---|
| Power at 1 kHz, below 12 % distortion | 85 to 150 W | 142 W |
| Power at most | below 230 W | 169 W |
| Unwanted sound, channel 4 with every knob at 100 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, every rate, without a cabinet | -34.5 / -28 / -25.5 dB | -35.6 / -29.2 / -26.5 dB at worst, at 44.1 kHz |
| Click when the channel is switched | -44 dB | -47.5 dB to channel 1, below -120 dB to the others, without a cabinet |
| CPU, stereo at 48 kHz, without a cabinet | 25 % of one core | 15 % on Linux with AVX2 |
| Silence after a loud note, 24 random settings, every cabinet | below -90 dB | passes |
| Also | silence, stereo against mono, block sizes, damaged input, no memory allocation, every knob does what its name says | passes |

## 7. Caveats

- Nobody has compared it with a real one, and nobody has judged it by ear yet.
- The drawing is a trace by a builder, not the maker's. The values of the maker's own drawing are blank, and it says that they changed over the years.
- The trace has 1 µF for Presence. That lifts everything above 50 Hz almost equally, so it would be no treble control, and the maker names 4 kHz. Another drawing, of unknown origin, has 100 nF, and we took that.
- With the [1x15 Open 418-8H](../cabs/a418_1x15.md) and Deep below about 40 % it hums at 35 Hz by itself, loudly. ngspice did the same with an even lower resonance of that speaker. We do not know if a real one does it.
- Deep has the values of the trace. With these its peak is at 150 Hz, while the maker names 90 Hz.
- R17 at the cathode of V1b is 3.3 kΩ on one copy and 2.2 kΩ on another. We took 3.3 kΩ. The value of C20b is hard to read.
- The maker recommends KT77 today. Ours are EL34.
- Channel 4 agrees less with SPICE than the others. Every tube more makes a small difference in the time of a clipped edge larger.

## 8. Sources

1. Drawings traced by a builder, 2012, with corrections of 2016, in this thread: https://guitar-gear.ru/forum/topic/3360-diezel-vh4/
2. Diezel, drawing of the VH4 without values, 28 May 2005, in the same thread
3. Diezel, page of the VH4 with photos: https://www.diezelamplification.com/products/vh4
4. Diezel, service manual, in the same thread
5. Output transformer: Hammond 1750U, see [Marechal 1959](marechal_1959.md)
6. Tubes: see [Marechal 800-2203](marechal_800_2203.md)
