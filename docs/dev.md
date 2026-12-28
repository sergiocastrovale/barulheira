# Development

How to build and test Barulheira, how the code is organised, and how to add to it. How to install and use it is in the [README](../README.md).

## Build

Needs CMake 3.22 or newer and a C++20 compiler. JUCE, LAME and Signalsmith Stretch are downloaded automatically. The plugin ends up in `build/Barulheira_artefacts/Release/VST3`, the app in `Standalone` next to it.

### macOS

Once: install Apple's command line tools, which bring the compiler and git, and wait until their window says they are done. The full Xcode app is not needed. Then install CMake and Ninja with [Homebrew](https://brew.sh).

```
xcode-select --install
```
```
brew install cmake ninja
```

Then build:

```
git clone https://github.com/sergiocastrovale/barulheira.git
cd barulheira
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Install it for your user, and rescan plugins in your DAW:

```
mkdir -p ~/Library/Audio/Plug-Ins/VST3
rm -rf ~/Library/Audio/Plug-Ins/VST3/Barulheira.vst3
cp -R build/Barulheira_artefacts/Release/VST3/Barulheira.vst3 ~/Library/Audio/Plug-Ins/VST3/
```

The old copy has to go first: macOS may refuse to load a signed program that was overwritten in place. A plugin you built yourself needs no `xattr` command.

The result runs on Apple Silicon and Intel, from macOS 11. To build only for your own Mac, in about half the time, add `-DCMAKE_OSX_ARCHITECTURES=$(uname -m)` to the first `cmake` line.

### Linux

On Debian or Ubuntu, install these first:

```
sudo apt install libasound2-dev libjack-jackd2-dev libfreetype-dev libfontconfig1-dev libx11-dev libxext-dev libxrandr-dev libxinerama-dev libxcursor-dev libxrender-dev libxi-dev
```

Then, in the folder of the repository:

```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

### Windows

The same two `cmake` commands as on Linux work with the Visual Studio 2022 Build Tools. From WSL, there are scripts:

```
scripts/win_unlock.sh    # once: allows writing to VST3\Barulheira
scripts/win_build.sh     # build, test, install
scripts/win_check.sh     # pluginval and REAPER, against the installed plugin
```

All scripts and their options are in [scripts.md](scripts.md).

### Test

`ctest --test-dir build -j 8` measures the plugin: gain and frequency curves, timing, aliasing, clicks, delay, stability, tuner accuracy, presets, saved state, and the circuits against SPICE.

Every test that writes files does it in a temporary folder of its own, so several can run at once.

Speed is measured too, in the tests with "cost" in their name. They need a computer that is doing nothing else.

GitHub can also run some of the tests with sanitizers, which find memory used wrongly and threads that get in each other's way (`.github/workflows/sanitizers.yml`). It never starts by itself. Start it by hand before a release that changes what the threads share.

## Code

| Folder | Content |
|---|---|
| `pedals/<name>` | One pedal: sound, panel layout, artwork |
| `amps/<name>` | One amp, built like a pedal |
| `core` | What every pedal and amp is built on, the board, cabinets, and shared signal processing |
| `plugin` | The plugin itself: signal path, presets, saved state |
| `app` | The window of the app around the same plugin, with the sound card |
| `studio` | What only the app has: recordings, the track to play along with, drums, foot switches |
| `presets` | The factory presets, one file for each folder |
| `ui` | The window |
| `render` | Blender scene that produces the artwork |
| `tests` | One test program, see `tests/Main.cpp` |
| `docs` | How to use every pedal, amp and cabinet and what it is based on: part values, sources, checks, open questions |

### How circuits are calculated

`Netlist` turns a schematic into equations, and `MultiSection` in `core/dsp/Section.h` solves them for every sample. Where something switches hard, like an op amp at the end of its supply, use `FineSection`: it divides those steps, so that edges stay where they belong. Three things make that fast:

