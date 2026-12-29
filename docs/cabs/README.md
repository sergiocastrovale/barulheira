# Cabinet reference

One file per cabinet that is built:

| File | Cabinet | Speaker | Quality of the evidence |
|---|---|---|---|
| [v30_4x12.md](v30_4x12.md) | 4x12 Vintage 30, closed | Celestion Vintage 30 | Good for the tone: Celestion's curve, corrected by recordings of a Mesa/Boogie 4x12. Low for the load, which has typical values |
| [g12m_4x12.md](g12m_4x12.md) | 4x12 Greenback, closed | Celestion G12M | The same, with a Marshall 1960TV |
| [t75_4x12.md](t75_4x12.md) | 4x12 G12T-75, closed | Celestion G12T-75 | Good for the speaker: Celestion's curve. Low for the box and the load, which have typical values. No recordings |
| [g12h_4x12.md](g12h_4x12.md) | 4x12 G12H, closed | Celestion G12H Anniversary | Good for the speaker: Celestion's curve. Low for the box and the load, which have typical values. No recordings |
| [oxford_2x12.md](oxford_2x12.md) | 2x12, open back | Oxford 12T6-10 | Good for the tone: recordings of a Twin Reverb from 1971. Low for the load, which is that of a Jensen C12N |
| [jc120_2x12.md](jc120_2x12.md) | 2x12, open back | Roland JC-120 | Medium for the tone: six recordings of one. Low for the load, which is that of a Jensen C12N |
| [p10r_4x10.md](p10r_4x10.md) | 4x10, open back | Jensen P10R | Good for the tone and the load: Jensen's curves, corrected by 68 recordings of a '65 Super Reverb with ten microphones |
| [p10r_3x10.md](p10r_3x10.md) | 3x10, open back | Jensen P10R | Good for the speaker and the load: Jensen's curves and values. Medium for the box: corrected by the recordings of the 4x10 |
| [c15n_1x15.md](c15n_1x15.md) | 1x15, open back | Jensen C15N | Good for the speaker and the load: Jensen's curves and values. Low for the box |
| [b15_1x15.md](b15_1x15.md) | 1x15, closed | Jensen C15N | Good for the speaker. Medium for the box and the load, calculated from the size of an Ampeg B-15N. Its vent is left out |
| [c10r_1x10.md](c10r_1x10.md) | 1x10, open back | Jensen C10R | Good for the speaker and the load: Jensen's curves and values. Medium for the box, corrected by other open cabinets |
| [p8r_1x8.md](p8r_1x8.md) | 1x8, open back | Jensen P8R | Good for the speaker and the load: Jensen's curves and values. Medium for the box, corrected by other open cabinets |
| [p12r_1x12.md](p12r_1x12.md) | 1x12, open back | Jensen P12R | The same |
| [p12n_2x12.md](p12n_2x12.md) | 2x12, open back | Jensen P12N | Good for the speaker and the load: Jensen's curves and values. Medium for the box, corrected by other open cabinets |
| [blue_2x12.md](blue_2x12.md) | 2x12, open back | Celestion Blue | Good for the tone of the speaker: Celestion's curve. Medium for the box, corrected by other open cabinets. Low for the load |
| [g12h_2x12.md](g12h_2x12.md) | 2x12, open back | Celestion G12H Anniversary | Medium for the tone: Celestion's curve, corrected by three recordings whose place is not known. Low for the box and the load |
| [g12m_2x12.md](g12m_2x12.md) | 2x12, open back | Celestion G12M | Good for the speaker: Celestion's curve. Medium for the box, corrected by other open cabinets. Low for the load |
| [evh_4x12.md](evh_4x12.md) | 4x12 EVH, closed | Celestion G12EVH | As the 4x12 Vintage 30, with an EVH 5150III 4x12 |
| [f70_4x12.md](f70_4x12.md) | 4x12 F70, closed | Fane Ascension F70 | Good for the speaker and the load: Fane's curves and values. Medium for the box, calculated from the size of a Hiwatt |
| [v30_2x12.md](v30_2x12.md) | 2x12 Vintage 30, closed | Celestion Vintage 30 | As the 4x12 Vintage 30, with a Mesa/Boogie 2x12 |
| [creamback_1x12.md](creamback_1x12.md) | 1x12, open back | Celestion G12M-65 Creamback | The same, with a Mesa/Boogie Badlander 50 |
| [evm12l_1x12.md](evm12l_1x12.md) | 1x12, closed | Electro-Voice EVM12L | Good for the speaker: Electro-Voice's curve and values. Medium for the box, whose port we leave out |
| [evm12l_4x12.md](evm12l_4x12.md) | 4x12 EVM12L, closed | Electro-Voice EVM12L | Good for the speaker: Electro-Voice's curve. Low for the box, whose size is an estimate. No recordings |
| [lead80_2x12.md](lead80_2x12.md) | 2x12, open back | Celestion Classic Lead 80 | Good for the tone: Celestion's curve, corrected by recordings in an Eminence 2x12. Low for the box and the load |
| [a417_4x12.md](a417_4x12.md) | 4x12 417-8H, closed | Altec Lansing 417-8H | Good for the speaker: Altec's curve. Medium for the box, calculated from the size of a Marshall 1960B. Low for the load, derived from sister models. No recordings |
| [a418_1x15.md](a418_1x15.md) | 1x15 418-8H, open back | Altec Lansing 418-8H | Good for the speaker and the load: Altec's curve and values. Low for the box. No recordings |

