# Cabinet reference

One file per cabinet that is built:

| File | Cabinet | Speaker | Quality of the evidence |
|---|---|---|---|
| [v30_4x12.md](v30_4x12.md) | 4x12 Vintage 30, closed | Celestion Vintage 30 | Good for the tone of the speaker: Celestion's curve. Low for the box and the load, which are typical values |
| [g12m_4x12.md](g12m_4x12.md) | 4x12 Greenback, closed | Celestion G12M | The same |
| [c12n_2x12.md](c12n_2x12.md) | 2x12, open back | Jensen C12N | Good for the speaker and the load: Jensen's curves and values. Low for the box |
| [c15n_1x15.md](c15n_1x15.md) | 1x15, open back | Jensen C15N | The same |
| [c10r_1x10.md](c10r_1x10.md) | 1x10, open back | Jensen C10R | The same |
| [blue_2x12.md](blue_2x12.md) | 2x12, open back | Celestion Blue | Good for the tone of the speaker: Celestion's curve. Low for the box and the load |
| [g12h_2x12.md](g12h_2x12.md) | 2x12, open back | Celestion G12H Anniversary | The same |
| [evh_4x12.md](evh_4x12.md) | 4x12 EVH, closed | Celestion G12EVH | The same |
| [v30_2x12.md](v30_2x12.md) | 2x12 Vintage 30, closed | Celestion Vintage 30 | The same |
| [creamback_1x12.md](creamback_1x12.md) | 1x12, open back | Celestion G12M-65 Creamback | The same |
| [evm12l_1x12.md](evm12l_1x12.md) | 1x12, closed | Electro-Voice EVM12L | Good for the speaker: Electro-Voice's curve and values. Medium for the box, whose port we leave out |
| [lead80_2x12.md](lead80_2x12.md) | 2x12, open back | Celestion Classic Lead 80 | Good for the tone of the speaker: Celestion's curve. Low for the box and the load |

## How a cabinet is calculated

`core/dsp/CabinetModel.cpp` turns facts about a speaker into an impulse response, 45 ms long, in about 5 to 8 ms at 48 kHz. `juce::dsp::Convolution` plays it without added latency.

1. **Speaker:** the response that its maker published, taken far away on the axis.
2. **Box:** the bass of that curve is replaced by the bass of a box of our choice. A closed one lifts the resonance of the speaker, an open one leaves it where it is.
3. **Close microphone:** the cone is cut into 14 rings of 32 parts. Every part reaches the microphone from its own direction with its own delay. High notes come from the inner part only. That makes the edge darker than the middle.
4. **Neighbours:** the other speakers of the cabinet reach over with their low notes.
5. **Open back:** the back of the cone pushes when the front pulls. That sound goes around the edge of the box to the microphone, so it arrives later, turned over, and weaker, and it takes away bass. We use one way around the box, and above about 500 Hz the box casts a shadow. A closed cabinet leaves this step out.
6. **Microphone:** three general types, no certain models. Dynamic and Condenser hear mostly the front, Ribbon hears front and back, so both get more bass close up, Ribbon the most.
7. **Loudness:** every setting comes out equally loud between 80 and 6000 Hz, so that a change of tone is not mistaken for a change of level.

The response reacts as early as possible (minimum phase), as a speaker nearly does by itself. Steps 2 to 6 use formulas and typical values, not measurements.

## Two microphones

Every cabinet has two microphones, each with its own type, position and distance. "Mic 1" and "Mic 2" choose whose controls are shown, and the slider between them sets how much of each is heard. All the way to the left there is only the first one, which is how it starts. In the picture the first stands to the right of the middle of the cone and the second to the left, only to tell them apart: the sound depends on the distance to the middle.

The two responses are added and brought to the usual loudness. Real microphones at different distances hear the same note at different times, which makes a blend hollow until somebody lines up the recordings. Ours are always lined up, because both responses react as early as possible.

A good start: Mic 1 dynamic at 30 % and 2.5 cm for bite, Mic 2 ribbon at 50 % and 8 cm for body, blend 35 to 50 %. The defaults of the second one are ours.

