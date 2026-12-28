# Neblina

<img src="images/neblina.webp" alt="Neblina" height="360">

Reverb after the Strymon blueSky V2. Origins are explained in the [index](../README.md).

## How to use it

Use it as a room around your sound, as a surf-style spring, or as a cloud to play into.

- **Place:** last, or just before Feitio.
- **Verb:** Plate is smooth and dense, Room sounds like a place, Spring drips.
- **Mix:** equal parts are at 75%, not in the middle, so small amounts are easy to set.
- **Low and High:** more lets lows and highs ring longer. On bass, turn Low down to keep the bottom clear.
- **Pre-Delay:** some of it keeps your attack in front of the reverb.
- **Shimmer:** adds octaves to the tail. Best with long Decay and slow playing.
- **Switched off**, the tail rings on for up to 20 seconds and then fades. [More](../live.md#echoes-ring-on)

| To get | Verb | Decay | Mix | Others | Factory preset |
|---|---|---|---|---|---|
| Cloud | Plate | 62% | 62% | Shimmer 65%, High 50%, Mod deep | Morning Fog |
| Surf spring | Spring | 45% | 55% | Pre-Delay 0 ms, Mod off | Drip |
| A room behind you | Room | 45% | 48% | Mod light | last pedal in Broken Memory |

## 1. Exact model

| | |
|---|---|
| Maker and model | Strymon, blueSky Reverberator |
| Version we follow | V2, manual revision C, © 2022 [1] |
| Why this one | It is the current version, its manual is complete, and it does nearly everything the first version does and more |
| Looks | Drawn after photos of the blueSky V2, the one with the Shimmer knob, at two shops [6, 7] |

The pedal is digital and its program is not public. There is no schematic that would help, and nobody has published measurements of its reverb. **The manual tells what each control does, almost never by how much.** Behaviour comes from the manual; the reverb itself is ours.

| | V1 [2] | V2 [1] |
|---|---|---|
| Knobs | Decay, Pre-Delay, Mix, Low Damp, High Damp | Decay, Pre-Delay, Mix, Low, High, Shimmer |
| Mode switch | norm, mod, shimmer | Mod: off, light, deep. Shimmer has its own knob |
| Shimmer | plate: octave up; room and spring: octave and fifth | plate: octave up; room: octave and fifth; spring: octave down with a pulsing tremolo |
| Highest input | +8 dBu | +10 dBu |
| Supply | 9 V, 250 mA | 9 V, 300 mA |

## 2. Published specs

All from the V2 manual [1].

| Item | Value |
|---|---|
| Input impedance | 1 MΩ |
| Output impedance | 100 Ω |
| Converters | 24 bit, 96 kHz |
| Processor | 520 MHz ARM, 32-bit floating point |
| Highest input | +10 dBu |
| Signal to noise | 115 dB, typical |
| Dry signal | analog, never converted |
| Bypass | relay, or buffered as an option |
| Output adjustment | ±3 dB |
| Presets | 300 |
| Inputs and outputs | stereo |

The V1 manual gives a frequency response of 20 Hz to 20 kHz.

## 3. Circuit

Digital, so there are no parts to list. What is known about the signal path (manual):

- The dry signal stays analog. The reverb is added to it.
- Pre-Delay is the time before the reverb starts. The manual advises a lower Mix when it is long.
- Low and High change how the reverb decays, not a tone control after it.
- Shimmer is a pitch shifter. With the plate it regenerates, so it works inside the reverb. The V1 manual says the same of its shimmer in all types.

Published descriptions of reverbs of the same kind, used as a starting point for our own:

| Reverb type | Reference |
|---|---|
| Plate | Dattorro 1997 [3]: input diffusers and a figure-of-eight tank with moving all-pass filters |
| Spring | Välimäki, Parker and Abel 2010: chains of all-pass filters that smear lows and highs differently |

None of this is known to be what Strymon does.

## 4. Controls

### Knobs

| Control | What the original does (manual) | Published numbers |
|---|---|---|
| Decay | Length of the reverb | none |
| Pre-Delay | Time before the reverb starts | none |
| Mix | Full dry to full wet | equal parts at about 3 o'clock |
| Low | Lows inside the reverb: damped at minimum, none at maximum | none |
| High | Highs inside the reverb: damped at minimum, none at maximum | none |
| Shimmer | Amount of pitch-shifted sound | none |

### Switches

| Switch | Positions |
|---|---|
| Verb | plate; room, from a bedroom to an arena; spring |
| Mod | off, light, deep |

### Shimmer by reverb type

| Verb | Pitch |
|---|---|
| Plate | octave up, regenerating: each round goes up again |
| Room | octave plus a fifth |
| Spring | octave down, with a pulsing tremolo that gets faster past 12 o'clock |

### Footswitches and hidden settings

| Setting | Behaviour | Default |
|---|---|---|
| ON | on and bypass | |
| FAV | recalls the favorite setting. Holding it, then pressing again, saves | |
| Boost/Cut | ±3 dB while on, saved with each preset | 0 dB |
| Spillover | reverb rings out after bypass or a preset change | off |
| Bypass | true or buffered | true |
| Input level | instrument, or line with 10 dB more headroom | instrument |
| EXP/MIDI jack | expression pedal on any knob, or MIDI | expression on Mix |

### MIDI controllers

Useful as a list of what the original treats as one parameter.

| CC | Parameter | CC | Parameter |
|---|---|---|---|
| 11 | Verb, 1 to 3 | 15 | Mod, 1 to 3 |
| 12 | Decay | 16 | Mix |
| 13 | Low | 17 | High |
| 14 | Pre-Delay | 18 | Shimmer |

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/neblina/Reverb.h`, `Reverb.cpp` | The reverb: only the wet signal |
| `pedals/neblina/Neblina.cpp` | Knobs, defaults, Mix, layout |
| `core/dsp/Ring.h` | Delay memory and diffusers |
| `render/pedals/neblina.json` | The looks, measured on the photos |

Everything runs at the sample rate of the project. All values in this section are **ours** unless noted.

### Order of the signal

Pre-delay, input tone (Low, High), diffusers, tank, output. Shimmer takes the output of the tank, shifts it and feeds it back in after the input tone.

| Knob | Mapping |
|---|---|
| Decay | seconds for 60 dB, evenly spread in ratio. Plate 0.5 to 20, room 0.3 to 12, spring 0.6 to 7 |
| Pre-Delay | 300 ms × knob² |
| Mix | knob to the power of 2.41, then equal power. Equal parts at 75 %, three o'clock (manual) |
| Low | reverb time of the lows: 8 to 100 % of the middle's. Input high-pass 200 to 20 Hz |
| High | reverb time of the highs: 6 to 100 %. Corner 900 Hz to 9 kHz, input low-pass 3 to 18 kHz |
| Shimmer | level of the shifted signal, divided by how much the tank builds up, so it never runs away |
| Mod | off; light 0.14 ms at 0.55 Hz; deep 0.45 ms at 0.85 Hz. Every line has its own speed |

### Plate and room

Eight delay lines that feed each other equally (Hadamard matrix), each with a diffuser inside. The gain of each line follows from its length, so Decay is the true reverb time.

| | Plate | Room |
|---|---|---|
| Lines | 31.7 to 61.7 ms | 41.9 to 88.7 ms × size |
| Size | fixed | 0.4 to 1.6, follows Decay: bedroom to arena |
| Diffusers inside | 4.3 to 11.9 ms, 0.5 | the same |
| Diffusers before | four per side, 3.4 to 12.7 ms, 0.75 and 0.625 | the same |
| First sound | at once, straight from the diffusers | five early reflections per side, from 9.1 ms × size |

### Spring

One tank per side with two springs. Chains of first-order all-pass filters delay highs and lows differently, which makes the drip. They run at about 9.6 kHz, because springs carry little above 4 kHz.

| | Value |
|---|---|
| One way through the springs | 33.3, 41.1, 35.9, 44.3 ms |
| All-pass filters | 50 on the way in, 100 per round trip, coefficient 0.62 |
| Above 4.5 kHz | a faint, short, diffuse sound that arrives with the springs |
| Damping | 650 Hz at High 0 %, none at 100 % |

### Shimmer

Two read heads that take turns over 90 ms. No lows below 120 Hz and little above 5 kHz go in, and the level is limited.

| Verb | Pitch (manual) | Extra |
|---|---|---|
| Plate | × 2, and again on every round | |
| Room | × 3 | |
| Spring | × 0.5 | tremolo 4 Hz, up to 12 Hz past the middle of the knob. The amount is reached at the middle |

Changing Verb fades out, clears the reverb and starts again.

### Differences in the looks

- Other names, in similar letters.
- The footswitch FAV and its light are left out: presets and scenes do that here. The name stands further left instead, level with the footswitch, and the maker is left out.
- The box is as high as all our pedals, and the camera leans 12 degrees towards the player.

## 6. Checks

`tests/TimePedalTests.cpp`, groups "Neblina" and "Neblina cost". There is nothing to compare with, so these check that the reverb does what this file says.

| Check | Result |
|---|---|
| Reverb time at 1 kHz, plate at 10 / 50 / 90 % | 0.73 / 3.15 / 13.7 s, wanted 0.72 / 3.16 / 13.8 |
| Room | 0.46 / 1.97 / 8.3 s, wanted 0.43 / 1.90 / 8.3 |
| Spring | 0.78 / 2.03 / 5.2 s, wanted 0.77 / 2.05 / 5.5 |
| High and Low at 0 % | highs and lows die clearly sooner than at 100 % |
| Echo density of the plate (1 = as dense as noise) | 0.49 at 40 ms, 0.89 at 100 ms, 1.0 from 200 ms |
| Shimmer at 100 %, against the note | plate -7 dB (octave), -16 dB (two octaves); room -6 dB; spring -13 dB |
| Shimmer at 0 % | nothing above -45 dB |
| Loudness of the wet signal against the input | -0.4 to +3.6 dB, whatever Decay is |
| Left against right | unrelated: correlation of 0.05 at most, with noise |
| Everything at its end, 8 s of a loud chord with noise | stays in bounds |
| Pre-delay, Mix at both ends, clicks, silence, broken input, block sizes | pass at 44.1, 48, 96 and 192 kHz |
| Cost, stereo 48 kHz | 0.6 to 0.8 % of a core |

## 7. Caveats and open questions

- **The sound is ours.** The number of echoes, their spacing, the decay times and the modulation are not published. This pedal follows the original in what the controls do, not in how it sounds.
- **Decay in seconds and Pre-Delay in milliseconds** are not given anywhere we looked. Both ranges are our choice.
- **"No damping" at the maximum of Low and High** describes the knob, not a frequency. The corner frequencies are our choice.
- **Mod** has two strengths without any published speed or depth.
- **Mix** is the one knob with a published point: equal parts at about 3 o'clock, not at noon. The curve around it is our choice.
- **A recording of a real unit** would settle most of this: a click through each reverb type at three Decay positions gives decay time, spacing and damping.
- **Spring tremolo.** The manual says the speed rises past 12 o'clock, but not from what to what.

## 8. Sources

1. [Strymon blueSky V2 manual, revision C](https://www.strymon.net/manuals/blueSky_v2_UserManual_RevC.pdf): all controls, specs and MIDI numbers.
2. [Strymon blueSky V1 manual](https://www.strymon.net/manuals/blueSky_UserManual.pdf), revision B: the differences to V1.
3. [Jon Dattorro, Effect Design Part 1](https://ccrma.stanford.edu/~dattorro/EffectDesignPart1.pdf), Journal of the Audio Engineering Society, 1997: plate reverb structure.
4. V. Välimäki, J. Parker, J. S. Abel, "Parametric Spring Reverberation Effect", Journal of the Audio Engineering Society, 2010: spring reverb structure.
5. [Guitar.com, blueSky V2 review](https://guitar.com/reviews/effects-pedal/strymon-bluesky-v2-review/): seen in a search result only, no numbers used.
6. [Kraft Music, Strymon blueSky V2](https://www.kraftmusic.com/products/strymon-bluesky-reverberator-v2-reverb-pedal): photo straight from above, the main one for the artwork.
7. [Vintage King, Strymon blueSky V2](https://vintageking.com/products/strymon-bluesky-v2-reverberator-pedal): photo at an angle, for the shape of the box.
