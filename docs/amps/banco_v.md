# Banco V

<img src="images/banco_v.webp" alt="Banco V" width="720">

Guitar amp after the Mesa/Boogie Mark V, 90 watts. Origins are explained in the [index](../README.md).

## How to use it

Three channels with six knobs each, and three modes in each channel. Nine sounds, from a Fender-like clean one to the leads of the Mark IIC+ and Mark IV.

- **Place:** after overdrives and fuzz, before delay and reverb.
- **The lights next to the knobs** choose the channel. The switch at its top left picks the mode.
- **Channel 1:** Clean, Fat with more bass, Tweed with a tube driven hard. **Channel 2:** Edge, Crunch, and Mark I, which is thick and singing. **Channel 3:** IIC+, Mark IV, Extreme.
- **The order of the tone controls matters.** In channel 3 they come before most of the gain. So Treble is a second gain knob, and Bass above 40 % turns to mud. Bring the bass back with the equalizer behind the distortion.
- **Equalizer:** each channel takes the five sliders or a fixed curve with its own Depth. The classic setting is a V: 80 and 6600 Hz up, 750 Hz down.
- **45 W** switches the inner pair of power tubes off. **Triode** makes the outer pair softer, in channel 3 only.
- Low Cut of the cabinet at 70 to 90 Hz keeps low tunings clear.

| To get | Channel, mode | Gain | Tone | Master | Equalizer |
|---|---|---|---|---|---|
| Clean | 1, Clean | 50 % | Treble 55, Mid 50, Bass 40 % | 60 % | off |
| Classic rock | 2, Crunch | 60 % | Treble 55, Mid 55, Bass 35 % | 45 % | off |
| Heavy rhythm | 3, Mark IV | 60 % | Treble 70, Mid 40, Bass 25 % | 45 % | 70, 55, 25, 55, 70 % |
| Lead | 3, IIC+ | 70 % | Treble 75, Mid 50, Bass 20 % | 50 % | fixed curve, Depth 40 % |

## 1. Exact model

| | |
|---|---|
| Maker and model | Mesa/Boogie, Petaluma, USA, Mark Five, 90 watt head with four 6L6GC |
| Year | Sold from 2009 on. The drawings are of 10 March 2009 |
| Circuit we follow | Mesa's drawings "Mark V", board MARKV-1, eight pages [1] |
| Tubes | Seven 12AX7, four 6L6GC, one 5U4GB |
| Looks | Drawn after photos of a black head from 2010 [2]: three blocks of six knobs, five sliders. The panel is a little higher than the real one, so that its small switches can be hit |
| Cabinet it is meant for | 8 or 4 ohms, [4x12 V30](../cabs/v30_4x12.md) here |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 90, 45 or 10 W for each channel | manual [3] |
| Supplies at rest | 448, 445, 376 to 410, 334 to 405 V, by channel | drawing [1] |
| Bias | -51 V | drawing [1] |
| 45 W | Two of the four tubes | manual [3] |
| Triode or Pentode | For the outer tubes of channel 3 at 90 W. Triode is how the first IIC+ were wired | manual [3] |

## 3. Circuit

All values: drawings [1], unless noted.

### Up to the second tube

| Part | Value | Function | In our model |
|---|---|---|---|
| V1a, R4, R5, R2, C1 | 12AX7, 100 kΩ or 150 kΩ, 1.5 kΩ, 0.47 µF | First tube, for all channels | yes |
| C2 with J175A | 15 µF | More bass in some modes | yes |
| Channel 1: C4, R7, C5, C6, R6, C3 | 250 pF, 100 kΩ, 100 nF, 47 nF, 82 kΩ, 150 nF | Tone controls in front of Gain, like a Fender | yes |
| Channel 1: Gain, C7, R216, R110 | 1 MΩ, 120 pF, 100 kΩ, 475 kΩ | | yes |
| Channel 2: C7A, R8, R9, C8A | 5 nF, 220 kΩ, 1 MΩ, 500 pF | In front of Gain | yes |
| Channel 2: V2a, R11, R19, R20, C12, C13 | 12AX7, 100 kΩ, 1.5 kΩ twice, 15 µF, 0.22 µF | Extra tube, less gain in Edge | yes |
| Channel 2: R212, R12, C8 to C11A, R207 | 150 kΩ, 100 kΩ, 500 pF, 250 pF, 47 nF, 100 nF, 15 kΩ | Tone controls behind Gain, changed in each mode | yes |
| Thick: R13 | 10 MΩ | Takes C8 away in Mark I | yes |
| Channel 3: C14, C15, R27, C16, C17 | 250 pF, 750 pF, 100 kΩ, 100 nF, 47 nF | Tone controls in front of Gain | yes |
| Channel 3: C18, R22 to R25 | 180 pF, 386 kΩ, 570 kΩ | Lets the highest notes past Treble | yes |