## How a cabinet is calculated

`core/dsp/CabinetModel.cpp` turns facts about a speaker into an impulse response, 45 ms long, in about 5 to 8 ms at 48 kHz. `core/dsp/Convolver.h` plays it without added latency.

1. **Speaker:** the response that its maker published, taken far away on the axis.
2. **Box:** the bass of that curve is replaced by the bass of a box of our choice. A closed one lifts the resonance of the speaker, an open one leaves it where it is.
3. **Close microphone:** the cone is cut into 14 rings of 32 parts. Every part reaches the microphone from its own direction with its own delay. High notes come from the inner part only. That makes the edge darker than the middle.
4. **Neighbours:** the other speakers of the cabinet reach over with their low notes.
5. **Open back:** the back of the cone pushes when the front pulls. That sound goes around the edge of the box to the microphone, so it arrives later, turned over, and weaker, and it takes away bass. We use one way around the box, and above about 500 Hz the box casts a shadow. A closed cabinet leaves this step out.
6. **Microphone:** three general types, no certain models. Dynamic and Condenser hear mostly the front, Ribbon hears front and back, so both get more bass close up, Ribbon the most.
7. **Recordings:** ten cabinets are then corrected by [recordings of a real one](#recordings-that-correct-a-cabinet), and six by [what the open ones among them have in common](#what-open-cabinets-have-in-common).
8. **Loudness:** every setting comes out equally loud between 80 and 6000 Hz, so that a change of tone is not mistaken for a change of level.

The response reacts as early as possible (minimum phase), as a speaker nearly does by itself. Steps 2 to 6 use formulas and typical values, not measurements.

## Recordings that correct a cabinet

The formulas get the character right, but not the details. Next to recordings of the same cabinets, they are 3 to 5 dB off. All closed ones had too much between 2 and 4 kHz, and the open Creamback had too much bass. So `scripts/fit_cabs.py` compares recordings with the calculation for the same place of the microphone, and writes the difference to `core/CabRecordings.h`: 100 numbers per position, 12 per octave from 60 Hz up. Between two positions the model draws straight lines, and beyond the first and the last one it keeps the correction level. Distance stays calculated. The script takes the folders with the unpacked recordings, one or more.

| Cabinet | Recordings | Off without the correction | Off with it | Two real speakers apart |
|---|---|---|---|---|
| 4x12 Vintage 30 | 108, SM57 | 3.0 dB | 1.4 dB | 1.5 dB |
| 2x12 Vintage 30 | 20, SM57 | 4.2 dB | 1.7 dB | 1.5 dB |
| 4x12 Greenback | 84, SM57 | 3.4 dB | 2.0 dB | 2.3 dB |
| 4x12 EVH | 56, SM57 | 4.2 dB | 1.7 dB | 2.0 dB |
| 1x12 Open Creamback | 6 SM57, 6 M160, 7 BU87 | 4.3 to 5.4 dB | 0.2 to 0.6 dB | only one recorded |
| 4x10 Open P10R | 22 of four dynamic ones, 33 of four ribbons, 13 of two condensers | 4.6 to 5.4 dB | 1.8 to 2.8 dB | only one recorded. Two microphones: 1.6 to 2.2 dB |
| 2x12 Open Oxford | 8 each: SM57, R121, C414 | 6.0 to 7.9 dB | 2.1 to 2.6 dB | 2.0 to 2.5 dB |
| 2x12 Open JC-120 | 3 C414, 3 C636 | 6.1 dB | 2.3 dB | not known. The two microphones: 2.2 dB |
| 2x12 Open Classic Lead | 6 SM57 and 545SD, 11 of three ribbons, 6 of two condensers | 4.0 to 5.2 dB | 1.3 to 2.8 dB | only one recorded |
| 2x12 Open G12H | 3 of three condensers | 3.6 dB | 1.6 dB. A Matchless of another maker: 3.5 instead of 4.2 dB | only one recorded |

The numbers are the usual (RMS) difference between 80 Hz and 10 kHz, a twelfth of an octave at a time. "Off with it" is measured on a speaker that was left out of the correction, so it tells how close another speaker of the same cabinet would be. The Creamback had only one speaker, so there one position was left out, which is easier. For the P10R, the JC-120, the Classic Lead and the G12H it was one of the microphones. The Oxford and the JC-120 start from the curve of another speaker, the Jensen C12N, which is why they were further off.

A type of microphone without recordings uses the correction of another type. For the Creamback and the Oxford we could test that with the Dynamic correction: it leaves 3 to 5 dB, where no correction leaves 5 to 8 dB.

### What open cabinets have in common

All recorded cabinets with an open back were off in much the same way: up to 9 dB too much below 150 Hz, and 2 to 3 dB too little between 350 and 1200 Hz. So the mean of the four whose speaker has a published curve, smoothed over an octave, corrects open cabinets that nobody recorded. They are the Creamback, the P10R, the Classic Lead and the G12H, and each counts the same.

| Corrected by the other three only | Off without | Off with it |
|---|---|---|
| 1x12 Open Creamback, three types of microphone | 4.3, 5.4 and 5.4 dB | 3.2, 3.8 and 4.4 dB |
| 4x10 Open P10R, three types | 4.6, 5.4 and 4.6 dB | 3.7, 4.3 and 3.8 dB |
| 2x12 Open Classic Lead, three types | 5.2, 4.1 and 4.0 dB | 5.4, 3.7 and 3.7 dB |
| 2x12 Open G12H, Condenser | 3.6 dB | 2.9 dB |

The Blue, the P8R, the C10R, the P12R, the P12N and the Open Greenback use it. For the C15N we have one recording, a Fender Tweed Pro from 1956 with an SM57, which its maker calls "Enhanced". There the correction made it worse, 4.8 instead of 4.4 dB, so the C15N stays as calculated. Closed cabinets have less in common: the same idea made some of them better and others worse, so we do not use it there.

### What did not pass

A correction only stays if it comes closer to recordings that it does not use. Two did not pass:

| Cabinet | Recordings | What happened |
|---|---|---|
| 2x12 Open Blue | One each of two AC30 from 1964, by two makers | Each one, used as the correction, took us further from the other: from 4.1 to 4.4 dB, and from 3.7 to 4.7 dB. The common correction leaves 2.6 and 3.7 dB |
| 1x12 EVM12L | Two makers, four in all, one of them processed | Three came closer by 0.3 to 1.1 dB, the fourth went from 3.3 to 4.5 dB |

What would help: the same speaker with one microphone at several known positions, as for the other cabinets.

The recordings are not part of this project, only the numbers made from them. They belong to their makers and are used with permission:

| Maker | Cabinets |
|---|---|
| OutmodedElectronics, on [TONE3000](https://www.tone3000.com) | Vintage 30, Greenback, EVH, Creamback, P10R and Classic Lead |
| [Dahman Music](https://www.DahmanMusic.com) | Oxford |
| timr, on [TONE3000](https://www.tone3000.com) | JC-120 |
| akka5, on [TONE3000](https://www.tone3000.com) | G12H |

## Two microphones

Every cabinet has two microphones, each with its own type, position and distance. "Mic 1" and "Mic 2" choose whose controls are shown, and the slider between them sets how much of each is heard. All the way to the left there is only the first one, which is how it starts. In the picture the first stands to the right of the middle of the cone and the second to the left, only to tell them apart: the sound depends on the distance to the middle.

The two responses are added and brought to the usual loudness. Real microphones at different distances hear the same note at different times, which makes a blend hollow until somebody lines up the recordings. Ours are always lined up, because both responses react as early as possible.

A good start: Mic 1 dynamic at 30 % and 2.5 cm for bite, Mic 2 ribbon at 50 % and 8 cm for body, blend 35 to 50 %. The defaults of the second one are ours.

## What the amp feels

The amp also feels the cabinet: resistance, coil and resonance of the speaker are part of its circuit.

## Your own impulse response

`Load IR` takes WAV, AIFF or FLAC files. They run through the same path and are brought to the same loudness, so a louder file never seems better. A file with another sample rate than your project is converted without losing treble. The microphone controls disappear.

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
| Free packs on the internet, also those on TONE3000 | Free to use, but mostly not free to pass on. Only with the permission of the maker |
| [CabImpulse](https://github.com/DCisHurt/CabImpulse), 21 cabinets under the MIT licence | Unclear. It does not say who recorded them |
| Speaker data sheets: response curve, resonance | Yes, as facts to build a model from |
| Recordings made by us, or given to us with written permission | Yes. See [Recordings that correct a cabinet](#recordings-that-correct-a-cabinet) |
