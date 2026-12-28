# Lesma 147

<img src="images/lesma_147.webp" alt="Lesma 147" width="720">

Rotating speaker with its own amp, after the Leslie 147, 40 watts. Origins are explained in the [index](../README.md).

## How to use it

Made for organs, and guitarists soon plugged in too. Inside a horn and a drum turn, so every note wavers in pitch and loudness.

- **Place:** in an amp slot. It is its own cabinet, so choose none. Best next to a second amp that stays still, or alone.
- **Volume:** clean up to about the middle with a guitar. Higher, or with a boost in front, its tubes growl.
- **Slow / Fast:** the lever. The horn is there after two seconds, the heavy drum needs seven. That passage is the best part of it.
- **Two microphones:** left and right of the front, so the sound moves from side to side. It needs a stereo track. With one microphone both sides are the same.
- **Level** (below the amp): loudness only. The sound stays the same.

| To get | Volume | Speed | Factory preset |
|---|---|---|---|
| A slow shimmer behind a clean amp | 50 % | Slow | Glow On Strange Gem |

## 1. Exact model

| | |
|---|---|
| Maker and model | Leslie (Electro Music), 147 |
| Circuit we follow | The maker's drawing 3SU4 [1] |
| Tubes | One 12AU7, two 6550, and an 0C3 that keeps a voltage steady |
| Speakers | One of 15 inches that faces a turning drum below, a driver with a turning horn above, 800 Hz between them |
| Looks | Drawn after photos of closed and open cabinets [6] [7] |

## 2. Published specs

| Item | Published | Our model |
|---|---|---|
| Power | 40 W [2] | 36 W at 12 % distortion, 43 W at most |
| Crossover | 800 Hz, 12 dB per octave [2] | the same |
| Speed of the horn, slow and fast | 44 and 402 turns per minute [4] | the same |
| Speed of the drum | 42 and 372 per minute [4] | the same |
| Time to get faster, and slower | horn 1.8 and 2.4 s, drum 7 and 5.5 s [4] | 95 % of the way in that time |

The speeds and times are those of Hammond's later 122H and 142H, whose manual is the only paper of the maker with all of them.

## 3. Circuit

All values: the maker's drawing [1]. It has no part numbers.

| Part | Value | Function | In our model |
|---|---|---|---|
| Preamp | | | ours: a clean gain of 10, because the amp expects several volts from an organ |
| Volume | 10 kΩ | At the input | yes |
| 12AU7 | two of 56 kΩ, 820 Ω for both | Amplifies, and makes the opposite side: its second half gets a part of what the first one gives | yes |
| Coupling | two of 0.1 µF, 220 kΩ and 18 kΩ, 220 kΩ | | yes |
| 100 pF with 56 kΩ, twice | | From the anode of each power tube to its grid | yes |
| Two 6550 | 150 Ω, 200 µF | Power tubes, their cathodes at the ends of the 16 ohm winding | yes |
| Supply | 30, 30, 30, 10 µF, a choke, 470 Ω, 10 kΩ, 0C3 | | yes, without the hum. The 0C3 always keeps 105 V |
| Motors, relay | | Slow and fast | as times, see above |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Volume | 10 kΩ linear | 50 % | divider | drawing |
| Slow / Fast | switch on the organ | Slow | speed of both | drawing |
| Microphones | switch | two | one in front, or two, 90° apart | ours |
| Power | switch | on | takes the speaker out | ours |

Defaults are ours.

The front follows the photos [6] [7]: dark wood with edges that stick out and long slots. A real one is much taller, and has its volume knob at the back and its switch on the organ. We put both on a plate at the front. Its name is our own, in a free font.

Level in dB of steady tones behind the amplifier, on average over many turns at Fast, and at the softest and loudest moment, one microphone:

| | 50 Hz | 100 | 200 | 400 | 800 | 1600 | 3200 | 6400 |
|---|---|---|---|---|---|---|---|---|
| Average | -1.9 | 0.4 | 0.5 | 0.3 | -1.9 | -0.9 | -6.0 | -21.1 |
| Softest | -2.1 | -0.2 | -1.1 | -2.9 | -21.7 | -12.5 | -11.0 | -26.8 |
| Loudest | -1.6 | 1.4 | 2.6 | 3.5 | 2.9 | 4.4 | -0.4 | -16.1 |

## 5. How our code models it

| File | Role |
|---|---|
| `amps/lesma_147/LesmaPower.*` | The amplifier |
| `amps/lesma_147/LesmaCabinet.*` | Crossover, horn, drum, walls, microphones |
| `amps/lesma_147/Lesma147Circuit.h` | Both, with the preamp in front |
| `core/dsp/PowerAmp.h` | Power tubes, output transformer, supply |
| `render/amps/lesma_147.json` | The front |

- **Horn:** its mouth is a point on a circle. The way to each microphone gets longer and shorter, by 1.05 ms as measured [3], which bends the pitch by up to 38 cents at Fast and 4 at Slow. The nearer it is, the louder.
- **Where the horn points:** loudness in every direction from the published curves at 2 and 5 kHz, with the deflector in its mouth [2]. Below 1.3 kHz it is the same everywhere.
- **Its tone:** five filters, fitted to the published curve [2] with 1.5 dB of difference on average.
- **Drum:** only gets louder and softer, and only above about 200 Hz, as published [2].
- **Walls:** the back and both sides reflect the horn, each as one more microphone behind the wall.
- The way that the sound always has to go is left out, so it is not later than another amp.
- The cathodes of the power tubes follow the speaker one step late, 5.2 µs, and the driver's equations predict that.
- 192 kHz inside, at 48 kHz.

