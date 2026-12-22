# Barulheira

Open source guitar and bass pedals as VST3 plugins for Windows, macOS and Linux. Every pedal is its own plugin. They share one core, so they look and behave alike.

| Pedal | What it does |
|---|---|
| **Aperto** | Compressor and clean boost on separate footswitches, with a three-band EQ |

![Aperto](docs/aperto.png)

## Aperto

Signal path: Comp, Boost, EQ. No added latency.

| Control | Range | Notes |
|---|---|---|
| Comp | 0 to 100% | More means a lower threshold, a higher ratio (up to 6:1) and more make-up gain. A steady -18 dBFS tone keeps its level at every setting |
| Blend | 0 to 100% | Mixes the dry signal back in |
| Boost | 0 to +24 dB | Clean gain, no clipping inside the pedal |
| Bass, Mid, Treble | ±12 dB | 100 Hz shelf, 650 Hz bell, 3.5 kHz shelf. Always on, exactly flat at noon |

The Comp light dims as the compressor works harder. Double-click a knob to reset it. Drag the corner to resize the window.

## Install

Download the newest build for your system from the [Actions page](../../actions) (GitHub login needed) and copy `Aperto.vst3` to:

| System | Folder |
|---|---|
| Windows | `C:\Program Files\Common Files\VST3` |
| macOS | `~/Library/Audio/Plug-Ins/VST3` |
| Linux | `~/.vst3` |

Builds are not signed yet. macOS blocks unsigned downloads until you run `xattr -dr com.apple.quarantine ~/Library/Audio/Plug-Ins/VST3/Aperto.vst3`.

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

The plugin ends up in `build/plugins/aperto/Aperto_artefacts/Release/VST3`. `BarulheiraTests` measures it: transparency, gain, EQ and compressor curves, timing, clicks, stability and saved state.

Windows from WSL, with the Visual Studio 2022 Build Tools installed:

```
scripts/win_unlock.sh    # once: allows writing to VST3\Barulheira
scripts/win_build.sh     # build, test, install
scripts/win_check.sh     # pluginval and REAPER, against the installed plugin
```

## Add a pedal

1. Describe the panel in `render/pedals/<name>.json`: finish, knobs, switches.
2. Render it (Blender 5.2): `render/blender.sh <name> /tmp/art --quality final --parts enclosure`, then `python3 render/assemble.py <name> /tmp/art`. Knobs, switches and lights already exist in `core/assets`.
3. Add `plugins/<name>/` with a class derived from `BaseProcessor`, and one `barulheira_add_plugin()` call. Copy `plugins/aperto` as a start.

## Licence

[AGPL-3.0](LICENSE). Built with [JUCE](https://juce.com), used under its AGPLv3 option. VST is a registered trademark of Steinberg Media Technologies GmbH. Fonts: Righteous and Barlow Condensed, SIL Open Font License.
