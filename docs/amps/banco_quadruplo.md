# Banco Quádruplo

<img src="images/banco_quadruplo.webp" alt="Banco Quádruplo" width="720">

Guitar amp after the Mesa/Boogie Quad Preamp with one side of a Mesa/Boogie 2:90 behind it, 90 watts. Origins are explained in the [index](../README.md).

## How to use it

Two Mesa amps of the eighties in one rack: channel 1 is close to a Mark IIC, channel 2 to a Mark III, says the maker [2]. Each has a rhythm and a lead sound, its own knobs and its own graphic equalizer.

- **Place:** after overdrives and fuzz, before delay and reverb.
- **Mode:** the four red lights in the middle. Rhythm 1, Rhythm 2, Lead 1, Lead 2. Rhythm 1 is the clean one, Rhythm 2 is already dirty, the leads have far more gain than most amps.
- **Volume:** gain of both sounds of a channel. **Lead Drive:** gain of the lead tubes. **Lead Master:** level of the lead sound, works only there. **Master:** level of the channel.
- **Treble, Bass, Middle:** they come before nearly all the gain. Keep Bass low when Volume is high.
- **Equalizer:** as on [Banco 2C+](banco_2c.md). Its switch puts it into the rhythm sound, into the lead sound, or takes it out. The light shows when it is heard.
- **Pull:** on the original you pull a knob for these. Here you click the word above it. Bright, Treble Shift (more mids and gain; in channel 1 only with Lead), Bass Shift, Deep, Lead Bright.
- **Output:** how hard the power amp works, for all four. The manual advises 20 to 40 %. **Presence:** treble of the power amp. **Reverb:** for both channels.

| To get | Mode | Volume, Treble, Bass, Middle | Drive, Lead Master, Master | Equalizer | Factory preset |
|---|---|---|---|---|---|
| The maker's channel 1, Bright and Deep on | Lead 1 | 67, 60, 30, 50 % | 60, 30, 50 % | Lead: 75, 60, 25, 60, 75 % | |
| The maker's channel 2, Deep on | Rhythm 2 | 80, 75, 45, 40 % | 45, 30, 40 % | Rhythm: the same | |
| Clean with sparkle, Bright on | Rhythm 1 | 45, 60, 30, 50 % | Master 60 % | off | |
| Under a distortion pedal, 1991, Bright on | Rhythm 1 | 60, 60, 30, 80 % | Master 50 % | Rhythm: 76, 28, 50, 88, 78 % | Scent of Teen Soul |

## 1. Exact model

| | |
|---|---|
| Maker and model | Mesa/Boogie Quad Preamp, of the late eighties, into one side of a Mesa/Boogie Simul-Class 2:Ninety. The Quad was made for the 295 and the Strategy 400 [2]; the 2:90 followed them |
| Circuit we follow | Mesa's drawing of the Quad [1] and of the 2:90, board SC290C [3]. Where the first cannot be read or shows nothing, Mesa's drawing of the Studio Preamp [4], a sister with one channel |
| Tubes | Quad: ECC83 only. 2:90, one side: two ECC83, four 6L6GC |
| Looks | Drawn after photos of a used Quad Preamp [5], in a black rack case. The names are our own |
| Cabinet it is meant for | 16 ohms, [4x12 Vintage 30](../cabs/v30_4x12.md) here |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Power | 90 W per side | the name of the power amp, 2:Ninety |
| Channels | Two, with two modes and a five band equalizer each | manual [2] |
| Reverb | Two tanks of different sizes, three springs each | manual [2] |
| Bias of the power tubes | -52 V | drawing [3] |

## 3. Circuit

Values of the preamp: drawing [1], those of the power amp: drawing [3], unless noted.

### Each channel

| Part | Value | Function | In our model |
|---|---|---|---|
| First tube | ECC83, 150 kΩ, 1.5 kΩ, 0.47 µF and 15 µF over Bass Shift, 22 kΩ | | yes |
| Tone controls | 250 pF, 750 pF (channel 1) or 500 pF (2) over Treble Shift, 100 kΩ, 0.1 µF, 47 nF, 250 kΩ, 250 kΩ, 10 kΩ | Treble, Bass, Middle | yes |
| Volume | 1 MΩ, 120 pF over Bright | | yes |
| Second tube | ECC83, 100 kΩ, 1.5 kΩ, 15 µF, 47 nF | | yes |
| Lead Drive | 1 MΩ, 475 kΩ | From the second tube | yes |
| First lead tube | ECC83, 82 kΩ, 1.5 kΩ, 2.2 µF (channel 1) or 3.3 µF (2); 20 nF, 270 kΩ, 68 kΩ, in channel 2 with 1 nF | | yes |
| Second lead tube | ECC83, 270 kΩ, 3.4 kΩ with 0.47 µF (channel 1) or 3.9 kΩ with 1 µF (2), over Lead Bright, 22 kΩ; in channel 2 with 1 nF at its anode | | yes |
| Behind it | 47 nF, 150 kΩ with 250 pF, 100 kΩ with 500 pF | | yes. Resistors and 47 nF: drawing [4]. The small capacitors: Mark IIC+ |
| Third tube | ECC83, 100 kΩ, 1.5 kΩ, 47 nF; in channel 2 with 0.47 µF at its cathode | | yes |
| Master | 1 MΩ, Lead Master 250 kΩ to ground | | yes. Both pots: drawing [4] |
| Equalizer | Transistors and five resonant circuits, as in [Banco 2C+](banco_2c.md) | | yes, as an ideal amplifier that clips at +32 and -16 V |
| Optocouplers | | Switch between rhythm and lead, Treble Shift, equalizer | yes, 250 Ω lit and 50 MΩ dark, within 10 ms |

