# Feitio

<img src="images/feitio.webp" alt="Feitio" height="360">

Micro-looper and ambience after the Chase Bliss MOOD MKII. Origins are explained in the [index](../README.md).

## How to use it

Use it to build a background from what you just played: clouds, broken repeats, loops at half speed or backwards.

It has two footswitches. **Wet** is an effect on your playing. **Loop** plays back what you did a moment ago, because the looper records all the time.

1. Switch Wet on and Loop off, choose Reverb, and find a Mix you like.
2. Play a phrase, then switch Loop on. It repeats.
3. Set Routing to In + Loop, so the wet channel works on the loop too.
4. Turn Clock: slower is longer, deeper and rougher.

- **Place:** last, or in front of Neblina to smooth it.
- **Freeze:** holds the wet sound so you can play over it.
- **Dub:** records new notes onto the loop.
- **Switched off** as a whole, in the row of pedals or by a scene, the wet sound rings on for up to 15 seconds and then fades. A loop or a frozen sound fades within 2 seconds. [More](../live.md#echoes-ring-on)

| To get | Settings | Factory preset |
|---|---|---|
| Broken repeats | Wet: Slip, Modify 88%, Time 45%, Clock 24 kHz, Mix 32% | Broken Memory |
| Loop at another speed or backwards | Loop: Tape, turn its Modify | |
| Endless pad | Wet: Reverb, high Modify, Freeze on | |

## 1. Exact model

| | |
|---|---|
| Maker and model | Chase Bliss, MOOD MKII |
| Version | MKII. The original MOOD is used where its manual explains something the newer one does not |
| Designers | Chase Bliss with Drolo FX (micro-looper) and Old Blood Noise Endeavors (wet effects), credited in the original's manual [4] |
| Why this one | It is the current version, in stereo, with three published documents. Its Classic switch brings back the original's behaviour, so one pedal covers both |
| Looks | Drawn after the maker's own photos of the MOOD MKII in purple [5] |

The pedal is digital and its program is not public. Unlike most, its maker publishes clock steps, loop lengths and playback speeds. **Behaviour and those numbers come from the manuals; the algorithms are ours.**

## 2. Published specs

| Item | Value | Source |
|---|---|---|
| Supply | 9 V, about 270 mA | manual [1] |
| Audio | stereo, mono, or mono to stereo | manual |
| Bypass | buffered and analog. True bypass by tapping both footswitches three times | manual |
| Clock | 2k to 64k in eleven steps, or smooth | MIDI manual [2] |
| Loop length | 1 to 32 s, set by the clock | manual |
| Presets | 2 on the pedal, 122 by MIDI | MIDI manual |

Converters, noise and frequency response are not published.

## 3. Circuit

Digital, so there are no parts to list. Two channels run on one shared clock:

| Channel | Modes |
|---|---|
| Wet channel | Reverb, Delay, Slip |
| Micro-looper | Env, Tape, Stretch |

### Clock and loop length (manuals)

The clock is the sample rate of the whole pedal. A lower clock means longer loops and delays, a darker sound, and more aliasing. Neighbouring steps are a fourth or a fifth apart, so turning the knob transposes in harmony.

| Clock | Loop length, full (MKII) | Loop length, half (like the original) | CC 18 |
|---|---|---|---|
| 2k | 32 s | 16 s | 0 to 4 |
| 3k | 21 s | 12 s | 5 to 16 |
| 4k | 16 s | 8 s | 16 to 28 |
| 6k | 11 s | 6 s | 29 to 40 |
| 8k | 8 s | 4 s | 41 to 53 |
| 12k | 5.3 s | 3 s | 54 to 69 |
| 16k | 4 s | 2 s | 70 to 83 |
| 24k | 2.6 s | 1.5 s | 84 to 95 |
| 32k | 2 s | 1 s | 96 to 109 |
| 48k | 1.3 s | 0.75 s | 110 to 121 |
| 64k | 1 s | 0.5 s | 122 to 127 |

What follows from the table (derived):

| | Value |
|---|---|
| Samples in a full loop, if the clock is the sample rate | about 64,000 |
| The same, if the sample rate is half the clock | about 32,000 |
| Exact lengths behind the rounded ones | 64 s divided by the clock in thousands: 21.3 s at 3k, 10.7 s at 6k, 5.33 s at 12k, 2.67 s at 24k, 1.33 s at 48k |

### Wet channel (manual)

| Mode | Time | Modify | Frozen |
|---|---|---|---|
| Reverb: a dense cluster of echoes | decay and size together | from separate echoes to a smooth reverb | pad, or a pattern when Modify is low |
| Delay | delay time. Changes without bending the pitch | feedback. At maximum the repeats stay stable, like a looper | looping echo |
| Slip: keeps sampling the input and plays it back | size of the sample. Small is a pitch shifter, large plays phrases behind you | speed and direction in semitones: 2x backwards, neutral in the middle, 2x forwards | repeating tone |

### Micro-looper (manual)

It always records. Switching it on keeps the last stretch of sound and repeats it. There is no stop. Its loop survives a change of mode.

| Mode | Length | Modify |
|---|---|---|
| Env: repeats the current slice for as long as it hears you play | size of the slice | sensitivity |
| Tape: a tape loop | length of the loop | speed and direction |
| Stretch: plays longer or shorter without changing the pitch | size of the slice | amount and direction |

Speeds, as knob ranges of 0 to 127 (MIDI manual):

| Tape speed | CC 19 | Stretch | CC 19 |
|---|---|---|---|
| 4x backwards | 0 to 4 | none, backwards | 0 to 15 |
| 2x backwards | 5 to 23 | 1.5x backwards | 16 to 30 |
| 1x backwards | 24 to 42 | 2x backwards | 31 to 46 |
| 0.5x backwards | 43 to 61 | 4x backwards | 47 to 60 |
| 0.5x forwards | 62 to 84 | stalled | 61 to 80 |
| 1x forwards | 85 to 97 | 4x forwards | 81 to 96 |
| 2x forwards | 98 to 119 | 2x forwards | 97 to 111 |
| 4x forwards | 120 to 127 | 1.5x forwards | 112 to 126 |
| | | none, forwards | 127 |

### Routing and overdubbing (manual)

- With both channels on, the wet channel gets the input, the input and the loop, or the loop only.
- A loop that goes through the wet channel is heard only through it, unless Direct Micro-Loop is turned up.
- While the micro-looper is off and recording, it also records the wet channel, whatever the routing says.
- Overdubs take the clean input only.
- The clock can be moved while overdubbing: new notes stay where they were played.

## 4. Controls

| Control | What the original does |
|---|---|
| Time, Modify, mode, footswitch | Wet channel, see section 3. Holding the footswitch freezes the sound |
| Length, Modify, mode, footswitch | Micro-looper, see section 3. Holding the footswitch overdubs |
| Mix | Balance of input and effect, for both channels |
| Clock | Eleven steps, see section 3 |
| Routing | input, input and loop, loop |
| Presets | two stored settings and the current one |

### Hidden options

| Option | What it does |
|---|---|
| Stereo Width | Width of the wet channel while Spread is on |
| Direct Micro-Loop | Adds the untouched loop when it runs through the wet channel, from none to unity |
| Tone | Takes highs from the wet channel |
| Fade | Loops fade while overdubbing. At the lowest settings the looper acts like a delay |
| Level Balance | Loudness of one channel against the other |
| Sync | Loop length follows Time, or Time moves in steps of the loop length, or neither |
| Spread Solo | Spread on one channel only |
| Loop Length | full, or half as on the original |
| Ramping Waveform | triangle, square, sine, random, smooth random |

Steps of the synchronised knobs (MIDI manual):

| Knob range | Time follows the loop | Length in Tape mode follows |
|---|---|---|
| 0 to 12 | 1/32 note | loop × 1/32 |
| 13 to 36 | 1/16 | × 1/16 |
| 37 to 61 | 1/8 triplet | × 1/8 |
| 62 to 84 | 1/8 | × 1/4 |
| 85 to 110 | dotted 1/8 | × 1/2 |
| 111 to 127 | 1/4 | × 1 |

### Customize switches

| Switch | What it does |
|---|---|
| Classic | Brings back the original: noise, loops that slowly wear out, a ringing reverb, an uneven Slip with aliasing, a Delay that bends in pitch, and Length as a chopper in Tape mode |
| MISO | Mono in, stereo out |
| Spread | Stereo effects: scattered echoes in Reverb, ping-pong in Delay, slow panning in Slip and Stretch, panning in Env while you play, and in Tape the right side forwards and the left side backwards |
| Dry Kill | Removes the dry signal, even while bypassed |
| Trails | Effects ring out after bypass |
| Latch | The hold functions stay on |
| No Dub | Overdubbing keeps nothing of the old loop, which turns the looper into a slightly late live effect. In Classic, the loop is silent while overdubbing |
| Smooth | Clock without steps |

All switches sit on top of the pedal. The second bank chooses which knobs move by themselves (ramping), or follow a pedal or a control voltage, and how. While a knob ramps, Mix sets the speed.

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/feitio/Feitio.cpp` | Knobs, clock, routing, Mix, layout |
| `pedals/feitio/Ambience.h`, `Ambience.cpp` | Wet channel |
| `pedals/feitio/MicroLooper.h`, `MicroLooper.cpp` | Micro-looper |
| `render/pedals/feitio.json` | The looks, measured on the photos |

- **Clock:** both channels count time in ticks of one clock, at the eleven steps of the manual. The input is read at the moment of each tick without any filter against aliasing, and a straight line connects two ticks at the output. So a slow clock sounds rough and dark, and changing it transposes what is playing.
- **The clock is the sample rate**, as in the MKII manual, not half of it.
- **Clean signal:** goes around everything, without delay.
- **Loop:** 64,000 samples, which gives the manual's 1 to 32 s.
- **Cross-fades:** 6 ms for everything that would click.

All values below are **ours** unless noted.

| Knob | Mapping |
|---|---|
| Mix | both channels at full level at the middle. Left of it the effect fades, right of it the clean signal |
| Clock | 2, 3, 4, 6, 8, 12, 16, 24, 32, 48, 64 kHz, with the knob ranges of the MIDI manual |

### Wet channel

| Mode | Time | Modify |
|---|---|---|
| Reverb | length of the cluster: 1,200 to 23,200 ticks (19 to 363 ms at 64k), and feedback 0.25 to 0.85 | from eight separate echoes to four diffusers in a row, blurring more on every round |
| Delay | 400 + 31,600 × knob² ticks (6 to 500 ms at 64k). A new time fades in, the pitch stays (manual) | feedback 0 to 1. At 1 the repeats keep their level for ever (manual) |
| Slip | window of 400 to 16,000 ticks | speed in semitones: half speed in the middle, double at both ends, backwards on the left (original's manual) |

Freeze: Reverb and Delay repeat what is in them, unchanged, and let nothing in. Slip stops recording and repeats its window.

### Micro-looper

| Mode | Length | Modify |
|---|---|---|
| Env | slice of 640 to 32,000 ticks | sensitivity: repeats while the input is above -10 to -60 dBFS |
| Tape | the last 1,000 to 64,000 ticks of the loop | speed, with the ranges of the MIDI manual |
| Stretch | slice of 400 to 16,000 ticks | stretch and direction, with the ranges of the MIDI manual |

- While it is off it records, the wet channel included. Switching it on plays the last 64,000 ticks from the start.
- Overdub adds the clean signal at the place that is playing. Nothing old is lost. Above full scale the sum bends and never reaches twice full scale.
- With Routing at In + Loop or Loop, the loop is heard only through the wet channel. If that is off, it is heard directly.

### Spread

| Mode | What it does |
|---|---|
| Reverb | different echo times left and right, every other echo from the opposite side |
| Delay | ping-pong, left first |
| Slip, Stretch | slow panning, 0.23 and 0.17 Hz |
| Env | every repeat on the other side |
| Tape | right side forwards, left side backwards (manual) |

### What the original has and ours does not

Presets on the pedal (the plugin has its own), the hidden options, Classic, Trails, Dry Kill, Latch, No Dub, Smooth, Sync, ramping, half loop length.

### Differences in the looks

- The small print is larger, so that it can be read on the screen.
- Another name, in similar letters.
- Freeze, Spread and Overdub are a red block of three small switches between the footswitches. The original has a lever there. It has two such blocks at its back edge, and freezes and overdubs while a footswitch is held.
- The light in the middle shows Freeze.
- The lever in the middle has words instead of signs: In, In+Loop, Loop.
- The box is as high as all our pedals, and the camera leans 12 degrees towards the player.

## 6. Checks

`tests/TimePedalTests.cpp`, groups "Feitio" and "Feitio cost", at 44.1, 48, 96 and 192 kHz.

| Check | Accepted |
|---|---|
| Clock steps at 64, 32 and 16 kHz | exact |
| Delay time with these clocks | within 1 ms |
| Loop comes round after 64,000 ticks, twice | within 3 ms |
| Tape at × 4, 2, 1, 0.5, forwards and backwards | pitch within 2.4 % |
| Stretching | keeps the pitch within 5 % |
| Half the clock | half the pitch, within 1.4 % |
| Slip at 0, 50, 75, 100 % | × 2 (backwards), 0.5, 1, 2 |
| Delay with full feedback | same level three seconds later, within 0.5 dB, with and without Spread |
| Freeze in all three modes | same level three seconds later, within 0.6 dB |
| Routing | the loop is heard directly, or only through the delay |
| Overdub | old and new note both go round, equally loud |
| Env | stays in its slice while playing, moves on in silence |
| Clicks from every switch and mode, silence, broken input, block sizes | pass |
| Cost, stereo 48 kHz | 0.5 % of a core |

## 7. Caveats and open questions

- **The sound is ours.** Controls, clock steps, loop lengths and speeds follow the manuals. The reverb's echoes, the slicing, the cross-fades and the detector do not, because nothing about them is published.
- **Clock against sample rate: the two manuals disagree.** The original's manual says the sample rate is half of the clock value. The MKII manual says the clock sets the sample rate and does not mention a half. The difference is audible: at 64k the sound reaches to 16 or 32 kHz, at 2k to 500 Hz or 1 kHz.
- **The half column does not fully match.** It is the table in the original's manual. At 3k, 6k, 12k, 24k and 48k it shows 12, 6, 3, 1.5 and 0.75 s, while half of the MKII's lengths would be 10.7, 5.3, 2.7, 1.3 and 0.67 s. The original may have used a different memory size at those steps, or simply rounded.
- **CC 18 overlaps.** The MIDI manual prints 16 both as the end of 3k and the start of 4k.
- **Not published:** the range of Time in any mode, the number of echoes in Reverb, slice sizes in Env and Stretch, the size range of Slip, the detector's times, the corner of Tone.
- **Slip on the original** went from half to double speed in both directions [4]. The MKII manual shows 2x at both ends and "neutral" in the middle, without saying how slow it gets around there.
- **A recording of a real unit** would help most with Reverb at low Modify, where the single echoes can be counted.

## 8. Sources

1. [MOOD MKII manual, Chase Bliss](https://www.chasebliss.com/s/MOOD-MKII_Manual_Pedal_Chase-Bliss.pdf): controls, modes, hidden options, loop lengths.
2. [MOOD MKII MIDI manual](https://www.chasebliss.com/s/MOOD-MKII_MIDI-Manual_Pedal_Chase-Bliss.pdf): clock steps, speeds, knob ranges.
3. [What's new in MKII](https://www.chasebliss.com/s/MOOD-MKII_Whats-New_Pedal_Chase-Bliss.pdf): differences to the original, the Classic switch.
4. [Original MOOD manual](https://www.chasebliss.com/s/MOOD_Manual_Pedal_Chase-Bliss.pdf): sample rate as half of the clock, shorter loops, the designers.
5. [Chase Bliss, MOOD MKII](https://www.chasebliss.com/mood-mkii): photos from above and from behind, for the artwork.