- **Zeros are left out.** Most parts of a circuit do not touch each other, so many numbers in the equations are always zero. `core/dsp/Patterns.h` lists where, and the compiler leaves those out. The list is generated. Write it again after a change to a schematic: `BarulheiraTests --patterns > /tmp/Patterns.h && mv /tmp/Patterns.h core/dsp/Patterns.h`, then build again. The test "Patterns" fails if it is out of date. For a circuit that is not in the list, everything is calculated.
- **Every circuit is compiled twice.** One version is for processors with AVX2 and FMA (Intel since 2013, AMD since 2015), the other for all older ones. The plugin chooses when it starts. They sound the same: the test "Fast circuits" allows a difference of -90 dB. `core/Fast.h` explains how it works. `BarulheiraTests --plain` runs any test with the version for older processors. ARM processors have only one version.
- **Silent pedals and amps rest.** See `core/CircuitStage.h`. If a circuit does something on its own, such as a tremolo, or needs minutes to settle, give it a constant named `neverRests`. The tests "at rest" compare every amp, and the pedals listed in `tests/AmpTests.cpp`, with one that never rests.

### What keeps it stable

- **An effect that breaks down starts over.** `core/Stage.cpp` drops the block if it is not made of numbers, or is louder than +120 dB, which no gear reaches.
- **Nobody listens, nothing plays.** While the DAW bypasses the plugin, or the tuner is open in it, pedals and amps do not run. In the app they go on behind the tuner, because it may be recording. They start over when the sound comes back.
- **The DAW knows how long the sound rings out**, so it does not cut off echoes at the end of a song. `Board::getTailSeconds()` says 20 seconds with an echo or reverb in the row, else 5 for the springs of an amp. A new echo or reverb has to override `secondsOfEchoes()`.
- **Projects are saved and loaded on the message thread**, also when the DAW asks on another one, because the window uses the same presets, scenes and amps.
- **Cabinets have their own convolution**, `core/dsp/Convolver.h`, without a queue or a thread. That of JUCE can crash when two threads talk to it. A microphone that is moved by automation is also in time when a song is bounced faster than real time.

### Add a pedal

1. Describe the panel in `render/pedals/<name>.json`: size, finish, knobs, toggles, sliders, footswitches. There are four sizes, all equally high: `slim` for one column of knobs, `normal` for two columns or a triangle, `wide` for three or four, and `widest`, as wide as a wide and a slim one, for more. Keep switches out of the rows of knobs. No pedal is made this way at the moment, because all of them look like real ones.
   A pedal that looks like a certain real one has a `"shape"` instead of a size, and everything on it is measured on photos: `render/pedals/grito.json` is an example. `render/boxes.py` has the shapes and materials that most of them need, `render/hardware.py` more boxes, footswitches, levers and lamps, `render/knobs.py` more knobs, and `render/ornaments.py` drawings such as waves and torn gold leaf. It also has its own pictures of foot switch and light. A knob can have another `"style"` than the rest, see `render/pedals/brasa.json`; `--knob-style` renders that one. `"radius"` makes a single one larger or smaller, and `"turn"` is for one that does not turn all the way, in degrees clockwise from the top: see `render/pedals/enxame.json`. Put a `--mockup` of it beside the photo before you call it done. The photos stay out of the repo, and the pages they are from go into the sources. Name the exact model and version on them in the row "Looks" of the pedal's file, and list what differs under "Differences in the looks".
   Choices that the real one does not have on its front, like between two versions of it, go into `choices` of its `PedalLayout`. They appear in the menu that a right click opens. `pedals/careta/Careta.cpp` is an example.
   A display with numbers is a `readout` in the JSON, which gives only its window, and an entry in `readouts` of the `PedalLayout`, which draws the digits: `pedals/beira/Beira.cpp`.
   A pedal that a foot rocks has a `treadle`: `pedals/birra/Birra.cpp`, `render/pedals/birra.json`. It is rendered with `--parts front treadle`.