### From the second tube to the equalizer

| Part | Value | Function | In our model |
|---|---|---|---|
| V1b, R27, R26, C19, C20 | 12AX7, 100 kΩ, 1.5 kΩ, 15 µF, 47 nF | Second tube | yes |
| R30 to R34, C22, C23, C118 | 475 kΩ, 3.3 MΩ, 2.2 MΩ, 680 kΩ, 500, 20 and 180 pF | The way to V3a, a different one in Clean, Tweed and the others | yes |
| R51, Gain, R52, C35, V5a, R54, C36 | 680 kΩ, 1 MΩ, 475 kΩ, 120 pF, 12AX7, 82 kΩ, 2.2 µF | First extra tube of channel 3 | yes |
| C37, R55, R56, C38, C39, V4b, R40, R57 | 20 nF, 270 kΩ, 68 kΩ, 1 nF, 120 pF, 12AX7, 270 kΩ, 3.3 kΩ | The second one | yes |
| Bright: C40 with J175J | 0.22 µF | More highs in channel 3 | yes |
| R39, C27, R36 to R38, C24 to C26 | 220 kΩ, 250 pF, 3.3 MΩ, 87 kΩ, 20 pF, 547 pF | Channel 3 to V3a | yes |
| V3a, R43, R44, C31, C32 | 12AX7, 100 kΩ, 1.5 kΩ, 100 µF, 2.2 µF | For all channels | yes |
| Channel 1: V3b, R68, R67, R98, R137 | 12AX7, 47 kΩ, 150 kΩ twice, 1 kΩ | Bold puts R98 beside R67 | yes |
| Channel 2: R65, C105, R185, R186, Master | 220 kΩ, 1 nF, 150 kΩ, 330 kΩ, 1 MΩ | No further tube | yes |
| Channel 3: V6a, R45 to R49, R210, C44, C42 | 12AX7, 47 kΩ, 150 kΩ, 4.7 kΩ, 3.3 kΩ, 120 pF, 15 µF | | yes |
| Four 1N4744 | 15 V | Limit what goes to the equalizer | yes |

### Behind the preamp

