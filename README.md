# Barulheira

An open source pedalboard for guitar and bass. One VST3 plugin for Windows, macOS and Linux: pick pedals, put them in any order, save the result.

![The pedalboard](docs/barulheira.png)

| Pedal | What it does |
|---|---|
| **[Aperto](#aperto)** | Compressor and clean boost on separate footswitches, with a three-band EQ |
| **[Crista](#crista)** | Overdrive with three kinds of clipping, after the EarthQuaker Devices Plumes |
| **[Fado](#fado)** | Dynamic overdrive built from FETs and transistors, after the Boss BD-2 |
| **[Bruto](#bruto)** | High-gain amp-style distortion, after the Friedman BE-OD |
| **[Hairy](#hairy)** | Russian-style fuzz with blend, gate and parametric mids, modelled part by part |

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
| Crista | Two independent traces, [PedalPCB](https://docs.pedalpcb.com/project/Greengage.pdf) and PCB Guitar Mania. They disagree on one resistor (R6); 4.7k is what builders who compared it with an original confirmed. The gain pot is taken as audio taper for the same reason | -37 to -92 dB | -43 dB at most |
| Fado | Boss's own factory drawing, 70567645 | -41 to -84 dB | -38 dB at most |
| Bruto | Four independent traces that agree, among them [PedalPCB](https://docs.pedalpcb.com/project/ThermionicDistortion.pdf) and GuitarPCB | -41 to -82 dB | -27 dB at most |

- **Difference to SPICE:** how much the plugin differs from a simulation of the same schematic with ngspice, over plucked guitar and bass notes at several settings (`tests/spice`). The larger numbers belong to op amps driven flat out, where the edges land a fraction of a sample earlier or later.
- **Finer device models:** how much the sound would change with SPICE's complete models of the same diodes and transistors.
- **Not verified:** none of the three was measured against a real unit. Parts of real pedals differ by 5 to 20%, so two originals differ from each other as well.
- **Left out:** the electronic bypass switch, and buffers that pass the signal unchanged.

Crista, Fado and Bruto are independent projects. They are not made, endorsed or checked by EarthQuaker Devices, Boss or Friedman Amplification. Plumes is a trademark of EarthQuaker Devices LLC, Boss and Blues Driver are trademarks of Roland Corporation, and Friedman and BE-OD are trademarks of their owner.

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

### Add a pedal

1. Describe the panel in `render/pedals/<name>.json`: finish, knobs, toggles, footswitches.
2. Render it (Blender 5.2): `render/blender.sh <name> /tmp/art --quality final --parts enclosure`, then `python3 render/assemble.py <name> /tmp/art`. Knobs, switches and lights already exist in `ui/assets`.
3. Add `pedals/<name>/` with a class derived from `Pedal`, and list it in `core/PedalRegistry.cpp`. Copy `pedals/aperto` as a start. For a clone, describe the schematic with `Netlist` and derive from `CircuitPedal`, which needs little more than that: see `pedals/crista`.
4. Add `tests/<Name>Tests.cpp`, and the new parameter IDs to `tests/parameter_ids.txt`. `tests/Testing.h` has the checks every pedal must pass.

## Licence

[AGPL-3.0](LICENSE). Built with [JUCE](https://juce.com), used under its AGPLv3 option. VST is a registered trademark of Steinberg Media Technologies GmbH. Fonts: Righteous and Barlow Condensed, SIL Open Font License.