### Both channels

| Part | Value | Function | In our model |
|---|---|---|---|
| Mixer | 2.2 MΩ (channel 1), 3.3 MΩ (2), 330 kΩ from the reverb, 150 kΩ | | yes |
| V14 | ECC83, 220 kΩ, 1.5 kΩ with 2.2 µF; a cathode follower with 100 kΩ | | yes |
| Deep | 15 µF at the cathode of V14 | More bass | yes, but it is on no drawing. See Caveats |
| Reverb | 330 kΩ (channel 1) or 680 kΩ (2), 475 kΩ, ECC83 with 3.4 kΩ, 2 nF; springs; ECC83, 100 kΩ, 1.5 kΩ; 250 kΩ | | yes, with one spring of each tank. 2 nF: drawing [4] |
| Effects loop | 22 kΩ, 10 kΩ, 22 kΩ, 5.6 kΩ | Nothing is plugged in, switch at line level | yes. The drawing seems to say 56 kΩ, but [4] has 5.6 kΩ at that place |
| V22 | ECC83, 120 kΩ, 1 kΩ, 2.2 µF, 0.1 µF, 10 kΩ, Output | | yes |

### Power amp

| Part | Value | Function | In our model |
|---|---|---|---|
| Input | 4.7 kΩ, 1.5 kΩ | Switch at "line" | yes |
| V1 | ECC83, 120 kΩ, 1 kΩ, 15 µF, 47 nF, 22 kΩ, Level 250 kΩ | | yes, Level fully up |
| Phase inverter | ECC83, 68 kΩ, 100 kΩ, 470 Ω, 22 kΩ, 150 kΩ, 0.1 µF | | yes. 68 kΩ is smudged. It fits the printed voltages |
| Feedback and Presence | 0.1 µF, 3.3 kΩ with 3 nF, 250 kΩ, 56 kΩ, 15 kΩ with 5 nF; 1.5 kΩ, 3.3 kΩ with 47 nF | From the 8 ohm winding | yes |
| Power tubes | four 6L6GC, 470 Ω at each screen, 1.5 kΩ, 260 pF between the sides | | yes, all four in one class |
| Supply | 220 µF, choke, 30 µF, 2.7 kΩ, 30 µF | | yes, choke 5 H and 230 Ω |
| Mains transformer, diodes | | Voltage falls while the amp plays loud | as 100 Ω |
| Deep, Modern and Half Drive of the 2:90, the second side of both, hum of the mains | | | no |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Volume 1, 2 | 1 MΩ | 67, 80 % | 15 % at half | drawing; the taper is ours |
| Treble 1, 2 | 250 kΩ linear | 60, 75 % | divider | drawing |
| Bass 1, 2 | 250 kΩ | 30, 45 % | 15 % of the resistance at half | drawing; the taper is ours |
| Middle 1, 2 | 10 kΩ linear | 50, 40 % | resistance | drawing |
| Master 1, 2 | 1 MΩ | 50, 40 % | 15 % at half | drawing [4]; the taper is ours |
| Lead Drive 1, 2 | 1 MΩ | 60, 45 % | 15 % at half | drawing; the taper is ours |
| Lead Master 1, 2 | 250 kΩ | 30 % | 15 % of the resistance at half | drawing [4]; the taper is ours |
| Sliders | 50 kΩ | 75, 60, 25, 60, 75 % | as on [Banco 2C+](banco_2c.md) | see there |
| Reverb | 250 kΩ | 20 % | see [index](README.md) | drawing |
| Output | 100 kΩ | 30 % | 15 % at half | ours, an estimate |
| Presence | 250 kΩ | 45 % | 15 % of the resistance at half | drawing [3]; the taper is ours |
| Mode | foot switch | Rhythm 2 | | manual |
| Bright, Treble Shift, Bass Shift, Deep, Lead Bright, 1 and 2 | switches | Bright 1 and both Deep on | | manual |
| Equalizer 1, 2 | three positions | Lead, Rhythm | | manual |
| Power | switch with a light | on | takes the amp and its cabinet out | ours |

