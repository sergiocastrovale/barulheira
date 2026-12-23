# Eterno

Holds the present sound for ever, after the Electro-Harmonix Freeze. Origins are explained in the [index](README.md).

## 1. Exact model

| | |
|---|---|
| Maker and model | Electro-Harmonix, Freeze "Infinite Sound Retainer" |
| Year | 2010, date of the first review [2] |
| Is it the same? | The controls and what they do are those of the manual [1]. The sound is made by a program in a chip that nobody has published, so **the algorithm is ours** |

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Control | Effect Level. The clean signal "at its original volume" always passes | manual [1] |
| FAST | "will immediately sustain the current input" until the switch is released, then "immediately disengage" | manual [1] |
| SLOW | Fades in and out. Three pairs to choose from: 200 / 400 ms, 200 ms / 1.0 s, 800 ms / 3.2 s | manual [1] |
| LATCH | Every press "will immediately replace the sustained sound with the new current input", "a double-tap will silence the effect" | manual [1] |
| Lamp | On "while the effect is sounding or fading out" | manual [1] |
| Input / output impedance | 2.2 MΩ / 470 Ω | manual [1] |
| Current | 140 mA at 9 V | manual [1] |
| Algorithm | "derived from one of their 'infinite reverb' algorithms": what is in the reverb "is looped within a modified reverb algorithm" | review [3] |

## 3. Circuit

There is no public schematic, and it would not help: the sound is made by software.

The reviewer describes "an indefinite, smooth-sounding drone, with an almost organ-like quality" and "no giveaway end-of-loop glitches" [2]. That is our goal. We do not use a reverb for it, because a reverb that never ends makes a chord flutter. Ours holds every overtone separately.

## 4. Controls

| Control | Default | Mapping | Origin |
|---|---|---|---|
| Level | 60 % | twice the square of the knob: 0.7 is as loud as it was played, 1.0 is 6 dB louder | ours |
| Mode | Latch | FAST, SLOW, LATCH | manual |
| Hold | off | the footswitch | manual |

The pedal has one footswitch that turns the effect on by holding it down. A plugin is clicked or automated, so our Hold switch stays where it is put:

| Mode | Hold turned on | Hold turned off |
|---|---|---|
| FAST, SLOW | holds | lets go |
| LATCH | holds the present sound | also holds the present sound. Two changes within 0.4 s end it |

The original has no bypass switch. Ours has one, as all our pedals do. Bypass forgets the held sound.

| Time | Value | Origin |
|---|---|---|
| FAST, in and out | 10 ms | ours, "immediately" |
| SLOW | 200 ms in, 1.0 s out | manual, the middle pair, which the reviewer prefers [2] |
| LATCH, from one sound to the next | 50 ms | ours |
| Double tap | 0.4 s | ours |

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/eterno/HeldSound.h` | One held moment of sound |
| `pedals/eterno/Eterno.cpp` | Modes, fades, level, layout |

1. A press takes the last 170 ms (8192 samples at 48 kHz) and a second window that is 43 ms older.
2. The angle between both tells how fast every overtone turns.
3. Every 43 ms a new window follows in which all of them have turned by that angle once more. Four windows overlap.
4. Bins between two peaks turn with the nearer peak. This keeps overtones pure.

- The six transforms after a press are spread over 13 ms, so no audio block takes long. That is the delay between the press and the start of the fade.
- Four sounds can overlap. If all are fading and a fifth is wanted, the quietest one has to go within 10 ms.
- Nothing below 15 Hz is held.
- No delay for the clean signal, no oversampling: it only adds.

## 6. Checks

`tests/TimePedalTests.cpp`, groups "Eterno" and "Eterno cost". There is nothing to compare with, so these check the behaviour of the manual.

| Check | Limit | Measured |
|---|---|---|
| Steady tones of 41.2 Hz to 5 kHz go on in step with the played tone | error below -45 dB | -65 to -70 dB |
| Six-string chord, one minute after the guitar stopped | within 1 dB, 2 cents | 0.2 dB, 0 cents |
| Change of level within a minute | 0.1 dB | passes |
| Left and right are held separately | 0.3 Hz | passes |
| FAST, SLOW, LATCH, double tap | times and levels of section 4 | passes |
| 54 presses in 2.7 s, all modes, block sizes 64, 128 and 2048 | no click, same result | passes |
| CPU with four sounds, stereo at 48 kHz | 6 % of one core | 1.0 % |

## 7. Caveats

- Nobody has compared it with a real Freeze. Its algorithm is secret, and ours is a different one.
- It may be cleaner than the original. A looped reverb is likely to move a little; ours does not move at all on a clean chord.
- What is held is the average of the last 170 ms. Press a moment after the attack, not on it: right on it, the window still holds what was there before. The reviewer gives the same advice for the original: "wait a second after playing a chord" [2].
- Hiss and hum are held as well, and turn into faint steady tones. Put the gate in front if this bothers.
- Presets do not contain Hold, so changing a preset neither starts nor ends a held sound.
- A project that is loaded with Hold on starts silent, because there is nothing to hold yet.

## 8. Sources

1. Electro-Harmonix, Freeze manual: https://www.ehx.com/wp-content/uploads/2021/01/freeze-manual.pdf
2. Sound On Sound, review of the Freeze, December 2010: https://www.soundonsound.com/reviews/electro-harmonix-freeze
3. Sound On Sound, review of the Superego, February 2013: https://www.soundonsound.com/reviews/electro-harmonix-superego