## What the amp feels

The amp also feels the cabinet: resistance, coil and resonance of the speaker are part of its circuit.

## Your own impulse response

`Load IR` takes WAV, AIFF or FLAC files. They run through the same path and are brought to the same loudness, so a louder file never seems better. The microphone controls disappear.

The other files of the same folder are shown then. A click loads one, the arrows beside the name and the up and down keys load the one before or after, and folders can be opened. Plugin and app remember the last folder for all projects, in `IR folder.txt` beside your presets.

Low Cut, High Cut and Level still work. A project contains the sound of the file. A preset only remembers where the file is, so nobody passes on a bought file by accident.

"No cabinet" is for people who use another plugin for that. The amp then still feels its usual cabinet.

## What we looked at

The list of real cabinets and speakers found while looking at what the [Neural DSP plugins](../neural-dsp.md) follow, each one listed once. The file of a cabinet is written when the cabinet is built.

## Cabinets that are named

| Cabinet | Speakers | In plugin | Evidence |
|---|---|---|---|
| Mesa/Boogie Rectifier Standard Slant 4x12 | not named by Neural DSP | Mesa Boogie Mark IIC+ Suite X | Official |
| Mesa/Boogie Rectifier Traditional Slant 4x12 | not named by Neural DSP | Mesa Boogie Mark IIC+ Suite X | Official |
| Mesa/Boogie Rectifier Horizontal 2x12, two stacked | not named by Neural DSP | Mesa Boogie Mark IIC+ Suite X | Official |
| Morgan 112, open back 1x12 | Celestion Creamback | Morgan Amps Suite X | Official |
| Fender combo 1x15 (Vibroverb) | CTS 15-inch | John Mayer X | Official |
| Dumble cabinet, 12-inch | Electro-Voice EVM12L | John Mayer X | Official |
| Peavey 4x12 | Celestion G12K-85, 1987 | Tom Morello | Press, Artist |
| Omega Ampworks | not named | Granophyre | Official |
| Darkglass DG210C 2x10, bass | Eminence, with a crossover | Darkglass Ultimate | Official |
| Darkglass DG810ES 8x10, bass | not named | Darkglass Ultimate | Official |

## Only the speaker or the size is known

| Speaker | Cabinet | In plugin | Evidence |
|---|---|---|---|
| Celestion Vintage 30 | 4x12 | Misha Mansoor X | Official |
| Celestion Vintage 30 | angled cabinet; 2x12 | Nolly X | Official |
| Celestion Vintage 30 | not named | Rabea X | Official |
| Celestion G12M Greenback | 4x12 | Misha Mansoor X | Official |
| Celestion G12M Greenback | 1x12 or 2x12, sources disagree | John Mayer X | Official for the speaker |
| Celestion Creamback H, mid-1970s | not named | Nolly X | Official |
| Eminence GA | 1x12 | Misha Mansoor X | Official. No published curve found, so it is not built |
| Probably Eminence made for Tone King, and Celestion G12H-30 | combo | Tone King Imperial MKII X | Our reading of "E33" and "H30" |

## Not published

Soldano SLO-100 X, the three Fortin suites, Parallax X, and the Archetypes Mateus Asato, Petrucci X, Tim Henson X, Gojira X, Cory Wong X, Plini X and Abasi.

## What we may use

A real cabinet is normally reproduced from an impulse response: a short recording of the cabinet through a microphone. Such recordings belong to whoever made them.

| Source | Usable here? |
|---|---|
| Recordings inside commercial plugins | No |
| Free packs on the internet | Free to use, but mostly not free to pass on. None found so far whose licence clearly allows it and whose origin is known |
| [CabImpulse](https://github.com/DCisHurt/CabImpulse), 21 cabinets under the MIT licence | Unclear. It does not say who recorded them |
| Speaker data sheets: response curve, resonance | Yes, as facts to build a model from |
| Recordings made by us, or given to us with written permission | Yes |
