# Micróbio

<img src="images/microbio.webp" alt="Micróbio" height="360">

Guitar synthesizer after the Electro-Harmonix Micro Synthesizer. Origins are explained in the [index](../README.md).

## How to use it

It makes four voices out of one note, and a filter that sweeps every time you pluck. No keyboard, no MIDI, no delay: everything is made from the string itself. The name is Portuguese for microbe, a very small thing that is alive.

- **Play one note at a time.** Sub Octave and Square Wave follow one string. Chords work with Guitar alone, and growl with the others.
- **Trig:** how much louder a new note has to be than what is left of the last one, to start the sweep again. At 10 a firm pluck does it, at 3 only a hard one after a pause. At 1 and below it never starts, and the filter stays at Stop Freq.
- **Voice Mix:** Sub Octave (an octave below), Guitar, Octave (an octave above) and Square Wave. Guitar at 10 is as loud as without the pedal.
- **Attack Delay:** the note swells like a bowed string, for up to a second.
- **Filter Sweep:** a note starts at Start Freq and goes to Stop Freq. Down sounds like a synthesizer, up like a tape that plays backwards. The higher Rate, the slower. Resonance makes the filter sing.
- **It shuts between the notes.** Hum and muted strings below about 2 mV do not come through, so you do not need the gate.
- **Right-click, "Version":** the pedal for guitar, or the one for bass, which waits longer before it takes a new note for one.
- **Right-click, "Trimmer of the preamp":** a trimmer inside the real pedal. Humbuckers amplifies half as much, Weak Pickups twice as much.
- **Right-click, "Plugged into it":** the pedal loads a passive pickup, which takes some treble. Choose a pedal if one with a buffer stands before it.
- **Place:** first, or after a compressor, which makes notes last longer. Echo sounds good behind it. Both are the maker's advice [4].

The maker gives settings with their pedals. These come from its sheet [4], in the order of the sliders:

| To get | Trig | Sub | Guitar | Octave | Square | Attack | Reso | Start | Stop | Rate | Factory preset |
|---|---|---|---|---|---|---|---|---|---|---|---|
| Synth bass with a wide sweep | 8.5 | 10 | 5.5 | 6 | 10 | 0 | 9.5 | 9 | 1.5 | 0 | Rubber Robot, a little slower |
| Synth bass, short | 6 | 10 | 4.5 | 0 | 7.5 | 0 | 3.5 | 8 | 1.5 | 1.5 | |
| Bass pedals of an organ | 7 | 10 | 0 | 0 | 7 | 0 | 10 | 10 | 0 | 7 | Twelve Foot Pedals |
| Violin | 0 | 0 | 10 | 0 | 0 | 2.5 | 0 | 0 | 7 | 0 | Fretless Violin |
| Fuzz played backwards | 0 | 0 | 0 | 0 | 10 | 5 | 0 | 0 | 10 | 0 | |
| Fuzz an octave above | 0 | 0 | 0 | 10 | 2.5 | 0 | 0 | 0 | 10 | 0 | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Electro-Harmonix Micro Synthesizer, sold from 1979 on, and built again since the 1990s [5] |
| Circuit we follow | The maker's own drawing, EC6000 for the EH7900 and EH7950, by L. Dang, 2002 [1] |
| Second source | The drawing of the bass version, after D. Cockerell's revision of December 1978, drawn again by F. Hartery in 1996 [2] |
| Third source | Rob Strand's analysis of the circuit, quoted in [3] |
| Amplifiers with a current input | Data sheet of the CA3094 [6] |
| Looks | Drawn after a photo of an old one [5] |

The two drawings are 24 years apart and agree in almost every value. Where they do not, the circuit decides:

| Part | Maker's drawing | Bass drawing | Ours |
|---|---|---|---|
| R13, C8 at the rectifier | 680 Ω, 47 nF | 27 kΩ, 1.8 nF | 27 kΩ, 1.8 nF, as Strand has it. With 680 Ω there would be almost no octave |
| R54, around the filter | 47 kΩ | 4.7 kΩ | 47 kΩ, like its neighbours |
| R97, base of Q4 | short of the op amp | 820 Ω to -10 V behind 8.2 kΩ | the second. The first would draw 20 mA from an op amp |
| At the emitter of Q1 | nothing | 22 kΩ | 22 kΩ. Without it the current would have no limit |
| R65, base of Q2 | 12 kΩ | 1 kΩ | 12 kΩ. Both switch it fully |

