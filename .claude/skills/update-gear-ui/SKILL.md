---
name: update-gear-ui
description: Apply the unchecked visual changes to pedals and amps listed in docs/_GEAR_VISUAL_TWEAKS.md, rebuild the VST3 and the Windows app, and wait for approval before committing.
---

# Update the looks of gear

The list is `docs/_GEAR_VISUAL_TWEAKS.md`. An open change is a line with `[ ]`, with or without a `- ` in front. Lines with `[x]` are done: leave them alone. A change under "All pedals" or "All amps" applies to the gear it names, or to all of that kind.

1. Read the whole list and collect the open changes. Without any, say so and stop.
2. If a change can be read in two ways, or needs a new name or drawing that the list does not give, ask before editing. Ask about all of them at once.
3. Make the changes. Read `CLAUDE.md` ("Looks of pedals", "Pictures of gear") and `docs/dev.md` first. A rename covers files, folders, code, tests, presets, docs and the README; search for the old name in every spelling afterwards. Keep IDs of saved projects in mind: there are no users yet, so replace and do not keep the old ones.
4. After changes of artwork run `python3 render/sizes.py`, then `python3 scripts/docs_pictures.py`. Look at the new pictures and compare each with its change.
5. Run `scripts/win_build.sh`: it builds, runs all tests and installs the VST3. Only if it passed, copy the app, whose path it prints, over `Barulheira.exe` on the Windows desktop. If Windows refuses because the DAW or the app is open, say so.
6. Check off (`[x]`) each change that is done. Leave the others open and say why.
7. Report what changed, with the paths of the new pictures. **Do not commit.** Wait until the user approves. A change they reject goes back to `[ ]`.
8. After approval, commit only the files of this run, the list included. Do not push.
