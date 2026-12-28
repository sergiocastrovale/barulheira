# Espiral

<img src="images/espiral.webp" alt="Espiral" height="360">

Phaser after the Boss PH-3. Origins are explained in the [index](../README.md). One more is used here: **recording** means measured by us in the demo recordings Boss publishes [3].

## How to use it

Use it for a classic swirl, for sweeps that never seem to end, or for movement in time with the song.

- **Place:** after overdrive for a clear sweep, before it for a softer one that blends in.
- **Stage:** 4 is the classic soft swirl. 8, 10 and 12 are denser. Fall and Rise go in one direction for ever. Step jumps.
- **Res:** at 0% it is round, higher it gets sharper and more vocal.
- **Sync:** locks the sweep to the closest note length of the song's tempo.
- **Rate fully left:** the filter stands still, which works as a fixed tone colour.

| To get | Rate | Depth | Res | Stage | Factory preset |
|---|---|---|---|---|---|
| Classic swirl | 2.5 s | 80% | 0% | 4 | Vintage Swirl |
| Endless rise | 3.4 s | 80% | 65% | Rise | Barber Pole |
| Rhythmic jumps | to taste, Sync on | 80% | 50% | Step | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Boss (Roland), PH-3 Phase Shifter |
| Made | since 2000, still in production |
| Manuals used | © 2000 [2] and the revision of 2018 [1]. Same controls, same text |
| Looks | Drawn after Boss's own photo of the PH-3 as sold today [7] |

The pedal is digital. No schematic or service notes were found, and its program is not public. The manual gives the seven modes and the range of the tempo. **Everything about the filters comes from Boss's own recordings:** the last chord of each example rings for a few seconds while the notches travel through its overtones, which shows where they are.

The older analog Boss phasers are not copied. Their drawings were only used to see how Boss wires resonance (section 3).

## 2. Published specs

