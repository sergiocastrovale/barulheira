---
name: update-docs
description: Bring the docs of a pedal, amp or cabinet up to date - pictures (also those in the README), missing sections, and new findings about the real gear or our model. Use after gear was added or changed, or when asked to update the gear docs. Without an argument it does all gear.
argument-hint: "[gear, e.g. fado, \"Voz 30\" or \"Boss BD-2\"]"
user-invocable: true
---

# Update the gear docs

Argument: `$ARGUMENTS`

## 1. Choose the files

- With an argument: find the one file in `docs/pedals`, `docs/amps` or `docs/cabs` that it means. It can be an ID (`voz_30`), our name ("Voz 30") or the real model ("Vox AC30"). The tables in the `README.md` of each folder have all three. If it fits several, ask which one. If it fits none, say so and stop.
- Without one: every file in the three folders. Run the scripts for all at once, then go through the files folder by folder and say after each folder what changed.

Look at `git status` first. Files can hold uncommitted work of somebody else: keep it, and add to it.

## 2. Pictures

Follow `docs/pictures.md`:

1. `python3 scripts/docs_pictures.py [ID]`. It builds the test program, so the pictures show the current looks. It makes the full-size picture in `docs/img/pedals` or `docs/img/amps`, the one in the gear's file and the one in the README, and puts the picture into a file that has none. Reuse a build folder with `--build` if there is one.
2. Look at the picture of the chosen gear and at `docs/all_pedals.webp` or `docs/all_amps.webp`.

Cabinets have no pictures. Skip this step if only a cabinet was asked for.

## 3. Missing sections

1. `python3 scripts/check_gear_docs.py [ID]` and `python3 scripts/docs_pictures.py --check`.
2. Fill in what they name. Take the form from a finished file of the same folder, and the content from the code, the tests and the sources. Never write filler to satisfy the check: if something is not known, say that in the section.
3. Read the file against the code. Part values, ranges, controls, choices, defaults and check results must be those of the code today. Correct the doc if the code changed on purpose (`git log` of its folder tells).
4. "Exact model" names maker, model, version and years as exactly as the sources allow. The row "Looks" names the unit on the photos, which can be another version than the circuit.
5. The gear has a row in the table of its folder's `README.md` and in the main `README.md`, and they say the same as the file.

## 4. New findings

1. From our side: what this conversation, the commits since the file was last changed, and the tests have shown about this gear.
2. From outside: search the web for what the file lists under "Caveats", and for better sources: factory drawings, service notes, measurements of real units. Without an argument, search only for gear whose caveats name something that a source could settle.
3. Add a finding only if a page that you have read supports it. Give it its origin (see `docs/README.md`) and add the page to "Sources" with the next free number. Do not renumber.
4. If sources disagree, write down both. Remove a caveat only when it is settled.
5. **Do not change the sound or the looks.** If a finding shows that a value in the code is wrong, report it to the user with the source and what would change.

Do not put photos, drawings or manuals of others into the repo, only links. Do not work around sites that block automated reading.

## 5. Finish

1. Run both checks of step 3 again. Both must pass.
2. Read the diff. Write plain, short English like the files around it.
3. Do not commit unless asked.
4. Report: files changed, sections added, findings with their sources, values in the code that look wrong, and what could not be found out. Say it plainly if nothing was new.