| Constant | Value | Origin |
|---|---|---|
| 12AU7, 6550 | As in [Amparo SVT](amparo_svt.md) | derived from data sheets |
| Output transformer | 3800 Ω, a winding for 16 Ω with a centre | manual: a replacement for this amp [5] |
| Its coils and wire | those of a Hammond 1750N [8], scaled | derived; the capacitance is an estimate |
| What the amp feels of its speakers | 16 Ω, a resonance at 55 Hz | estimate |
| Radius of the horn | 0.18 m | derived from the 1.05 ms [3] |
| Radius of the drum | 0.19 m | estimate, sets how much it swells |
| Walls | 50 % at the back, 35 % at the sides | estimate |
| Their distance | half of 29.2 and of 20.6 inches | manual: size of the cabinet [4] |
| Microphones | 0.5 m from the middle | ours |
| Horn against drum | equally loud | ours |
| Lowest tones | 50 Hz | estimate |

At rest the model has 420, 306 and 253 V at the supplies, 4.3 V at the cathode of the 12AU7, 105 V at its anodes and 24.8 V at the cathodes of the 6550. The drawing says 420, 310, 260, 4.5, 115 and 25 V.

## 6. Checks

`tests/AmpCircuitTests.cpp`, groups "Lesma147", "Lesma147 circuit", "Lesma147 cost" and "Two speakers". References from `tests/spice/lesma_147.py`, where ngspice solves the whole amplifier at once, plucked notes.

| Case | Note, peak voltage behind the preamp | Volume | Difference to SPICE | Test limit |
|---|---|---|---|---|
| quiet | 440 Hz, 0.2 V | 50 | -47.4 dB | -44 |
| clean | 196 Hz, 1 V | 70 | -45.8 dB | -43 |
| loud | 110 Hz, 4 V | 100 | -43.0 dB | -40 |
| over | 82.4 Hz, 12 V | 100 | -46.0 dB | -43 |
| high | 1318.5 Hz, 1 V | 80 | -31.6 dB | -29 |

| Check | Limit | Measured |
|---|---|---|
| Power at 1 kHz into its own speaker, below 12 % distortion | 35 to 75 W | 36 W |
| Voltages at rest against the drawing | 2 to 12 % | passes |
| Unwanted sound of the amplifier, overdriven, at 1330 / 2643 Hz | -60 / -50 dB | -83 / -79 dB |
| How the way from the horn changes | 1.0 to 1.1 ms | passes |
| Horn after 1.8 s of Fast, drum after 20 s | 382 and 372 turns per minute | passes |
| Swelling at 60 / 400 / 2000 Hz | below 2.5, 3 to 12, above 9 dB | 0.7 / 6.3 / 12.9 dB |
| Two microphones are wide, one is not | at 2 kHz | passes |
| Moving a switch | -60 dB | -148 dB |
| CPU, stereo at 48 kHz | 25 % of one core | 5 % on Linux with AVX2 |
| Also | silence, clicks, stereo against mono, block sizes, damaged input, no memory allocation | passes |

## 7. Caveats

- Nobody has compared it with a real Leslie, and nobody has judged it by ear yet.
- **The drum is the weakest part:** no measured depth of its swelling was found, so that follows from its size alone.
- The reflections are three simple ones, and how much the walls throw back is an estimate. A real cabinet has many.
- The places of the two microphones and the balance of horn and drum are estimates too.
- Horn and drum turn against each other here. No source tells the direction.
- The published curves of the horn end at 12 kHz, and are read from small charts.
- Left out: the noise of motors and wind, and the wobble of the belts.
- The papers on the horn are about other Leslie models. By [3] their horns are evidently all the same.

## 8. Sources

1. Leslie, drawing 3SU4 of the 147 amplifier: http://www.captain-foldback.com/Leslie_sub/Leslie_schematics/147.GIF
2. Clifford A. Henricksen, "Unearthing the Mysteries of the Leslie Cabinet", 1981: https://dannychesnut.com/Music/Leslie/LeslieMystery.html
3. Julius Smith and others, "Doppler Simulation and the Leslie", 2002: https://ccrma.stanford.edu/~jos/doppler/doppler.pdf
4. Hammond, manual of the Leslie 122H and 142H: https://www.hammond.eu/download/om-142h-122h.pdf
5. Tube Amp Doctor, output transformer for Leslie 122 and 147: https://www.tubeampdoctor.com/en/output-transformer-for-leslie-122/147-class-a?c=105
6. Photo of a closed cabinet: https://commons.wikimedia.org/wiki/File:Leslie_122.jpg
7. Photo of an open cabinet: https://commons.wikimedia.org/wiki/File:Leslie_Speaker.jpg
8. Hammond 1750N, data sheet: https://www.hammfg.com/files/parts/pdf/1750N.pdf
