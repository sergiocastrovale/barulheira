# Medida 3+

<img src="images/medida_3.webp" alt="Medida 3+" width="720">

Lead sound of a rack preamp after the Custom Audio Electronics 3+ SE, with a 90 watt power amp after the Mesa/Boogie 2:90. Origins are explained in the [index](../README.md).

## How to use it

Singing American lead: much gain, thick low mids, and soft on top. It has one sound. For clean guitar take another amp.

- **Place:** after wah, overdrives and fuzz, before delay and reverb.
- **Gain:** distorts early. Clean only below 5 %, clearly distorted from 10 % when played hard and from 20 % when played softly. Lead sits between 45 and 70 %.
- **Bright:** adds up to 14 dB of treble, less the further Gain is up. Leave it off for single notes high up the neck.
- **Middle:** does most of the work around 800 Hz. Turn it up for solos, down for rhythm.
- **Master:** from about 30 % up the power amp distorts too, and it hardly gets louder.
- **Presence:** treble of the power amp.

| To get | Gain | Bright | Tone | Master | Factory preset |
|---|---|---|---|---|---|
| Solo with a wah | 58 % | off | Bass 42, Middle 70, Treble 52 % | 25 % | Dustman Solo |
| Smooth lead | 65 % | off | Bass 45, Middle 65, Treble 45 % | 25 % | |
| Rhythm | 45 % | on | Bass 50, Middle 45, Treble 50 % | 25 % | |
| Edge of breakup | 6 % | off | Bass 40, Middle 60, Treble 60 % | 30 % | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Custom Audio Electronics (Bob Bradshaw), USA, 3+ SE |
| Version | Lead sound only. The real one also has a clean and a crunch sound, for which we have no values |
| Tubes | Five halves of an ECC83 in this sound |
| Power amp | Not part of the real unit. Ours is one side of a Mesa/Boogie 2:90, the same as in [Banco Quádruplo](banco_quadruplo.md) |
| Looks | Our own. We did not follow a photo |

## 2. Published specs

None that we could check.

## 3. Circuit

From a drawing by a hobbyist, who calls it the lead sound of the 3+ SE [1]. It is not a drawing by the maker, and people who compared the drawings on the net say that they differ from each other [2].

| Part | Value | Function | In our model |
|---|---|---|---|
| First tube | 68 kΩ, 2.7 kΩ, 0.68 µF, 220 kΩ with 470 pF, 100 nF | | yes |
| Gain | 1 MΩ with 1 nF, 1 MΩ, 470 pF with a switch, 475 kΩ | Gain, Bright | yes |
| Second tube | 15 kΩ without a capacitor, 221 kΩ with 470 pF, 22 nF | Biased cold: cuts one half of the wave first | yes |
| Third tube | 475 kΩ twice, 2.7 kΩ, 10 kΩ with 220 nF, 100 kΩ with 470 pF, 22 nF | | yes |
| Fourth tube | 475 kΩ twice, 221 kΩ, 1 kΩ, 1 µF, 100 kΩ | | yes |
| Fifth tube | 10 kΩ, 100 kΩ | Cathode follower | yes |
| Tone controls | 470 pF, 47.5 kΩ, 22 nF twice, 220 kΩ, 1 MΩ, 25 kΩ | Treble, Bass, Middle | yes |
| Master | 332 kΩ, 220 kΩ | Master | yes |
| Supplies | 220 V with 10 kΩ and 50 µF, 200 V, 310 V | | yes, the last two without sag |
| Output stage | not on the drawing | | a line amplifier without a sound of its own |

## 4. Controls

| Control | Real part | Range |
|---|---|---|
| Gain, Bass | 1 MΩ | logarithmic is our choice |
| Middle | 25 kΩ | linear is our choice |
| Treble | 220 kΩ | linear is our choice |
| Master | 220 kΩ | logarithmic is our choice |
| Presence | 250 kΩ, of the power amp | |

Level from input to speaker in dB, quiet signal, with the 4x12 V30. Knobs at their defaults:

