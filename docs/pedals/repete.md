# Repete

<img src="images/repete.webp" alt="Repete" height="360">

Digital delay after the Boss DD-2 of 1983, the first one in a small pedal. Origins are explained in the [index](../README.md).

## How to use it

Clear echoes with a soft top. They are brighter than those of [Saudade](saudade.md) and darker than those of [Beira](beira.md): nothing above 7 kHz. The name is Portuguese for "it repeats".

- **E. Level:** how loud the echoes are. All the way right they are as loud as the guitar.
- **F. Back:** how many there are. Beyond about 90 % they grow by themselves and never end.
- **D. Time:** the time, inside the range that Mode chooses. Most of it happens in the right third of the knob, as on the real one.
- **Mode:** S is 12 to 50 ms, for doubling and metallic tones. M is 50 to 200 ms, for slapback. L is 200 to 800 ms. The last place is Hold.
- **Hold:** with Mode at Hold you only hear the guitar, until you switch on **Keep**. Then the last 200 to 800 ms go round without an end, and you play over them. On the real one you hold the foot down for that.
- **Sync:** makes the time the closest note length at the tempo of the song. In the app that is the tempo in the bottom row.
- **Stereo:** a click on the second output plugs a cable in there. Then the left side only has the echoes and the right side only the guitar. It needs the stereo button at the bottom of the window.
- **Switched off**, the echoes ring on, except with Hold or with F. Back above 85 %, where they would not end: then they fade within 2 seconds. [More](../live.md#echoes-ring-on)

| To get | E. Level | F. Back | D. Time | Mode |
|---|---|---|---|---|
| Dotted eighths at 126 BPM | 60 % | 30 % | 80 %, Sync on | L |
| Slapback | 45 % | 5 % | 85 % | M |
| Behind a solo | 35 % | 35 % | 85 % | L |
| Doubling | 80 % | 0 % | 85 % | S |
| Robot | 100 % | 75 % | 0 % | S |

## 1. Exact model

| | |
|---|---|
| Maker and model | Boss (Roland), DD-2 Digital Delay, 1983 to 1986 |
| Circuit we follow | Boss's service notes of September 1986 for the DD-2 and the first DD-3 [1]. They say: "The difference between DD-2 and DD-3 is nothing but the pedal", the lid with the name |
| Second source | Two later drawings of the DD-3, [A](https://stompboxelectronics.com/wp-content/uploads/2023/01/BOSS-DD3_A_ServiceNotes.pdf) and [B](https://stompboxelectronics.com/wp-content/uploads/2023/01/BOSS-DD3_B_ServiceNotes.pdf), which differ in the digital half |
| Looks | Drawn after photos of a DD-2 of 1984 [2] |

## 2. Published specs

| | Theirs [1] | Ours |
|---|---|---|
| Delay | 12.5 to 50, 50 to 200, 200 to 800 ms | 12.4 to 51, 50 to 205, 199 to 819 ms: what their clock and memory give |
| Hold | 200 to 800 ms | 199 to 819 ms |
| Clock of the converters | 82.5 to 20 kHz | the same |
| Echoes | 40 Hz to 7 kHz, +1 and -3 dB | -1.7 dB at 50 Hz, +2.4 dB at 7 kHz, -15 dB at 10 kHz |
| Plain sound | 10 Hz to 60 kHz, +1 and -3 dB | flat within 0.1 dB from 50 Hz to 10 kHz |
| Input | 1 MΩ | 1 MΩ |
| Residual noise | -95 dBm | none |

## 3. Circuit

Buffer, treble boost, filter with six poles, compressor, converter, memory, the same converter back, filter with four poles, expander, both pots, mixer that takes the treble down. F. Back goes into the compressor.

### Parts (numbers as in the service notes [1])

| Part | Value | Function | In our model |
|---|---|---|---|
| R1, C1, R2, Q1, R3 | 10 kΩ, 27 nF, 1 MΩ, 2SK30A-O, 33 kΩ | Input | yes |
| Q2, R4 | 2SC732, 10 kΩ | Follower | yes |
| C3, R6, R5 | 1 µF, 1 kΩ, 100 kΩ | Second output, straight from there | yes, without R6 |
| IC1b, C2, R7, C4, R8, R12, C5 | M5218, 1 µF, 47 kΩ, 4.7 nF, 10 kΩ, 33 kΩ, 33 pF | Treble boost | yes |
| R9 to R11, C8, C9, Q3 | 10 kΩ, 2.7 nF, 4.7 nF | Filter | yes |
| R20 to R22, C14, C15, Q4 | 10 kΩ, 470 pF, 6.8 nF | Filter | yes |
| R23 to R25, C16, C17, Q6 | 10 kΩ, 220 pF, 18 nF | Filter | yes |
| IC2a, C18, R28, C19, R29, R40, C32 | NE570, 10 µF, 47 kΩ, 2.7 nF, 22 kΩ, 3.3 kΩ, 0.68 µF | Compressor, lifts the treble once more | yes |
| C26, R33, C25, R31 | 1 µF, 47 kΩ, 2.7 nF, 22 kΩ | F. Back comes in here | yes |
| IC3 to IC7, R73, IC11 to IC13 | 12 bits, three memories of 64 kbit | Converters and memory: 1024, 4096 or 16384 samples | yes, but not rounded to 12 bits |
| R47 to R50, C37 to C39, Q10 | 10 kΩ, 1.2 nF, 2.7 nF | Filter | yes |
| R44 to R46, C35, C36, Q9 | 10 kΩ, 150 pF, 6.8 nF | Filter | yes |
| IC2b, C34, R40, R42, C20, R41, C33 | NE570, 10 µF, 2.7 kΩ, 47 kΩ, 2.7 nF, 22 kΩ, 0.68 µF | Expander | yes |
| Q8, C29, R37, R38, C28 | 2SK30A-Y, 1 µF, 1 MΩ | Switch of the effect | yes |
| VR2, VR3 | 50 kΩ, linear | F. Back, E. Level | yes |
| IC1a, R13 to R16, Q5, C10, C12, C13 | 33 kΩ, 33 kΩ, 10 kΩ, 47 kΩ, 4.7 nF, 33 pF, 1 µF | Mixer, takes the treble down | yes |
| C11, R17, R18 | 1 µF, 1 kΩ, 100 kΩ | First output | yes, without R17 |
| IC8, VR1, C46, R56, R68, D8, D10 | 74HC00, 10 kΩ audio, 33 pF, 22 kΩ, 2.7 kΩ | Clock, 1.28 to 5.18 MHz | as a curve, from a simulation |

Two resistors are called R40, one in each half of the compander.

### D. Time (derived)

| D. Time | 0 % | 30 % | 50 % | 70 % | 80 % | 90 % | 100 % |
|---|---|---|---|---|---|---|---|
| Mode S | 12.4 ms | 13.2 ms | 14.4 ms | 17.6 ms | 22 ms | 34 ms | 51 ms |
| Mode M | 50 ms | 53 ms | 58 ms | 70 ms | 88 ms | 135 ms | 205 ms |
| Mode L and Hold | 199 ms | 211 ms | 231 ms | 282 ms | 352 ms | 541 ms | 819 ms |

## 4. Controls

| Control | Original | Default | Mapping | Origin |
|---|---|---|---|---|
| E. Level, F. Back | 50 kΩ, linear | 50 %, 35 % | the same | [1] |
| D. Time | 10 kΩ, audio | 80 % | see above | [1], 15 % at half a turn is ours |
| Mode | rotary switch, four places | L | the same | [1] |
| Keep | the footswitch held down, with Mode at Hold | off | a small switch | [1], the switch is ours |
| Sync | none | off | D. Time jumps to the closest note, dotted ones included, that the mode can make | ours |
| Stereo | a plug in the second output | off | the same | [1] |

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/repete/RepeteCircuit.h` | The circuit, part by part |
| `core/dsp/DigitalMemory.h` | The memory, shared with Beira |
| `core/dsp/Compander.h` | Half an NE570, shared with Saudade and Dimensão |
| `pedals/repete/Repete.cpp` | Knobs, defaults, layout |
| `core/NoteLength.h` | The closest note for Sync |
| `render/pedals/repete.json` | The looks, measured on the photo |

- Runs at about 192 kHz.
- **Five networks:** input, the six poles, the four poles, the amplifier of the expander, and pots with mixer.
- **Memory:** takes a sample at every tick of its clock. D. Time moves the clock, as in the original, so turning it bends the pitch of the echoes.
- **Not rounded:** the compander hides the 12 bits of the original well. We leave out the little noise that is left.

| Constant | Value | Origin |
|---|---|---|
| Speed of the clock over D. Time | a table of eleven values | `tests/spice/repete_clock.py`, with 18 pF for what the gates and the board add, which is ours |
| Range of the converters | -2.02 to +2.43 V around the rest | from R52 and the ladder R73 |
| The NE570 bends | 2.8 V from its rest in the compressor, 3.9 V in the expander | ours, from its supply |

Left out: noise, the bypass, the mute after switching on, R6 and R17.

### Differences in the looks

- Another name instead of the model number, and other names for the maker.
- Keep and Sync: two small switches on the panel that the real one does not have.
- The box is as high as all our pedals, and the camera leans 12 degrees towards the player.

## 6. Checks

`tests/TimePedalTests.cpp`, groups "Repete", "Repete circuit" and "Repete cost".

**Against ngspice** (`tests/spice/repete.py`), plucked notes. The memory is an ideal delay there:

| Case | Mode, F. Back, E. Level | Note, peak voltage | Output peak | Difference | Test limit | What finer device models change |
|---|---|---|---|---|---|---|
| guitar | S, 40 %, 70 % | 196 Hz, 0.15 V | 0.20 V | -52.3 dB | -47 dB | -70.7 dB |
| loud | S, 60 %, 100 % | 110 Hz, 0.80 V | 1.40 V | -48.9 dB | -44 dB | -69.2 dB |
| quiet | S, 30 %, 50 % | 329.6 Hz, 4 mV | 6 mV | -55.4 dB | -50 dB | -70.8 dB |
| echoes, two cables | M, 80 %, 100 % | 146.8 Hz, 0.20 V | 0.30 V | -46.7 dB | -42 dB | -65.5 dB |

**Against the waveforms in the service notes [1]**, square wave of 1 kHz with 100 mV from top to bottom:

| Place | Boss | Plugin | Test limit |
|---|---|---|---|
| Behind the converter | 2.3 V | 2.56 V | 0.35 V off |
| Echoes at the output | 140 mV | 151 mV | 15 mV off |

| Check | Limit | Measured |
|---|---|---|
| Delay, five places of the knob | 0.7 ms | within it |
| Sync, four tempos | 0.7 ms | within it |
| Echoes at half F. Back, five seconds later | below -90 dB | they are |
| F. Back full: inside the supply | 4.5 V | it is |
| What it holds, four rounds later | 0.3 dB | the same |
| Cost of one core, stereo, 48 kHz | 8 % | 5.3 % |

## 7. Caveats and open questions

- **Never compared with a real DD-2 by us.**
- **Treble of the echoes:** the parts on the drawing give a gentle rise of 3 dB from 440 Hz to 7 kHz. Boss names +1 dB as the most. ngspice agrees with our model, so the difference lies in the tolerances or in the drawing.
- **F. Back at full:** the echoes grow by 2 to 4 dB per second until the converters clip. Whether a real one is on the same side of the border depends on its parts.
- **F. Back is drawn the wrong way round** in the service notes: its first end at the signal. We follow the front, where MIN is at the left.

## 8. Sources

1. [Boss, DD-2/3 Service Notes](https://stompboxelectronics.com/wp-content/uploads/2023/01/BOSS-DD2-DD3_ServiceNotes.pdf), first edition, September 1986: drawing, board, parts list, specifications, waveforms, calibration.
2. [Retrofret, Boss DD-2 Digital Delay, 1984](https://retrofret.com/products/boss-dd-2-digital-delay-compressor-effect-1984-12516): photos, the model for the artwork.
