# Nuvens

<img src="images/nuvens.webp" alt="Nuvens" height="360">

Granular processor after the module Clouds by Mutable Instruments. Origins are explained in the [index](../README.md).

## How to use it

It keeps recording the last second of what you play, and plays short pieces of that again: grains. Many of them on top of each other are a cloud. The name is Portuguese for clouds.

- **Position:** how far back in time the grains are taken. All the way left is right now.
- **Size:** how long a grain is, from a click to a whole chord.
- **Pitch:** two octaves up and down. It rests at the useful intervals.
- **Density:** in the middle there are no grains at all. To the right they start at random, to the left evenly, like a ringing echo. The further, the more.
- **Texture:** how each grain starts and ends, from hard to soft. From 75 % on, the whole cloud gets blurred.
- **Blend** has four jobs, and the small black button chooses one: dry and wet, stereo spread, feedback, reverb. The lamp shows which.
- **In Gain** decides how loud it gets, also behind the module. At 69 % your own sound is as loud as without it. When the red lamp is on it distorts softly.
- **Freeze:** nothing new is recorded, and you can walk around in the sound that is held. Right-click it for a foot switch.
- **Place:** after the amp, or as the last pedal before a clean one.

Things that the real one hides or gets through cables are in the menu that a right-click on the pedal opens:

- **Mode:** Granular, or three others that the maker built in. **Stretch** changes the pitch of single notes more smoothly. **Looping Delay** is an echo, or a loop when frozen. **Spectral** takes the sound apart into its frequencies and smears those.
- **Memory:** 1, 2, 4 or 8 seconds. The longer ones are mono, or darker and rougher like a cassette, or both.
- **Clock in the socket TRIG:** a grain on the beat of the song. With Density in the middle there are no others.
- **Random voltage in the socket POS:** every grain comes from another moment. Its maker recommends that for dense clouds, which otherwise sound like a metal pipe.
- **Level that it gets:** "Synthesizer" is the real module, which wants ten times the voltage of a guitar. "Guitar" puts 12 dB before it and takes them away behind it.

| In the mode | Position | Size | Density | Texture |
|---|---|---|---|---|
| Stretch | moment | length of the pieces | blurs | darker to the left, thinner to the right |
| Looping Delay | delay time | smoothness when transposed, frozen: length of the loop | blurs | the same |
| Spectral | which of its memories | shifts and turns around the frequencies, unchanged in the middle | left: parts stand still, right: smears | left: coarse, right: noisy |

Factory presets: Fog Machine, Stained Glass Organ and Broken Music Box.

## 1. Exact model

| | |
|---|---|
| Maker and model | Mutable Instruments Clouds, sold from 2015 on |
| Version | Drawing v3.0 [1], program of April 2019 [2] |
| Program | The maker's own, published under the MIT licence [2]. We run it, we did not rebuild it |
| Circuit we follow | The maker's drawing [1] |
| Converter | Wolfson WM8731, by its data sheet [3] |
| What it should do | The maker's manual [4], and the page about the hidden modes [5] |
| Looks | Drawn after the maker's photo [6] |

The maker publishes the program, the drawing and the manual, so nothing here had to be traced or guessed. The two do not agree everywhere:

| | Manual [4] | Drawing or program | Ours |
|---|---|---|---|
| In Gain | -18 to +6 dB | -16.5 to +7.7 dB | as drawn |
| Shortest grain | 16 ms | 32 ms, or 64 ms with a Lo-Fi memory | as in the program |

## 2. Published specs

| | Theirs [4] [7] | Ours |
|---|---|---|
| Rate and memory | 32 kHz stereo for 1 s, to 16 kHz mono for 8 s | 1.02, 1.86, 4.09 and 7.42 s |
| Kind of memory | 16 bits, or 8 bits like a telephone | the same |
| Grains at once | 40 to 60 | 32 or 46 in stereo, 40 or 57 in mono |
| Longest grain | 1 s | 0.51 s, or 1.02 s with a Lo-Fi memory |
| Pitch | not given | -24 to +24 semitones |

## 3. Circuit

An op amp makes the guitar louder or softer, the converter turns it into numbers 32,000 times per second, a processor does all the rest, and the same converter and another op amp bring it back.

### Parts

