# Aperto

Compressor, clean boost and three-band EQ in one box. Origins are explained in the [index](README.md).

## 1. Exact model

There is none. Aperto is an original design and does not follow a real pedal or a schematic. Every value below is **ours** unless marked otherwise. The goals were a clean boost without distortion, a compressor that works on a five-string bass without pumping on the waveform, and an EQ that is exactly transparent at noon.

## 2. Published specs

None. The specs are the ones this file and the tests define:

| Item | Value | Held by |
|---|---|---|
| Added latency | none | the pedal reports none |
| Transparency with everything off or flat | difference below 1e-6 of full scale | test |
| Boost accuracy | ±0.1 dB from 0 to 24 dB, distortion below -100 dB | test |

## 3. Circuit

Digital, no parts. Signal path: compressor gain, boost gain, then the EQ. Compressor and boost are plain gains, so the dry and compressed paths stay in phase.

### Compressor

| Constant | Value | Purpose |
|---|---|---|
| Detector high-pass | 90 Hz, one pole | Keeps lows from controlling the gain |
| Detector link | highest peak of left and right | The stereo image does not move |
| Knee | 8 dB, quadratic | Soft start of compression |
| Reference level | -18 dBFS | A steady tone here keeps its level at every Comp setting |
| Threshold | -10 - 24 × amount, in dB | amount is the Comp knob from 0 to 1 |
| Ratio | 1 + 5 × amount | up to 6:1 |
| Make-up gain | the reduction a steady tone at the reference level gets | derived from the curve |
| Attack | 6 ms (one-pole) | |
| Hold | 17 ms | Half a cycle of a low B (30.9 Hz), so the gain does not follow the waveform |
| Hold slack | 0.1 dB | Sampled peaks of a steady note are never exactly equal |
| Release | 120 ms (one-pole) | |

What the Comp knob does (derived from the formulas above, steady tone with its energy above the detector's 90 Hz corner):

| Comp | Threshold | Ratio | Make-up | Output for -40 dBFS in | Output for -6 dBFS in |
|---|---|---|---|---|---|
| 0 % | -10 dB | 1:1 | 0 dB | -40.0 dB | -6.0 dB |
| 25 % | -16 dB | 2.25:1 | 0.1 dB | -39.9 dB | -11.4 dB |
| 40 % (default) | -19.6 dB | 3:1 | 1.3 dB | -38.7 dB | -13.8 dB |
| 50 % | -22 dB | 3.5:1 | 2.9 dB | -37.1 dB | -14.6 dB |
| 75 % | -28 dB | 4.75:1 | 7.9 dB | -32.1 dB | -15.5 dB |
| 100 % | -34 dB | 6:1 | 13.3 dB | -26.7 dB | -16.0 dB |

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
| Comp | 0 to 100 % | 40 % | linear to amount 0 to 1, see the table above |
| Blend | 0 to 100 % | 100 % | gain = 1 + blend × (compressor gain - 1) |
| Boost | 0 to +24 dB | 6 dB | linear in dB |
| Bass, Mid, Treble | ±12 dB | 0 dB | linear in dB |
| Comp switch | on/off | on | 10 ms fade |
| Boost switch | on/off | off | 10 ms fade |

The Comp light shows the gain reduction: full brightness without reduction, 30 % at 16 dB or more.

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/aperto/Aperto.cpp`, `.h` | Parameters and the per-sample loop |
| `core/dsp/Compressor.h` | Detector and curve. Computes only a gain |
| `core/dsp/ToneStack.h` | The three EQ bands, double precision |
| `core/dsp/SmoothedSwitch.h` | 10 ms fades of the switches |

- Knobs are smoothed over 30 ms. EQ coefficients are recalculated every 16 samples while a knob moves.
- The detector keeps running while Comp is off, so switching it on starts from the right gain.
- No oversampling: nothing in the pedal distorts on purpose.
- The boost has no limit inside the pedal. Loud input plus 24 dB can go over 0 dBFS, which only the output of the plugin or the DAW will clip.

## 6. Checks

`tests/ApertoTests.cpp`, through the plugin's real audio callback at 44.1, 48 and 96 kHz.

| Check | Compared against | Limit |
|---|---|---|
| Everything off, blend 0 %, boost 0 dB, comp 0 %, host bypass | the input, block sizes 1 to 2048 | below 1e-6 |
| Boost 1, 6, 12, 24 dB | the knob value, 997 Hz | ±0.1 dB, distortion below -100 dB |
| EQ at the band frequency and far away | the share of the knob value expected there | ±0.5 dB |
| Compressor curve, Comp 25, 50, 100 % at -50, -30, -18, -6 dB | the formulas in section 3 | ±0.3 dB, distortion below -60 dB |
| Low notes 30.9, 41.2, 82.4 Hz at full compression | pure tone | distortion below -50 dB |
| Attack | 6 ms | ±1 ms |
| Release including hold | 143 ms (17 + 120 + 6) | ±8 ms |
| Switching Comp, Boost, bypass | step size of the steady tone | no larger than a 10 ms fade allows |
| Processing cost | one core, stereo 48 kHz | limit 5 %, measured 0.17 % |

## 7. Caveats and open questions

- All values are ours. Free to change, as long as the tests change with them.
- The detector's 90 Hz high-pass means a pure low E on a bass (41 Hz) is compressed less than its level suggests. That is intended.
- At 100 % Comp a noise floor is lifted by the 13.3 dB of make-up gain. There is a gate at the start of the board, none in this pedal.

## 8. Sources

None outside this repository.