## 2. Published specs

| | Theirs | Ours |
|---|---|---|
| Swing of the op amps | +7 and -8 V, printed on both drawings [1][2] | +7.07 and -8.07 V |
| Supplies | +9 and -10 V [1][2] | the same |
| Low-pass before the voices | 700 Hz, two poles [3] | computed from its parts |
| Gain of the rectifier | 1.8 [3] | 1.8 |
| Trimmer | set so that hard strokes with Guitar at 10 and Stop Freq at 5 are just not distorted [7] | a gain of 5, which also makes Guitar at 10 as loud as the input |

## 3. Circuit

The preamp feeds the Guitar slider directly. A filter leaves the fundamental of the note for the other voices. The octave above comes from a full-wave rectifier, the square wave from an amplifier that is driven far into its limits. For the octave below, comparators watch the peaks of the note and flip a divider. During every second cycle an amplifier with a tiny capacitor follows the guitar, and during the others it holds the last voltage.

All voices meet in a filter with three poles whose frequency a current sets, and leave through an amplifier that another current opens and closes. A smoothed copy of the note goes through a logarithmic amplifier, so that a jump in loudness looks the same for loud and soft notes. Three detectors behind it find the beginning of a note, its end, and silence.

### Parts

Numbers as in the maker's drawing [1].

| Part | Value | Function | In our model |
|---|---|---|---|
| R1, R2, R3, TRIM1, U2A | 4.7 kΩ, 68 kΩ, 470 Ω, 100 kΩ | Preamp | yes, trimmer in the menu |
| R4 to R6, C1 to C3, U2B | 2.2 kΩ, 33 kΩ, 33 kΩ, 100, 22 and 2.2 nF | Low-pass that leaves the fundamental | yes |
| R7 to R13, C4, C8, D1, D2, U3 | 10 kΩ, 15 kΩ, 7.5 kΩ, 27 kΩ, 470 nF, 1.8 nF | Full-wave rectifier | yes |
| C11, C12, R21 to R23 | 470 nF, 82 nF, 820 Ω, 4.7 kΩ, 8.2 kΩ | Takes the lows from the octave | yes |
| R37 to R42, C13, C18, C19, U6A, U8 | 27 kΩ over 2.7 kΩ, then a CA3094 | Square wave, as loud as the note | yes |
| R70 to R76, C14 to C17, D16 to D19, U15, U16 | 4.7 µF, 220 Ω, 10 kΩ | Finds the peaks of the note | yes |
| U17, CD4013 | | Latch, and divider by two | yes |
| R79, R80, C26, U18, C27, Q6 | 3.9 kΩ, 47 kΩ, 100 nF, 3.3 nF, 2N4302 | Follows and holds the guitar | yes |
| C28, C33, R89, R99 | 1 µF, 82 nF, 10 kΩ | Softens the octave below | yes |
| P2 to P5, R44, R93 | 100 kΩ, 470 Ω, 13 kΩ | Voice Mix | yes |
| U10 to U12, C21 to C23, R45 to R58, P7 | three CA3094, 3.3 nF, 47 kΩ over 1 kΩ | Filter, and Resonance | yes |
| R11, R14 to R16, C6, C7, C10, C56, U4B | 1 µF, 470 nF, 56 nF, in the bass 2.2 µF, 1 µF, 100 nF | Smooths the rectified note | yes |
| D4 to D7, R17, R18, U4A, C9, R36, P1 | 1 kΩ, 22 kΩ, 1 µF, 2.2 kΩ | Logarithm, and Trig | yes |
| U5A, U7, R19, R20, R32 to R35 | | Detectors: silence, beginning, end | yes |
| U5B, U6B, Q1, C20, R29 to R31 | 4.7 µF, 220 Ω, 6.8 kΩ, 120 kΩ | Loudness of the square wave | yes |
| Q3 to Q5, C29, R94 to R98, P6, U14, R28 | 10 µF, 22 kΩ, 47 kΩ, 1 kΩ | Attack Delay, and the amplifier at the end | yes |
| U9A, Q2, P8, P9, R64 to R69 | 3.3 kΩ, 820 Ω, 4.7 kΩ, 12 kΩ | Start Freq and Stop Freq | yes |
| U13, C24, R59 to R63, D12, D14, P10 | 10 µF, 2.2 kΩ, in the bass R62 is 12 kΩ | Sweep, and Rate | yes |
| Trimmer for silence | | Cancels the offset of an op amp | left out, ours has none |
| Power supply, bypass | | | left out |