| Item | 2000 [2] | 2018 [1] |
|---|---|---|
| Input impedance | 1 MΩ | 1 MΩ |
| Output impedance | 1 kΩ | 1 kΩ |
| Nominal level, in and out | -20 dBu | -20 dBu |
| Residual noise | -92 dBu (IHF-A) | not given |
| Current at 9 V | 50 mA | 40 mA (Boss's web page: 50 mA) |
| Inputs and outputs | mono, buffered bypass | the same |
| Tempo range | 0.2 to 16 s per cycle | the same |

## 3. What the recordings show

Method: follow the level of up to 70 overtones while the chord dies away, then find the phaser that explains their movement best (2 to 12 stages, one or two in a row, any feedback, any sweep). "Unexplained" is the average movement that is left, in dB. Overtones of a chord also beat against each other, so it never gets close to zero.

Unexplained movement for each number of stages, everything else fitted anew each time:

| Recording | Time | No phaser | 2 | 4 | 6 | 8 | 10 | 12 | 2 × 2 | 2 × 4 | 2 × 6 |
|---|---|---|---|---|---|---|---|---|---|---|---|
| Guitar, 1st example | 17.4 to 21.3 s | 4.21 | 3.80 | **3.08** | 3.88 | 4.02 | 4.06 | 4.01 | 3.80 | 3.10 | 3.88 |
| Guitar, 2nd example | 34.6 to 38.1 s | 4.79 | 4.42 | 4.38 | 4.17 | **3.73** | 4.01 | 4.15 | 4.41 | 4.34 | 4.19 |
| Bass, end | 49.6 to 55.1 s | 6.08 | 5.60 | **4.24** | 5.07 | 5.25 | 5.32 | 5.36 | 5.55 | 4.31 | 5.07 |

So the first is 4 stages without feedback, the second 8 stages with a feedback of 0.15 to 0.17, the bass 4 stages with 0.63 to 0.65. Two groups of four come close to four stages, because feedback can make them look alike. The simpler answer fits best and matches a mode of the pedal. A third guitar example, 40 to 51 s, is RISE with a feedback of 0.36 to 0.38.

The start of the bass recording, 0.4 to 6.2 s, fits 4 stages with about the same feedback. 10 stages, 12 stages and STEP were not found in either recording.

**Sweep**

| | 4 stages, guitar | 4 stages, bass | 8 stages |
|---|---|---|---|
| Lowest and highest corner | 110 and 3670 Hz | 211 and 1750 Hz | 593 and 6190 Hz |
| Centre, in octaves | 636 Hz | 608 Hz | 1915 Hz |
| To each side | 2.5 octaves | 1.5 octaves | 1.7 octaves |
| Time of a cycle | 2.90 s | 3.34 s | 2.75 s |

- Both 4-stage recordings have the same centre on a logarithmic scale, with a different width. So Depth widens the sweep around a fixed centre, in octaves.
- The sweep is a triangle, slightly bent: quick through the lows, slower above. The bend is weak evidence. It helps the first recording (3.08 against 3.25 for straight in octaves) and makes no difference to the other two (3.73 against 3.69, 4.24 against 4.23). A triangle that is straight in Hz is clearly wrong (3.75, 4.27 and 4.61).

**Resonance**

- Feedback taken from the output of the filters into the input, where the clean part of the mix is taken *after* that point: `(1 + P) / (1 - g P)`. Taking the clean part before it explains less (4.33 against 4.23). The analog PH-1R is wired the same way [4].
- The feedback loses lows below about 90 Hz (4.21 against 4.25, a weak sign). No loss of highs was found.

**Rise**

- Peaks and notches move up in straight, parallel lines: 0.53 octaves per second, 1.85 octaves apart, so one comes past every 3.5 s. That is from 11 s of playing, 40.2 to 51.3 s. Single distances are 1.75 to 1.95 octaves. The last chord alone, 51.8 to 55.8 s, fits best with 3.1 to 3.2 s and 2.0 to 2.1 octaves, but it is short.
- **How the filters are grouped is not decided.** Pairs give equal distances, groups of four give 1.75 and 1.95 octaves in turn. The last chord fits both: 4.19 for pairs, 4.12 for fours, 4.21 for sixes, 4.85 without a phaser. The choice moves a notch by 0.05 octaves.
- The strength is the same from 250 Hz to at least 6 kHz. Below it fades: 24 dB of movement at 220 Hz, 17 dB at 165 Hz, 8 dB at 110 Hz. A second-order high-pass at 150 Hz on the shifted sound gives the same.

**Knobs.** Where the knobs stood in the demos is not published. The manual prints eight example settings [2], and we assume that the demos use four of them. The knobs are drawn, not numbered, so the percentages are read from the pictures, for a knob that turns 300°.

| Recording | Example in the manual | Knob | Our curve gives | Recording |
|---|---|---|---|---|
| Guitar, 1st example | Vintage Phase Shift 1 | Res 0 % | feedback 0 | 0 |
| Guitar, 2nd example | Standard Phase Shift | Res 50 % | 0.22 | 0.15 to 0.17 |
| Guitar, RISE | Standard FALL/RISE | Res 65 % | 0.38 | 0.36 to 0.38 |
| Bass | Vintage Phase Shift 2 | Res 80 % | 0.58 | 0.63 to 0.65 |
| Guitar, RISE | Standard FALL/RISE | Rate 35 % | 3.45 s | 3.5 s |

- **For the assumption:** the Rate curve only uses the two end points of the manual, and still meets the fifth row. Feedback rises in the same order as the Res knob.
- **Not evidence:** how well the Res rows fit. Our curve was drawn through them.
- **Against it:** the bass sweep is 1.5 octaves wide to each side. With our reach that is Depth 47 %, but Vintage Phase Shift 2 has Depth at 80 %. So the bass was recorded with other settings, at least for Depth, and its Res may differ too.

## 4. Controls

| Control | What the original does (manual) | Published numbers |
|---|---|---|
| RATE | speed. At MIN the filter does not move | tempo: 0.2 to 16 s |
| DEPTH | how far the filter moves. At MIN it stops, except in FALL and RISE | none |
| RES | strength of the effect. High settings distort easily | none |
| STAGE 4 | "a light, vintage phaser effect with a classic feel" | 4 stages |
| STAGE 8 | "a balanced phaser sound" | 8 stages |
| STAGE 10 | "a deep phaser effect" | 10 stages |
| STAGE 12 | "with two six-stage phasers connected in series" | 2 × 6 stages |
| FALL, RISE | falls or rises without end | none |
| STEP | "filter modifications occur in a non-consecutive manner". One example is called "Random Step Sound" | none |
| Pedal | on and off, always starting at the lowest point. Held for two seconds: tap the tempo | |
| EXP/CTL jack | expression pedal on RATE, or a switch for the tempo | |

All eight examples of the manual, in percent of the knob's way. "Any" is printed as an arrow in both directions.

| Example | Rate | Depth | Res | Stage |
|---|---|---|---|---|
| Vintage Phase Shift 1 | any | 80 | 0 | 4 |
| Vintage Phase Shift 2 | any | 80 | 80 | 4 |
| Standard Phase Shift | any | 65 | 50 | 8 |
| Deep Phase Shift | any | 80 | 35 | 10 |
| Hard Resonance Sound | any | 80 | 65 | 12 |
| Standard FALL/RISE Sound | 35 | 80 | 65 | FALL or RISE |
| Random Step Sound | 50 | 100 | 100 | STEP |
| Tremolo Sound | 50 | 35 | 0 | 4 |

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/espiral/Phaser.h`, `Phaser.cpp` | the phaser |
| `pedals/espiral/Espiral.cpp` | knobs, defaults, tempo, layout |
| `render/pedals/espiral.json` | the looks, measured on the photos |

Runs at the sample rate of the project, without added delay. The feedback loop is solved exactly, so it needs no sample of delay either.

| Item | Value | Origin |
|---|---|---|
| Rate | 16 s × (0.2 / 16)^knob, stands still at 0 | manual (both ends), recording (the curve, one point) |
| Feedback | 0.93 × knob^2.1 | recording up to 80 %, if the knobs stood as assumed. Ours above |
| 12 stages, feedback | 1 - √(1 - feedback) in each of the two, so the peaks are as high as in the other modes | ours |
| Feedback high-pass | 90 Hz, first order | recording, weak |
| Bend of the triangle | 0.3 (0 would be straight in octaves) | recording, weak |
| Volume | (1 - feedback)^0.35 / √2; 12 stages: 0.5 instead of 0.35 | ours. A guitar gets 0 to 3 dB louder with full Res |

| Mode | Stages | Centre | Reach at full Depth | Origin |
|---|---|---|---|---|
| 4 | 4 | 610 Hz | ±3.2 octaves | recording |
| 8 | 8 | 1850 Hz | ±2.6 octaves | recording |
| 10 | 10 | 2640 Hz | ±2.4 octaves | ours, continued from 4 and 8 |
| 12 | 2 × 6, moving together | 1170 Hz | ±2.9 octaves | manual (2 × 6), ours (the rest) |
| STEP | 8 | as 8 | as 8 | ours |

- **Reach** follows from the two guitar recordings only if their Depth stood where the manual's examples say (80 and 65 %).
- **FALL and RISE:** six pairs of filters, 1.85 octaves apart (recording), all moving in one direction. Pairs, and six of them, are ours. A pair that arrives at one end (9 Hz, or above 15 kHz) goes on at the other. Far below the sound a pair turns it by a full circle, far above by nothing, and both are the same, so nobody hears the change. One cycle of Rate moves everything by one distance.
- **Depth in FALL and RISE** sets how much of the shifted sound is mixed in, 40 to 100 %. Ours: the manual only says that the effect does not stop at MIN.
- **STEP** jumps to a random place within the sweep four times per cycle, in 3 ms. Four is ours. The same place in a song always gives the same step.
- **Rate at 0** brings the sweep to its lowest point and leaves it there, so Depth moves a fixed filter.
- **Sync** replaces tapping the tempo. The cycle becomes the closest note length, dotted ones included, at the tempo of the song, and starts at its lowest point on the beat, as the original does when it is tapped.
- **Changing STAGE** fades to the clean sound and back in 10 ms.

### Differences in the looks

- Other names, in similar letters. The big words are those of the original.
- Where the original explains how to tap the tempo, ours has a small switch for Sync.
- The marks of the EXP/CTL jack are left out, as is the jack.
- The box is as high as all our pedals, and the camera leans 12 degrees towards the player.
- INPUT and OUTPUT are small and run up the sides, without arrows. So the lid is 1 cm shorter, with the jacks further down, and the knobs have more room.
- The name of the type has no number.

## 6. Checks

`tests/TimePedalTests.cpp`, groups "Espiral", "Espiral numbers" and "Espiral cost".

| Check | Result |
|---|---|
| Notches of 4, 8, 10 and 12 stages at two depths | right number, right place within 0.4 % |
| Corner frequencies, feedback and cycle time against section 3 | within the tolerances in "Espiral numbers" |
| Time of a cycle, way down mirrors way up, start at the lowest point | within 12 ms |
| RISE and FALL: one notch per cycle, an octave takes 1/1.85 of a cycle, in the right direction | within 2 and 3 % |
| RISE and FALL: ticks while pairs change ends, loud 82 Hz note | below -75 dB above 1.5 kHz |
| Sync: lowest point on the first beat of the bar, also when starting in the middle | within 20 ms |
| Volume, noise in the range of a guitar | -1.5 to +3 dB up to 60 % Res, at most +8 dB at 100 % |
| Clicks on every switch and knob, silence, broken input, block sizes, left and right apart | pass at 44.1, 48, 96 and 192 kHz |

The finished engine, with its knobs where the manual's examples have them, against the recordings:

| Recording | Without phaser | Ours | Best possible fit |
|---|---|---|---|
| Guitar, 1st example | 4.19 | 3.19 | 3.05 |
| Guitar, 2nd example | 4.77 | 3.73 | 3.70 |
| Bass, end (Depth set to 47 %, the width that was measured) | 6.06 | 4.42 | 4.23 |
| Guitar, RISE | 4.83 | 4.21 | 4.1 to 4.2 |

Time of the cycle and start of the sweep were taken from the recordings here.

## 7. Caveats and open questions

- **Knob positions of the demos are not known.** The width of the sweep at full Depth and the curve of Res depend on the assumption in section 3, and the bass recording speaks against part of it.
- **10, 12 and STEP were never heard by the measurement.** Number of stages is from the manual, the rest continues what 4 and 8 do. Whether the two halves of the 12-stage mode move together is not known.
- **STEP** has the least evidence of all modes: how many steps per cycle, how many stages, and whether the order is really random.
- **Distortion.** The manual warns that high Res distorts. That is the original running out of headroom. Ours does not distort.
- **Stereo.** The original is mono. Ours treats both sides the same.
- **A teardown exists** at [mirosol.kapsi.fi](https://mirosol.kapsi.fi/?p=2550). The site turns automated readers away, so it was not read. It may name the chips and the sample rate.
- **Best next step:** record white noise through a real PH-3, 20 s for each mode, knobs at 0, 50 and 100 %. That would settle every value marked "ours".

## 8. Sources

1. [Boss PH-3 owner's manual, 2018](https://static.roland.com/assets/media/pdf/PH-3_eng01_W.pdf): controls, specs, tempo.
2. [Boss PH-3 owner's manual, 2000](https://www.musicalstore2005.com/strumenti_accessori/boss_PH3.pdf), copy at a shop: residual noise, example settings.
3. [Boss PH-3 product page](https://www.boss.info/us/products/ph-3/): [guitar demo](https://static.roland.com/assets/media/mp3/ph_3_tonedemo.mp3) and [bass demo](https://static.roland.com/assets/media/mp3/ph_3_tonedemobass.mp3), 128 kbit/s MP3. Not part of this repository.
4. [Boss PH-1R drawing by R.G. Keen](https://music-electronics-forum.com/filedata/fetch?id=915102), 2007: wiring of the resonance in an older Boss phaser.
5. [Boss PH-2 drawing](https://superphasermods.blogspot.com/2009/08/schematics.html): looked at for its number of stages, no values used.
6. [Rex and the Bass, PH-3 review](http://www.rexbass.com/2015/02/boss-ph-3-phase-shifter-guitar-effect.html): confirms what the controls do.
7. [Boss, PH-3, photos](https://www.boss.info/global/products/ph-3/): photo straight from above, for the artwork.