| Part | Value | Function | In our model |
|---|---|---|---|
| Q1 to Q4 | MPSA06, MPSA56 | Follower and amplifier of the equalizer | as an ideal amplifier with their limits |
| Five sliders, L1 to L5 | 50 kΩ, 1 H to 33 mH with 3.3 µF to 33 nF | Five resonant circuits | yes |
| Fixed curve, Depth | resistors, 10 kΩ | The same without the sliders | yes |
| Reverb: V4a, V5b | 12AX7, three springs | Its knobs are at the back of the real one | yes, one knob for the channel that is on |
| Effects loop, Output, Solo | V6b | | no, as if switched off. Reverb and Triode have their place on our front |
| V7, R100 to R104 | 12AX7, 82 kΩ, 91 kΩ, 470 Ω, 22 kΩ, 3.3 kΩ, 1.5 kΩ | Phase inverter | yes |
| R103, C59, R106, C111, C60 | 56 kΩ, 5 nF, 3.3 kΩ, 500 pF, 100 nF | Feedback from the 4 ohm winding. Nearly gone in Extreme | yes |
| Presence, three times | 250 kΩ | Treble in the feedback | yes |
| Inner tubes | two 6L6GC, 2.2 kΩ at the grid | Lose their cathodes at 45 W | yes |
| Outer tubes | two 6L6GC, 150 kΩ and 2.2 MΩ at the grid | Lower bias, pentode or triode | yes |
| Supply | 110 µF, choke, 30 µF, 5.6 kΩ, 33 µF, 1 kΩ, 33 µF | Four stages. Channels 2 and 3 change their resistors | yes |
| Mains transformer, diodes | | Voltage falls while the amp plays loud | as 100 Ω |
| 10 W, tube rectifier, Variac, EL34 | | | no |
| Hum of the mains | | | no |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Gain, three times | 1 MΩ | 50, 60, 60 % | 15 % at half | drawing |
| Master 1, Master 3 | 100 kΩ | 60, 45 % | resistance, 15 % at half | drawing |
| Master 2 | 1 MΩ | 45 % | 15 % at half | drawing |
| Treble, three times | 250, 250, 200 kΩ | 55, 55, 70 % | 15 % at half | drawing |
| Mid, three times | 10 kΩ | 50, 55, 40 % | 15 % of the resistance at half | drawing |
| Bass, three times | 250 kΩ | 40, 35, 25 % | 15 % of the resistance at half | drawing |
| Presence, three times | 250 kΩ | 45, 45, 40 % | 15 % of the resistance at half | its value is not printed |
| Reverb, three times | not printed | 20, 0, 0 % | 15 % at half | ours |
| Five sliders | 50 kΩ | 70, 55, 25, 55, 70 % | flat at 50 % | drawing |
| Depth, three times | 10 kΩ | 50, 50, 60 % | linear | drawing |
| Mode, three times | switch | Clean, Crunch, Mark IV | | drawing, manual |
| Bold, Thick, Bright | switch | off | | drawing |
| 45 W, three times | switch | off | | drawing |
| Triode | switch | off | | drawing |
| Channel | the three lights | 3 | | ours. The real one has a switch and a foot switch |
| Power | switch | on | takes the amp and its cabinet out | ours |

Defaults are ours. Painted, but without a function: Standby.

Level in dB for very quiet notes, through the usual cabinet with its microphone as preset. Knobs at 50 %, Reverb at 0 %, no equalizer.

Channel 3, Mark IV:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | 11.3 | 41.8 | 46.0 | 37.1 | 48.2 | 59.3 | 59.2 | 33.4 |
| Bass 0 / 100 % | -10.5 / 18.6 | 24.2 / 45.5 | 37.2 / 46.9 | 42.8 / 31.2 | 50.1 / 48.0 | 59.7 / 59.3 | 59.3 / 59.2 | 33.3 / 33.4 |
| Mid 0 / 100 % | 11.0 / 12.6 | 41.3 / 43.9 | 45.3 / 49.3 | 34.1 / 45.4 | 48.0 / 49.5 | 59.3 / 59.7 | 59.2 / 59.4 | 33.4 / 33.4 |
| Treble 0 / 100 % | 11.5 / 6.7 | 42.4 / 38.5 | 47.2 / 47.5 | 33.2 / 52.3 | 46.2 / 55.9 | 58.8 / 62.0 | 59.1 / 58.5 | 33.4 / 30.7 |
| Presence 0 / 100 % | 11.5 / 7.1 | 40.6 / 41.9 | 44.5 / 47.2 | 35.8 / 37.8 | 46.8 / 48.6 | 55.9 / 61.9 | 51.7 / 62.5 | 20.8 / 36.6 |
| Bright | 2.9 | 36.5 | 43.0 | 37.1 | 50.0 | 63.6 | 62.9 | 37.1 |
| IIC+ | 5.6 | 34.9 | 38.3 | 29.1 | 40.5 | 51.6 | 51.7 | 26.0 |
| Extreme | 9.3 | 44.6 | 48.9 | 39.2 | 49.6 | 61.8 | 60.7 | 32.9 |
| 80 Hz 100 % | 18.1 | 55.5 | 53.9 | 40.2 | 48.6 | 59.3 | 59.0 | 33.0 |
| 240 Hz 100 % | 10.1 | 43.8 | 52.8 | 49.9 | 52.9 | 60.4 | 58.9 | 32.5 |
| 750 Hz 0 % | 10.9 | 41.2 | 43.6 | 30.9 | 39.5 | 54.4 | 57.4 | 32.9 |
| 2200 Hz 100 % | 2.2 | 34.9 | 40.9 | 34.8 | 51.0 | 64.6 | 62.3 | 34.9 |
| 6600 Hz 100 % | 5.3 | 36.5 | 41.3 | 33.2 | 44.3 | 59.8 | 63.9 | 38.1 |
| Fixed curve, Depth 100 % | 12.7 | 48.2 | 47.4 | 31.4 | 44.5 | 62.6 | 63.2 | 35.3 |