### What the stages compute to (derived)

| Start Freq or Stop Freq | 0 | 1 | 3 | 5 | 7 | 9 | 10 |
|---|---|---|---|---|---|---|---|
| Filter, Rate at 3 | 190 Hz | 600 Hz | 830 Hz | 1.1 kHz | 1.7 kHz | 3.9 kHz | 13 kHz |

Rate also shifts the filter at rest a little: at 0 by a quarter down.

| Rate | 0 | 2 | 4 | 6 | 8 | 10 |
|---|---|---|---|---|---|---|
| From Start 9 to Stop 1, until half way in octaves | 34 ms | 205 ms | 357 ms | 498 ms | 629 ms | 751 ms |
| The same, until within a semitone | 91 ms | 555 ms | 933 ms | 1.27 s | 1.56 s | 1.83 s |
| From Start 1 to Stop 9, until within a semitone | 36 ms | 320 ms | 563 ms | 780 ms | 979 ms | 1.16 s |

| Trig | 1 | 3 | 5 | 7 | 10 |
|---|---|---|---|---|---|
| A new note has to be louder by, at 110 Hz | never starts | 23 dB | 17 dB | 14 dB | 11 dB |
| At 440 Hz | never starts | 21 dB | 15 dB | 12 dB | 9.5 dB |