Numbers as in the drawing, for the left side [1]. The right side has the same.

| Part | Value | Function | In our model |
|---|---|---|---|
| R57, R46, R42 | 22 kΩ, 3.3 kΩ, 50 kΩ with audio taper | In Gain | yes, taper 15 % |
| R55, R56 | 5.6 kΩ, 5.6 kΩ | Half the voltage for the converter | yes, with its 30 kΩ beside them |
| C44 | 220 pF | Radio | no, 283 kHz |
| C37 | 10 µF | Keeps direct voltage out | no, below 1 Hz |
| IC8, WM8731 | 1 V RMS at most, 16 bits | Converter | its filters, its limits and its steps |
| Its filter for direct voltage | 3.7 Hz at 48 kHz, so 2.5 Hz here | | yes |
| IC5, STM32F405 | | Runs the program | the program |
| C33, R59, R51, R49 | 10 µF, 39 kΩ, 5.6 kΩ, 39 kΩ | Output, 7 times | yes, 3.3 Hz |
| C40 | 18 pF | Highs | no, 227 kHz |
| R61 | 1 kΩ | Protects the output | no |
| R18, R43 and the other pots, MCP6002 and MCP6004 | | Read the knobs and sockets | as the program smooths them |

**The converter.** Its data sheet promises no loss up to 0.4535 of the rate, half at 0.5, and 60 dB less from 0.5465 on, 50 dB on the way out. Our filters have the same three points, and also go from the rate of your DAW to the 32 kHz of the module and back.

**The program** is in `pedals/nuvens/firmware`. The [note there](../../pedals/nuvens/firmware/README.md) lists the few lines that we changed and why.

### What the stages compute to (derived)

| In Gain | 0 % | 25 % | 50 % | 65 % | 75 % | 100 % |
|---|---|---|---|---|---|---|
| Op amp | -16.5 dB | -12.0 dB | -6.2 dB | -2.2 dB | +0.5 dB | +7.7 dB |

| Clean sound | 10 Hz | 20 Hz | 40 Hz | 100 Hz to 14 kHz | 15 kHz | 17 kHz |
|---|---|---|---|---|---|---|
| Compared to 1 kHz | -0.7 dB | -0.2 dB | -0.1 dB | 0.0 dB | -0.9 dB | -52 dB |

| Clean sound, In Gain at 69 % | 0.25 V | 0.5 V | 1 V | 2 V peak |
|---|---|---|---|---|
| Softer by | 0.0 dB | 0.1 dB | 0.8 dB | 5.7 dB |
| Distortion | 0.1 % | 0.3 % | 6 % | 27 % |

| Pitch knob | 0 % | 6.6 % | 13.3 % | 46 to 54 % | 86.7 % | 93.4 % | 100 % |
|---|---|---|---|---|---|---|---|
| Semitones | -24 | -12 | -7 | 0 | +7 | +12 | +24 |

## 4. Controls

