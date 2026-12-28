# Pictures of pedals and amps

Make them again after every new pedal or amp, and after every change to the looks of one:

```
python3 scripts/docs_pictures.py           all of them
python3 scripts/docs_pictures.py fado      only one
```

It builds the test program first, which takes minutes the first time. The pictures take less than a minute. It needs [Pillow](https://pypi.org/project/pillow/) (`pip install pillow`). All options are in [scripts.md](scripts.md#docs_picturespy).

## What it makes

| Picture | Where it is shown |
|---|---|
| `docs/pedals/images/<name>.webp` | At the top of `docs/pedals/<name>.md` |
| `docs/amps/images/<name>.webp` | At the top of `docs/amps/<name>.md` |
| `docs/img/pedals/<name>.webp`, `docs/img/amps/<name>.webp` | Not shown in a page. Every pedal and amp at the full size of its artwork, about 1.7 times as large as the ones above |
| `docs/all_pedals.webp`, `docs/all_amps.webp` | In the README, above the tables |

It puts the picture into the file of a new pedal or amp by itself. Pictures of gear that no longer exists are deleted.

## For new gear

1. Write `docs/pedals/<name>.md` or `docs/amps/<name>.md`. The first line is the title.
2. Add a row to the table in `docs/pedals/README.md` or `docs/amps/README.md`. The picture with all of them takes its order and names from there.
3. Add a row to the table in the [README](../README.md).
4. Run the command above with the name of the gear.
5. Look at the new pictures, and commit them together with the gear.

If a file or a row is missing, the script names it and changes nothing.

## Check

```
python3 scripts/docs_pictures.py --check
```

This needs neither a build nor Pillow. It names each pedal or amp without a file, a row or a picture. `ctest` runs it as the test "Pictures". It cannot tell that a picture is out of date, so run the script after you change the looks of something.

## How it works

`BarulheiraTests --pictures FOLDER` draws every pedal and amp with the code of the plugin, switched on and with its default settings. The script builds that program in `build/`, or in the folder after `--build`. It stops if the program does not know the same gear as the source. Then it cuts off the empty border and saves WebP with a transparent background, which GitHub shows on light and dark pages. Sizes, rows and the colour of the names are at the top of `scripts/docs_pictures.py`.

The screenshots of the window, like `docs/barulheira.png`, are not made by this script.