Attack Delay takes up to 0.71 s until a note is half as loud. A steady tone of 2 mV at the input stays silent, one of 2.5 mV sounds.

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Trig | 100 kΩ, linear | 80 % | | [1] |
| Sub Octave, Guitar, Octave, Square Wave | 100 kΩ, linear | 70, 50, 30, 50 % | | [1] |
| Attack Delay | 100 kΩ, linear | 0 % | | [1] |
| Resonance | 100 kΩ, linear | 50 % | | [1] |
| Start Freq, Stop Freq | 100 kΩ, linear | 90, 25 % | see above | [1] |
| Rate | 100 kΩ, linear | 40 % | 10 is slow. The drawing marks the upper end of each slider, and the maker's settings only make sense this way | [1][4] |
| Version | | Guitar | | [1][2] |
| Trimmer of the preamp | 100 kΩ | Factory | a gain of 2.5, 5 or 10 | steps are ours |
| Plugged into it | | Guitar | as in [Careta](careta.md) | ours |

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/microbio/MicrobioCircuit.h` | The circuit, part by part |
| `core/dsp/GuitarSource.h` | The pickup before it |
| `pedals/microbio/Microbio.cpp` | Sliders, defaults, menu, layout |
| `render/pedals/microbio.json`, `render/synth.py` | The looks, measured on the photo |

Nine sections. What one hears runs at 192 kHz, at 48 kHz. The smoothing, the detectors and the sweep run at a quarter of that, and what they send goes over evenly to the next step. The octave above and the square wave are calculated as the mean of each step, so their corners do not come back as wrong tones. The moments in which the divider flips are found between the steps.

A CA3094 is a current that bends with the voltage between its inputs like a pair of transistors does. 1.04 times what goes into its program input comes out, as in a complete model with all 13 transistors.

### Differences in the looks

- The name, the lamp and its words are lined up with the edges of the panel.
- Another name and maker, in similar letters. The name stands at the top, where the real one has words for its jacks. The big row at the bottom is left out, so the box is lower.
- Without its mains cable, dust and scratches. Two sliders had lost their caps.
- The lamp shines while the pedal is on. On the real one it shows the mains.

## 6. Checks

`tests/ClassicPedalTests.cpp`, groups "Microbio", "Microbio circuit" and "Microbio cost". References from `tests/spice/microbio.py`. All inputs are plucked notes after 20 ms of silence.

| Case | What it covers | Note, peak voltage | Output peak | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| guitar | Guitar alone | 146.8 Hz, 0.17 V | 0.17 V | -56.5 dB | -56 dB |
| octave | Octave alone | 196 Hz, 0.17 V | 0.16 V | -49.1 dB | -47 dB |
| square | Square Wave alone | 110 Hz, 0.17 V | 0.07 V | -54.9 dB | -52 dB |
| sub | Sub Octave alone | 110 Hz, 0.17 V | 0.13 V | -61.4 dB | -60 dB |
| sweep | three voices, resonance, sweep down | 82.4 Hz, 0.21 V | 0.09 V | -48.4 dB | -45 dB |
| bowed | three voices, Attack Delay, sweep up | 220 Hz, 0.17 V | 0.015 V | -37.4 dB | -35 dB |
| bass | bass version, Sub Octave and Square Wave | 41.2 Hz, 0.21 V | 0.14 V | -53.1 dB | -49 dB |
| loud | everything at 10 | 98 Hz, 0.55 V | 0.37 V | -29.8 dB | -27 dB |

What remains is timing. The amplifier at the end and the filter open some 30 µs later than in SPICE, because the detectors run at a quarter of the rate, so the first milliseconds of a note differ. In "loud" the filter whistles at 9 kHz just then. In "bowed", the filter ends up 0.7 % higher. Later in the note, the difference is between -60 and -78 dB in the other cases, and -46 dB in "loud".

The CA3094 with all its transistors changes less than 0.3 dB in any band, and the rest is 30 to 46 dB below the signal.

| Check | Limit | Measured |
|---|---|---|
| Guitar at 10, compared to the input | -1 to +1.5 dB | +0.5 dB |
| Octave: the note itself, below the octave | 60 dB | 97 dB |
| Square Wave: even harmonics, below the note | 60 dB | 97 dB |
| Sub Octave: the octave below, over the note | 2 to 7 dB | 4 dB |
| Filter from open to shut, at 1 kHz | 45 to 55 dB | 50 dB |
| A tone 40 dB below the usual level | silence | silence |
| Attack Delay at 5 and 10 | 0.3 to 0.45 s, 0.6 to 0.85 s | 0.38 and 0.71 s |
| Tones that do not belong there, 1.3 kHz, everything at 10 | -75 dB | -85.3 dB |
| Cost of one core, stereo, 48 kHz | 13 % | 8.4 % |

## 7. Caveats and open questions

- **Never compared with a real one by us.** The circuit is known, but the sweep, the attack and the divider depend on parts that differ from pedal to pedal by 5 to 20 %.
- **The trimmer of the preamp** decides how much the voices bend and how early the pedal shuts. The maker only says how to set it by ear, so our factory setting is an estimate.
- **Between -46 and -30 dB** is how closely our CA3094 follows the one with all transistors. That is less exact than in our other pedals, and still far less than two chips differ.
- **Glitches of the octave below** on overtones and dying notes belong to the circuit. They depend on the string and on where you pluck it.

## 8. Sources

1. [New Sensor, drawing EC6000, Micro Synthesizer, 2002](https://music-electronics-forum.com/filedata/fetch?id=975682): the complete circuit with part numbers.
2. [Bass Micro Synthesizer, after D. Cockerell, drawn by F. Hartery](https://experimentalistsanonymous.com/diy/Schematics/Guitar%20Synth%20and%20Misc%20Signal%20Shapers/EHX%20Bass%20Microsynth.pdf), 1978 and 1996.
3. [Madbean Pedals forum, Micro Synth](https://www.madbeanpedals.com/forum/index.php?topic=31340.0): quotes Rob Strand's analysis, and discusses the errors of the drawings.
4. [Electro-Harmonix, MicroSynth sample templates](https://paulreno.de/wp-content/uploads/2020/03/EHX-Micro-Synth-XO-Sample-Templates.pdf): settings for 14 sounds. Values read from the pictures, so to about a quarter of a step.
5. [Paul Reno, EHX Micro Synthesizer](https://paulreno.com/ehx-micro-synthesizer/): history, and the photo that the artwork follows.
6. [Intersil, CA3094 data sheet](https://www.experimentalistsanonymous.com/diy/Datasheets/CA3094.pdf).
7. [Electro-Harmonix, Micro Synthesizer manual](https://paulreno.de/wp-content/uploads/2020/03/EHX-Micro-Synthesizer-Manual.pdf): controls, and how to set the trimmer.
