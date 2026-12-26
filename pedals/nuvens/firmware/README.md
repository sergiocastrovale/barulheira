# The program of the real module

`clouds` and `stmlib` are parts of the program that runs in the module, © Emilie Gillet, published under the MIT licence. The licence is at the top of each file and stays there.

| Folder | From | Version |
|---|---|---|
| `clouds` | [pichenettes/eurorack](https://github.com/pichenettes/eurorack/tree/master/clouds) | `2a468734bdd53bea0f25165bf34d92a4c571db13`, April 2019 |
| `stmlib` | [pichenettes/stmlib](https://github.com/pichenettes/stmlib) | `d18def816c51d1da0c108236928b2bbd25c17481` |

`Program.h` is ours. It puts all of it into `NuvensModule.cpp` in one piece.

## What we changed

None of this changes the sound: `tests/spice/nuvens.py` runs the original of April 2019 with nothing but the third change, and ours gives the same numbers.

1. Empty constructors became `= default`, so that all memory starts at zero, as it does in the module.
2. The state of the dice in `stmlib/utils/random.*` is separate for each thread. `NuvensModule.cpp` keeps one for each pedal.
3. `clouds/dsp/correlator.cc` no longer shifts a number of 32 bits by 32. The processor of the module gives 0 for that, others do not.
4. The parts for its processor, lamps and buttons are not here.
5. `Interpolate` in `stmlib/dsp/dsp.h` no longer reads the value behind the end of a table, and `clouds/dsp/granular_processor.cc` keeps Blend at 1 where adding it up went a little above. Whatever was read there hardly counted.

## Not the newest version

In 2023 a cleanup took the line `done_ = false;` out of `Window::Start` in `clouds/dsp/window.h`. Since then nothing comes out of the mode Stretch. All other files of `clouds` that we use are the same in both versions.
