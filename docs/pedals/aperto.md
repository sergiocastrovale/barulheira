# Aperto

<img src="images/aperto.webp" alt="Aperto" height="360">

Two compressors in a row after the Origin Effects Cali76 Stacked Edition, with a clean boost and a three-band EQ of our own. Origins are explained in the [index](../README.md).

## How to use it

Use it to even out your playing, to push the pedal behind it, or as an EQ that is always on. It has two footswitches: Comp and Boost work alone or together. The EQ stays on in either case.

- **Place:** first, so every pedal after it gets a steady signal. The maker also advises the place right after the guitar. Last, if you want the boost to raise the volume and not the distortion.
- **In:** there is no threshold knob. More In means more compression, and far up the preamp begins to distort. Set it until the Stage 1 light glows on normal notes and is bright on loud ones.
- **Att/Rel:** left is a fast attack with a slow release, smooth and even. Right is a slow attack with a fast release, which lets the pick through and lifts the end of a note. On bass keep it left of the middle: a fast release distorts low notes, as in the original.
- **Thru:** how hard the first compressor drives the second. Fully left the second one hardly works. The first should work harder than the second.
- **Dry and Out:** the untouched and the compressed signal, mixed freely. Some Dry brings back the attack.

| To get | In | Att/Rel 1 | Thru | Att/Rel 2 | Dry | Out | Boost and EQ | Factory preset |
|---|---|---|---|---|---|---|---|---|
| Even clean chords | 48% | 50% | 45% | 30% | 20% | 44% | Bass -1.5, Treble +2 dB | Clean Squeeze |
| A lift for solos | 42% | 50% | 45% | 30% | 30% | 44% | Boost 8 dB, Mid +3 dB | Solo Lift |
| Steady bass | 50% | 50% | 45% | 30% | 15% | 44% | flat | first pedal in Bass Grit |
| Long sustain | 65% | 30% | 60% | 20% | 0% | 40% | flat | |
| Slightly dirty amp | 95% | 60% | 70% | 40% | 0% | 36% | flat | |
| Guitar straight into the desk, distorted, 1971 | 95% | 60% | 75% | 40% | 0% | 40% | Bass +2, Mid +3, Treble -9 dB | Dark Hound |

## 1. Exact model

| | |
|---|---|
| Maker and model | Origin Effects, Cali76 Stacked Edition (Cali76-SE) |
| What it is | Two complete compressors in the style of the UREI 1176 in series, built from discrete class A transistors |
| Manuals used | 2019 and 2022 |
| Boost and EQ | Not in the original. They are **ours** |
| Looks | Drawn after photos of a Cali76 Stacked Edition in its silver box with the black field, at two shops. See the end of the sources |

Origin publishes no schematic, no ratio, no threshold and no times. Where its manual gives only behaviour, the figures are those of the UREI/Universal Audio 1176 the pedal is based on, or ours. **This is a model of the published behaviour, not of the circuit, and it was never compared with a real unit.**

## 2. Published specs

| Item | Value | Origin | In our pedal |
|---|---|---|---|
| Topology | two Cali76 compressors in series, FET, no VCA, no op amps | manual | two equal stages |
| Threshold | fixed, inside | manual | fixed |
| In | gain of the preamp before compressor 1. Too much makes it clip and distort | manual | same |
| Att/Rel 1 and 2 | left: fast attack and slow release. Right: slow attack and fast release | manual | same |
| Thru | level into compressor 2. To the left it stays below its threshold | manual | same |
| Dry | amount of untouched signal at the output | manual | same |
| Out | level of the compressed signal at the output | manual | same |
| Lights | one per compressor, brighter with more reduction | manual | same |
| Impedances | 1 MΩ in, 1 kΩ out | manual | not modelled, no effect behind an audio interface |
| Supply | 24 V inside (current version) | manual | sets the level where the preamp clips |
| Attack of an 1176 | 20 to 800 µs | manual (Universal Audio) | same range |
| Release of an 1176 | 50 ms to 1.1 s | manual (Universal Audio) | same range |
| Ratios of an 1176 | 4, 8, 12, 20:1 | manual (Universal Audio) | 4:1 per stage |

## 3. Circuit

0 dBFS stands for 1 V peak. Signal path: In, preamp, compressor 1, Thru, compressor 2, Out, plus Dry. Then boost and EQ.

### One compressor

