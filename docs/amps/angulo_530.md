# Ângulo 530

<img src="images/angulo_530.webp" alt="Ângulo 530" width="720">

Rack preamp after the Engl E530, with a 90 watt power amp after the Mesa/Boogie 2:90. Origins are explained in the [index](../README.md).

## How to use it

German high gain in a small box: dense, even, and dark enough for heavy strings. It has a clean and a crunch sound with tone controls of their own.

- **Place:** after overdrives and fuzz, before delay and reverb.
- **Sound:** four red buttons. Clean and Crunch use the upper row of knobs, the two Lead sounds the lower one.
- **Crunch and High Lead:** the same knobs as Clean and Low Lead, with one more tube. High Lead has very much gain: start with Gain at 40 to 60 %.
- **Post Treble:** takes away treble behind the tone controls when turned down. Use it against fizz.
- **Bright:** for Clean and Crunch. It does less the further Gain is up.
- **Volume and Output:** how loud it is. Match the sounds with the two Volumes, then set Output.
- **Presence:** treble of the power amp.

| To get | Sound | Gain | Tone | Volume | Factory preset |
|---|---|---|---|---|---|
| Heavy rhythm | High Lead | 45 % | Bass 45, Middle 50, Treble 52, Post Treble 55 % | 40 % | The Curtain Drops |
| Lead | High Lead | 60 % | Bass 40, Middle 65, Treble 50, Post Treble 45 % | 45 % | |
| Hard rock | Low Lead | 65 % | Bass 45, Middle 60, Treble 55, Post Treble 65 % | 45 % | |
| Edge of breakup | Crunch | 40 % | Bass 40, Middle 60, Treble 55 % | 40 % | |
| Clean | Clean | 45 % | Bass 50, Middle 50, Treble 55 % | 70 % | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Engl, Germany, E530, "Tubepreamp Typ 530", rack preamp |
| Version | The drawing has no date |
| Tubes | Two ECC83 |
| Power amp | Not part of the E530. Ours is one side of a Mesa/Boogie 2:90, the same as in [Banco Quádruplo](banco_quadruplo.md) |
| Looks | Our own. We did not have a photo to follow. The names of the controls are those of the drawing, only the Presence and the lamps are ours |

## 2. Published specs

None that we could check. The drawing names no voltages.

## 3. Circuit

From Engl's own drawing [1], which has every value but no part numbers.

| Part | Value | Function | In our model |
|---|---|---|---|
| First tube | half an ECC83, 100 kΩ, 1.5 kΩ, 22 µF, 47 nF, 2.2 MΩ | All sounds | yes |
| Clean tone controls | 1 nF, 100 kΩ, 22 nF, 47 nF, 250 kΩ, 250 kΩ, 10 kΩ | Treble, Bass, Middle | yes |
| Clean | 47 kΩ twice, 1 MΩ, 220 pF with a switch | Clean Gain, Bright | yes |
| Lead | 1 MΩ | Lead Gain | yes |
| Second tube | half an ECC83, 100 kΩ, 1 kΩ, 22 µF, 47 nF, 2.2 MΩ | Lead sounds | yes |
| Relays 2 and 4 | | Choose the way | yes |
| Third tube | 220 kΩ twice, 470 kΩ, half an ECC83, 330 kΩ, 1 kΩ, 47 nF | Crunch, High Lead | yes |
| Fourth tube | 330 kΩ, 1 MΩ, half an ECC83, 100 kΩ, 1 kΩ, 22 µF, 47 nF, 1 MΩ | All sounds | yes |
| Lead tone controls | 1 nF, 100 kΩ, 47 nF twice, 250 kΩ, 1 MΩ, 20 kΩ | Treble, Bass, Middle | yes |
| Post treble | 1 MΩ, 10 nF | Post Treble | yes |
| Volumes | 220 kΩ and 50 kΩ, twice | Clean Volume, Lead Volume | yes |
| Relays 3 and 7, 100 kΩ, 47 kΩ | | The way out | yes |
| J105 with six diodes | | Silences the output while a relay moves | yes, about 50 ms |
| TL074 with 50 kΩ | gain of 1.1 to 6.1 | Output | yes, one side, with its limit |
| Speaker filter, headphone amp, second side | | Line and headphone outputs | left out |

## 4. Controls

| Control | Real part | Range |
|---|---|---|
| Clean Gain, Lead Gain, Post Treble | 1 MΩ, logarithmic | |
| Clean Bass, Clean Middle | 250 kΩ, 10 kΩ, logarithmic | |
| Lead Bass, Lead Middle | 1 MΩ, logarithmic, 20 kΩ, linear | |
| Clean Treble, Lead Treble | 250 kΩ, linear | |
| Clean Volume, Lead Volume | 50 kΩ, linear, and logarithmic | |
| Output | 50 kΩ trimmer | gain of 1.1 to 6.1 |
| Presence | 250 kΩ, of the power amp | |

