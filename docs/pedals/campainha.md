# Campainha

<img src="images/campainha.webp" alt="Campainha" height="360">

Ring modulator after the Maestro RM-1A. Origins are explained in the [index](../README.md).

## How to use it

It multiplies your guitar with a tone of its own. What comes out is neither of the two, but their sum and their difference: play 300 Hz against 971 Hz, and you hear 1,271 and 671 Hz. They rarely fit a scale, so notes turn into bells, gongs, robots and broken radios. The name is Portuguese for doorbell.

- **Play single notes.** Each note and each of its harmonics makes a pair of its own. Chords become noise.
- **Pitch** tunes the oscillator, and the switch below chooses 31 to 343 Hz or 339 Hz to 3.7 kHz.
  - At the bottom of LOW it is too slow for a tone of its own: the notes growl and shake, like the robots of old television.
  - In the middle they clang.
  - High up they turn to glass.
- **Modulation** goes from the guitar alone to the bells alone. In the middle you still hear which note you play.
- **Volume** stands before the chip, so it also decides when the pedal distorts. Turn it down after a fuzz.
- **Tuned to the key** it is almost musical. Play the note that the oscillator has, and you get its octave.
- **It falls silent between notes.** A gate closes when the guitar gets quiet, or you would hear the oscillator all the time. A long note ends early. For soft playing choose "Loose", or put Aperto before it.
- **Right-click, "Squelch" and "Carrier null":** two trimmers inside the real one, see [Controls](#4-controls).
- **Right-click, "Plugged into it":** Volume loads a passive pickup with 50 kΩ, which takes some highs away. Choose a pedal if one with a buffer stands before it.
- **Place:** after distortion, before delay and reverb.

| Oscillator | A1, 55 Hz | A2, 110 Hz | A3, 220 Hz | A4, 440 Hz | A5, 880 Hz | A6, 1,760 Hz | A7, 3,520 Hz |
|---|---|---|---|---|---|---|---|
| Switch | LOW | LOW | LOW | HIGH | HIGH | HIGH | HIGH |
| Pitch | 1.9 | 4.3 | 7.2 | 0.8 | 3.2 | 5.8 | 9.6 |

Factory presets: Doorbell Solo, Temple Bells and Pepper Pot Robot.

## 1. Exact model

| | |
|---|---|
| Maker and model | Maestro RM-1A Ring Modulator, by Norlin (Gibson), early 1970s |
| Circuit we follow | The maker's drawing [1], and the instructions of its service manual for the five trimmers, quoted in [2] |
| Second source | The drawing, parts list and building text of General Guitar Gadgets [2] |
| Third source | A layout with values by Dirtbox [3] |
| The chip | Motorola MC1495, with the 16 transistors that its data sheet shows [4] |
| Looks | Drawn after photos of an old one [7], in another shape, see below |

Where they do not agree:

| Part | Maker's drawing | Others | Ours |
|---|---|---|---|
| Pitch slider | 2 x 50 kΩ | 2 x 150 kΩ | 50 kΩ. Only then does the top of LOW meet the bottom of HIGH: 343 and 339 Hz |
| Its taper | not given | [2]: logarithmic | logarithmic, turned around so that the notes are spread evenly |
| Pin 7 of the chip | "12", without a sign | [2]: -12 V, after the data sheet | -12 V |
| R25 | without a value | [2]: 3.3 kΩ | 3.3 kΩ, like its neighbours |

## 2. Published specs

The maker gives settings for the trimmers instead of specs [2]. We followed them in the same order:

| Step | Theirs | Ours |
|---|---|---|
| Null of the signal | no guitar in the output | trimmer at that point |
| Sine | 5.5 V from top to bottom at test point A, Pitch at 10, HIGH | TR5 = 1,165 Ω gives 5.5 V |
| Null of the carrier | no oscillator in the output | trimmer at that point |
| Squelch | "for optimum balance between carrier suppression and natural-sounding instrument decay" | by ear in the real one. Three steps in the menu |

We found no published range of the oscillator. Ours follows from the parts: 30.9 to 343 Hz, and 339 Hz to 3.70 kHz.

## 3. Circuit

An op amp makes the guitar up to 48 times louder. Another op amp makes a tone by itself, a Wien bridge, and two Zener diodes keep it from growing. Both go into a chip that multiplies them.

No such chip is perfect: a little of the oscillator always leaks through. So a third part listens to the guitar, turns it into a voltage, and opens a transistor behind the chip only while somebody plays. At the end the Modulation slider goes from the amplified guitar to the bells.

### Parts

Values as in the maker's drawing [1], numbers as in [2].

| Part | Value | Function | In our model |
|---|---|---|---|
| C1, Volume, R1, C2 | 0.33 µF, 50 kΩ, 10 kΩ, 200 pF | How loud | yes |
| IC1a, R2, R3, C3 | 1 kΩ, 47 kΩ, 20 µF | First amplifier, 48 times | yes |
| R40, R39 | 18 kΩ, 47 kΩ | Into the chip | yes |
| IC4, R41, TR5 | 4.7 kΩ, 1,165 Ω | Oscillator, how much it wants to swing | yes |
| Pitch, R44, R45 | 2 x 50 kΩ, 4.7 kΩ | Its pitch | yes |
| C8, C10 | 0.015 µF | Its pitch in HIGH | yes |
| C7, C9 | 0.15 µF | Added by LOW | yes |
| D4, D5 | 1N746 | Keep its size | yes |
| R38, R37 | 47 kΩ | Into the chip | yes |
| Chip, RX, RY, R24 to R26 | MC1495, 10 kΩ, 3.3 kΩ | Multiplies | yes, as a formula, see [below](#5-how-our-code-models-it) |
| R4, R6 to R8, D1, D2, IC1b | 10 kΩ, 5.1 kΩ, 1N4148 | Rectifier of the squelch, for both halves of the wave | yes |
| IC2a, R9, R11, TR1 | 100 kΩ | Its amplifier and threshold | yes |
| D3, R12, C4, R13 | 1 kΩ, 20 µF, 10 kΩ | Opens within 20 ms, closes within 0.2 s | yes |
| T1 | 2N4360 | The gate behind the chip | yes |
| IC2b, R19, R20 | 47 kΩ, 1 kΩ | Second amplifier, 48 times | yes |
| R14 to R18, Modulation | 47 kΩ, 50 kΩ | From guitar to bells | yes |
| C6, R5, R10, R42 | | Pass everything we hear, or balance tiny currents | left out |
| Sockets | | Expression pedals for Pitch and Modulation, another tone in place of the oscillator, and the oscillator alone | left out |
| Supply | | | left out |

### What the stages compute to (derived)

| Pitch slider | 0 | 2.5 | 5 | 7.5 | 10 |
|---|---|---|---|---|---|
| Oscillator, LOW | 30.9 Hz | 66.4 Hz | 133 Hz | 234 Hz | 343 Hz |
| Oscillator, HIGH | 339 Hz | 727 Hz | 1.45 kHz | 2.54 kHz | 3.70 kHz |
| Its size at test point A, top to bottom | 3.6 V | 4.2 V | 4.7 V | 5.2 V | 5.5 V |

| Volume | 0 | 2.5 | 5 | 7.5 | 10 |
|---|---|---|---|---|---|
| The guitar alone | -78 dB | -11.6 dB | -1.0 dB | +7.5 dB | +15.4 dB |
| The bells alone | -75 dB | -7.9 dB | +2.7 dB | +11.3 dB | +19.2 dB |

| What comes out, for 0.2 V at 300 Hz and Pitch at 3.5 | |
|---|---|
| 671 and 1,271 Hz, difference and sum | -14.3 dB each |
| 2,613 and 3,213 Hz, the same with the third harmonic of the oscillator | -36 dB each |
| 300 Hz, the guitar | -100 dB |
| 971 Hz, the oscillator, with "Carrier null" exact | nothing |
| 971 Hz, the oscillator, a little off | -39 dB, and -73 dB while nobody plays |

The oscillator is no perfect sine. Its third harmonic lies 22 dB below it, and that is why one note makes four tones instead of two.

## 4. Controls

| Control | Pot | Default | Mapping | Origin |
|---|---|---|---|---|
| Volume | 50 kΩ, audio | 50 % | | [1], taper [2] |
| Pitch | 2 x 50 kΩ, reverse audio | 35 % | see above | [1], taper [2] |
| Modulation | 50 kΩ, linear | 70 % | | [1] |
| Pitch Range | switch | HIGH | | [1] |
| Modulate | switch | off | switches the pedal | [1] |
| Squelch | TR1, inside | Balanced | a steady note opens it from about 0.05 V with "Tight", 0.03 V with "Balanced", 0.01 V with "Loose". Volume at 5 | steps are ours |
| Carrier null | TR4, inside | Exact | "A Little Off" is 0.03 V beside the right point | steps are ours |
| Plugged into it | | Guitar | as in [Careta](careta.md) | ours |

## 5. How our code models it

| File | Role |
|---|---|
| `pedals/campainha/CampainhaCircuit.h` | The circuit, part by part |
| `core/dsp/GuitarSource.h` | The pickup before it |
| `pedals/campainha/Campainha.cpp` | Knobs, defaults, menu, layout |
| `render/pedals/campainha.json`, `render/ringmod.py` | The looks, measured on the photos |

Four sections at 384 kHz, at 48 kHz: preamp, squelch, oscillator, and everything after the chip.

The chip is a formula. We built it in the simulator with all its transistors, played both inputs through their whole range, and fitted the formula to what came out. The two differ by less than -56 dB, up to 13 V at the input. One effect outside the multiplication is in it too: above about 6 V the preamp drives pin 4 into the chip's own supply, which cuts one half of the wave.

The Zener diodes follow their data sheet [5]: 2.15 V at 1 mA, 3.3 V at 20 mA. The transistor of the gate is set to the middle of its data sheet [6].

### Differences in the looks

- The original is a wide box with a slanted front and sliders that go sideways. Ours is an upright pedal in the shape of [Bruto](bruto.md): three sliders that go up, and the two switches below them.
- Another name, in similar letters, on a small plate with one red bell in place of three horns.
- The jack PEDAL INPUT is left out.
- Without rust and scratches.

## 6. Checks

`tests/ClassicPedalTests.cpp`, groups "Campainha", "Campainha circuit" and "Campainha cost". References from `tests/spice/campainha.py`, with every transistor of the chip. All inputs are plucked notes.

| Case | What it covers | Note, peak voltage | Output peak | Difference to SPICE | Test limit |
|---|---|---|---|---|---|
| bell | HIGH, Pitch at 3.5, only bells | 440 Hz, 0.29 V | 0.44 V | -37.8 dB | -36 dB |
| half | LOW, half guitar, half bells | 146.8 Hz, 0.29 V | 0.44 V | -48.0 dB | -46 dB |
| shake | LOW, Pitch at 0 | 220 Hz, 0.22 V | 0.27 V | -51.5 dB | -50 dB |
| loud | Volume at 10, everything overdriven | 196 Hz, 0.43 V | 2.5 V | -40.3 dB | -38 dB |
| short | a short note until the gate has closed | 329.6 Hz, 0.34 V | 0.33 V | -46.2 dB | -44 dB |
| leak | a soft note, carrier null a little off | 110 Hz, 0.07 V | 0.19 V | -48.6 dB | -46 dB |

What remains is the pitch of the oscillator, which runs freely in both: ours is 0.01 % higher at most. With complete models of the op amps, diodes and transistors, SPICE itself comes out 0.6 % lower, a tenth of a semitone. Parts of real ones differ by far more.

| Check | Limit | Measured |
|---|---|---|
| Oscillator, HIGH | 339.2 Hz to 3,701 Hz, off by 0.3 and 2 Hz at most | met |
| Oscillator, LOW | 30.9 Hz to 341 Hz, off by 0.2 and 3 Hz at most | met |
| Test point A, Pitch at 10, HIGH | 5.45 to 5.55 V | 5.49 V |
| Difference and sum equally loud | within 0.5 dB | -14.31 and -14.32 dB |
| Guitar and oscillator below them | -55 dB | -85 dB, -131 dB |
| Tones that do not belong there | -75 dB | -84.8 dB |
| Cost of one core, stereo, 48 kHz | 13 % | 8.0 % |

## 7. Caveats and open questions

- **Never compared with a real one by us**, and we found no measurements of one.
- **Real chips are not matched this well.** Ours has 16 equal transistors, so with exact trimmers nothing leaks. A real one always leaks a little and drifts with heat. "A Little Off" is for that.
- **The tapers** come from a copy, not from the maker.
- **PEDAL INPUT** is left out. In the real one an expression pedal plugs in there. Ours takes one through MIDI, on Pitch or Modulation.
- **When it is off**, ours passes the guitar as it is.

## 8. Sources

1. [Maestro Ring Modulator, the maker's drawing](http://www.schematicheaven.net/effects/maestro_ringmodulator.pdf), with test points and trimmers.
2. General Guitar Gadgets, Maestro Ring Modulator: [drawing](https://generalguitargadgets.com/wp-content/uploads/maestro_ring_mod_sc.gif), [parts](https://generalguitargadgets.com/wp-content/uploads/maestro_ring_mod_bm.txt), [building text](https://generalguitargadgets.com/wp-content/uploads/maestro_ring_mod_instructions.txt) with the service manual's instructions for the trimmers.
3. [Dirtbox Layouts, Maestro RM-1A](http://dirtboxlayouts.blogspot.com/2020/10/maestro-rm-1a-ring-modulator.html).
4. [Motorola, MC1495 data sheet](https://www.komponenten.es.aau.dk/fileadmin/komponenten/Data_Sheet/Linear/MC1495.pdf): the circuit inside and its limits.
5. [1N746 data sheet](https://ee6131b.mit.edu/document/1n746a.pdf).
6. 2N4360, Fairchild catalogue of 1969: 3 to 30 mA of current, 700 Ω at most when open.
7. [Matrixsynth, vintage Maestro Ring Modulator RM-1](https://www.matrixsynth.com/2016/09/vintage-maestro-ring-modulator-rm-1-by.html): the photos that the artwork follows.
