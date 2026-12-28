# Studio, drums and tempo

Recording, playing along to a song or to drums, and the metronome are in the app only, because a DAW has them already. For scenes, foot switches and the live view, see [live.md](live.md).

![The Studio](studio.png)

## Record

1. Choose your sound card in the audio settings, behind the cog at the bottom right. That switches the input on.
2. Open the Studio with the wave icon beside the cabinets.
3. Choose what to record: `Dry`, `Chain` or `Both`.
4. Press the red button and play. Press it again to stop.

| File | What is in it |
|---|---|
| `(dry)` | The guitar as it comes in, before the INPUT knob and all pedals |
| `(chain)` | What you hear: after amps, OUTPUT and the limiter. Without track, drums and metronome |
| `(mix)` | Chain and track or drums in one file, as you heard them. Only if there are any, and with `Mix` switched on |

All files of a recording start at the same sample, so they fit onto each other in any other program. The dry file has one channel, because the guitar is one.

Recordings are WAV files with 24 bits at the rate of the sound card, in the folder `Barulheira` inside your music folder. The menu "..." at the top right shows that folder or chooses another one. `FLAC` or `MP3 320` converts each new recording right away. The new file is read back completely first, and only then replaces the WAV. If something goes wrong, the WAV stays. MP3 has no rates above 48 kHz, so a recording with 96 kHz becomes 48 kHz.

Recording goes on while you open other pages or change the preset. The wave icon is red meanwhile. The metronome never gets into a recording.

### Count-in

COUNT-IN clicks one or two bars before recording or playing starts, also if the metronome is off, and shows large numbers meanwhile. The recording begins exactly with beat 1, so it has no clicks and no silence at its start. Pressing the button again during the count stops everything.

## Play along

Drop a song onto the page or press "Load". WAV, AIFF, FLAC, OGG, Opus and MP3 work, up to 20 minutes.

- **Click** into the track to go there.
- **Drag** over a part to repeat it. A click outside of it ends that.
- **LEVEL** makes the track louder or quieter, also in the mix.
- **SPEED** plays it slower, down to half, at the same pitch. Below 75% you begin to hear it.
- **Space** starts and stops.

The red button starts track and recording together. If the metronome is on, both start with the first beat of a bar, but the metronome does not know the tempo of a song: type it or tap it. The count-in has the same tempo.

A recording can be the track too: click its name in the list, then record a second guitar over it. There is one track at a time, so for a third guitar, use the mix of the first two.

## Drums

![The drummer with a song](drums.png)

"Drums" in the place of "Song" plays a real drum kit, at the tempo below the row of pedals and amps. There are 12 styles with 3 grooves each: rock, hard rock, punk, metal, pop, indie, funk, blues, ballad, reggae, six eight and three four. The menu shows for which tempo each of them is good.

- `A` and `B` are two ways to play a groove, such as verse and chorus.
- `Fill` plays one in the next bar. By itself, the drummer plays one every 8 bars, or as often as you choose.
- Everything you change comes with the next bar, so it stays in time.
- LEVEL makes the drums louder or quieter.

**Song parts** plays parts in a row, such as `Intro 4 · Verse 8 · Chorus 8`. `+` adds the next one. Click a part to go there, drag it to another place, or right-click it for the number of bars, the fill at its end, its name, and to repeat only that part. Choose groove and `A` or `B` for the part that is marked. The last part ends with a hit on the crash. "Songs" saves songs and opens them again.

Drums get into `(mix)`, never into `(dry)` or `(chain)`. "Write as WAV into the recordings", in the menu "Songs", makes a file of the drums alone, for any other program.

For a second guitar over the drums, click the `mix` of the first recording. Then the drums are in it.

## Speed trainer

It starts slowly and gets faster by itself while you practise. The button "Trainer" switches it on, and the text beside it changes how it works.

- **With a song:** drag over the difficult part and press play. It starts at 70 % and gets 5 % faster every 2 rounds, up to 100 %, at the same pitch. Without a marked part, a round is the whole song.
- **With drums or the metronome:** the tempo goes from 80 to 120 BPM, 5 BPM faster every 4 bars.

The next speed is calculated while you play. If it is not ready at the end of a round, that round comes once more, so there is never a gap. While you record, the speed stays.

## Try other sounds on a recording