Level from input to speaker in dB, quiet signal, with the 4x12 V30. Knobs at their defaults:

| Setting | 50 Hz | 100 Hz | 200 Hz | 400 Hz | 800 Hz | 1.6 kHz | 3.2 kHz | 6.4 kHz |
|---|---|---|---|---|---|---|---|---|
| Clean | -35.1 | -11.5 | -8.8 | -10.0 | -8.9 | -3.4 | -4.2 | -26.5 |
| Clean, Bright | -35.1 | -11.6 | -8.3 | -8.5 | -5.4 | 3.7 | 6.9 | -12.5 |
| Crunch | -7.3 | 19.8 | 22.7 | 17.3 | 13.3 | 15.1 | 12.2 | -11.5 |
| Low Lead, Volume 50 | -1.6 | 19.6 | 18.4 | 16.7 | 18.2 | 24.1 | 23.6 | 1.1 |
| High Lead, Volume 50 | 26.6 | 47.2 | 46.1 | 45.0 | 46.4 | 51.7 | 50.6 | 27.2 |
| High Lead, Volume 50, Post Treble 0 | 26.8 | 47.3 | 44.0 | 38.8 | 36.2 | 37.1 | 30.9 | 1.8 |
| High Lead, Volume 50, Middle 0 | 25.5 | 45.5 | 41.8 | 42.6 | 45.0 | 50.5 | 49.5 | 26.2 |

## 5. How our code models it

The preamp is cut between its two ECC83 and in front of the power amp. The front hears the grids behind it one step late, through at least 220 kΩ.

| Value | | Source |
|---|---|---|
| Supply of the tubes | 280 V | another model of the E530 on the net [2]. Not on the drawing |
| Closed and open relays | 100 Ω, 10 GΩ | ours |
| Limit of the op amp | 10.5 V | ours, for its 24 V supply |
| ECC83 | See [Marechal 800-2203](marechal_800_2203.md) | see there |
| Power amp | See [Banco Quádruplo](banco_quadruplo.md) | see there |

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "Angulo530", "Angulo530 circuit" and "Angulo530 cost". References from `tests/spice/angulo_530.py`, where ngspice solves preamp and power amp at once, plucked notes.

| Case | Note, peak voltage | Settings | Difference to SPICE |
|---|---|---|---|
| clean | 196 Hz, 50 mV | Clean, Bright: Bass 40, Treble 60, Volume 60 | -32.2 dB |
| crunch | 196 Hz, 50 mV | Crunch: Gain 60, Middle 70 | -24.7 dB |
| low_lead | 110 Hz, 0.1 V | Low Lead: Gain 60, Middle 40, Treble 60, Volume 60, Presence 70 | -36.7 dB |
| high_lead | 110 Hz, 0.2 V | High Lead: Gain 80, Bass 60, Treble 70, Post Treble 80, Volume 70, Output 80, Presence 90 | -33.5 dB |

Knobs that are not named are at 50 %.

| Check | Limit | Measured |
|---|---|---|
| Power at 1 kHz, below 12 % distortion | 70 to 135 W | 99 W |
| Power at most | below 220 W | 153 W |
| Unwanted sound, High Lead with every knob at 100 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, every rate, without a cabinet | -36 / -32.5 / -29.5 dB | -37.6 / -34.0 / -30.8 dB at worst, at 44.1 kHz |
| Click when the sound is switched | -40 dB | -49.9 dB to Clean, below -80 dB to the others |
| CPU, stereo at 48 kHz, without a cabinet | 25 % of one core | 10 % on Linux with AVX2 |
| Calm with every cabinet, 1152 combinations of settings, notes and rates | | passes |
| Also | silence, stereo against mono, block sizes, damaged input, no memory allocation, every knob does what its name says | passes |

## 7. Caveats

- Nobody has compared it with a real one, and nobody has judged it by ear yet.
- The voltage of the supply is not on the drawing.
- Relay 2 has a second contact beside the grid of the last tube, whose wires are not drawn. We left it out.
- The real unit is stereo behind the tubes and has filtered outputs for a mixing desk. Ours has one way out, into a power amp.

## 8. Sources

1. Engl Gerätebau GmbH, drawing 530, "Engl Tubepreamp Typ 530"
2. LiveWDF, a model of the lead sound of the E530, used for the supply voltage and to confirm how the relays choose the way
3. Power amp: see [Banco Quádruplo](banco_quadruplo.md)
4. Tubes: see [Marechal 800-2203](marechal_800_2203.md)
