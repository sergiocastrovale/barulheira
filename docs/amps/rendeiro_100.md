# Rendeiro 100

<img src="images/rendeiro_100.webp" alt="Rendeiro 100" width="720">

Transistor head after the Randall RG100ES of 1985, 120 watts: field effect transistors instead of tubes, two channels, one of them with high gain. Origins are explained in the [index](../README.md).

## How to use it

The red channel is tight, dry and aggressive. The green one is a hard clean that breaks up when it is pushed.

- **Channels:** click the red or the green light. A right click has a third choice, both at once.
- **Gain and Master:** each channel has its own pair. Gain sets the distortion, Master the loudness.
- **PULL:** the small light above Treble. It gives the red channel more sustain and squashes it more, at a lower level. Turn its Master up.
- **Presence:** the brilliance on top, after the other tone controls.
- **Reverb:** springs, for both channels.
- **Scooped sound for metal:** Middle low, Bass and Treble high.

| To get | Channel | Gain / Master | Treble / Middle / Bass | More | Factory preset |
|---|---|---|---|---|---|
| Tight metal rhythm | Red | 70 / 30 % | 70 / 20 / 70 % | Presence 60 % | |
| Lead | Red | 85 / 60 % | 60 / 60 / 50 % | PULL, Reverb 20 % | |
| Clean | Green | 30 / 60 % | 50 / 50 / 50 % | Reverb 25 % | |
| Hard rock crunch | Green | 90 / 50 % | 60 / 60 / 50 % | | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Randall, RG100ES, head, board PCB 21 46B, drawing in revision A of September 1985 [1] |
| Years | The drawing is from 1985, the units on the photos from 1987 [3] [4] |
| Transistors | 2N5484 field effect transistors in the preamp, 2N6254 at the output, no tubes |
| Looks | Drawn after photos of a black one from 1987 [3]. The controls are the same as on a second one [4] |
| Cabinet it is meant for | Any of 4 or 8 Ω. It gets the [4x12 V30](../cabs/v30_4x12.md) |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power at 2 % distortion | 120 W into 4 Ω, 80 W into 8 Ω | [2] |
| Bass, Middle, Treble | 15 dB at 50 Hz, 10 dB at 600 Hz, 16 dB of treble | [2] |
| Presence | 15 to 18 dB | [2] |
| Supply of the power amp and of the preamp | 40 V up and down, 24 V | [1] |
| Gate and source behind the tone controls | 14 and 15 V, within 10 % | [1] |
| Drain and source of the first transistor | 15 and 1 V, within 10 % | [1] |
| Damping factor | 2 to 4 at 8 Ω | [2] |
| Size | 11 by 29 1/4 inches | [2] |

## 3. Circuit

All values: factory drawing [1].

| Part | Values | In our model |
|---|---|---|
| Input | 68 kΩ. The other jack is 6 dB quieter | the louder jack |
| Green, first transistor | 33 kΩ, 2.2 kΩ, 10 nF, 1 MΩ, 250 pF | yes |
| Green Gain | 50 kΩ with 5 nF across its upper half | yes |
| Green, second and third | 33 kΩ, 2.2 kΩ with 10 µF, 20 pF, then a follower with 4.7 kΩ | yes |
| Red, first transistor | the same with 0.47 µF at its source | yes |
| Red Gain | 50 kΩ with 22 kΩ and 5 nF across its upper half | yes |
| Red limiter | two zener diodes for 4 V against each other behind the follower | yes |
| Sustain boost, pull on Treble | switches two silicon diodes to ground, which limit at 0.6 V instead of 4 V | yes |
| Masters | 10 kΩ each, 2 nF across the red one | yes |
| Tone | 4.7 kΩ, 2 nF, 0.22 and 0.2 µF, 50 kΩ, 50 kΩ, 2 kΩ | yes |
| Presence | 2 kΩ with 0.1 µF behind one more follower | yes |
| Reverb | an op amp drives the springs, another one brings them back, 2 kΩ, 47 kΩ | yes |
| Power amp | nine transistors, 22 kΩ, 330 Ω, and 0.18 Ω below the speaker | in SPICE each one. In the plugin an op amp with the same gain, limits and supply |
| Send, return, line output, fan | | no |

