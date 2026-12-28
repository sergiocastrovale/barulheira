# Barulheira

Claude Code reads this file at the start of every session. It replaces the auto-memory of this project: write new lasting facts here, not into memory files. This repository is public, so private notes go into `CLAUDE.local.md`, which git ignores and which is read at the start as well. It is only in the main checkout: in another worktree, read it from there (`git worktree list` shows the path first).

How to build, test and add gear: `docs/dev.md`. All scripts: `docs/scripts.md`.

## No weak sources

The user's rule of 2026-12-28. Do not accept weak sources when building any piece of gear, or when representing the rig of an artist. Stop, tell the user why they are weak, and do not go on without the user's approval.

- **Gear:** weak is a circuit without a trustworthy drawing, for example a single unconfirmed one by a hobbyist, or a modification that nobody documents.
- **Rigs:** weak is gear that only fans or forums name, that is known from the tour and not from the record, or that has no source at all.

## Pictures of gear: every time

Every time we build a pedal or an amp, or update one, add its full-size picture to `docs/img/pedals` or `docs/img/amps`:

```
python3 scripts/docs_pictures.py <name>      without a name: all of them
```

- The same command renews the picture at the top of the gear's own doc, and `docs/all_pedals.webp` or `docs/all_amps.webp` in the README.
- Gear is not finished until this is done. Look at the new pictures, and commit them with the gear.
- `--check` finds missing pictures, but not outdated ones. So run the script after every change to the looks.

The window has four fixed sizes, and every picture has a copy for each: `python3 render/sizes.py`. `render/assemble.py` does it by itself. After changing artwork in any other way, run it and commit the copies too.

## Looks of pedals

- All pedals look like the real ones, after photos, so that they are recognised at a glance: parody names, own lettering, no traced logos. There is no generic panel left.
- New pedals get a `"shape"` spec measured on photos. Photos and drawings of others never go into the repo. Their pages go into the sources of the doc.
- Docs name the exact model. The row "Looks" says which unit is on the photos.
- New names in `render/hardware.py`, `render/knobs.py` and `render/ornaments.py` must not repeat one of the older modules: `render/boxes.py` merges the tables, and the last one wins silently.
- Chosen by Claude, not by the user, so free to question: Quimera in gold (the photos were of silver ones), Ferrugem without a light, small levers or switches for functions the real ones lack (Sync on Espiral and Saudade; Freeze, Spread and Overdub on Feitio), a second "Limpo" half on Aperto, Maré's stereo as a cable that plugs into OUTPUT B.

## No users yet

As of 2026-12-25 nobody uses the app. When something gets a better version, replace it and delete the old one, without keeping both for compatibility. Check whether this still holds once a release has users.

## When all work on a request is done

Always, without asking again, as the last step (the user's wish of 2026-12-26, to try every change at once):

1. `scripts/win_build.sh`: builds, runs all tests, replaces the installed VST3.
2. Only if that passed: copy the app, whose path the script prints, over `Barulheira.exe` on the Windows desktop.

If the DAW or the app is open, Windows refuses: say so.

## Push and release

The user's rule of 2026-12-27: CI builds only macOS. Windows and Linux are always built and tested locally, and added to the release by hand.

- As of 2026-12-27 `.github/workflows/ci.yml` still builds all three on every push to main and on pull requests. Until that is changed, put `[skip ci]` into the message of the last commit of a push, then start `gh workflow run ci.yml --ref main -f system=macOS`.
- Windows: `scripts/win_build.sh`. Linux: a Release build with cmake. It needs the ALSA and JACK headers. Without sudo: `apt-get download` them, unpack with `dpkg -x`, and set CPATH, LIBRARY_PATH and PKG_CONFIG_PATH.
- Each system has two zips, `Barulheira-<version>-<system>.zip` (plugin) and `Barulheira-<version>-<system>-app.zip`, both with LICENSE. The macOS ones are inside the CI artifact.
- Create the release as a draft, and publish it when the macOS files are in.

## Circuits

- `MultiSection<States, ...>`: States must equal the number of capacitors exactly. One too many gives NaN at rest.
- Probes of new circuits need an empty pattern table, or terms get lost without a warning.