Click `dry` in the list. The dry guitar now goes through the pedals and amps in the place of your own, and you can turn knobs and change presets while it plays. Record it again to keep the result. "Through the amps" switches this off, and it plays like any other track.

## Timing

Your ears get the track late, and the app gets your guitar late, by the delay of the sound card. The app cuts off as much of the guitar as the sound card reports, so that guitar and track fit in the files. Some sound cards report it wrong. To correct that:

1. Turn the metronome off, load a song with a clear beat, and record yourself playing exactly on it.
2. Listen to the mix.
3. If the guitar is late, choose "Timing" in the menu "..." and type how many milliseconds. If it is early, type a number below 0.

## Recordings

A click on a name plays the most complete file, a click on `dry`, `chain` or `mix` that one. The three dots or a right-click open a menu: rename, convert, show in the folder, delete. Deleting moves the files to the recycle bin. Renaming or adding files in the folder itself works too: `Name (dry).wav` belongs to `Name`.

## Tempo

At the right, below the row of pedals and amps: the metronome with the tempo beside it, and `TAP`.

- Click the metronome to switch it on or off.
- Click the number to type a tempo from 30 to 300, or drag it up and down. With Shift it moves in tenths.
- Click `TAP` in time with the music. The tempo is the average of the last four gaps. After a pause of 2 seconds it starts again.
- A right-click on the metronome chooses the beats in a bar and how loud it is. The first beat is higher.

[Espiral](pedals/espiral.md), [Saudade](pedals/saudade.md) and [Beira](pedals/beira.md) follow the tempo when their SYNC is on. In a DAW, they follow the song, and the same place shows its tempo. Presets do not change the tempo.

## How it works

| Part | Code |
|---|---|
| Tempo and taps | `plugin/Tempo.h` |
| Clicks | `core/dsp/Metronome.h` |
| Speed trainer | `studio/Trainer.h` |
| The drummer, its grooves and its sounds | `studio/Drums.h`, `studio/grooves.txt`, `studio/Kit.h` |
| Recording and track | `studio/Studio.h` |
| Names and folder of the recordings | `studio/Takes.h` |
| Reading, converting, mixing, slowing down | `studio/SoundFiles.h` |

- The audio thread copies samples into a buffer for 4 seconds, and another thread writes them to the disk. If the disk is too slow for that, the recording ends with a message, and what is there stays. The same happens with less than 200 MB free, on the disk of the recordings or on that of the temporary folder, where the parts of a mix wait.
- A track is read into memory completely, at the rate of the sound card: about 23 MB for each minute at 48 kHz. Slowed down, it takes that much again for its new length. If its file is gone when the sound card changes its rate, the one in memory is converted.
- The threads of the Studio only start when they have work. In a DAW they never have any.
- The drums are the MuldjordKit, recorded by Lars Muldjord and the DrumGizmo team with 16 microphones. `scripts/make_kit.py` mixes them to stereo and keeps 2 to 7 strengths of each drum with 2 to 6 different hits. They are only in the app, and are unpacked when you first choose "Drums". How to write a groove is in [dev.md](dev.md#add-a-groove).
- The same song of the drummer always sounds the same, to the last sample, so a file of the drums fits every recording.
- While track, drums or metronome sound, a second limiter keeps the sum below -1 dB.

Checked in `tests/StudioTests.cpp` and `tests/PracticeTests.cpp` at 44.1, 48, 96 and 192 kHz:

| | Result |
|---|---|
| Dry and chain against what went in and came out | the same to the last of 24 bits, no sample lost |
| Guitar against track, through a sound card with a known delay | on the same sample |
| Clicks | on the exact sample, for any block size |
| A loop | exactly as long as chosen, no click where it starts again |
| Count-in | the first sample of the recording is beat 1, for any block size |
| Trainer | the right speed after each number of rounds, without a gap or a click |
| Drums | every hit on the exact sample, parts and fills end with the bar, and the file is the same as what you hear |
| Pitch at half speed | stays. Everything else is at least 30 dB quieter |
| Track with another sample rate | everything that does not belong to it is below -85 dB |
| FLAC | the same as the WAV, bit for bit |
| Cost with track and metronome, and of the drums | 0.1 % and 0.5 % of a core |

Not checked here: how exactly real sound cards report their delay, and whether the grooves feel good. That needs ears.