- **No tubes, but built like a tube preamp.** Each field effect transistor stands where a triode would, so the red channel is two of them and a limiter.
- **The power amp follows the current** through the speaker more than the voltage across it. So the low resonance and the highs of the cabinet come out stronger, a little like with tubes.
- **The drawing and the manual disagree.** The manual names a damping factor of 2 to 4 at 8 Ω, and 250 mV for full power. The drawing gives neither. Owners and technicians found the feedback of the current in real ones [5] [6], so we follow the drawing.
- **The gate behind the tone controls** has 14 V on the drawing, but two equal resistors from 24 V give 12 V. We follow the resistors. The transistor only passes the sound on there, so nothing changes that one could hear.
- **R38** at the reverb is 47 kΩ here. A later drawing from 1997 has 4.7 kΩ there, and 0.22 Ω instead of 0.18 Ω below the speaker.

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Channel | footswitch | Red | shorts the channel that is not in use. "Both" is what the amp does without its footswitch | schematic; the lights as buttons are ours |
| Boost (PULL) | switch at the Treble knob | off | | schematic; the light as a button is ours |
| Green Gain, Red Gain | 50 kΩ | 50 and 60 % | 15 % at half | the curve is ours |
| Green Master, Red Master | 10 kΩ | 50 and 30 % | linear | the curve is ours |
| Treble, Middle | 50 and 2 kΩ | 60 and 40 % | linear | the curve is ours |
| Bass | 50 kΩ | 60 % | 15 % at half | the curve is ours |
| Presence | 2 kΩ | 50 % | linear | the curve is ours |
| Reverb | 2 kΩ | 0 % | linear | the curve is ours |
| Power | switch | on | takes the amp and its cabinet out | ours |

Defaults are ours.

The front follows the photos [3]: black covering with metal corners, a white cord around it, the grey panel below, ribbed black knobs. The name is our own, in a free font.

Level in dB for very quiet notes, through the 4x12 V30 with its microphone as preset, Reverb at 0. Red channel, every knob at 50 %:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| As above | -32.2 | 2.7 | 5.7 | 1.0 | 0.1 | 8.0 | 9.4 | -11.5 |
| Gain 25 / 100 % | -42.8 / -15.6 | -8.0 / 19.3 | -4.8 / 22.2 | -9.4 / 16.7 | -10.0 / 14.4 | -1.9 / 21.0 | -0.2 / 21.6 | -20.8 / -0.9 |
| Treble 0 / 100 % | -32.0 / -32.3 | 3.1 / 2.3 | 6.5 / 5.1 | 2.2 / 0.2 | -0.2 / 2.3 | 2.7 / 12.0 | 1.2 / 14.0 | -20.8 / -6.8 |
| Middle 0 / 100 % | -32.7 / -31.7 | 2.0 / 3.3 | 4.7 / 6.8 | -1.8 / 3.3 | -6.8 / 3.4 | 4.1 / 10.3 | 6.6 / 11.3 | -14.1 / -9.8 |
| Bass 0 / 100 % | -41.2 / -26.0 | -5.5 / 6.4 | -0.3 / 6.8 | -0.9 / 0.0 | 1.6 / -0.7 | 8.8 / 7.8 | 9.6 / 9.4 | -11.5 / -11.5 |
| Presence 0 / 100 % | -32.2 / -32.2 | 2.7 / 2.6 | 5.9 / 5.6 | 1.5 / 0.7 | 1.2 / 0.1 | 8.6 / 9.2 | 7.0 / 11.7 | -18.9 / -8.8 |

Green channel, every knob at 50 %:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| As above | -32.6 | 1.2 | 1.7 | -7.0 | -10.7 | -3.2 | -1.3 | -22.1 |
| Gain 25 / 100 % | -43.2 / -15.9 | -9.4 / 17.9 | -8.9 / 18.3 | -17.4 / 9.1 | -20.7 / 3.7 | -12.6 / 8.8 | -10.3 / 8.8 | -30.8 / -14.2 |

## 5. How our code models it

| File | Role |
|---|---|
| `amps/rendeiro_100/Rendeiro100Circuit.*` | The circuit |
| `amps/rendeiro_100/Rendeiro100.cpp` | Knobs, switches, layout |
| `render/amps/rendeiro_100.json` | The front |
| `core/dsp/Section.h` | Field effect transistors, diodes, limits of the op amps |
| `core/dsp/Springs.*` | The springs |

