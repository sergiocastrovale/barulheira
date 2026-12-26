# Órbita

<img src="images/orbita.webp" alt="Órbita" height="360">

Tape echo and spring reverb after the Roland RE-201 Space Echo. Origins are explained in the [index](../README.md).

## How to use it

A loop of tape runs past one recording head and three playback heads. Each echo that goes back onto the tape gets softer, darker and a little out of tune. The name is Portuguese for orbit, because the tape goes round and round.

- **Mode Selector:** which heads play. 1 to 4 are echo alone, 5 to 11 have the springs too, and at the bottom are the springs alone.
- **Repeat Rate:** the speed of the tape, from long echoes on the left to short ones on the right. Turn it while echoes play, and they bend: the motor takes seconds to follow.
- **Intensity:** how many echoes. From about 77 % on they grow by themselves until the tape is full. Turn it back, or play Repeat Rate.
- **Echo Volume, Reverb Volume:** how much you hear. Bass and Treble change the echoes only, not your direct sound.
- **Instrument Volume:** also how hard you hit the tape. At 25 % it is as loud as without the pedal, and with most guitars the needle dances around 0. When Peak Level lights up often, the echoes get rough, which many people want.
- **Output Level:** H, M and L. For more tape at the same loudness, turn Instrument Volume all the way up and choose M.
- **Echo / Normal:** past the echo. What is on the tape still plays.
- **Right-click, "Repeat rate in time with the song":** the first head plays the closest note length. The other two come at 1.9 and 2.75 times that.
- **Switched off**, the echoes ring on, except when they would not end: then they fade within 2 seconds. [More](../live.md#echoes-ring-on)
- **Place:** after the amp, or after distortion. The two Mic Volumes amplify the guitar more, for more dirt.

| To get | Mode | Rate | Intensity | Echo | Factory preset |
|---|---|---|---|---|---|
| Dub, short of running away | 7 | 8 % | 70 % | 78 % | Kingston Basement |
| Floating chords, 1997 | 9 | 22 % | 38 % | 72 % | Homesick Astronaut |
| Rockabilly slap | 1 | 25 % | 0 % | 60 % | |
| Springs alone | Reverb Only | | | | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Roland RE-201 Space Echo, 1974 to 1990 |
| Version | From serial number 587250 on, with the filter board FL-7 |
| Circuit we follow | Roland's service manual of 1977 and 1978, with part numbers [1] |
| Second source | The drawing of the RE-101 in the same manual, which has the same amplifiers but was drawn again [1]. All values agree |
| Roland's test figures | Levels, tone controls, speed of the tape, start of the runaway echoes [1] |
| Delays of the heads | Manual of Universal Audio's model of it [2] |
| Motor and unsteady speed | Measured by others on a real one [3] |
| Looks | Drawn after a photo of an RE-201 [4] |

The manual disagrees with itself about the types of the transistors: 2SC1000 and 2SA493 beside the drawing of the board, 2SC828 and 2SA733 or 2SA493 in the list of parts. All of them amplify about as much, and ours is a typical one.

## 2. Published specs

| | Theirs | Ours |
|---|---|---|
| Direct sound, -24 dBm at 1 kHz into Instrument | -15 dBm, 1 dB more or less [1] | -16.1 dBm |
| The same with the switch at Normal | -12.5 dBm [1] | -13.1 dBm |
| Bass at 100 Hz | 10 dB up and down [1] | +12.4 and -11.7 dB |
| Treble at 5 kHz | 10 dB up and down [1] | +11.3 and -11.4 dB |
| Echoes grow by themselves | from the mark that is at about 77 % [1] | from 80 % |
| 0 on the meter | -50 dBm into a microphone jack [1] | set to that |
| Speed of the tape | "approx." 12 to 40 cm/s [1] | 12.4 to 31.8 cm/s |
| First head | 69 to 177 ms [2] | 69 to 177 ms |
| Second head | 131 to 337 ms [2] | 131 to 337 ms |
| Third head | 189 to 489 ms [2] | 191 to 489 ms |
| Motor, until 86 % of the new delay is reached | 3.8 s to longer, 2.1 s to shorter delays [3] | set to that |

## 3. Circuit

One amplifier for the instrument and both microphones. From there one way goes to the output, one to the tape and one to the springs. What the playback heads feel is straightened by an amplifier with much feedback, and goes back to the recording amplifier through Intensity and to the output through the tone controls.

### Parts

Numbers as in the manual [1].

| Part | Value | Function | In our model |
|---|---|---|---|
| VR3, R13, C91, SW3, R3 | 10 kΩ, 8.2 kΩ, 1 nF, 47 kΩ | Instrument Volume, Echo / Normal | yes |
| VR1, VR2, R1, R2 | 1 kΩ, 4.7 kΩ | Mic Volumes. We feed the guitar to both | yes |
| Q1, Q12, Q2, R21 to R34, C22 to C30 | three transistors, 120 kΩ over 270 Ω of feedback | Input amplifier | yes |
| R35, VR5, C61, R73, VR12 | 27 kΩ, 20 kΩ, 2.2 nF, 10 kΩ, trimmer | Into the tape, and Intensity | yes, trimmer at 12 kΩ |
| Q3, Q4, R36 to R48, C31 to C36, VR11 | two transistors, C35 68 nF for more treble | Recording amplifier | yes, trimmer in the middle |
| L21, C37 | 14 mH, 470 pF | Keep the bias out of the amplifier | yes |
| T1 and its transistors | about 60 kHz | Bias and erase head | only as the straight tape it makes |
| Heads R-280 | one for recording, three for playback | | yes, see below |
| Q5, Q13, Q6, R60 to R72, C51 to C60 | three transistors, C59 6.8 nF | Playback amplifier | yes |
| VR6, R74 to R79, C62 to C64, Q7 | 20 kΩ | Echo Volume | yes |
| VR7, VR8, R78 to R87, C65 to C70, Q8 | 100 kΩ each | Bass and Treble | yes |
| R50 to R52, C40, TA7200P, R59 | 330 kΩ, 22 kΩ, 100 kΩ, 2.2 nF, 10 Ω | Drives the springs | filter yes, chip as a soft limit at 4.4 V |
| Reverb unit Z-3F | see below | Springs | as a model |
| Q10, R55 to R58, C48 to C50, C92, VR10 | one transistor, 50 kΩ trimmer at the back | Behind the springs | yes, trimmer in the middle, which is ours |
| VR9, SW1 | 50 kΩ, Mode Selector | Reverb Volume | yes |
| Q11, Q9, R5 to R10, R86, R88, C1 to C6, C72 | two transistors | Mixer and output | yes |
| FL-7 | 1 kΩ, 1 kΩ, 470 Ω, 4.4 nF, 2.2 nF, 2.2 nF | Takes away the rest of the bias | yes |
| R90 to R92, SW4 | 560 Ω, 1.5 kΩ, 3.3 kΩ | Output Level: 0, -8.3 and -19.6 dB | yes |
| Meter and lamp | | | yes, from the same point |
| Motor PMH-502E, VR4 | | Repeat Rate | speed and inertia |

**The tape.** What the recording head leaves lies on the tape by place, not by time, in cells of 1 µm. When the motor changes its speed, notes that are already on the tape bend like the real ones until they have passed the last head. The losses go by the length of a wave on the tape, so slow tape is dark and fast tape is bright.

| | Value | Origin |
|---|---|---|
| Places of the heads | 21.9, 41.8 and 60.6 mm behind the recording head | from the delays [2], with 12.4 cm/s as the slowest speed |
| Curve | that of particles whose thresholds are spread like a bell | textbook |
| Full tape | peaks of 0.3 mA in the head. 0 on the meter is about half of that | ours, 1.6 % of third harmonic at 0 |
| Loss in the tape | 13.3 µm, the usual 70 µs at 19 cm/s | standard for such tape |
| Loss from gap and distance | 3.2 µm | ours, for a head in good order |
| Unsteady speed | 0.12 % once per turn of the roller, 0.08 % once per turn of the shaft, 0.15 % at random | ours, 0.6 % peak in all |
| Motor | 63 % of the way in 1.75 s speeding up and 1.34 s slowing down | from the times above [3] |

**The springs.** The replacement that is sold for this machine is an Accutronics 8AB2D1A: two springs, medium decay. Its coils and its loss are in its data sheet. Its delays are not, so they are ours: 23 and 29 ms. The sound dies away by 60 dB in 2.2 s.

### What the stages compute to (derived)

Echo alone in dB, compared to 1 kHz, tone controls in the middle:

| Speed of the tape | 50 Hz | 100 Hz | 200 Hz | 500 Hz | 2 kHz | 3 kHz | 5 kHz | 8 kHz | 10 kHz | 13 kHz |
|---|---|---|---|---|---|---|---|---|---|---|
| Slowest | -13.9 | -6.5 | -2.0 | 0.2 | -1.5 | -2.9 | -5.4 | -9.2 | -11.9 | -15.9 |
| Middle | -14.8 | -7.6 | -3.1 | -0.6 | 0.2 | 0.1 | -0.8 | -3.2 | -5.2 | -8.5 |
| Fastest | -16.0 | -7.9 | -3.4 | -0.8 | 0.9 | 1.4 | 1.5 | 0.1 | -1.4 | -4.3 |

| Repeat Rate | First head | Second head | Third head |
|---|---|---|---|
| 0 % | 177 ms | 337 ms | 489 ms |
| 25 % | 127 ms | 242 ms | 351 ms |
| 50 % | 99 ms | 189 ms | 274 ms |
| 75 % | 81 ms | 155 ms | 225 ms |
| 100 % | 69 ms | 131 ms | 191 ms |

| Mode Selector | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | Reverb Only |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Heads | 1 | 2 | 3 | 2, 3 | 1 | 2 | 3 | 1, 2 | 2, 3 | 1, 3 | all | none |
| Springs | | | | | yes | yes | yes | yes | yes | yes | yes | yes |

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Mic Volume, twice | 1 kΩ, linear | 0 % | | [1] |
| Instrument Volume | 10 kΩ, linear | 25 % | | [1] |
| Mode Selector | switch | 2 | see above | [1] |
| Bass, Treble | 100 kΩ, linear | 50 % | see above | [1] |
| Reverb Volume | 50 kΩ, linear | 30 % | | [1] |
| Repeat Rate | | 50 % | 12.4 to 31.8 cm/s, evenly | ends [2], evenly is ours |
| Intensity | 20 kΩ, linear | 45 % | | [1] |
| Echo Volume | 20 kΩ, linear | 50 % | | [1] |
| Echo / Normal | switch | Echo | | [1] |
| Output Level | switch | H | 0, -8.3, -19.6 dB | [1] |
| Repeat rate in time with the song | in the menu | off | the closest note length that the tape can reach | ours |

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/orbita/OrbitaCircuit.h` | The circuit, part by part, the motor and the heads |
| `core/dsp/Tape.h` | The tape |
| `core/dsp/Springs.*` | The springs, shared with the amps |
| `pedals/orbita/Orbita.cpp` | Knobs, defaults, time with the song, meter, layout |
| `render/pedals/orbita.json`, `render/echo.py` | The looks, measured on the photo |

Eight sections: input, recording, playback, tone controls, three around the springs, and the output. Where two of them pull at the same point, each takes the voltage of the other from one step before. 192 kHz inside, at 48 kHz.

Left out: hiss, hum, the splice that passes once per turn, worn heads and tape, the solenoid for the foot switch, which lifts the tape, and the jack for a second machine.

### Differences in the looks

- Another name and maker, in similar letters.
- Lettering a third larger, because the front is small on a screen.
- The mode knob clicks into its twelve places, so it never stands between two.
- The needle and the lamps move and shine.
- No scratches, dust or missing corners.

## 6. Checks

`tests/TimePedalTests.cpp`, groups "Orbita", "Orbita circuit" and "Orbita cost". References from `tests/spice/orbita.py`. In SPICE the tape is a formula and runs at 31.8 cm/s without drift, and a resistor stands in for the springs. All inputs are plucked notes.

| Case | What it covers | Note, peak voltage | Output peak | Difference to SPICE | Test limit | What finer device models change |
|---|---|---|---|---|---|---|
| one | one head | 196 Hz, 0.22 V | 0.40 V | -60.5 dB | -52 dB | -55.7 dB |
| repeats | Intensity 65 %, Treble 70 % | 293.7 Hz, 0.17 V | 0.32 V | -58.8 dB | -50 dB | -51.7 dB |
| heads | heads 2 and 3, Bass 80 %, output M | 146.8 Hz, 0.17 V | 0.11 V | -59.0 dB | -51 dB | -57.5 dB |
| loud | Instrument Volume full, tape far beyond 0 | 110 Hz, 0.85 V | 2.2 V | -69.5 dB | -53 dB | -62.0 dB |
| mic | both microphone jacks as well | 164.8 Hz, 0.14 V | 0.86 V | -72.8 dB | -54 dB | -59.5 dB |
| quiet | 2 mV through a full machine | 329.6 Hz, 2.9 mV | 10 mV | -63.3 dB | -47 dB | -53.2 dB |
| normal | past the echo | 196 Hz, 0.29 V | 0.80 V | -87.6 dB | -54 dB | -61.8 dB |
| reverb | the way through the springs | 440 Hz, 0.14 V | 1.16 V | -59.9 dB | -52 dB | -43.1 dB |

| Check | Limit | Measured |
|---|---|---|
| Roland's levels, direct and Normal | 1.5 dB | 1.1 and 0.6 dB off |
| Roland's tone controls | 2.8 dB for Bass, 1.8 dB for Treble | 2.4 and 1.4 dB off |
| 0 on the meter | 3 % | 0.1 % off |
| Delay of each head, slow to fast | 2 % and 1 ms | within it |
| Delays in time with the song | 2 % and 1 ms | within it |
| Echoes at half Intensity are gone after 7 s, at full they stay | | they do |
| Speed off by | 0.2 to 0.9 % | 0.58 % |
| Speed one second after Repeat Rate was turned down | 16.2 to 17.8 cm/s | within it |
| Tones that do not belong there, 2.6 kHz played, middle speed | -75 dB | -78.4 dB |
| Cost of one core, stereo, 48 kHz | 20 % | 10.8 % |

The tape alone meets the exact formula within -83 dB. The tones that do not belong there come from its cells: one below 1.3 kHz, between 78 and 106 dB below the note at seven speeds. The hiss of a real tape is far louder.

## 7. Caveats and open questions

- **Never compared with a real RE-201 by us.** The electronics follow Roland's drawing and meet Roland's figures. How dark the tape is, how much it distorts and how unsteady it runs is calculated or chosen, and changes in a real one with the age of its tape and heads.
- **How long the echoes are** goes back to one source [2]. Others on the web give shorter and longer ones, without saying how they measured.
- **The springs** are those of the replacement. Nobody publishes the ones Roland used.
- **The trimmer for the reverb** has no figure in the manual. Ours is in the middle.
- **Runaway echoes** start at 80 % instead of 77 %.
- **It takes more of the computer** than the other pedals, because the whole machine is calculated: 11 % of one core.

## 8. Sources

1. [Roland RE-101 and RE-201, service manual](https://cdn.shopify.com/s/files/1/0555/7796/8739/files/Roland-RE-101_201_service_manual.pdf), 1977 and 1978: drawings, parts, adjustments and test figures.
2. [Universal Audio, Roland RE-201 Space Echo manual](https://help.uaudio.com/hc/en-us/articles/33538271334164-Roland-RE-201-Space-Echo-Manual): delays of the three heads, modes, and what the controls do. We know the delays as search engines quote them, because the page cannot be opened by our tools.
3. [Downing and Terjesen, Real-Time Digital Modeling of the Roland Space Echo](https://hajim.rochester.edu/ece/sites/zduan/teaching/ece472/projects/2016/Downing_Terjesen_paper.pdf), University of Rochester, 2016: how fast the motor of a real one follows, and why the curve of the tape is the one we use.
4. [Soundgas, Roland RE-201 Space Echo](https://soundgas.com/products/roland-re-201-space-echo-631632): photos. The model for the artwork.
