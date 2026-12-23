# Barulheira

An open source pedalboard for guitar and bass. One VST3 plugin for Windows, macOS and Linux: pick pedals, put them in any order, save the result.

![The pedalboard](docs/barulheira.png)

| Pedal | What it does |
|---|---|
| **[Aperto](#aperto)** | Compressor and clean boost on separate footswitches, with a three-band EQ |
| **[Abismo](#abismo)** | One and two octaves down, after the Boss OC-2 |
| **[Crista](#crista)** | Overdrive with three kinds of clipping, after the EarthQuaker Devices Plumes |
| **[Fado](#fado)** | Dynamic overdrive built from FETs and transistors, after the Boss BD-2 |
| **[Ferrugem](#ferrugem)** | Gritty distortion with a slow chip, after the ProCo RAT |
| **[Bruto](#bruto)** | High-gain amp-style distortion, after the Friedman BE-OD |
| **[Hairy](#hairy)** | Russian-style fuzz with blend, gate and parametric mids, modelled part by part |
| **[Enxame](#enxame)** | Fuzz, locked oscillator and subharmonics, after the EarthQuaker Devices Data Corrupter |
| **[Turbina](#turbina)** | Analog flanger with two knobs, after the MXR Micro Flanger |
| **[Espiral](#espiral)** | Phaser with 4 to 12 stages, endless rise and fall, and steps, after the Boss PH-3 |
| **[Deriva](#deriva)** | Random pitch drift and a low-pass that follows your playing, after the Fairfield Circuitry Shallow Water |
| **[Eterno](#eterno)** | Holds a note or chord while you play over it, after the Electro-Harmonix Freeze |
| **[Saudade](#saudade)** | Analog echo with modulation, after the Electro-Harmonix Memory Toy |
| **[Neblina](#neblina)** | Plate, room and spring reverb with shimmer, after the Strymon blueSky |
| **[Feitio](#feitio)** | Ambience and micro-looper on one shared clock, after the Chase Bliss MOOD MKII |

Every pedal has a file in [docs](docs/README.md) with the exact model, part values, sources, what was checked and what is assumed.

## The board

- **Order:** drag a pedal, or its icon in the bar below. Sound flows from left to right.
- **More than three pedals:** the arrows at the sides move the row by one pedal. The mouse wheel works too, and a pedal you drag to the side pulls the row along.
- **On and off:** click a pedal's icon. **Remove:** the x on the icon. **Add:** the + in the bar. Right-click a pedal for all of these.
- **Knobs:** drag up and down, hold Ctrl (Cmd on macOS) for fine steps, double-click to reset.
- **Window:** drag the corner, from 50 to 150%.

Everything around the pedals, in the order the signal passes it:

| Control | Range | Notes |
|---|---|---|
| Input | ±24 dB | Also sets how hard the pedals are driven |
| Mono / Stereo | | Mono listens to the left input only, for a guitar in input 1 |
| Gate | -90 to -20 dB | Silences hiss before it reaches the pedals |
| *the pedals* | | |
| Doubler | 1 to 30 ms | Delays the right side, which sounds like two guitars. Summed back to mono it sounds hollow |
| Output | ±24 dB | |

**Tuner:** from below a low B on a bass to high up the neck, within 1 cent. The output is silent while it is open.

**Presets** hold the pedals, their order, gate, doubler and output. They leave Input, Mono/Stereo and the tuner reference alone, because those belong to your guitar. The `...` menu imports, exports and opens the folder.

**DAW:** every knob and switch can be automated. The order of the pedals cannot, it is saved with the project. Pedals that are off or not on the board use no CPU.

## Aperto

Signal path: Comp, Boost, EQ. No added latency.

| Control | Range | Notes |
|---|---|---|
| Comp | 0 to 100% | More means a lower threshold, a higher ratio (up to 6:1) and more make-up gain. A steady -18 dBFS tone keeps its level at every setting |
| Blend | 0 to 100% | Mixes the dry signal back in |
| Boost | 0 to +24 dB | Clean gain, no clipping inside the pedal |
| Bass, Mid, Treble | ±12 dB | 100 Hz shelf, 650 Hz bell, 3.5 kHz shelf. Always on, exactly flat at noon |

The Comp light dims as the compressor works harder.

## Abismo

After the Boss OC-2 of 1982. Play one note at a time: chords make it stumble, like the original.

| Control | Range | Notes |
|---|---|---|
| Oct 1, Oct 2 | 0 to 100% | One and two octaves down |
| Direct | 0 to 100% | The clean signal |

How close is it? The circuit follows Boss's own service notes, part by part, and the sound differs from a SPICE simulation by -44 to -72 dB. The notes also list measured levels. Five of six agree within 1 dB. The sixth, two octaves down from a very quiet note, is 2.4 dB too low.

## Crista, Fado and Bruto

These three are their circuit and nothing else: every resistor, capacitor, diode, transistor and op amp of the original schematic is solved for every step of the signal, about 384,000 times per second. Each delays the signal by less than half a millisecond, which the DAW compensates.

0 dBFS counts as 1 volt. A real pedal is far louder than its bypass at noon, and so are these. Level therefore starts lower, where the pedal is about as loud as the clean signal.

### Crista

After the EarthQuaker Devices Plumes.

| Control | Range | Notes |
|---|---|---|
| Level, Tone, Gain | 0 to 100% | As on the original |
| Clipping | LED, Open, Silicon | A pair of LEDs, no diodes at all (only the op amp clips, much louder), or silicon diodes, one against two, which clip unevenly |

### Fado

After the Boss BD-2 Blues Driver. Level, Tone and Gain as on the original.

### Bruto

After the Friedman BE-OD.

| Control | Range | Notes |
|---|---|---|
| Volume, Bass, Treble, Presence, Gain | 0 to 100% | As on the original |
| Tight | 0 to 100% | Takes lows away before the distortion |
| Trim | 0 to 100% | The gain trimmer that hides inside the original. Its factory position is not published, so it starts in the middle |

### How close are they?

| | Schematic | Difference to SPICE | Finer device models |
|---|---|---|---|
| Crista | Two traces, [PedalPCB](https://docs.pedalpcb.com/project/Greengage.pdf) and PCB Guitar Mania. They disagree on one resistor (R6); one owner of an original measured 4.7k. The audio taper of the gain pot rests on a single builder's trace | -37 to -92 dB | -43 dB at most |
| Fado | Boss's own factory drawing, 70567645 | -41 to -84 dB | -38 dB at most |
| Bruto | Four documents that agree on the sound, among them [PedalPCB](https://docs.pedalpcb.com/project/ThermionicDistortion.pdf) and GuitarPCB. They probably go back to one trace | -41 to -82 dB | -27 dB at most |

- **Difference to SPICE:** how much the plugin differs from a simulation of the same schematic with ngspice, over plucked guitar and bass notes at several settings (`tests/spice`). The larger numbers belong to op amps driven flat out, where the edges land a fraction of a sample earlier or later.
- **Finer device models:** how much the sound would change with SPICE's complete models of the same diodes and transistors.
- **Not verified:** none of the three was measured against a real unit. Parts of real pedals differ by 5 to 20%, so two originals differ from each other as well.
- **Left out:** the electronic bypass switch, and buffers that pass the signal unchanged.

Crista, Fado and Bruto are independent projects. They are not made, endorsed or checked by EarthQuaker Devices, Boss or Friedman Amplification. Plumes is a trademark of EarthQuaker Devices LLC, Boss and Blues Driver are trademarks of Roland Corporation, and Friedman and BE-OD are trademarks of their owner.

## Ferrugem

After the ProCo RAT with the LM308 chip.

| Control | Range | Notes |
|---|---|---|
| Distortion | 0 to 100% | From nearly clean to fuzz |
| Filter | 0 to 100% | The more, the darker, as on the original |
| Volume | 0 to 100% | |

How close is it? Two independent drawings of the circuit agree on every part, and the sound differs from a SPICE simulation by -66 dB or less. The LM308 is slower than other chips, which is a large part of the sound. Its speed is read from the data sheet.

## Hairy

Inspired by the Electro-Harmonix Sovtek Deluxe Big Muff Pi. Signal path: fuzz, Mids, Blend, Volume, Gate. Delays the signal by less than half a millisecond, which the DAW compensates.

| Control | Range | Notes |
|---|---|---|
| Volume | 0 to 100% | Level of the whole pedal. The clean signal passes at its original level at 25% |
| Blend | 0 to 100% | Clean on the left, fuzz on the right |
| Tone | 0 to 100% | Dark to bright |
| Sustain | 0 to 100% | Amount of fuzz |
| Gate | 0 to 100% | Silences hiss between notes. Off when fully left |
| Wicker | on/off | Lifts the three treble-cut capacitors for a brighter, rawer fuzz |
| Mids, Freq, High Q | ±10 dB, 310 Hz to 5 kHz | A mids control on its own footswitch. High Q makes it narrow and resonant |

How close is it?

- **Fuzz:** all four transistors, four diodes and every resistor and capacitor of the "Tall Font Green Russian" circuit, as [traced by Kit Rae](http://www.bigmuffpage.com), are solved for every step of the signal. The maker names this as the circuit inside the Deluxe. The result differs from a SPICE simulation of the same schematic and device equations by -57 dB or less (`tests/spice`). SPICE's more detailed transistor and diode models would change the sound by another -39 dB at most.
- **Gate, Mids, Blend, Wicker:** no schematic of the Deluxe is public. These follow the ranges and behaviour in its manual. Gate timing, the two mids widths and the clean level are judged, not measured.
- **Left out:** the input buffer switch, because an audio interface already buffers the guitar, and the expression pedal jack, because Freq can be automated.
- **Level:** 0 dBFS counts as 1 volt. If your guitar is recorded quietly, use more Sustain.

Hairy is an independent project. It is not made, endorsed or checked by Electro-Harmonix. Sovtek, Big Muff and Electro-Harmonix are trademarks of New Sensor Corporation.

## Enxame

After the EarthQuaker Devices Data Corrupter. It takes one note at a time, makes a square wave of it, and locks an oscillator to that. Chords are chaos, by design.

| Control | Range | Notes |
|---|---|---|
| Square, Sub, Osc, Level | 0 to 100% | The three voices and all of it |
| Osc Interval | x1 to x8 | From the note to three octaves above |
| Sub Interval | /2 to /9 | From one octave to three octaves and a second below |
| Osc Root | Unison, -1, -2 octaves | Where the oscillator starts counting |
| Sub Root | Unison, Osc | The sub follows your note or the oscillator |
| Pitch | Vibrato, Glide | How the oscillator gets to a new note: swinging or sliding |
| Rate | 0 to 100% | How fast |

How close is it? The circuit is that of the Madbean Tone Virus, a published clone with the same controls. All intervals are exact. How fast the oscillator slides and swings rests on our estimate of its chip, which runs outside its data sheet here.

## Turbina

After the MXR M152 Micro Flanger of 1981. Rate and Regeneration as on the original: one sweep takes from 5 seconds to a fifth of a second, and Regeneration goes from a gentle swirl to a jet engine.

How close is it? The circuit follows MXR's own factory drawing, part by part: both amplifiers, both filters, the delay chip that takes samples on its own clock, and the oscillator that moves that clock. The sound differs from a SPICE simulation by -33 to -64 dB, and the sweep by 2% at most. What the drawing does not tell is how fast the clock runs, so two values are fitted to the 0.39 to 4 ms of the manual. The manual prints the shorter time as 3.9 microseconds, which no such chip can do.

## Espiral

After the Boss PH-3.

| Control | Range | Notes |
|---|---|---|
| Rate | off, 16 to 0.2 s per cycle | Off holds the filter still at its lowest point |
| Depth | 0 to 100% | How far the filter moves. In Fall and Rise: how strong it is |
| Res | 0 to 100% | Sharper and more vocal |
| Stage | 4, 8, 10, 12, Fall, Rise, Step | Fall and Rise never seem to end. Step jumps |
| Sync | on/off | Locks the cycle to the closest note length of the song |

How close is it? The PH-3 is digital and its program is not public. The modes and the tempo come from the manual. The sweep and the resonance of the 4 and 8 stage modes, and the whole Rise mode, were measured in the demo recordings that Boss publishes. The 10 and 12 stage modes and Step are in none of them, so those are judged. The original distorts at high Res, this one does not.

## Deriva

After the Fairfield Circuitry Shallow Water.

| Control | Range | Notes |
|---|---|---|
| Rate | 0 to 100% | How often the pitch goes somewhere else, at random |
| Damp | 0 to 100% | Smooths these steps |
| Depth | 0 to 100% | How far they go |
| LPG | 0 to 100% | How easily your playing opens the low-pass. A bass needs 65% or more |
| Mix, Volume | 0 to 100% | |

How close is it? The circuit is that of the PedalPCB Low Tide, a published clone. It differs from a SPICE simulation by -47 to -113 dB while the pitch stands still. The random steps come from a processor whose program is not public, so their timing is ours.

## Eterno

After the Electro-Harmonix Freeze. The clean signal always passes, the held sound is added.

| Control | Range | Notes |
|---|---|---|
| Level | 0 to 100% | Of the held sound. 70% is as loud as you played it |
| Mode: Fast, Slow | | Holds while Hold is on. Slow fades in and out |
| Mode: Latch | | Every click on Hold takes the present sound instead of the old one. A double click ends it |
| Hold | on/off | Automate it, or map it to a foot controller in your DAW |

Press Hold a moment after the attack, not on it: it takes the last sixth of a second.

How close is it? The modes and times come from the manual. The program inside the original is secret, so the way ours holds a sound is our own.

## Saudade

After the Electro-Harmonix Memory Toy.

| Control | Range | Notes |
|---|---|---|
| Delay | 30 to 550 ms | Turning it bends the pitch of the repeats |
| Blend | 0 to 100% | Clean on the left, echo only on the right |
| Feedback | 0 to 100% | Oscillates by itself near the end |
| Mod | on/off | Slow chorus on the repeats |

How close is it? No schematic of the Toy is public. Electro-Harmonix says it is based on the Deluxe Memory Man, so the filters, the feedback path and the compander are those of the Memory Man, part by part, with the delay chips and the range of the Toy. The response agrees with the calibration figures that its designer published in 1978, and with SPICE by -34 to -50 dB. Depth of the modulation is judged. The hiss and the whine of the original are left out.

## Neblina

After the Strymon blueSky V2.

| Control | Range | Notes |
|---|---|---|
| Decay | Plate 0.5 to 20 s, room 0.3 to 12 s, spring 0.6 to 7 s | The room grows with it |
| Pre-Delay | 0 to 300 ms | |
| Mix | 0 to 100% | Equal parts at three o'clock |
| Low, High | 0 to 100% | How long lows and highs last. Not damped at all on the right |
| Shimmer | 0 to 100% | Plate: an octave up, again and again. Room: an octave and a fifth up. Spring: an octave down, pulsing faster past the middle |
| Verb | Plate, Room, Spring | |
| Mod | Off, Light, Deep | |

How close is it? The controls do what the manual says. The reverb itself is ours: the blueSky is digital and its algorithms are not public.

## Feitio

After the Chase Bliss MOOD MKII. Two channels that feed each other: a wet channel, and a looper that always records. Switch the looper on to repeat what you just played.

| Control | Notes |
|---|---|
| Clock | 2 to 64 kHz in eleven steps, the sample rate of both channels. Slower is longer, deeper and rougher. The loop is 1 s long at 64 kHz and 32 s at 2 kHz |
| Mix | Both the clean signal and the effects are at full level in the middle |
| Wet: Reverb | Time: size and length. Modify: from single echoes to a smooth cloud |
| Wet: Delay | Time: delay. Modify: feedback, for ever at the end |
| Wet: Slip | Plays what you play at another speed. Time: length of the pieces. Modify: half speed in the middle, double at both ends, backwards on the left |
| Loop: Env | Repeats the present slice for as long as you play. Length: size of the slice. Modify: sensitivity |
| Loop: Tape | Length: how much of the loop. Modify: speed and direction |
| Loop: Stretch | Longer without changing the pitch. Length: size of the slices. Modify: amount and direction |
| Routing | What the wet channel gets: you, you and the loop, or only the loop |
| Freeze, Spread, Dub | Hold the wet sound. Widen everything. Record onto the loop |

How close is it? Clock steps, loop lengths, speeds and what every control does come from the manuals. The algorithms are ours. The hidden options, the Classic mode and the ramping of the original are not there.

Turbina, Espiral, Saudade, Neblina and Feitio are independent projects. They are not made, endorsed or checked by Dunlop, Boss, Electro-Harmonix, Strymon or Chase Bliss. MXR and Micro Flanger are trademarks of Dunlop Manufacturing, Boss of Roland Corporation, Memory Toy and Memory Man of New Sensor Corporation, Strymon and blueSky of Strymon, and Chase Bliss and MOOD of Chase Bliss Audio. None of the pedals was measured against a real unit.

The same is true for Abismo, Ferrugem, Enxame, Deriva and Eterno, and for ProCo, EarthQuaker Devices and Fairfield Circuitry. Boss is a trademark of Roland Corporation, RAT of its owner, Data Corrupter of EarthQuaker Devices LLC, Shallow Water of Fairfield Circuitry, and Freeze and Electro-Harmonix of New Sensor Corporation.

## Install

Download the newest build for your system from the [Actions page](../../actions) (GitHub login needed) and copy `Barulheira.vst3` to:

| System | Folder |
|---|---|
| Windows | `C:\Program Files\Common Files\VST3` |
| macOS | `~/Library/Audio/Plug-Ins/VST3` |
| Linux | `~/.vst3` |

Builds are not signed yet. macOS blocks unsigned downloads until you run `xattr -dr com.apple.quarantine ~/Library/Audio/Plug-Ins/VST3/Barulheira.vst3`.

## Build

Needs CMake 3.22 or newer and a C++20 compiler. JUCE is downloaded automatically. On Debian or Ubuntu, install these first:

```
sudo apt install libfreetype-dev libfontconfig1-dev libx11-dev libxext-dev libxrandr-dev libxinerama-dev libxcursor-dev libxrender-dev libxi-dev
```

Then:

```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

The plugin ends up in `build/Barulheira_artefacts/Release/VST3`. `ctest --test-dir build -j 8` measures it: gain and frequency curves, timing, aliasing, clicks, delay, stability, tuner accuracy, presets, saved state, and the circuits against SPICE.

Windows from WSL, with the Visual Studio 2022 Build Tools installed:

```
scripts/win_unlock.sh    # once: allows writing to VST3\Barulheira
scripts/win_build.sh     # build, test, install
scripts/win_check.sh     # pluginval and REAPER, against the installed plugin
```

## Code

| Folder | Content |
|---|---|
| `pedals/<name>` | One pedal: sound, panel layout, artwork |
| `core` | What every pedal is built on, the board, and shared signal processing |
| `plugin` | The plugin itself: signal path, presets, saved state |
| `ui` | The window |
| `render` | Blender scene that produces the artwork |
| `tests` | One test program, see `tests/Main.cpp` |
| `docs` | What every pedal is based on: part values, sources, checks, open questions |

### Add a pedal

1. Describe the panel in `render/pedals/<name>.json`: finish, knobs, toggles, footswitches.
2. Render it (Blender 5.2): `render/blender.sh <name> /tmp/art --quality final --parts enclosure`, then `python3 render/assemble.py <name> /tmp/art`. Knobs, switches and lights already exist in `ui/assets`.
3. Add `pedals/<name>/` with a class derived from `Pedal`, and list it in `core/PedalRegistry.cpp`. Copy `pedals/aperto` as a start. For a clone, describe the schematic with `Netlist` and derive from `CircuitPedal`, which needs little more than that: see `pedals/crista`.
4. Add `tests/<Name>Tests.cpp`, and the new parameter IDs to `tests/parameter_ids.txt`. `tests/Testing.h` has the checks every pedal must pass.
5. Write `docs/<name>.md`: the exact model, every value and where it comes from.

## Licence

[AGPL-3.0](LICENSE). Built with [JUCE](https://juce.com), used under its AGPLv3 option. VST is a registered trademark of Steinberg Media Technologies GmbH. Fonts: Righteous and Barlow Condensed, SIL Open Font License.
