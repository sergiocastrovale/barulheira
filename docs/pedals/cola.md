# Cola

<img src="images/cola.webp" alt="Cola" height="360">

Small compressor after the Xotic SP Compressor. Origins are explained in the [index](../README.md).

## How to use it

It makes quiet notes louder and loud ones quieter, so everything rings longer and more evenly. Mixing in the clean guitar keeps the attack of the pick.

- **Place:** first, right behind the guitar. After distortion it only lifts the noise.
- **Blend:** the clean guitar alone at the left, the compressed one alone at the right. 50 to 70 % sounds like no compressor at all, only better.
- **The small lever:** how much it compresses. HI at the top, LO in the middle, MID at the bottom.
- **Volume:** unity at about the middle. All the way up it is a clean boost of 15 dB.
- In the menu of the pedal are the four small switches from inside the real one:
  - **Attack and release:** Slow is the soft pump of the seventies. Fast catches the pick, and is back sooner.
  - **High cut:** off gives a little more sparkle.
  - **Input pad:** for loud pickups. Takes 4.6 dB and some bass.
- **Plugged into it:** guitar, or another pedal in front.

| To get | Lever | Blend | Volume | Attack and release |
|---|---|---|---|---|
| Always on, hardly noticed | LO | 60 % | 55 % | Slow |
| Country picking | MID | 80 % | 55 % | Fast |
| Long clean solo notes | HI | 100 % | 50 % | Slow |
| Clean boost | LO | 0 % | 80 % | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Xotic, SP Compressor |
| Circuit we follow | That of the SP is not public. Its manual describes the controls [1]. The compressors with this kind of sound come from the MXR Dyna Comp, whose circuit is known completely [2]. So: the circuit of a Dyna Comp, with the controls of the SP around it |
| Looks | Drawn after Xotic's photos and the drawing in the manual [1] [3] |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Boost | up to 15 dB | [3] |
| Input and output impedance | 1 MΩ and 10 kΩ | [1] |
| Supply | 9 V, 5 mA | [1] |
| Size | 89 x 38 x 38 mm | [1] |
| Switches inside | 1 and 2: attack and release. 3: high cut with 220 pF. 4: input pad, which also cuts bass | [1] |

## 3. Circuit

Numbers of the parts as in [2]. "Ours" means that nothing is published.

| Part | Value | Function | In our model |
|---|---|---|---|
| C1, R1, R2, Q1, R3 | 10 nF, 10 kΩ, 1 MΩ, 2N3904, 10 kΩ | Input follower | yes |
| Input pad | 1.1 nF in series, 470 kΩ instead of R1 | 4.6 dB less, and less bass | ours |
| C2, R4, R5, R6, trimmer | 1 µF, 1 MΩ, 470 kΩ, 1 MΩ, 2 kΩ in the middle | Bias of the amplifier | yes |
| R7, C4, C3 | 15 kΩ, 10 nF, 1 µF | The amplifier hears the difference across half of the trimmer: a ninth of the bass, all of the treble | yes |
| CA3080 | | Amplifier whose gain follows a current | a current that follows the tanh of its input |
| R8, C5 | 150 kΩ, 1 nF | Load. Takes the extra treble away again | yes. C5 is 780 pF, and High Cut adds 220 pF |
| Q2, R9, R10 | 2N3904, 10 kΩ, 10 kΩ | Gives the signal twice, once turned around | yes |
| C6, R11, D1, Q3 and C7, R12, D2, Q4 | 10 nF, 1 MΩ, 1N914, 2N3904 | Each empties C8 on one half of the wave when it gets louder than about 0.6 V | yes |
| R13, C8 | 150 kΩ, 10 µF | The memory for loudness. Fills up again slowly | yes. 4.7, 2.2 or 1 µF for the faster steps, ours |
| Q5, R17 | 2N3904, 27 kΩ | Turns it into the current of the amplifier | yes |
| Sustain | 470, 120 or 10 kΩ instead of a pot of 500 kΩ | More current, more gain, more compression | ours |
| C9, R14, volume | 50 nF, 10 kΩ and 50 kΩ | Output of the original | as a load of 60 kΩ |
| Blend, Volume, 15 dB | | Clean path beside it | ideal, ours. The compressed side is halved so that both are about equally loud |

## 4. Controls

| Control | Range | Default | What it does |
|---|---|---|---|
| Volume | up to 15 dB, audio | 55 % | Loudness of everything |
| Blend | 0 to 100 % | 70 % | Share of the compressed guitar |
| Sustain | High, Low, Mid | Mid | The lever, from top to bottom |
| Attack and release | Slow, Medium, Fast, Fastest | Slow | Switches 1 and 2 |
| High cut | Off, On | On | Switch 3 |
| Input pad | Off, On | Off | Switch 4 |
| Plugged into it | see [birra.md](birra.md) | Guitar | |

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/cola/ColaCircuit.h` | Everything |
| `core/dsp/GuitarSource.h` | The pickup, cable and pots of the guitar |
| `render/pedals/cola.json` | The looks, measured on the photos |

Two sections, solved one after the other: the input up to the amplifier, and the splitter with both detectors. C8 and Q5 are calculated step by step between them, because C8 moves slowly. It runs at 192 kHz.

### Differences in the looks

- Our own words in our own letters, and none for the two jacks. The small lever sits lower, with more room between the knobs and the edge.
- The knobs are white and not clear like glass.

## 6. Checks

`tests/MorePedalTests.cpp`, groups "Cola", "Cola circuit", "Cola cost" and "cola at rest". References from `tests/spice/cola.py`. All inputs are plucked notes, Volume 50 to 70 %.

| Case | Note, voltage | Setting | Output peak | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| low | 196 Hz, 0.25 V | Low | 0.653 V | -63.0 dB | -50 |
| middle | 147 Hz, 0.25 V | Mid | 1.262 V | -63.5 dB | -50 |
| high | 110 Hz, 0.20 V | High | 2.187 V | -67.1 dB | -50 |
| quiet | 82 Hz, 2 mV | High | 0.093 V | -74.2 dB | -50 |
| mixed | 196 Hz, 0.25 V | Mid, Blend 50 %, Fastest, High cut off | 0.766 V | -60.2 dB | -50 |
| pad | 110 Hz, 0.60 V | High, Medium, Input pad, behind a pedal | 1.047 V | -49.3 dB | -42 |

| Check | Limit | Measured |
|---|---|---|
| Clean boost at most | 14 to 15.5 dB | 15 dB |
| Clean guitar, -50 against -14 dBFS | no difference | passes |
| Compression, the same with Blend at 100 % and Mid | 8 to 35 dB | passes |
| Aliasing at its loudest, -12 dBFS tone at 440 / 1318.5 / 2637 Hz | -110 dB | -130 dB or better |
| Processing cost, stereo 48 kHz | 12 % of a core | 4.6 % |

## 7. Caveats and open questions

- **Not the circuit of the SP.** A tracing of its board would replace the guesses marked "ours" above. Its real behaviour can differ, above all in the attack.
- The two switches for attack give four steps in the manual without times. Ours follow its order, and nothing else is known.
- The real one hisses when it lifts quiet notes, ours does not.

## 8. Sources

1. [Xotic, SP Compressor manual](https://xotic.us/support-faq/pdf/SP_Compressor_manual.pdf): controls, switches, specifications.
2. [ElectroSmash, MXR Dyna Comp analysis](https://web.archive.org/web/2020/https://www.electrosmash.com/mxr-dyna-comp-analysis), kept by the Internet Archive: complete drawing and values.
3. [Xotic, SP Compressor](https://www.xotic.us/effects/sp-compressor): photos, boost.
