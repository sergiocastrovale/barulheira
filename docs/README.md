# Documentation

| Folder or file | What is in it | State |
|---|---|---|
| [pedals](pedals/README.md) | One file per pedal | 53 pedals, all built |
| [amps](amps/README.md) | One file per amp. The real amps we want to follow, and which circuit drawings exist | 38 amps built |
| [cabs](cabs/README.md) | One file per cabinet, and how they are calculated. The real cabinets we want to follow | 20 cabinets built |
| [studio.md](studio.md) | Recording, playing along, drums, speed trainer and tempo | Built |
| [live.md](live.md) | Scenes, foot switches by MIDI and the live view | Built |
| [presets.md](presets.md) | Every factory preset, and how to write one | 306 presets in 10 folders |
| [classic-presets.md](classic-presets.md) | The rigs of 38 famous records that the folder "Classic" copies, and the gear we still miss | In progress |
| [dev.md](dev.md) | How to build and test, how the code is organised, how to add a pedal, preset, groove, amp or cabinet | |
| [scripts.md](scripts.md) | What every script does and how to call it | |
| [pictures.md](pictures.md) | How to make the pictures of pedals and amps again, after each new one | |
| [neural-dsp.md](neural-dsp.md) | Which hardware the Neural DSP plugins are based on. Research only | December 2026 |

Every pedal, amp and cabinet gets one file of the same form: how to use it, the exact model, published specs, circuit, controls, how the code does it, checks, open questions, sources. Change a value in the code and in its file here together.

## Where a value comes from

Every value carries its origin:

| Origin | Meaning |
|---|---|
| schematic | Read from a circuit drawing or its parts list |
| manual | Stated by the maker in a manual, data sheet or product page |
| recording | Measured by us in a recording: one that the maker published (Espiral), or impulse responses of real cabinets |
| others | Measured or reported by somebody else: repair logs, build documents, forum posts |
| derived | Calculated from values with one of the origins above |
| ours | Chosen by us, by judgement or by ear. Free to change |