| Constant | Value | Origin |
|---|---|---|
| Threshold | -10 dB (1 V = 0 dB), in the middle of the knee | ours |
| Ratio | 4:1, both together 16:1 | ours. The softest of the 1176; other Cali76 models start there too |
| Knee | 12 dB wide | ours. A published analysis of the 1176 finds a softer knee at low ratios |
| Attack | 20 to 800 µs, equal knob travel per octave | manual (Universal Audio); curve ours |
| Release | about 50 ms to 1.1 s, equal knob travel per octave | manual (Universal Audio); curve ours |
| Memory | 30 % of the reduction is held by a second capacitor with 0.25 s | ours. The 1176 manual describes reduction that stays after a long loud passage |
| Second harmonic of the FET | 0.8 % × (1 - gain) × volts | ours, for 0.09 to 0.16 % at 7 dB |
| Stereo | the louder side sets the gain of both | ours. The original is mono |

The slowest release uses 0.8 s in the code: together with the memory it measures 1.1 s from outside.

The original listens to its own output. Our code calculates the result of that loop directly from the input, so attack and ratio are the ones measured from outside.

| Input into one compressor | -20 dB | -10 dB | 0 dB | +10 dB | +20 dB |
|---|---|---|---|---|---|
| Reduction (derived) | 0 dB | 1.1 dB | 7.5 dB | 15 dB | 22.5 dB |

### Preamp and output

| Constant | Value | Origin |
|---|---|---|
| Clipping | ±11 V | derived from the 24 V supply |
| Third harmonic below that | grows with the square of the level | fitted to measured 1176 units: 0.01, 0.06, 0.25 % at 0, +9, +16 dBu |
| Output capacitor | 2 Hz high-pass on the compressed path | ours. Keeps back the 0 Hz part the FET curve adds |

### EQ

| Band | Type | Frequency | Q |
|---|---|---|---|
| Bass | low shelf | 100 Hz | 0.7071 |
| Mid | bell | 650 Hz | 0.7 |
| Treble | high shelf | 3.5 kHz | 0.7071 |

A shelf reaches half its dB value at the stated frequency. At 0 dB each band is an exact pass-through, so there is no bypass switch for the EQ.

## 4. Controls

| Control | Range | Default | Mapping |
|---|---|---|---|
| In | 0 to 100 % | 40 % | 0 to +36 dB, linear in dB. Ours |
| Att/Rel 1 | 0 to 100 % | 50 % | see the table below |
| Thru | 0 to 100 % | 45 % | -20 to +20 dB, linear in dB. Ours |
| Att/Rel 2 | 0 to 100 % | 30 % | see the table below |
| Dry | 0 to 100 % | 0 % | gain 0 to 1, linear. Ours |
| Out | 0 to 100 % | 44 % | gain 16 × knob⁴: silent, 0 dB at 50 %, +24 dB. Ours |
| Boost | 0 to +24 dB | 6 dB | linear in dB |
| Bass, Mid, Treble | ±12 dB | 0 dB | linear in dB |
| Comp switch | on/off | on | 10 ms fade |
| Boost switch | on/off | off | 10 ms fade |

| Att/Rel | Attack | Release in the code |
|---|---|---|
| 0 % | 20 µs | 0.80 s |
| 25 % | 50 µs | 0.40 s |
| 50 % | 126 µs | 0.20 s |
| 75 % | 318 µs | 0.10 s |
| 100 % | 800 µs | 0.05 s |

Reduction of a steady tone, stage 1 / stage 2 (derived):

| Input peak | Default (In 40 %, Thru 45 %) | In 60 %, Thru 60 % |
|---|---|---|
| -40 dBFS | 0 / 0 dB | 0 / 0.1 dB |
| -30 dBFS | 0 / 0 dB | 1.8 / 3.0 dB |
| -20 dBFS | 3.4 / 0.8 dB | 8.7 / 5.2 dB |
| -10 dBFS | 10.8 / 1.8 dB | 16.2 / 7.0 dB |
| -6 dBFS | 13.8 / 2.3 dB | 19.2 / 7.8 dB |

The default Out makes the pedal as loud as the clean signal for plucked chords. The stage lights are dark without reduction and fully bright from 15 dB.

## 5. How our code models it

| File | Role |
|---|---|
| `core/dsp/FetCompressor.h` | One compressor: curve, detector, FET |
| `pedals/aperto/StackedCompressor.h` | Preamp, both compressors, Thru, Dry and Out |
| `pedals/aperto/Aperto.cpp`, `.h` | Parameters, oversampling, switches, boost |
| `core/dsp/ToneStack.h` | The three EQ bands, double precision |
| `core/dsp/SmoothedSwitch.h` | 10 ms fades of the switches |
| `render/pedals/aperto.json` | The looks, measured on the photos |

- Runs at 176 to 192 kHz, because the attack is as short as one sample at 48 kHz and the gain moves within the waveform.
- The oversampling delays the signal by a few samples, also with Comp off, and reports it to the DAW. Dry takes the same way, so it stays in phase with the rest.
- The detector follows the waveform, not an average. That is why a fast release distorts low notes.
- Both compressors keep running while Comp is off, so switching on starts from the right gain.
- Knobs are smoothed over 30 ms, except Att/Rel, which only changes speeds.
- The boost has no limit inside the pedal. Loud input plus 24 dB can go over 0 dBFS.