2. Render it (Blender 5.2): `render/blender.sh <name> /tmp/art --quality final --parts front` (`enclosure` for one with a size), then `python3 render/assemble.py <name> /tmp/art`. That also makes the copies for each size of the window, see [scripts.md](scripts.md#sizespy). Knobs, switches, sliders and lights already exist in `ui/assets`.
3. Add `pedals/<name>/` with a class derived from `Pedal`, and list it in `core/PedalRegistry.cpp`. Copy `pedals/aperto` as a start. The last entry of its `PedalType` is the description for the list behind the +: the `subtitle` of the JSON, or a few words in capitals if the pedal has none. For a clone, describe the schematic with `Netlist` and derive from `CircuitPedal`, which needs little more than that: see `pedals/crista`.
   Add its types and its load to the table in `ui/GearTypes.cpp`, for the filter and the sorting of the list. The load is what its test with "cost" in the name prints.
4. Add `tests/<Name>Tests.cpp`, and the new parameter IDs to `tests/parameter_ids.txt`. `tests/Testing.h` has the checks every pedal must pass.
5. Write `docs/pedals/<name>.md`: how to use it, the exact model, every value and where it comes from. Add it to the table in `docs/pedals/README.md`, and to the one in the README.
6. Make the [pictures](pictures.md): `python3 scripts/docs_pictures.py <name>`. The test "Pictures" fails until this is done.

### Update the docs of gear

In [Claude Code](https://claude.com/claude-code), the skill `/update-docs` does this work:

```
/update-docs fado          one pedal, amp or cabinet: its ID, our name or the real model
/update-docs               all of them
```

It makes the [pictures](pictures.md) again, also those in the README, adds missing sections, compares the file with the code, and looks for new findings about the real gear, with sources. It does not change the sound or the looks, and it does not commit. All gear at once takes long, because there are more than 70 files. The skill is in `.claude/skills/update-docs/SKILL.md`.

Its check works without Claude too. It names missing sections, rows, sources and broken links:

```
python3 scripts/check_gear_docs.py [ID]
```

### Add a preset

See [presets.md](presets.md#write-one).

### Add a groove

The drummer reads `studio/grooves.txt`. A groove looks like this:

```
== Rock | Straight | 4 | 4 | 90-140
A
hat    X.x. X.x. X.x. X.x.
snare  .... X... .... X...
kick   X... .... X.x. ....
B
ride   X.x. X.x. X.x. X.x.
snare  .... X... .... X...
kick   X... ..x. X.x. ....
```

1. The first line has the style, the name, the beats in a bar, the steps in a beat, and the tempo it is good for. Three steps in a beat make a shuffle.
2. Below `A` and `B`, write one row for each drum: `kick`, `snare`, `hat`, `open`, `tom1` to `tom4`, `crash`, `crash2`, `ride`, `bell`, `china`. The steps are `X` hard, `x` normal, `o` soft, `-` very soft and `.` nothing. Spaces are only for the eye, and `|` starts the next bar.
3. Fills belong to a style and are one bar each, under the name "Fills" with `1` and `2` in the place of `A` and `B`. A groove uses those with as many beats as it has.
4. Run the test "Drum grooves". It finds rows with a wrong length, unknown drums, and styles without fills.

A name cannot change after a release, because saved songs remember it.

The sounds in `studio/kit` come from `scripts/make_kit.py`, which explains where to get the original and how to run it.

### Add an amp or a cabinet

An amp works like a pedal, with `render/amps/<name>.json`, `amps/<name>/` with a description at the end of its `AmpType`, a line in `core/AmpRegistry.cpp`, `docs/amps/<name>.md` and `python3 render/assemble.py <name> /tmp/art` after rendering. See `amps/solnado_100`. It ends the same way: a row in the table of `docs/amps/README.md` and of the README, then the [pictures](pictures.md).

Its JSON lists everything on the front from back to front: cloth, grille, panel, piping, name plate, print. Each `part` is a function in `render/parts.py`. The styles `marshall` and `fender` in `render/heads.py` build whole fronts at once. Switches and lights belong to the picture: `enclosure.png` shows all of them switched off, and `switches.png` has each one switched on. If the knobs do not exist in `ui/assets` yet, render all of their positions with `--parts front knob`. Write names in your own lettering, never with a traced logo. Render one amp at a time: several at once can crash the graphics driver.

A cabinet is one entry in `core/CabRegistry.cpp` and `docs/cabs/<name>.md`. If there are recordings of a real one and permission to use them, add them to `SETS` in `scripts/fit_cabs.py` and run it. It writes `core/CabRecordings.h` and `tests/cab_targets.txt`. Run it again after every change to `core/dsp/CabinetModel.cpp` or to the curve of a corrected cabinet, or the cabinet tests fail.