- The speaker is part of the power amp's section, because the current through it decides what the amp does next.
- The parts behind the followers are calculated apart from the channels. A rough copy of them loads each channel.
- 192 kHz inside, at 48 kHz. The springs run at an eighth of it.

| Constant | Value | Origin |
|---|---|---|
| 2N5484 | 1.9 mA/V², -1.1 V | between the limits of its data sheet, for the voltages and levels of the drawing |
| Zener diodes for 4 V | bend very softly: 22 Ω at 20 mA, 400 Ω at 1 mA | data sheet of the 1N749 |
| Supply | 42 V, 3.5 Ω, 6000 µF for each half | the drawing has 40 V and the capacitors; the ohms are ours, for the 80 and 120 W of the manual |
| Springs | a medium pan with a first coil of 600 Ω | the drawing only says "Type IV" |
| Highest and lowest volts at the speaker | see `Rendeiro100Circuit.cpp` | our SPICE model with every transistor |

At rest the first transistor has 13.5 V at its drain and 0.7 V at its source, the gate behind the tone controls 12.0 V, and the supply 41.8 V.

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "Rendeiro100", "Rendeiro100 circuit" and "Rendeiro100 cost". References from `tests/spice/rendeiro_100.py`, where ngspice solves the whole amp transistor by transistor, plucked notes.

| Case | Settings | Difference to SPICE | Test limit |
|---|---|---|---|
| green | Green, Gain 60, Master 50 % | -26.5 dB | -25 |
| red | Red, Gain 60, Master 20 % | -26.9 dB | -25.5 |
| boost | Red with PULL, Gain 80, Master 30 % | -22.5 dB | -21 |
| full | both channels, everything at 100 % | -25.5 dB | -24 |

| Check | Limit | Measured |
|---|---|---|
| Power into 8 Ω at 1 kHz, below 12 % distortion | 80 to 104 W | 94 W |
| Power at most | below 144 W | 129 W |
| At rest | the first transistor, the gate behind the tone controls and the supply, each within 0.1 V | passes |
| Calm without a signal | with every cabinet, three settings | passes |
| Unwanted sound, Both channels, everything at 100 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, 48 kHz | -46 / -35 / -27 dB | -56 / -42 / -50 dB |
| Every switch is quiet itself | -60 dB | passes |
| Every knob does what its name says | 2 dB | passes |
| CPU, stereo at 48 kHz, one amp with its cabinet | 25 % of one core | 8.0 % on Linux with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- Nobody has compared it with a real RG100ES, and nobody has judged it by ear yet.
- The curves of the knobs are not on the drawing. Neither are the exact field effect transistors: real ones differ a lot from each other, even in the same amp.
- How much the supply gives in under load is an estimate from the powers in the manual.
- The differences to SPICE are larger than for our tube amps. They are mostly in the soft zener diodes of the red channel and in the followers.
- **The sources contradict each other** about the damping factor, the voltage behind the tone controls and R38. Section 3 says what we took and why.
- In the plugin the power amp is an op amp with the limits of our SPICE model, not every transistor.

## 8. Sources

1. Randall, factory drawing of the RG80ES and RG100ES, PCB 21 46B, revision A, September 1985: https://el34world.com/charts/Schematics/files/Randall/Randall_rg80_100_guit_amp.pdf
2. Randall, owner's manual of the RG80ES and RG100ES: https://library.mikesservers.com/R/Randall/RG80ES-RG100ES-OwnersManual.pdf
3. True Tone Music, photos of a black RG100ES of 1987: https://www.truetonemusic.com/products/used-1987-randall-rg100-es-guitar-amp-head-black
4. Cream City Music, photos of an RG100ES of 1987 in snakeskin: https://www.creamcitymusic.com/vintage-randall-rg100es-120w-amp-head-snakeskin-1987/
5. GroupDIY, repair of an RG80-112SC with the same power amp: https://groupdiy.com/threads/randall-rg80-112sc-hum-solved.63366/
6. SSGuitar, threads about the feedback of these amps: https://www.ssguitar.com/index.php?topic=2324.30 and https://www.ssguitar.com/index.php?topic=3467.0