The gain is so high here that even these notes are already limited. So the table shows less of each knob than quiet notes would.

The other channels:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| Clean | -22.6 | 4.3 | 6.5 | -1.0 | -4.8 | 6.9 | 12.8 | -2.9 |
| Clean, Bold | -20.1 | 7.2 | 9.6 | 2.1 | -1.5 | 10.4 | 16.5 | 0.9 |
| Fat | -13.0 | 11.7 | 11.1 | 0.4 | -5.8 | 5.3 | 11.8 | -3.3 |
| Tweed | -4.0 | 21.0 | 20.6 | 10.1 | 4.2 | 15.6 | 22.4 | 7.7 |
| Edge | -25.8 | -0.9 | 1.0 | -2.9 | 2.5 | 14.6 | 18.4 | -1.8 |
| Crunch | -17.3 | 9.5 | 12.7 | 7.6 | 8.9 | 14.9 | 13.1 | -10.7 |
| Mark I | 1.7 | 25.4 | 23.4 | 12.2 | 11.6 | 17.8 | 17.6 | -4.4 |
| Mark I, Thick | 1.3 | 25.0 | 24.6 | 20.5 | 19.4 | 22.1 | 19.4 | -3.8 |

## 5. How our code models it

| File | Role |
|---|---|
| `amps/banco_v/BancoVCircuit.*` | The circuit |
| `amps/banco_v/BancoV.cpp` | Knobs, layout |
| `render/amps/banco_v.json` | The front |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h` | As for [Marechal 800-2203](marechal_800_2203.md) |

- The circuit is cut in front of the grids, and what a tube does to the one before it is predicted for the next step.
- Only the parts of the channel that is on are calculated.
- Channel 1, channel 3 and each mode of channel 2 rest at voltages of their own. All five are found at the start, so that nothing thumps when the relays move. Ours fades out in 5 ms, waits 15 and comes back in 5.
- The inner and the outer pair of power tubes are two devices on the same transformer. Each has its own grids.
- The feedback from the speaker is predicted for the next step, as in [Marechal 1959](marechal_1959.md). Below 50 % Presence there is more feedback, and the prediction is damped more, or the amp would whistle at 10 to 20 kHz.
- 192 kHz inside, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| 12AX7 | ECC83 of [Marechal 800-2203](marechal_800_2203.md) | see there |
| 6L6GC | See [Fenda Dupla](fenda_dupla.md) | see there |
| Output transformer | 2000 Ω from anode to anode, coils and wire of a Hammond 1750U, scaled, 2 nF | ours, as Mesa's other ones for four 6L6GC |
| J175 | 100 Ω when on | data sheet, 125 Ω at most |
| Current at rest | 41.5 mA for each power tube | result of Mesa's -51 V |

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "BancoV", "BancoV circuit" and "BancoV cost". References from `tests/spice/banco_v.py`, where ngspice solves the whole amp at once without its springs, plucked notes.

| Case | Note, peak voltage | Settings | Difference to SPICE |
|---|---|---|---|
| clean | 196 Hz, 0.1 V | Fat: Treble 60, Bass 40, Master 60 | -44.6 dB |
| tweed | 110 Hz, 0.3 V | Tweed, Bold, 45 W: Gain 90, Treble 70, Bass 30, Master 70 | -24.0 dB |
| crunch | 110 Hz, 0.15 V | Crunch: Gain 70, Treble 60, Bass 40 | -40.9 dB |
| mark1 | 196 Hz, 50 mV | Mark I, Thick: Gain 70, Bass 20 | -33.7 dB |
| iic | 196 Hz, 50 mV | IIC+, Bright, Triode: Gain 70, Treble 70, Mid 40, Bass 30, sliders as a V | -26.2 dB |
| iv | 110 Hz, 0.1 V | Mark IV: Gain 60, Treble 70, Mid 40, Bass 30, fixed curve with Depth 70 | -34.3 dB |
| full | 110 Hz, 0.2 V | Extreme, Bright: Gain and Master 100, Treble 80, Mid 60, Presence 90 | -30.7 dB |

Knobs that are not named are at 50 %.

| Check | Limit | Measured |
|---|---|---|
| Supplies at rest, against the drawing | | 447.5, 445.8, 373 to 410, 335 to 404 V |
| Power at 1 kHz, below 12 % distortion | around 90 W | 103 W, 37 W at 45 W |
| Power at most | | 145 W, 58 W at 45 W, 100 W with Triode |
| Unwanted sound, Mark IV with every knob at 100 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, every rate, without a cabinet | -34.5 / -28 / -25.5 dB | -35.3 / -28.9 / -27.8 dB at worst, at 44.1 kHz |
| Click when channel, mode or a switch changes | -44 dB | -49 dB at worst, Bright |
| CPU, stereo at 48 kHz, without a cabinet | 25 % of one core | 19 % on Linux with AVX2 |
| Silence after a loud note, every cabinet, Bass and Master of channel 3 up to 40 % | below -90 dB | passes |
| Also | silence, stereo against mono, block sizes, damaged input, no memory allocation, every knob does what its name says | passes |

## 7. Caveats

- Nobody has compared it with a real one, and nobody has judged it by ear yet.
- With much Gain, Bass and Master in channel 3 the amp swings by itself at 20 to 45 Hz after a loud note and does not stop. The drawn circuit does the same in SPICE, because V5a, V4b, V3a, V6a and the phase inverter share one supply. Bass at 40 % and Master at 50 % stay quiet with every Gain, as long as the 80 Hz slider is not at the top.
- Treble hardly changes notes above 3 kHz in channel 3, because C18 takes them past it. It changes the mids and the gain.
- The drawing does not say in which modes the transistors J175A, J175B and J175C are on. Ours: 15 µF and 100 µF in Fat, Tweed and Mark I, 2.2 µF in Clean, Edge, Crunch, Mark IV and Extreme, none of them in IIC+.
- The drawing puts the inner tubes on taps of the output transformer and gives no numbers. Ours are all on the whole winding.
- Owners say that amps made from 2010 on have slightly different tone controls in channel 3 [5].
- Extreme is louder than the other modes, because it has nearly no feedback.
- For the sound of an old Mark IIC+ switch Triode on. See also [Banco 2C+](banco_2c.md), which follows the drawing of that amp.
- The case Tweed agrees less with SPICE than the others. V3b is driven far into its limits there, and small differences in time grow.

## 8. Sources

1. Mesa/Boogie, drawings "Mark V", 10 March 2009: https://el34world.com/charts/Schematics/files/Mesa_boogie/Mesaboogiemark_v.pdf
2. Photos: https://www.bonedo.de/artikel/mesa-boogie-mark-v-head/
3. Mesa/Boogie, manual: https://images.thomann.de/pics/prod/224040_manual.pdf
4. Premier Guitar, review: https://www.premierguitar.com/gear/mesa-boogie-mark-v-amp-review
5. Later tone controls: https://boogieforum.com/threads/mark-v-90-watt-tube-rolling.87191/
6. Output transformer: Hammond 1750U, see [Marechal 1959](marechal_1959.md)
7. Tubes: see [Marechal 800-2203](marechal_800_2203.md) and [Fenda Dupla](fenda_dupla.md)
