# Lembra

<img src="images/lembra.webp" alt="Lembra" height="360">

Digital delay with ten characters after the TC Electronic Flashback. Origins are explained in the [index](../README.md).

## How to use it

- **Place:** behind the amps for clear echoes, or in front of a clean amp. The guitar itself always passes unchanged.
- **Delay:** time from 20 ms to 7 s. 350 ms is at 49 %. With Slap it goes from 20 to 300 ms.
- **Feedback:** number of repeats. Beyond about 98 % they never end.
- **FX Level:** loudness of the echoes. At 71 % the first one is as loud as the guitar.
- **The small lever:** echoes in quarter notes, in dotted eighths, or both at once. Delay always sets the quarter.
- **Tempo** in the menu: "Song" makes the delay the closest note length at the tempo of the song. In the app that is the tempo in the bottom row.

| Type | Character | Try it for |
|---|---|---|
| 2290 | Crisp, exactly what you play | Rhythms with the lever on dotted eighths |
| ANA | Every repeat is darker | Warm echoes behind a solo |
| TAPE | A little dark, it wobbles slightly | Everything, start here |
| LOFI | A broken toy: thin, rough, few bits | Effects |
| DYN | Echoes stay back while you play and come up when you stop | Fast solos |
| MOD | 2290 through three choruses | Wide clean chords |
| P.PONG | From left to right and back | Stereo |
| SLAP | One short tape echo | Country and rockabilly, Feedback at 0 |
| RVS | Each piece comes backwards | Feedback at 0, FX Level high |
| LOOP | The last piece goes round without an end, and you play over it | Play for one Delay time in another type, then turn to it |

## 1. Exact model

| | |
|---|---|
| Maker and model | TC Electronic, Flashback Delay and Looper, first version |
| Circuit we follow | None. The sound is a program in a signal processor, and TC has not published it. All of it is our own, after the descriptions of the types in TC's manual [1] |
| Looks | Drawn after a photo from above of the first version [2] |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Delay time | 20 ms to 7 s, Slap 20 to 300 ms | [1] |
| Subdivisions | quarter, dotted eighth, quarter and dotted eighth | [1] |
| Guitar | always passes at its original level, not digitised | [1] |
| Switching | true bypass, buffered by a switch inside | [1] |

The manual is that of the larger X4, which has the same types and some more.

## 3. What we calculate

There is no circuit to follow. The numbers here are our choice.

| Type | Into the memory, so on every round | Out of it |
|---|---|---|
| 2290 | nothing | |
| ANA | bass below 60 Hz and treble above 2.6 kHz go, bends softly towards 1 V | |
| TAPE | the same at 5.5 kHz, bends towards 0.8 V | speed swings by 0.55 ms at 0.6 Hz and 0.03 ms at 6.3 Hz |
| SLAP | the same at 7.5 kHz | like TAPE |
| LOFI | 220 Hz to 3.2 kHz, bends towards 0.45 V, then 7000 samples a second of 8 bits | |
| DYN | nothing | up to 18 dB quieter while you play |
| MOD | nothing | three voices, 1.1 ms at 0.53, 0.71 and 0.89 Hz, a quarter turn apart left and right |
| P.PONG | both inputs go in at the left, and each side feeds the other | |
| RVS | nothing | pieces of the length of Delay, at most 3.5 s, read backwards |
| LOOP | nothing new gets in | |

## 4. Controls

| Control | Range | Default | What it does |
|---|---|---|---|
| Delay | 20 ms to 7 s, even steps on a logarithmic scale | 50 %, 374 ms | Time of a quarter note |
| Feedback | 0 to 1.02 times | 30 % | How much of an echo goes in again |
| FX Level | 0 to 2 times, square law | 50 %, -6 dB | Loudness of the echoes |
| Type | the ten above | 2290 | |
| Notes | Quarter, Dotted Eighth, Both | Quarter | The lever |
| Tempo | Delay Knob, Song | Delay Knob | Our own addition |

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/lembra/LembraCircuit.h` | Everything, at the sample rate of the song |
| `core/dsp/Ring.h` | The memory |
| `render/pedals/lembra.json` | The looks, measured on the photo |

- A new type fades in within 10 ms after the old one has faded out. What the memory holds stays.
- Turning Delay bends the pitch with ANA, TAPE and SLAP. The others fade from one place in the memory to another.

### Differences to the real one

- The real LOOP is a looper of 40 seconds that you operate with the footswitch. Ours keeps what was last in the delay.
- No TonePrint, the eleventh type, which gets settings from a phone.
- The real one takes a tempo from strumming while you hold the footswitch. Ours takes that of the song.

### Differences in the looks

- Knobs, words, light and sockets sit a little lower, away from the round edge at the top.
- Our own words in our own letters.
- The paint is smooth and shines a bit less.

## 6. Checks

`tests/MorePedalTests.cpp`, groups "Lembra", "Lembra circuit" and "Lembra cost". Echoes are measured with a burst of 5 ms.

| Check | Wanted | Measured |
|---|---|---|
| First and second echo of 2290, Feedback 50 % | 1.00 and 0.51 | 1.00 and 0.51, also at 10 kHz |
| Dotted eighth, and both | echoes at 3/4 of the time, and at both | passes |
| Ping-Pong | first only left, second only right, in mono all of them | passes |
| Treble at 5 kHz against 500 Hz in the first echo, ANA / TAPE / SLAP / LOFI | less, and less again in the second | 0.49 / 0.75 / 0.84 / 0.54 |
| Dynamic | quieter while you play | passes |
| Reverse | the start of a piece comes last | passes |
| Loop after four rounds | unchanged | no difference |
| Processing cost, stereo 48 kHz | 5 % of a core | 0.3 % |

## 7. Caveats and open questions

- How the real types sound in detail we only know from words. Recordings of a real Flashback would show what to change.
- It is not known whether the real Feedback goes beyond 1.

## 8. Sources

1. [TC Electronic, Flashback X4 Delay & Looper manual, 2014](https://www.fullcompass.com/common/files/17616-tc-electronic-flashback-x4-manual-english.pdf): delay types, ranges, subdivisions, bypass.
2. [RockBoard, TC Electronic Flashback Delay](https://www.rockboard.de/en/pedalPedia/TC-Electronic/FLASHBACK-DELAY/68985209): photo from above, size.