| Control | Default | Mapping | Origin |
|---|---|---|---|
| Freeze | off | | [2] |
| Position | 25 % | | [2] |
| Size | 60 % | 32 to 512 ms, twice as long with every 25 % | [2] |
| Pitch | 50 % | see above | [2] |
| In Gain | 65 % | see above | [1] |
| Density | 70 % | no grains between 47 and 53 % | [2] |
| Texture | 70 % | square, triangle, bell at 75 % | [2] |
| Dry/Wet, Stereo Spread, Feedback, Reverb | 50, 50, 20, 30 % | | [2] |
| Blend Knob | Dry/Wet | which of the four the knob turns | [4] |
| Mode, Memory | Granular, 1 s Stereo | in the menu | [4] [5] |
| Trigger | Nothing | in the menu, every 4 beats to every quarter beat | ours, instead of a cable |
| Random Position | Nothing | in the menu, 4 % or 25 % to both sides, 20 times per second | ours, instead of a cable |
| Level | Guitar | in the menu, 12 dB or none | ours |

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/nuvens/firmware/` | The program, by its maker |
| `pedals/nuvens/NuvensModule.*` | What is around it: op amps, converter, knobs, meter |
| `pedals/nuvens/Nuvens.*` | Defaults, clock, lamps, layout |
| `render/pedals/nuvens.json`, `render/module.py` | The looks, measured on the photo |

The program always runs at 32 kHz in blocks of 32, whatever your DAW does. Its clean sound goes through the converter as well, so the pedal is 2.1 ms late, and says so to your DAW.

Left out: hiss, the other sockets, and the four places where the real one saves a frozen sound.

### What it does differently

- **A preset or project with Freeze on** starts with an empty memory. It waits until you have played enough to fill it, and then holds that.
- **The lamps** show the chosen job of Blend also while nothing plays. In the real one they are dark then. After a turn of Blend they show how far its four jobs are up by brightness. The real one also uses colours.
- **Blend** stands where its value is after you change the job. The real knob cannot turn by itself.

### Differences in the looks

- Another name, maker and emblem, in the maker's kind of lettering, and other drawings in the ornament.
- The small button for loading and saving sounds switches the pedal on and off, with another sign above it.

## 6. Checks

`tests/TimePedalTests.cpp`, groups "Nuvens", "Nuvens circuit" and "Nuvens cost". References from `tests/spice/nuvens.py`, which gets the maker's program, compiles it for a PC and lets it play two seconds of plucked notes.

| Case | What it covers | Difference to the original |
|---|---|---|
| grains | Granular, 1 s, triggers, Freeze on and off | none, every bit is the same |
| clock | Granular with even grains, 2 s mono | none |
| stretch | Stretch, 4 s Lo-Fi, triggers, Freeze | none |
| loop | Looping Delay, 8 s Lo-Fi, triggers, Freeze | none |
| spectral | Spectral, triggers, Freeze | none |

The test allows -60 dB, because another compiler may round a sine in another way.

| Check | Limit | Measured |
|---|---|---|
| Delay that it reports | 0.03 ms | exact |
| Clean sound compared to none of it, 1 kHz | -38 dB | within it |
| Highs up to 14.4 kHz | 0.2 dB | within it |
| Tones above half its rate, 17.6 and 19.5 kHz played | -90 dB | within it |
| A quarter of each memory in the mode Looping Delay | 10 ms | within it |
| Pitch at both ends | 2.5 % | within it |
| Grains on the beat | silent before, there within 30 ms | they are |
| Frozen for 6 s | as loud as at the start, 1 dB, 4 dB for grains at random | it is |
| Frozen from the start | holds the first sounds | it does |
| Cost of one core, stereo, 48 kHz | 4 % | 1.1 % with many grains, 1.2 % Stretch, 1.6 % Spectral |

## 7. Caveats and open questions

- **Never compared with a real module by us.** The program is the same, but a PC may round the last digit in another way than the processor of the module.
- **Taper of In Gain:** the usual 15 %, not measured.
- **Made for synthesizers.** What a guitar needs before it is ours. A real one behind a guitar needs a preamp too.
- **Spectral** works in blocks of 128 ms, so it answers late and softens every attack. That is what it does in the real one.
- **It throws dice.** The same riff sounds a little different every time.

## 8. Sources

1. [Mutable Instruments, Clouds, schematics v3.0](https://pichenettes.github.io/mutable-instruments-documentation/modules/clouds/downloads/clouds_v30.pdf), 2019, CC-BY-SA.
2. [Program of the Clouds](https://github.com/pichenettes/eurorack/tree/master/clouds) and [its library](https://github.com/pichenettes/stmlib), MIT licence, © Emilie Gillet.
3. [Wolfson WM8731, data sheet](https://cdn.sparkfun.com/datasheets/Dev/Arduino/Shields/WolfsonWM8731.pdf): filters, levels, input resistance.
4. [Mutable Instruments, Clouds, manual](https://pichenettes.github.io/mutable-instruments-documentation/modules/clouds/manual/).
5. [Mutable Instruments, Clouds, secrets](https://pichenettes.github.io/mutable-instruments-documentation/modules/clouds/secrets/): the three other modes.
6. [Photo of the front](https://pichenettes.github.io/mutable-instruments-documentation/modules/clouds/images/front.jpg). The model for the artwork.
7. [Mutable Instruments, Clouds](https://pichenettes.github.io/mutable-instruments-documentation/modules/clouds/): list of its features, year.
8. [D-DIN](https://github.com/amcchord/datto-d-din), the letters on our front, SIL Open Font License.
