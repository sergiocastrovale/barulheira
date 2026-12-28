# Scripts

What every script does and how to call it. Run them from the folder of the repository.

| Script | What it is for | Needs |
|---|---|---|
| [docs_pictures.py](#docs_picturespy) | Pictures of pedals and amps | CMake, a compiler, Pillow |
| [check_gear_docs.py](#check_gear_docspy) | What the files of pedals, amps and cabinets lack | |
| [preset_docs.py](#preset_docspy) | Writes [presets.md](presets.md) | |
| [win_unlock.sh, win_build.sh, win_check.sh](#windows-from-wsl) | Build, install and check on Windows | WSL, Visual Studio 2022 Build Tools |
| [check_fast.py](#check_fastpy) | Finds code that would crash on older processors | objdump |
| [fit_cabs.py](#fit_cabspy) | Corrects the cabinets by recordings | numpy, the recordings |
| [make_kit.py](#make_kitpy) | Makes the drum kit | ffmpeg, numpy, scipy |
| [render/blender.sh, render/assemble.py](#artwork) | Artwork of pedals, amps and cabinets | Blender 5.2, Pillow |
| [render/sizes.py](#sizespy) | The same artwork for each size of the window | Pillow |

The Python scripts need Python 3.

## Pictures and docs

### docs_pictures.py

Run it after every new pedal or amp, and after every change to the looks of one.

```
python3 scripts/docs_pictures.py                 all pedals and amps
python3 scripts/docs_pictures.py fado            only one
python3 scripts/docs_pictures.py "Voz 30"        the same by our name
python3 scripts/docs_pictures.py "Vox AC30"      or by the real model
python3 scripts/docs_pictures.py --check         makes nothing, only says what is missing
```

| Option | Meaning |
|---|---|
| `MODEL` | Only this pedal or amp: its ID, our name or the real model, or a part of them. If several fit, it names them and stops |
| `--check` | Only says which file, row or picture is missing. Needs no build and no Pillow. `ctest` runs it as "Pictures" |
| `--build FOLDER` | The build folder, `build` if not given. It is set up if it does not exist |
| `--program FILE` | Uses a test program that is already built, and builds nothing |

It first builds `BarulheiraTests`, so the pictures show the source as it is now. The first build takes minutes, later ones only as long as the changes need. Then it writes:

- `docs/img/pedals/<name>.webp`, `docs/img/amps/<name>.webp`: at the full size of the artwork
- `docs/pedals/images/<name>.webp`, `docs/amps/images/<name>.webp`: smaller, for the file of each
- `docs/all_pedals.webp`, `docs/all_amps.webp`: all together, for the README. With `MODEL`, only the one that it belongs to

Without `MODEL`, it also deletes pictures of gear that no longer exists. More in [pictures.md](pictures.md).

### check_gear_docs.py

```
python3 scripts/check_gear_docs.py               all files
python3 scripts/check_gear_docs.py fado voz_30   only these IDs
```

Names missing or empty sections, missing rows, sources that are cited but not listed, and broken links. It changes nothing, and ends with an error if it found something.

### preset_docs.py

```
python3 scripts/preset_docs.py
```

Writes `docs/presets.md` from the files in `presets/`. Run it after every change to a preset. Do not edit that page by hand.

## Windows, from WSL

```
scripts/win_unlock.sh                once: creates VST3\Barulheira and allows writing to it. Windows asks for an administrator
scripts/win_build.sh                 builds, runs all tests, installs the VST3
scripts/win_build.sh --no-install    stops after the tests
scripts/win_check.sh                 checks the installed VST3 with pluginval and REAPER
```

- `win_build.sh` copies the source to `barulheira-build` in your Windows user folder and builds there. It prints where the app is. Close your DAW first, because Windows does not replace a plugin that is in use.
- `win_check.sh` needs REAPER and a finished `win_build.sh`. It downloads pluginval the first time. REAPER runs with temporary settings, and yours are not touched. The results are in `barulheira-build\check`.

These four belong to them and are not called by hand:

| File | Used for |
|---|---|
| `win_env.sh` | Paths that the three scripts share |
| `win_capture.ps1` | Takes a picture of the plugin's window |
| `reaper_check.lua` | What REAPER does during the check |
| `make_test_wav.py` | Writes the sound for the check. Alone: `python3 scripts/make_test_wav.py OUT.wav` |

## Rarely needed

### check_fast.py

```
python3 scripts/check_fast.py PROGRAM [PROGRAM...]
```

Looks for AVX instructions outside the code that is meant for new processors. Give it a program with its symbols, such as `BarulheiraTests`. `ctest` runs it as "Old processors".

### fit_cabs.py

```
python3 scripts/fit_cabs.py FOLDER [FOLDER...]
```

Each folder holds one unpacked folder per set of recordings. It compares them with the calculated cabinets and writes `core/CabRecordings.h` and `tests/cab_targets.txt`. The recordings are not in this repository. See [cabs](cabs/README.md).

### make_kit.py

```
curl -L -o kit.tar.gz https://codeload.github.com/sfzinstruments/DrumGizmo.MuldjordKit/tar.gz/refs/heads/master
mkdir kit && tar -xzf kit.tar.gz -C kit
python3 scripts/make_kit.py kit
```

Mixes the MuldjordKit to stereo and writes it to `studio/kit`. Only needed to change the drum sounds.

## Artwork

```
render/blender.sh NAME FOLDER --quality final --parts front     renders a pedal or an amp
python3 render/assemble.py NAME FOLDER --mockup                 only writes FOLDER/mockup.png, to compare with a photo
python3 render/assemble.py NAME FOLDER                          puts the artwork into the repository
```

`NAME` is a file in `render/pedals`, `render/amps` or `render/cabs`, without `.json`. Set `BLENDER` to use another Blender than the one that is found. [dev.md](dev.md#add-a-pedal) has all steps for new gear. Run `docs_pictures.py` afterwards.

### sizes.py

```
python3 render/sizes.py                 makes what is missing or outdated
python3 render/sizes.py grito           only of one pedal, amp or cabinet
python3 render/sizes.py --all           makes everything again, in about a quarter of a minute
python3 render/sizes.py --check         makes nothing, only says what is missing or outdated
```

The window has four sizes, and each picture has a copy for each of them: `enclosure_75.png`, `_100`, `_125` and `_150` beside `enclosure.png`. The plugin copies them to the screen pixel for pixel. That is much sharper than shrinking one large picture while drawing. Blender is not needed.

`assemble.py` calls it at the end, so new artwork has its copies. Run it by hand only after changing a picture in another way. The test "Picture sizes" fails until that is done. The sizes are in `render/geometry.py` (`SETS`), `ui/Artwork.cpp`, `ui/Editor.h` (`scales`) and `CMakeLists.txt`.
