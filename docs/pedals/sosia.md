# Sósia

<img src="images/sosia.webp" alt="Sósia" height="360">

Pitch changer and delay after the Eventide H949 Harmonizer, a rack unit from the end of the seventies. Origins are explained in the [index](../README.md).

## How to use it

It writes the guitar into a memory and reads it at another speed. A little off, that is a second guitar. Far off, it is a harmony, or a machine that has gone mad.

- **Place:** behind the amp. That is where it was in a studio.
- **Pick a function:** FUNCTION SELECT in gives the red names, out gives the green ones. The four buttons beside it choose one.
- **MANUAL** does what the function needs: the pitch, or the speed of Random and Flange. The display shows the ratio: 0.500 is an octave down, 0.749 a fourth down, 1.498 a fifth up, 2.000 an octave up.
- **MIX** at 50 % is as much guitar as effect. Flange has the guitar in it already, so turn it to 100 %.
- **STEREO** puts the main output at the left and the Delay Only output at the right.
- **REPEAT** keeps the last 400 ms and takes nothing new until you step on it again.
- **Feedback with a changed pitch** climbs or falls with each round. Low and High shape it. High levels never end.
- **Switched off**, the echoes ring on, except with REPEAT or a lot of feedback. [More](../live.md#echoes-ring-on)

| To get | Function | Manual | Mix | Others | Factory preset |
|---|---|---|---|---|---|
| Thick leads of 1987 | red, ♭ | 40 %, display 0.989 | 36 % | Main feedback 60 % | Skating With the Martian |
| Thick leads of 1990, 9 cents flat | red, ♭ | 27 %, display 0.995 | 25 % | | For the Sake of Heaven |
| A second player | green, Random | 50 % | 50 % | Stereo | |
| Fourths below | red, Norm | 52.8 %, display 0.749 | 50 % | | |
| Spirals | red, Norm | display 1.060 | 60 % | Main delay 100, Main feedback 60 % | |
| Backwards | green, Reverse | display 1.000 | 100 % | | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Eventide Clockworks, H949 Harmonizer |
| Version we follow | The one of the owner's manual [1], with the de-glitch board LU618 |
| Looks | Drawn after Eventide's own photo of the front [2], which we turned from a rack unit into a box for the floor |

## 2. Published specs

All from the manual [1].

| Item | Value |
|---|---|
| Frequency response | 20 Hz to 15 kHz, ±1 dB |
| Dynamic range | more than 96 dB |
| Distortion | less than 0.15 % |
| Memory | 400 ms |
| Delay of the main output | 0 to 393.75 ms as a delay, 0 to 350 ms with a changed pitch |
| Delay Only output | 0 to 393.75 ms, in steps of 6.25 ms |
| Pitch ratio | 0.25 to 2.00 |

## 3. Circuit

There is no schematic that we know of. The manual explains what the unit does with its memory:

- **Reading faster or slower than writing** changes the pitch. Sooner or later the reader meets the writer or falls too far behind, so it has to jump.
- **Algorithm 2** jumps from one place to another. That can click, like the older H910.
- **Algorithm 1** has two readers that fade into each other. No clicks, but the level moves up and down, and one hears a short echo.
- **The de-glitch board** looks for a place where the sound is the same as here, and jumps there. It works with algorithm 2, in Norm and in both fine functions.

| Function | What it does | Range of MANUAL |
|---|---|---|
| Norm | another pitch, jumps within 25 ms | 0.25 to 2.00 |
| Extend | the same with up to 400 ms. Slower and rougher jumps, but clean lows | 0.25 to 2.00 |
| ♯, ♭ (µPC) | very fine steps, finest at the left | the table says 1.0 to 1.1 and 1.0 to 0.90, the text 1.07 and 0.93 |
| Delay | the main output is a delay | only moves the display |
| Random | the delay wanders between random limits within 25 ms | 0.99 to 1.01 |
| Flange | the guitar plus a delay that sweeps from 0 to 10 ms | 0.99 to 1.01 |
| Reverse | plays the memory backwards, in pieces of up to 400 ms | 0.25 to 2.00 |

Extend and Reverse use pieces of 400 ms, or of 200, 100 and 50 ms with the buttons 200, 100 and 50 pushed in one after the other.

## 4. Controls

| Control | Default | What it does | Origin |
|---|---|---|---|
| Input Level | 50 % | level in front of the converters. The red lamp comes on 1 dB before they clip | manual, 50 % is ours |
| Feedback Main, Dly Only | 0 % | how much of each output goes back in. 100 % is a full round | manual |
| Feedback Low, High | 50 % | tone of the feedback. Flat in the middle | manual |
| Manual | 40 % | see above | manual |
| Function Select, four buttons | red, ♭ | see above | manual, the default is ours |
| Algorithm Select | 2 | see above | manual |
| Main Output, Delay Only Output | none | delays that add up. The first three of the main output only count in Delay | manual |
| Repeat | off | the memory goes round | manual |
| Line | off | on and bypass | a footswitch instead of a button |
| Mix | 50 % | guitar against effect, equal power | **ours.** The real one has none: a mixing desk did that |
| Stereo | off | the two outputs at the two sides | **ours.** The real one has two sockets |
| De-glitch board | on | in the menu of the pedal | an option inside the real one |

With STEREO off a stereo signal stays stereo. The real unit is mono.

### Ratios for music (derived)

| Interval | Up | Down |
|---|---|---|
| Minor third | 1.189 | 0.841 |
| Major third | 1.260 | 0.794 |
| Fourth | 1.335 | 0.749 |
| Fifth | 1.498 | 0.667 |
| Octave | 2.000 | 0.500 |

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/sosia/PitchChanger.h`, `PitchChanger.cpp` | The memory, the readers and the feedback |
| `pedals/sosia/Sosia.cpp` | Knobs, defaults, mix, layout |
| `render/pedals/sosia.json` | The looks, measured on the photo |

It runs at the sample rate of the project and adds no latency. Values are **ours** unless noted.

| Part | How |
|---|---|
| Band | sixth-order low-pass at 16.8 kHz, less than 1 dB down at 15 kHz (manual) |
| Converters | clean up to about 1 dB below their limit, then a short soft bend |
| Reading between samples | 24 points of a windowed sinc. Going up, the highs that would fold back are taken out first |
| Manual in Norm, Extend, Reverse | 0.25 × 8^knob, so equal turns are equal intervals. 1.000 is at 66.7 % |
| Manual in ♯ and ♭ | 1 ± 0.07 × knob², the range of the text |
| Manual in Random and Flange | 1 ± 0.01 × knob² |
| A hard jump | fades over 1 ms |
| De-glitch | compares 10 ms of sound with every place it could jump to, at least 4 ms away, and fades over 5 ms. How the real board decides is not published |
| Low, up and down | +6 dB per octave below 240 Hz; high-pass at 400 Hz. Fitted to the curves in the manual: +8.3 and -12 dB at 100 Hz |
| High, up and down | +4 dB above 3 kHz; two low-passes at 6.5 kHz. Fitted the same way: -10.5 dB at 10 kHz |
| Against DC in the loop | high-pass at 10 Hz |
| Other buttons while playing | the old sound fades into the new one within 10 ms |

### Differences in the looks

- The small print is larger. The four buttons in the middle are a little further apart for it.
- Other names, in similar letters. The name stands between the footswitches only.
- The buttons for remote control and keyboard are left out. MIX and STEREO stand in their place.
- The power switch is gone. REPEAT and LINE are footswitches.

## 6. Checks

`tests/TimePedalTests.cpp`, groups "Sosia", "Sosia numbers" and "Sosia cost".

| Check | Result |
|---|---|
| Pitch, ratios 0.5 to 2 at 196 and 1047 Hz | within 6 cents of the display |
| Everything that is not the tone, with the de-glitch board | -54 dB at worst, better than -78 dB at 196 Hz |
| The same without the board, a fifth up | worse than -25 dB, as it should |
| Delays of both outputs | within 0.2 ms |
| Response of a plain delay, 20 Hz to 15 kHz | within ±1 dB, as in the manual |
| Distortion 6 dB below the limit | less than 0.15 %, as in the manual |
| Tone of the feedback, five points | within 1 dB of the curves |
| Repeat, after three seconds | the same level, within 0.2 dB |
| All functions with full feedback | stay in bounds |
| Clicks, silence, broken input, block sizes | pass at 44.1, 48, 96 and 192 kHz |
| Cost, stereo 48 kHz | 0.4 % of a core |

## 7. Caveats and open questions

- **Never compared with a real one.** The numbers follow the manual, the character of the jumps is ours.
- **Cleaner than the original, perhaps.** On single notes our de-glitch finds nearly perfect places. Chords still blur a little, as they must.
- **Range of ♯ and ♭.** The manual gives two. We took the smaller one, which is easier to set.
- **The curve of MANUAL** is not published.
- **Noise and the sound of the converters** are left out.

## 8. Sources

1. [Eventide H949 owner's manual](https://archive.org/details/Eventide_H949_Harmonizer_owners_manual), Internet Archive: functions, ranges, specs, curves of the feedback.
2. [Eventide, Flashback 7.2: The H949](https://www.eventideaudio.com/flashback-7-2-h949-the-new-one/): history and the photo of the front.