The defaults of the knobs come from the settings that the manual recommends [2], those of the sliders from the "V" it describes.

The real Quad has a second Output knob for its second side. In its place is the Presence of the power amp, which is a separate box on the original.

Level in dB for very quiet notes, through the usual cabinet with its microphone as preset. Every other knob at 50 %, sliders in the middle, Presence and Reverb at 0 %, all switches off.

Channel 1, rhythm:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| All at 50 % | -24.7 | 0.2 | 2.6 | -2.1 | 1.1 | 10.7 | 12.9 | -8.4 |
| Bass 0 / 100 % | -37.0 / -18.4 | -10.4 / 2.9 | -3.8 / 2.2 | -1.9 / -3.9 | 2.4 / 0.8 | 11.1 / 10.7 | 13.1 / 12.9 | -8.3 / -8.4 |
| Middle 0 / 100 % | -26.0 / -23.6 | -1.3 / 1.4 | 0.3 / 4.4 | -7.4 / 1.0 | -1.2 / 3.0 | 9.6 / 11.7 | 12.1 / 13.7 | -9.1 / -7.7 |
| Treble 0 / 100 % | -24.0 / -25.3 | 1.0 / -0.5 | 3.9 / 1.8 | -0.8 / -0.1 | -4.2 / 5.8 | -1.4 / 15.7 | -2.8 / 18.3 | -25.4 / -2.7 |
| Bright | -24.7 | 0.2 | 2.6 | -1.9 | 1.9 | 13.2 | 18.5 | 0.9 |
| Bass Shift | -18.1 | 6.8 | 8.2 | 1.4 | 2.6 | 11.2 | 13.1 | -8.3 |
| Deep | -22.4 | 1.2 | 2.9 | -2.0 | 1.1 | 10.7 | 12.9 | -8.4 |
| Presence 100 % | -24.9 | 4.0 | 8.0 | 2.5 | 6.8 | 18.7 | 23.4 | 3.9 |
| Volume 100 % | -8.2 | 16.6 | 19.0 | 14.3 | 17.5 | 27.0 | 29.3 | 9.0 |
| Equalizer 75, 60, 0, 60, 75 % | -21.2 | 3.2 | 3.7 | -6.2 | -9.4 | 8.5 | 14.7 | -5.4 |

The other three sounds:

| Setting | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| Lead 1 | -1.0 | 27.0 | 31.3 | 27.3 | 30.6 | 39.4 | 39.6 | 14.6 |
| Lead 1, Treble Shift | -1.1 | 26.7 | 32.7 | 35.6 | 39.2 | 44.3 | 41.6 | 15.3 |
| Lead 1, Lead Bright | -0.9 | 28.6 | 35.8 | 34.1 | 38.6 | 47.7 | 48.0 | 23.2 |
| Lead 1, Lead Drive 100 % | 16.9 | 44.6 | 49.3 | 45.5 | 48.6 | 57.6 | 57.9 | 33.6 |
| Rhythm 2 | -8.9 | 16.1 | 19.1 | 15.3 | 16.5 | 21.2 | 17.9 | -7.1 |
| Rhythm 2, Treble Shift | -9.1 | 15.6 | 19.3 | 21.5 | 23.9 | 25.6 | 19.8 | -6.5 |
| Rhythm 2, Bright | -8.9 | 16.1 | 19.2 | 15.5 | 17.4 | 23.7 | 23.5 | 2.1 |
| Lead 2 | 0.7 | 28.4 | 33.0 | 30.3 | 33.9 | 39.8 | 33.3 | -0.5 |
| Lead 2, Treble Shift | 0.6 | 28.0 | 33.2 | 36.6 | 41.3 | 44.2 | 35.1 | 0.1 |
| Lead 2, Lead Bright | 3.1 | 33.5 | 40.3 | 38.6 | 43.4 | 50.8 | 46.4 | 14.4 |

A note of 0.2 V at the default knobs peaks at -16.3 dBFS in Rhythm 1, -15.9 in Rhythm 2, -17.1 in Lead 1 and -17.6 in Lead 2.

## 5. How our code models it

| File | Role |
|---|---|
| `amps/banco_quadruplo/QuadChannel.*` | One channel, with the parts of the first or the second |
| `amps/banco_quadruplo/BancoQuadruploCircuit.*` | Mixer, reverb, power amp |
| `amps/banco_quadruplo/BancoQuadruplo.cpp` | Knobs, layout |
| `render/amps/banco_quadruplo.json` | The front |
| `core/dsp/Tube.h`, `core/dsp/PowerAmp.h`, `core/dsp/Section.h` | As for [Marechal 800-2203](marechal_800_2203.md) |
| `core/dsp/Springs.h` | The reverb, see [index](README.md) |

