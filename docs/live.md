# Scenes, foot switches and live view

For playing with a band. Scenes and the live view are in the app and in the plugin. Foot switches by MIDI are in the app only, because a DAW has its own way for that.

![The live view](live.png)

## Scenes

A preset can hold four sounds, such as clean, rhythm, lead and ambient. The buttons `1` to `4` are in the live view only. In the app, the keys 1 to 4 work there too.

1. Set up the first sound.
2. Click Live, left of DOUBLER, and then `2`. It starts as a copy of the first one.
3. Switch pedals with their tiles. For knobs, click Studio: you stay in scene 2, and the first one stays as it was.
4. Click "Save" in the normal view. One preset keeps all four.

| In every scene the same | In each scene its own |
|---|---|
| Which pedals, amps and cabinets there are, and their order | Every knob and switch of them, also on and off |
| Input level, limiter, mono or stereo | Gate, transpose, doubler, output level, Level and Pan of the amps, microphones |

- **A clean and a lead amp:** load two or three amps and switch a different one on in each scene. The sound dips for 20 ms then. Everything else changes without a gap.
- **A right-click** on a scene gives it a name, copies it to another one, or goes back to how the preset was saved.
- **A pedal that you add** gets the same settings in all scenes. From then on each scene has its own.
- **A and B** compare presets with all their scenes. Undo goes back to the scene in which you made the change.
- **In a DAW**, scenes are the parameter "Scene", for automation or a foot switch. A change arrives within a few ms while you play. For an exact place in an export that is faster than real time, automate the knobs themselves.

Presets and projects with scenes open in version 1.2 too, which only knows the first one.

### Echoes ring on

When Saudade, Órbita, Vaivém, Beira, Sósia, Nuvens, Neblina or Feitio are switched off, by a scene or by foot, nothing new goes in, and what is in there fades out by itself. After 15 to 20 seconds the rest fades within 2 seconds, and so does a loop or a frozen sound of Beira, Nuvens or Feitio right away. Then the pedal costs nothing.

"Echoes ring on when switched off", in the menu "..." beside "Save as", turns that off. DAW projects from version 1.2 or older open with it turned off, so that they sound as they did. Echoes also ring on into another preset, if the pedal is on its board, even switched off. If it is not, they end there.

## Foot switches and expression pedals

Connect a pedal that sends MIDI, by USB or with a MIDI interface. The app finds it by itself, also while it runs.

1. Right-click a knob, a switch, a scene, or a preset in the browser, and choose "Assign MIDI".
2. Press the foot switch once and let go, or move the expression pedal.

That is all. There is one list for all presets, on the page `MIDI` of the settings, which the cog at the bottom right of the app opens.

![The list of foot switches](midi.png)

"Assign..." in the list has what is not a knob or switch:

| | |
|---|---|
| Sounds | Scene 1 to 4, next and previous preset |
| Playing | Tap the tempo, metronome, tuner, live view |
| Studio | Record, play or stop, drums, A or B, fill, next part |

- **Kinds of messages:** control change, notes, and program change, also with bank select. Each channel counts on its own.
- **Kinds of switches:** some send a message when pressed and another when let go, and some send one with each press. The app finds out which it is while you assign. If a switch only works every second time, change "The switch also sends when it is let go" in its menu.
- **Expression pedals:** the menu of a knob sets where it is with the pedal up and with the pedal down, and "Reverse" swaps them. "Where the knob is now" takes over what you hear.
- **One switch for several things:** assign it to each of them. One thing has only one switch, though.
- **Tuner:** in the live view, the needle is always there. The foot switch silences the guitar meanwhile.
- **Undo** leaves out knobs and switches that you move by foot. A preset that you load by foot can be undone.

The last message that arrived is shown below the list. On Windows, a MIDI device often works in one program at a time: if the list says that another program may be using it, close that one and click "Look again".

In a DAW, use its own MIDI mapping. It sees every control of the plugin, and scenes as "Scene".

## Live view

The buttons Live and Studio are left of DOUBLER. Live turns the whole window into a view for the stage: the name of the preset, a tuner that does not silence the guitar, the scenes, one tile for each pedal and amp, and the levels. A lit tile is on. Click it to switch it. The large arrows go to the previous and next preset. While the drummer plays a song, its part and bar are there too. Studio goes back to all controls. Both buttons stay in the same place.

## How it works

| Part | Code |
|---|---|
| Scenes | `plugin/Scenes.h` |
| Echoes that ring on | `core/Stage.h` |
| Foot switches | `studio/MidiControl.h`, and the devices in `app/App.cpp` |
| Right-click menus | `ui/ControlMenu.h` |

- The scene that plays is in the parameters. The other three are lists of values, and are saved with the preset and the project.
- MIDI messages keep the time at which they came, so TAP is exact. They take effect on the message thread, like clicks.
- The list of foot switches is the file `MIDI.json` in the folder of your presets. If it is damaged, a copy named `MIDI damaged.json` stays beside it.

Checked in `tests/SceneTests.cpp`, `tests/MidiTests.cpp` and `tests/EditorTests.cpp`: every scene keeps its values through saving, loading, undo and A/B; no clicks when scenes change; echoes that ring on sound the same as without the switch, at 44.1, 48, 96 and 192 kHz; every kind of message and switch; the list after a new start and with a damaged file.

Not checked here: real foot pedals. All messages in the tests are made by the test program.