| Setting | 50 Hz | 100 Hz | 200 Hz | 400 Hz | 800 Hz | 1.6 kHz | 3.2 kHz | 6.4 kHz |
|---|---|---|---|---|---|---|---|---|
| Defaults | 4.6 | 30.1 | 33.7 | 29.1 | 27.2 | 30.5 | 22.5 | -12.8 |
| Bright | 4.6 | 30.0 | 33.7 | 30.2 | 31.3 | 38.6 | 34.0 | 1.4 |
| Gain 20 | -8.8 | 16.7 | 20.4 | 15.7 | 13.9 | 17.2 | 9.3 | -25.9 |
| Middle 0 | 4.2 | 29.8 | 33.2 | 26.1 | 19.7 | 26.6 | 19.9 | -15.0 |
| Bass 0, Treble 100 | -5.0 | 22.5 | 29.1 | 28.9 | 29.9 | 34.0 | 26.6 | -8.2 |

## 5. How our code models it

The preamp is cut in front of the third and the fourth tube, and in front of the power amp. Each part hears the grid behind it one step late, through at least 221 kΩ.

| Value | | Source |
|---|---|---|
| All values of the preamp | see above | the hobbyist's drawing [1] |
| Closed and open switch | 100 Ω, 10 GΩ | ours |
| Level into the power amp | 1.5 of 7.2 kΩ | the "line" switch of the 2:90, as in [Ângulo 530](angulo_530.md) |
| ECC83 | See [Marechal 800-2203](marechal_800_2203.md) | see there |
| Power amp | See [Banco Quádruplo](banco_quadruplo.md) | see there |

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "Medida3", "Medida3 circuit" and "Medida3 cost". References from `tests/spice/medida_3.py`, where ngspice solves preamp and power amp at once, plucked notes. They check our mathematics, not whether the drawing is right.

| Case | Note, peak voltage | Settings | Difference to SPICE |
|---|---|---|---|
| low | 196 Hz, 20 mV | Gain 30, Bass 40, Treble 60, Master 40 | -26.7 dB |
| lead | 110 Hz, 0.1 V | Bright, Gain 60, Middle 70, Treble 60, Master 40 | -26.0 dB |
| full | 110 Hz, 0.2 V | Bright, Gain 100, Bass 70, Middle 40, Treble 80, Master 70, Presence 90 | -22.1 dB |

Knobs that are not named are at 50 %.

| Check | Limit | Measured |
|---|---|---|
| Power at 1 kHz, below 12 % distortion | 70 to 135 W | 107 W |
| Power at most | below 220 W | 153 W |
| Unwanted sound, every knob at 100 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, every rate, without a cabinet | -20 dB | -56.3 / -43.4 / -41.5 dB at worst, at 44.1 kHz |
| Click of Bright | -60 dB | below -140 dB |
| CPU, stereo at 48 kHz, without a cabinet | 25 % of one core | 11 % on Linux with AVX2 |
| Calm with every cabinet, 1152 combinations of settings, notes and rates | | passes |
| Also | silence, stereo against mono, block sizes, damaged input, no memory allocation, every knob does what its name says | passes |

## 7. Caveats

- The circuit rests on one drawing by a third party. We could not check it against the maker's or against a real unit.
- Nobody has judged it by ear yet.
- The real unit has more behind the Master: a way for each sound, common tone controls and line outputs. We have no values for them.
- The preamp heard on records of 1991 was an earlier one than the 3+ SE. We do not know what differs.

## 8. Sources

1. Drawing "CAE +SE3 Lead Mod" in the format of the program Celine, made by a hobbyist
2. [elektroda.pl, "Custom Audio Electronics guitarpreamp - CAE3+SE schemat"](https://www.elektroda.pl/rtvforum/topic1698143.html), about how the drawings on the net differ
3. Power amp: see [Banco Quádruplo](banco_quadruplo.md)
4. Tubes: see [Marechal 800-2203](marechal_800_2203.md)