### Differences in the looks

- Other names, in similar letters. The maker's plate and the serial number are left out.
- On the original the knobs stand in two rows of three. Ours has all six in one row, with smaller knobs, and a second black field below it. That one, its light and its footswitch belong to Boost and EQ, which are ours, and are drawn in the manner of the rest.
- The big lens shows whether Comp is on.
- Stage 1 is the small light at the right, below its knobs, and stage 2 the one at the left, like on the original.
- The box is as high as all our pedals, and the camera leans 12 degrees towards the player.

## 6. Checks

`tests/ApertoTests.cpp`, through the plugin's real audio callback at 44.1, 48 and 96 kHz.

| Check | Compared against | Limit |
|---|---|---|
| Everything off, boost 0 dB, host bypass | the input, block sizes 1 to 2048 | below 1e-6 |
| Curve of one and of both compressors | the formulas in section 3 | ±0.4 and ±0.5 dB |
| Ratio far above the threshold | 4:1 and 16:1 | ±0.3 and ±3 |
| Attack at 0, 50, 100 % | 20, 126, 800 µs | ±5 % and 2 µs |
| Release at 0, 50, 100 % after a short sound | 1.1 s, 235 ms, 50 ms | ±12 % |
| Dry | the input, and in phase with Out from 41 Hz to 5 kHz | ±0.05 and ±0.1 dB |
| Aliasing with In, Att/Rel at maximum, 440 to 2637 Hz | | below -55 dB, measured -79 dB or better |
| Boost 1, 6, 12, 24 dB | the knob value, 997 Hz | ±0.1 dB, distortion below -100 dB |
| EQ at the band frequency and far away | the share of the knob value expected there | ±0.5 dB |
| Switching Comp, Boost, bypass | step size of the steady tone | no larger than a 10 ms fade allows |
| Processing cost | one core, stereo 48 kHz | limit 6 %, measured 1.2 % |

Distortion of one compressor at 7 dB of reduction, against two real 1176 units measured at 20:1 with the fastest times (Moore):

| Tone | Real units, fastest release | Ours, fastest release | Ours, slowest release |
|---|---|---|---|
| 1 kHz | 0.16 and 0.37 % | 0.16 % | 0.09 % |
| 50 Hz | 2.5 and 3.8 % | 2.5 % | 0.24 % |

The real units used the fastest attack as well. Our knob ties the fastest release to the slowest attack, so the comparison shows the size of the effect, not equality.

## 7. Caveats and open questions

- Ratio, knee, threshold, gain ranges and defaults are not published for the Stacked Edition. A measurement of a real unit would settle them.
- That its attack and release cover the range of the 1176 is an assumption.
- The harmonics are fitted to studio units of the 1176, not to the pedal.
- A component model of the 1176 Revision D reports a slowest release of 1.8 s instead of the 1.1 s of the manual. We follow the manual.
- Noise of the original is not modelled.
- Compression lifts the noise of the guitar. There is a gate at the start of the board, none in this pedal.

## 8. Sources

- [Origin Effects, Cali76 Stacked Edition manual, 2022](https://origineffects.com/wp-content/uploads/2022/08/Origin-Effects-Cali76-Stacked-Edition-manual.pdf): all controls, lights, place in the chain.
- [Origin Effects, product page](https://origineffects.com/product/cali76-stacked-edition/): supply and impedances of the current version.
- [Universal Audio, 1176LN manual](https://media.uaudio.com/assetlibrary/1/1/1176ln_manual.pdf): attack, release, ratios, behaviour after loud passages.
- [Austin Moore, thesis, University of Huddersfield](https://eprints.hud.ac.uk/id/eprint/34118/1/FINAL%20THESIS%20-%20MOORE.pdf): distortion measured on several 1176 units.
- [Sound on Sound, Cali76 Compact and Compact Deluxe](https://www.soundonsound.com/reviews/origin-effects-cali76-compact-compact-deluxe) and [Cali76 FET and Bass](https://www.soundonsound.com/reviews/origin-effects-cali76-fet-cali76-bass): ratios and threshold of the sister models.
- [Chicago Music Exchange, Cali76 Stacked Edition](https://www.chicagomusicexchange.com/products/origin-effects-cali76-stacked-edition-pedal-657499): photo straight from above, the main one for the artwork.
- [zZounds, Cali76 Stacked Edition](https://www.zzounds.com/item--ORICALI76STACKED): photos from the side, for the height of knobs and lens.