- A channel is cut in front of the grids and in front of the transistors, but not between the second tube and the first lead tube. With Lead Drive up nothing stands between them, and calculated one after the other they oscillated at 6 to 11 kHz.
- Only the channel that is heard is calculated. A change of channel fades out in 5 ms, starts the other one at rest, and waits 30 ms.
- The preamp has its own supply, which nothing pulls down. It is a constant 450 V.
- 192 kHz inside, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| ECC83, 6L6GC | As in [Banco 2C+](banco_2c.md) | see there |
| Output transformer | 2000 Ω from anode to anode, coils and wire of a Hammond 1750U scaled to that, 2 nF | ours, as for the other Mesa amps |
| Idle voltages | 456, 453 and 441 V | drawing [3] |
| Springs | 29 and 41.1 ms | ours, an estimate for a short and a long tank |
| Mains transformer and diodes, choke | 100 Ω; 5 H, 230 Ω | ours, an estimate |

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "BancoQuadruplo", "BancoQuadruplo circuit" and "BancoQuadruplo cost". References from `tests/spice/banco_quadruplo.py`, where ngspice solves the whole amp at once, plucked notes, without reverb.

| Case | Note, peak voltage | Settings | Difference to SPICE |
|---|---|---|---|
| rhythm1 | 196 Hz, 50 mV | Bright, Bass Shift: Volume 60, Treble 60, Bass 30, Master 60, Output 40 | -32.3 dB |
| lead1 | 196 Hz, 50 mV | Bright, Treble Shift, Deep: Volume 67, Treble 60, Bass 30, Drive 60, Lead Master 40, Output 40, EQ 80 60 25 60 75 | -29.9 dB |
| rhythm2 | 110 Hz, 0.1 V | Treble Shift, Deep: Volume 90, Treble 80, Middle 40, Master 60, Output 40, Presence 70, the same EQ | -20.2 dB |
| lead2 | 110 Hz, 0.2 V | All switches: Volume 100, Treble 80, Middle 60, Master 100, Drive 80, Lead Master 80, Output 80, Presence 90, EQ flat | -30.5 dB |

Knobs that are not named are at 50 %.

| Voltage at rest | Drawing | Model |
|---|---|---|
| Anode of V22 | 257 V | 250 V |
| Anode of the phase inverter | 311 V | 324 V |
| Its cathode | 75 V | 85 V |

| Check | Limit | Measured |
|---|---|---|
| Power at 1 kHz, below 12 % distortion | 70 to 135 W | 105 W |
| Power at most | below 220 W | 149 W |
| Unwanted sound, Lead 2, Output 40 %, -12 dBFS at 440 / 1318.5 / 2637 Hz, every rate, without a cabinet | -44 / -42 / -41 dB | -46.8 / -44.6 / -44.3 dB at worst, at 44.1 kHz |
| Click from Rhythm 2 to Lead 2 | -34 dB | -37.4 dB, without a cabinet. The other sounds: below -86 dB |
| CPU, stereo at 48 kHz, without a cabinet | 30 % of one core | 16 % on Linux with AVX2 |
| Silence after a loud note, 24 random settings, every cabinet | below -90 dB | passes |
| Also | silence, stereo against mono, block sizes, damaged input, no memory allocation, every knob does what its name says | passes |

## 7. Caveats

- Nobody has compared it with a real one, and nobody has judged it by ear yet.
- Deep is on none of the drawings. The manual says only that it works between the preamp and the effects return. We gave it the part that Deep has in the Mark IIC+, and it does little here.
- rhythm2 agrees less with SPICE than the others. With a very quiet note it comes to -36 dB, so the parts are the same, and the difference grows with the level. Finer steps bring only 1.6 dB. We did not find the reason.
- In the Simul-Class power amp two of the four tubes work in another class. Ours all work in one.
- The two spring tanks are one spring each, with estimated lengths.
- The tapers of the pots, and the value of Output, are not on the drawings.

## 8. Sources

1. Mesa/Boogie, drawing of the Quad Preamp: https://el34world.com/charts/Schematics/files/Mesa_boogie/Boogie_quadpreamp.pdf
2. Mesa/Boogie, manual of the Quad Preamp: https://www.gibson.com/cdn/shop/files/Quad_Preamp.pdf
3. Mesa/Boogie, drawing of the 2:90: https://el34world.com/charts/Schematics/files/Mesa_boogie/Boogie_290.pdf
4. Mesa/Boogie, drawing of the Studio Preamp: https://el34world.com/charts/Schematics/files/Mesa_boogie/Boogie_studiopreamp.pdf
5. Photos of a used one: https://www.finn.no/449458160
6. Tubes: see [Marechal 800-2203](marechal_800_2203.md) and [Fenda Dupla](fenda_dupla.md)
