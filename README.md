# Barulheira

An open source pedalboard with amps and cabinets, for guitar and bass. Pick pedals, put them in any order, add up to three amps, save the result. It is a VST3 plugin and an app that needs no DAW, for Windows, macOS and Linux.

![The pedalboard](docs/barulheira.png)

| Amps | Studio |
|---|---|
| ![The page of the amps](docs/amps.png) | ![The Studio, recording over a track](docs/studio.png) |

- **[60 pedals](#pedals), [57 amps](#amps) and [26 cabinets](#cabinets)**, based on the circuits and data of real ones. Your own impulse responses work too.
- **[350 presets](#presets)**, from clean to weird, for guitar and bass.
- **[Studio](#studio-and-tempo)** in the app: record, play along to a song or to a real drum kit, and write both into one file. A speed trainer gets faster while you practise.
- **[Scenes](#scenes)**: four sounds in one preset, for the parts of a song.
- **[On stage](#live-view-and-foot-switches)**: a view that is easy to read, a tuner, and foot switches by MIDI.

**[Download](../../releases)** · [Install](#install) · [How to use it](#how-to-use-it) · [Documentation](docs/README.md) · [Development](docs/dev.md)

## Install

The [Releases page](../../releases) has two zips for each system. Take the one with `app` in its name to play without a DAW, the other one for the plugin, or both. They share your presets.

### Plugin

Unpack the zip, copy `Barulheira.vst3` to the folder below, and rescan plugins in your DAW:

| System | Folder |
|---|---|
| Windows | `C:\Program Files\Common Files\VST3` |
| macOS | `~/Library/Audio/Plug-Ins/VST3` |
| Linux | `~/.vst3` |

In Ableton Live, turn on "Use VST3 Plug-in System Folders" in Settings, Plug-Ins, and rescan there. Logic Pro and GarageBand cannot load VST3 plugins.

### App

1. Unpack the zip anywhere. On macOS, move `Barulheira.app` to `Applications`.
2. Start it, and click the cog at the bottom right.
3. Choose your sound card. On Windows, first choose "ASIO" as the type if your sound card has a driver for it: the delay is much shorter. On Linux, "JACK" does the same.
4. Tick the input with your guitar. If two are ticked, the first one is used. It always plays on both sides.
5. Set the buffer to 128 samples or less. If it crackles, take the next larger one.
6. The input goes on by itself as soon as you have chosen a sound card. "Input is on" at the top of the audio settings switches it off and on. Before the first choice it is off, because a microphone near speakers would howl.

The last line of the audio settings shows the delay from string to speaker, as the sound card reports it. Below 10 ms is hard to notice. The cog is red when no sound card or no input is open. The app remembers its settings, and the sound you had when you closed it. It also saves that sound every 20 seconds, so a crash costs little.

### Which systems

The Linux builds need glibc 2.38 or newer, such as Ubuntu 24.04. On older systems, [build it yourself](docs/dev.md#build).

The macOS builds run on Apple Silicon and Intel, from macOS 11. They are not signed by a known developer, so macOS blocks them after a download. These commands, once, allow the plugin and the app:

```
xattr -dr com.apple.quarantine ~/Library/Audio/Plug-Ins/VST3/Barulheira.vst3
xattr -dr com.apple.quarantine /Applications/Barulheira.app
```

macOS asks once if the app may use the microphone. It means every input of a sound card, so without that you hear nothing.

Windows may warn about an unknown publisher when the app starts for the first time. Choose "More info", then "Run anyway".

## Pedals

![All pedals](docs/all_pedals.webp)

Each name links to the file of that pedal, amp or cabinet: how to use it, with settings to try, then the exact model, part values, sources, what was checked and what is assumed.

| Pedal | Emulates | What it does |
|---|---|---|
| **[Aperto](docs/pedals/aperto.md)** | Origin Effects Cali76 Stacked Edition | Two FET-style compressors in a row and a clean boost on separate footswitches, with a three-band EQ |
| **[Cola](docs/pedals/cola.md)** | Xotic SP Compressor | Small compressor that mixes in the clean guitar. Also a 15 dB boost |
| **[Impulso](docs/pedals/impulso.md)** | Seymour Duncan Pickup Booster | Clean boost of up to 25 dB. A switch makes a single coil sound more like a humbucker |
| **[Birra](docs/pedals/birra.md)** | Vox V846 wah, or a Cry Baby | The wah: a peak in the mids that a treadle moves, by mouse or with an expression pedal |
| **[Joia](docs/pedals/joia.md)** | GEM Wah-Wah (JEN) | Italian wah around 1970. Its peak lies higher than that of other wahs, so it cries more sharply |
| **[Catavento](docs/pedals/catavento.md)** | Fender Fuzz-Wah | Fuzz, wah and volume pedal in one treadle, each with its own switch |
| **[Miau](docs/pedals/miau.md)** | Musitronics Mu-Tron III | Envelope filter: a wah that follows how hard you pluck, up or down |
| **[Careta](docs/pedals/careta.md)** | Dallas Arbiter Fuzz Face | The fuzz of the 1960s, with silicon or germanium, and with the guitar as a part of it |
| **[Torto](docs/pedals/torto.md)** | Sola Sound Tone Bender Professional MkII | The fuzz of the first Led Zeppelin records: more gain than Careta, less bass |
| **[Fábrica](docs/pedals/fabrica.md)** | ZVEX Fuzz Factory | Fuzz with five knobs that all depend on each other. It tears, gates, and squeals on its own |
| **[Abismo](docs/pedals/abismo.md)** | Boss OC-2 | One and two octaves down |
| **[Crista](docs/pedals/crista.md)** | EarthQuaker Devices Plumes | Overdrive with three kinds of clipping |
| **[Grito](docs/pedals/grito.md)** | Ibanez TS808 Tube Screamer | Overdrive with a hump in the mids, made to push an amp |
| **[Faísca](docs/pedals/faisca.md)** | Boss SD-1 Super Overdrive | Overdrive that clips both halves of the wave differently, with more gain than Grito |
| **[Fagulha](docs/pedals/fagulha.md)** | Boss OD-1 Over Drive | The first overdrive that Boss made, father of Faísca, with only two knobs |
| **[Rasga](docs/pedals/rasga.md)** | Chandler Tube Driver | Overdrive with a 12AX7 that runs on a low voltage: smooth, full, and loud if you want |
| **[Quimera](docs/pedals/quimera.md)** | Klon Centaur | Clean boost that turns into a warm overdrive while the clean sound stays underneath |
| **[Quebra-Mágoas](docs/pedals/quebra.md)** | Marshall Bluesbreaker of 1991 | Soft overdrive that stays close to the clean guitar. A second version is brighter |
| **[Chefia](docs/pedals/chefia.md)** | Marshall Guv'nor of 1988 | The sound of a Marshall in a box: red LEDs that clip hard, and three tone knobs like on the amp |
| **[Triturador](docs/pedals/triturador.md)** | Marshall Shredmaster of 1991 | High gain with a Contour knob that scoops the middle. Known from British rock of the nineties |
| **[Couteiro](docs/pedals/couteiro.md)** | Dallas Rangemaster Treble Booster | Treble boost with one germanium transistor. It loads the guitar, as the real one |
| **[Empurrão](docs/pedals/empurrao.md)** | Colorsound Power Boost, about 1970, 18 volts | Loud, open boost that turns into overdrive and fuzz, with bass and treble |
| **[Fado](docs/pedals/fado.md)** | Boss BD-2 Blues Driver | Dynamic overdrive built from FETs and transistors |
| **[Brasa](docs/pedals/brasa.md)** | Boss DS-1 | Hard, bright distortion with a hole in the mids |
| **[Demais](docs/pedals/demais.md)** | MXR Distortion+ | One op amp and two germanium diodes. More Distortion also takes away bass |
| **[Dado 250](docs/pedals/dado.md)** | DOD Overdrive Preamp 250, grey, 1979 | The circuit of Demais with silicon diodes: louder and more open, made to push an amp |
| **[Labareda](docs/pedals/labareda.md)** | Boss DS-2 | Two distortions in one: a flat, crunchy one, and one with a hump in the mids that sings |
| **[Ferrugem](docs/pedals/ferrugem.md)** | ProCo RAT (LM308) | Gritty distortion with a slow chip |
| **[Serra](docs/pedals/serra.md)** | Boss HM-2 (made in Japan) | The Swedish death metal chainsaw, with two very strong tone knobs |
| **[Bruto](docs/pedals/bruto.md)** | Friedman BE-OD | High-gain amp-style distortion |
| **[Gravidade](docs/pedals/gravidade.md)** | Boss FBM-1 Fender '59 Bassman | A whole tweed Bassman in a pedal, with both its inputs |
| **[Alicerce](docs/pedals/alicerce.md)** | Tech 21 SansAmp Bass Driver DI, the first version | A bass amp with its cabinet in one small box: deep, hollow in the mids, bright on top |
| **[Pelo](docs/pedals/pelo.md)** | Electro-Harmonix Sovtek Deluxe Big Muff Pi | Russian-style fuzz with blend, gate and parametric mids |
| **[Mofo](docs/pedals/mofo.md)** | Electro-Harmonix Big Muff Pi of 1978, with op amps | Fuzz with op amps instead of transistors: harder and denser, with a hump at 1 kHz |
| **[Dezena](docs/pedals/dezena.md)** | MXR Ten Band EQ (M108S) | Equalizer with ten bands, level before and after |
| **[Bisturi](docs/pedals/bisturi.md)** | Furman PQ-3 | Parametric equalizer with three bands, and a preamp that can push an amp |
| **[Micróbio](docs/pedals/microbio.md)** | Electro-Harmonix Micro Synthesizer | Guitar synthesizer: octaves, square wave, filter sweep and slow attack |
| **[Campainha](docs/pedals/campainha.md)** | Maestro RM-1A Ring Modulator | Ring modulator: turns notes into bells, metal and robots |
| **[Enxame](docs/pedals/enxame.md)** | EarthQuaker Devices Data Corrupter | Fuzz, locked oscillator and subharmonics |
| **[Noventa](docs/pedals/noventa.md)** | MXR Phase 90 of 1974, or the later one with feedback | The phaser with one knob: slow swirl on solos, wobble like a rotating speaker on chords |
| **[Pedrinha](docs/pedals/pedrinha.md)** | Electro-Harmonix Small Stone, issue J, of 1977 | The other classic phaser: smoother and deeper than Noventa. Color makes it hollow and vocal |
| **[Remoinho](docs/pedals/remoinho.md)** | Shin-ei Uni-Vibe of 1970, with its foot pedal | The throb of 1969: a lamp that breathes, and four photocells that turn the phase |
| **[Coro](docs/pedals/coro.md)** | Boss CE-2 Chorus from Japan | The chorus of the 1980s: one guitar sounds like two |
| **[Conjunto](docs/pedals/conjunto.md)** | Boss CE-1 Chorus Ensemble | Chorus and vibrato of the first Boss pedal, wide and warm. Plain left, effect right in stereo |
| **[Maré](docs/pedals/mare.md)** | Boss CH-1 Super Chorus of 1989 | Clear chorus with its own highs, and a second output: effect on one side, guitar on the other |
| **[Dimensão](docs/pedals/dimensao.md)** | Boss DC-2 Dimension C | Wide chorus that does not wobble. Four buttons, no knobs |
| **[Turbina](docs/pedals/turbina.md)** | MXR M152 Micro Flanger of about 1981 | Analog flanger with two knobs |
| **[Ciclone](docs/pedals/ciclone.md)** | MXR 117 Flanger | The big flanger with four knobs |
| **[Amor](docs/pedals/amor.md)** | Electro-Harmonix Electric Mistress of 1976 | Soft, watery flanger, with a switch that stops the sweep |
| **[Espiral](docs/pedals/espiral.md)** | Boss PH-3 Phase Shifter | Phaser with 4 to 12 stages, endless rise and fall, and steps |
| **[Saudade](docs/pedals/saudade.md)** | Electro-Harmonix Memory Toy | Analog echo with modulation |
| **[Órbita](docs/pedals/orbita.md)** | Roland RE-201 Space Echo | Tape echo with three heads, and a spring reverb |
| **[Vaivém](docs/pedals/vaivem.md)** | Maestro Echoplex EP-3 | Tape echo with a sliding head, and its preamp |
| **[Beira](docs/pedals/beira.md)** | Korg SDD-3000 | Digital delay as clear as the guitar, with modulation, hold and stereo |
| **[Repete](docs/pedals/repete.md)** | Boss DD-2 | Digital delay of the eighties up to 800 ms, with hold and a second output |
| **[Lembra](docs/pedals/lembra.md)** | TC Electronic Flashback Delay | Delay with ten faces, from crisp and tape to backwards and a loop, up to 7 seconds |
| **[Sósia](docs/pedals/sosia.md)** | Eventide H949 | Pitch changer: detuning, harmonies, delay, flanging, reverse |
| **[Nuvens](docs/pedals/nuvens.md)** | Mutable Instruments Clouds | Granular: turns what you play into clouds, freezes it, stretches it and smears it |
| **[Neblina](docs/pedals/neblina.md)** | Strymon blueSky V2 | Plate, room and spring reverb with shimmer |
| **[Feitio](docs/pedals/feitio.md)** | Chase Bliss MOOD MKII | Ambience and micro-looper on one shared clock |

## Amps

![All amps](docs/all_amps.webp)

| Amp | Emulates | What it does |
|---|---|---|
| **[Marechal 800-2203](docs/amps/marechal_800_2203.md)** | Marshall JCM800 2203 (1988) | 100 watt head, from crunch to hard rock |
| **[Marechal 800-2205](docs/amps/marechal_800_2205.md)** | Marshall JCM800 2205 (1988) | 50 watt head with two channels, tight and compressed, with spring reverb |
| **[Marechal 800-4140](docs/amps/marechal_800_4140.md)** | Marshall 4140 "Club and Country" (1981) | 100 watt combo with two channels, each with its own tone controls, and spring reverb. Clean, until its volume knobs go up |
| **[Marechal Jubileu](docs/amps/marechal_jubileu.md)** | Marshall 2555 "Silver Jubilee" (1987) | Silver 100 watt head whose Lead is cut by diodes and LEDs in front of the tubes. A switch makes triodes of its power tubes, for half the power |
| **[Marechal JVM410](docs/amps/marechal_jvm.md)** | Marshall JVM410H, drawings of November 2006, 100 W (2007, UK) | Four channels with three modes each: from clean through every Marshall crunch to a tight, modern lead |
| **[Marechal 1959](docs/amps/marechal_1959.md)** | Marshall 1959 Super Lead "Plexi" (reissue) | Loud rock from 1967 on: two channels to join, no master volume |
| **[Marechal 1987](docs/amps/marechal_1987.md)** | Marshall 1987 Lead Mark II, 50 W, with 6550 tubes (1970s, United States) | Half a Super Lead with big American tubes: firmer, louder and cleaner than its 50 watts suggest |
| **[Marechal 1992](docs/amps/marechal_1992.md)** | Marshall 1992 Super Bass, 100 W (1970, United Kingdom) | The 1959 with more bass in its first tubes and a slower top: big, round and clean for longer |
| **[Marechal 45](docs/amps/marechal_45.md)** | Marshall JTM45, 35 W (1960s, United Kingdom) | The first British rock amp: round, warm and springy, with KT66 tubes and a rectifier tube |
| **[Marechal 45/100](docs/amps/marechal_100.md)** | Marshall JTM45/100, 100 W (1966, United Kingdom) | Four KT66 at 560 volts: the big, round and loud ancestor of all Marshall stacks |
| **[Marechal Major](docs/amps/marechal_major.md)** | Marshall 1967 "Major" (1967 to 1974) | 200 watts from four KT88. Clean where other Marshalls already distort, and louder than all of them |
| **[Lenha Supergrupo](docs/amps/lenha_supergrupo.md)** | Laney Supergroup 100 Mk1 (1969) | Early heavy rock: dark and huge from the bass input, hot supply, no master volume |
| **[Marechal Três-em-Um](docs/amps/marechal_tres.md)** | Marshall Super Lead with the "3-in-1" modification of Jose Arredondo | Hard rock of the 1980s and 1990s: one more tube, a master volume, both channels to join |
| **[Fenda Baixista](docs/amps/fenda_baixista.md)** | Fender Bassman 5F6-A | Tweed amp of 1958 for bass, loved for guitar: clean and full, then a fat growl |
| **[Fenda Gêmea](docs/amps/fenda_gemea.md)** | Fender Twin-Amp 5F8-A, 80 W (1959, USA) | The loudest amp of the tweed years: clean and wide, then thick and biting |
| **[Fenda Tweed](docs/amps/fenda_tweed.md)** | Fender Deluxe 5E3 | Small tweed combo of 1955 with three knobs that change each other: warm, then ragged and loud |
| **[Fenda Campeã](docs/amps/fenda_campea.md)** | Fender Champ-Amp 5F1, 5 W (1957, USA) | The smallest amp, with a single knob: sweet when low, and a fat, singing bark in front of a microphone when open |
| **[Fenda Luxo](docs/amps/fenda_luxo.md)** | Fender Deluxe Reverb (AB763) | Small Blackface combo with springs and tremolo: sweet and clean low down, singing by the middle of the knob, both channels |
| **[Fenda Palco](docs/amps/fenda_palco.md)** | Fender Dual Showman (AA763, 1963 to 1967) | Blackface head for loud stages: 85 clean watts without reverb, both channels with their own Bright switch, and tremolo |
| **[Fenda Baixista 100](docs/amps/fenda_baixista100.md)** | Fender Bassman 100 (silver panel, 1970s) | Loud silverface head for bass and guitar: firm, clean for long, with a master volume, and a growl when it is wide open |
| **[Fenda Dupla](docs/amps/fenda_dupla.md)** | Fender Twin Reverb (AB763) | Loud and clean, with spring reverb and tremolo |
| **[Fenda Vibrante](docs/amps/fenda_vibrante.md)** | Fender Vibroverb (AA763) | Blues amp that breaks up softly, with spring reverb and tremolo |
| **[Fenda Rei](docs/amps/fenda_rei.md)** | Fender Vibro-King, drawing 041253 in revision F, 60 W (1997, USA) | Boutique combo of the nineties: a reverb with three knobs in front of everything, as deep as the old separate units, tremolo, and a loud clean that growls when pushed |
| **[Fenda Príncipe](docs/amps/fenda_principe.md)** | Fender Princeton Reverb (AA1164) | Small amp that distorts early, with spring reverb and tremolo |
| **[Voz 30](docs/amps/voz_30.md)** | Vox AC30/6 with Top Boost (1964) | Chime and bright crunch, two channels |
| **[Sem Igual 30](docs/amps/sem_igual_30.md)** | Matchless DC-30 | Two very different channels, master volume, half power |
| **[Supremo 6424](docs/amps/supremo_6424.md)** | Supro S6424 "Dual-Tone" (1960s) | Small combo that is meant to be turned up: it roars and compresses, with tremolo |
| **[Prateado 1484](docs/amps/prateado_1484.md)** | Silvertone 1484 "Twin Twelve" (1960s) | Department store head that gets rough and woolly early, with a dark spring reverb and tremolo |
| **[Altivo 103](docs/amps/altivo_103.md)** | Hiwatt Custom 100 DR103 | Loud, firm and clean: British rock with punch, and the base for fuzz, phaser and echo |
| **[Laranja 120](docs/amps/laranja_120.md)** | Orange OR120 Graphic Mk II | Thick, woolly crunch with a sharp edge: 1970s rock, and stoner or doom with a fuzz in front |
| **[Amparo B-15](docs/amps/amparo_b15.md)** | Ampeg B-15NC Portaflex | Round, warm bass that growls when pushed: Motown, Stax and most soul records with a miked bass amp |
| **[Amparo SVT](docs/amps/amparo_svt.md)** | Ampeg SVT | Huge, clean bass that stays firm at any level, and bites when pushed: rock on big stages since 1969 |
| **[Sol 200S](docs/amps/sol_200s.md)** | Sunn 200S (1967) | Tube preamp in front of a hifi power amp, for bass and guitar: clean, tight and loud, and a famous base for fuzz |
| **[Galego 800](docs/amps/galego_800.md)** | Gallien-Krueger 800RB (1991) | Transistor bass head: fast, clear and punchy, with a growl from Boost, fixed filters and bi-amp |
| **[Solnado 100](docs/amps/solnado_100.md)** | Soldano SLO-100 (1996) | Thick, singing high gain, and a channel for crunch and clean |
| **[Carvão Legado](docs/amps/carvao_legado.md)** | Carvin Legacy VL100 (1999) | Round, singing lead sound with a lot of sustain, and a loud clean channel with spring reverb |
| **[Ervilha 5150](docs/amps/ervilha_5150.md)** | Peavey 5150, the first one (1992) | Dense, percussive metal rhythm |
| **[Helena 5150-3](docs/amps/helena_5150_3.md)** | EVH 5150 III, 100 watts (2007) | Three complete channels, from clean to very high gain |
| **[Gasóleo VH4](docs/amps/gasoleo_vh4.md)** | Diezel VH4, 100 watts | Four complete channels. Dense, even high gain for low tunings, and a clean one |
| **[Banco 2C+](docs/amps/banco_2c.md)** | Mesa/Boogie Mark IIC+ (1984) | Fluid leads and tight metal, with a five-band equalizer |
| **[Banco III](docs/amps/banco_iii.md)** | Mesa/Boogie Mark III, last version with the green stripe, 85 W (1989, California) | Two rhythm modes and a lead mode behind one set of tone controls, and a graphic equalizer: from clean to tight, biting leads |
| **[Banco Duplo](docs/amps/banco_duplo.md)** | Mesa/Boogie Dual Rectifier, two channels (1993) | Heavy modern metal: big loose lows and biting treble on the red channel, crunch or clean on the orange one, with tube or silicon rectifiers |
| **[Banco Estrelado](docs/amps/banco_estrelado.md)** | Mesa/Boogie Lone Star, 100 watts (2004) | Big American clean, a warm drive channel, spring reverb |
| **[Banco Quádruplo](docs/amps/banco_quadruplo.md)** | Mesa/Boogie Quad Preamp with a 2:90 power amp | Four sounds in a rack, from clean to very high gain, two graphic equalizers, spring reverb |
| **[Banco V](docs/amps/banco_v.md)** | Mesa/Boogie Mark V, drawings of March 2009, 90 W (2009, California) | Three channels with three modes each and a graphic equalizer: from sparkling clean through old Boogie crunch to the singing leads of progressive metal |
| **[Banco IV](docs/amps/banco_iv.md)** | Mesa/Boogie Mark IV, drawings of August and October 1992, 85 W (1990, California) | Two rhythm modes and a lead mode with their own knobs, and a graphic equalizer: tight, thick and singing |
| **[Ida MP-1](docs/amps/ida_mp1.md)** | ADA MP-1 with a Mesa/Boogie 2:90 power amp | Rack preamp of the eighties: tight, much gain, an equalizer that reaches far |
| **[Ângulo 530](docs/amps/angulo_530.md)** | Engl E530 with a Mesa/Boogie 2:90 power amp | German high gain in a rack: dense and even, with a clean and a crunch sound of their own |
| **[Feiticeiro 002](docs/amps/feiticeiro_002.md)** | Dumble Steel String Singer #002 | Very clean and firm, with two filters and spring reverb |
| **[Frito BE-100](docs/amps/frito_be_100.md)** | Friedman BE-100 v2 (2011) | Tight hot-rodded high gain and a clean channel |
| **[Bom Silva](docs/amps/bom_silva.md)** | Bogner Shiva with EL34 | Warm clean and full lead, each with its own tone controls |
| **[Orlando JC-120](docs/amps/orlando_jc_120.md)** | Roland JC-120 (1982) | Clean without tubes, with stereo chorus, vibrato and spring reverb |
| **[Fenda 85](docs/amps/fenda_85.md)** | Fender Eighty-Five (1988) | Transistor combo with red knobs: a firm, bright clean, and a hard, buzzing overdrive with a limiter: the grunge and Britpop of the nineties |
| **[Politom Mini](docs/amps/politom_mini.md)** | Polytone Mini-Brute II | Small transistor combo with the warm, round clean of jazz guitar, a fuzzy distortion and spring reverb |
| **[Rendeiro 100](docs/amps/rendeiro_100.md)** | Randall RG100ES (1985) | Transistor head with tight, dry high gain for metal, and a hard clean |
| **[Sol Beta](docs/amps/sol_beta.md)** | Sunn Beta Lead (about 1980) | Transistor head whose thick, soft fuzz comes from logic chips, with two equal channels and spring reverb |
| **[Lesma 147](docs/amps/lesma_147.md)** | Leslie 147, with its horn and drum | The rotating speaker of organs, with its own tube amplifier. Two microphones hear a horn and a drum that turn, slowly or fast |

## Cabinets

| Cabinet | Speaker |
|---|---|
| **[4x12 Vintage 30](docs/cabs/v30_4x12.md)** | Celestion Vintage 30 |
| **[4x12 Greenback](docs/cabs/g12m_4x12.md)** | Celestion G12M |
| **[4x12 G12T-75](docs/cabs/t75_4x12.md)** | Celestion G12T-75 |
| **[4x12 G12H](docs/cabs/g12h_4x12.md)** | Celestion G12H Anniversary |
| **[2x12 Open Oxford](docs/cabs/oxford_2x12.md)** | Oxford 12T6-10 |
| **[2x12 Open JC-120](docs/cabs/jc120_2x12.md)** | The speaker of the Roland JC-120 |
| **[1x15 Open C15N](docs/cabs/c15n_1x15.md)** | Jensen C15N |
| **[1x15 C15N](docs/cabs/b15_1x15.md)** | Jensen C15N, in the size of an Ampeg B-15N |
| **[1x10 Open C10R](docs/cabs/c10r_1x10.md)** | Jensen C10R |
| **[1x8 Open P8R](docs/cabs/p8r_1x8.md)** | Jensen P8R |
| **[4x10 Open P10R](docs/cabs/p10r_4x10.md)** | Jensen P10R |
| **[3x10 Open P10R](docs/cabs/p10r_3x10.md)** | Jensen P10R |
| **[1x12 Open P12R](docs/cabs/p12r_1x12.md)** | Jensen P12R |
| **[2x12 Open P12N](docs/cabs/p12n_2x12.md)** | Jensen P12N |
| **[2x12 Open Blue](docs/cabs/blue_2x12.md)** | Celestion Blue |
| **[2x12 Open G12H](docs/cabs/g12h_2x12.md)** | Celestion G12H Anniversary |
| **[2x12 Open Greenback](docs/cabs/g12m_2x12.md)** | Celestion G12M |
| **[4x12 EVH](docs/cabs/evh_4x12.md)** | Celestion G12EVH |
| **[4x12 F70](docs/cabs/f70_4x12.md)** | Fane Ascension F70 |
| **[2x12 Vintage 30](docs/cabs/v30_2x12.md)** | Celestion Vintage 30 |
| **[1x12 Open Creamback](docs/cabs/creamback_1x12.md)** | Celestion G12M-65 Creamback |
| **[1x12 EVM12L](docs/cabs/evm12l_1x12.md)** | Electro-Voice EVM12L |
| **[4x12 EVM12L](docs/cabs/evm12l_4x12.md)** | Four Electro-Voice EVM12L, closed |
| **[2x12 Open Classic Lead](docs/cabs/lead80_2x12.md)** | Celestion Classic Lead 80 |
| **[4x12 417-8H](docs/cabs/a417_4x12.md)** | Altec Lansing 417-8H |
| **[1x15 Open 418-8H](docs/cabs/a418_1x15.md)** | Altec Lansing 418-8H |

Every cabinet has [two microphones](docs/cabs/README.md#two-microphones) that can be moved and blended. Your own impulse responses can be loaded too, and arrows go through the files of a folder, all equally loud. The arrows also go through the cabinets.

## How to use it

### Size of the window

The icon beside the cog at the bottom right changes the size of the window: small (885 x 654), medium, large (1475 x 1090) or huge (1770 x 1308). In a DAW it is at the same place, without the cog. Pedals and amps have pictures of their own for each size, so their print stays sharp. The app can also be maximised. Then it uses the largest size that fits, and lists, waveforms and the row of icons get the rest of the space, and more pedals are in view at once.

### Pedals on the board

A new project has an amp and no pedals. **Add pedal**, above the row at the bottom, opens all of them as blocks, each with a picture and a few words. Those on the board are marked. A click adds one, switched on, where it usually stands in the signal, and another click takes it away again. It stays open, so you can choose several. Type to search by name, or choose a type like fuzz or delay at the top left. Beside it you can sort by name, type or CPU load, the leanest first. The arrow keys go through the list, and Enter adds the marked one or takes it away. **Reset** goes back to what was there when it opened, and the x, Esc or one of the icons above closes it. A pedal that you switch off, with its footswitch or the power button on its icon, stays where it is with its knobs. Its light goes out and its icon gets dark. A click on an icon shows that pedal or amp. Drag the icons to change the order.

### Up to three amps

Up to three amps play at once, each with its own tab and its own cabinet. The arrows beside an amp go through all of them, leaving out those in the other tabs. **Add amp** (**Change amp** if the tab has one), on the pages of the amps and cabinets, opens all of them once for each, side by side, with the same search, types (clean, crunch, high gain, bass) and keys. A click chooses an amp in place of the one before, and a click on the chosen one, or **Remove** above it, takes it out. With several amps, each has a dial for its Pan. Adding the second turns on stereo and puts the first on the left and the second on the right; their Pan knobs change that. Taking one out turns on mono again. A third amp starts in the middle. In mono each amp drives the next one. Together they are one block in the row of pedals. One amp takes 9 to 18 % of a processor core. Without a signal most of them stop after half a minute and take almost nothing. Those with a tremolo or a chorus go on.

### Transpose

TRANSPOSE, beside the gate, tunes the guitar up or down by up to 12 semitones, chords too: half a step down, a six-string as a seven-string, a capo, or a bass line on a guitar. It comes before the pedals, and the tuner still hears the strings as they are. It adds a delay of about 5 to 25 ms, longer for low notes and chords. At 0 it does nothing and adds none. Up to 5 semitones sound most natural. Turn up the monitoring or use headphones, or you hear the strings themselves next to it.

### Presets

There are 350 [presets](docs/presets.md) in folders: clean, dirty, rhythm, heavy, lead, ambient, weird, [classic](docs/classic-presets.md) rigs of famous records, bass, and pedals only for use in front of a real amp. A click on the name of the preset opens the browser. Type to search by name, folder, style or, for factory presets, amp. The up and down keys load one after the other. A star makes a preset a favourite, and all projects share your favourites. Your own presets can be sorted into folders too: "New folder..." is at the bottom of the browser, and "Save as" asks for the folder.

![The preset browser](docs/presets.png)

### Scenes

In the live view, the buttons 1 to 4 hold four sounds of one preset, such as clean, rhythm, lead and ambient. They share pedals and amps, but each has its own knobs and switches. A new one starts as a copy of the one you come from, and "Save" in the normal view keeps all four. Echoes ring on when a scene switches them off. In a DAW, scenes are one parameter for automation. [More about scenes](docs/live.md#scenes)

### Live view and foot switches

The buttons Live and Studio, left of DOUBLER, choose the view. Live turns the window into a view for the stage: a large name of the preset, the scenes, a tuner that does not silence the guitar, and a tile to switch each pedal and amp.

![The live view](docs/live.png)

In the app, a MIDI pedal can change scenes and presets, switch pedals, turn knobs, tap the tempo, and start recordings and drums. Right-click a control, choose "Assign MIDI", and press the foot switch. [How to use foot switches](docs/live.md#foot-switches-and-expression-pedals)

### Studio and tempo

The app can also record, dry, with everything, or both, and you can play along to a song: repeat a part of it, slow it down without changing its pitch, and write guitar and song into one file. In the place of a song, a drummer plays 36 grooves, or a whole song from parts such as intro, verse and chorus. A count-in gives you time to get ready, and the trainer repeats a part and gets faster by itself. Recordings become FLAC or MP3 if you like. Tempo, TAP and a metronome are at the bottom right, and Espiral and Saudade can follow them. In a DAW they follow the song. [How to use the Studio](docs/studio.md)

### Undo and compare

Undo and redo are left of the tempo and take back what you did in the window: knobs, presets, amps and pedals. In the app, Ctrl+Z and Ctrl+Shift+Z do the same, or Cmd on a Mac. Knobs that the DAW automates are left alone. A and B, beside mono and stereo, hold two sounds to compare. B starts as a copy of A, and "Copy A to B" is in the menu "...". Page Down goes to the next preset and Page Up to the one before, in a DAW only if it hands these keys to the plugin. Undo steps and the sound you do not hear are not saved with the project.

### Limiter

A limiter protects ears and speakers: nothing gets louder than -1 dB. It is always on, adds no delay, and changes nothing below that level. If it has to work often, turn OUTPUT down. In a DAW project in which it was switched off, or that is from version 1.1 or older, parts above -1 dB sound different now.

## Development

How to build and test Barulheira, how the code is organised, and how to add a pedal, preset, amp or cabinet: [docs/dev.md](docs/dev.md).

## Trademarks

Barulheira is an independent project. It is not made, endorsed or checked by any of the companies named here, and none of the pedals and amps was measured against a real unit. Names of real products only say what something is based on.

Boss, Blues Driver, Roland and Jazz Chorus are trademarks of Roland Corporation. Plumes and Data Corrupter are trademarks of EarthQuaker Devices LLC. Sovtek, Big Muff, Memory Toy, Memory Man and Electro-Harmonix are trademarks of New Sensor Corporation. MXR, Micro Flanger and Ten Band EQ are trademarks of Dunlop Manufacturing. Korg is a trademark of Korg Inc. Strymon and blueSky are trademarks of Strymon, Chase Bliss and MOOD of Chase Bliss Audio. Origin Effects and Cali76 are trademarks of Origin Effects, UREI and 1176 of Universal Audio. Marshall and JCM800 are trademarks of Marshall Amplification, Fender, Twin Reverb, Vibroverb and Princeton Reverb of Fender Musical Instruments, Vox and AC30 of Vox Amplification, Matchless of Matchless Amplifiers, Jensen of Jensen Loudspeakers, Celestion, Vintage 30, Greenback, Creamback and Celestion Blue of Celestion. Furman, Klon and Centaur, ProCo and RAT, Friedman, BE-OD and BE-100, Dumble and Steel String Singer, Bogner and Shiva, Soldano, Peavey, EVH and 5150, Mesa/Boogie and Lone Star, and Electro-Voice are trademarks of their owners.

## Licence

[AGPL-3.0](LICENSE). Built with [JUCE](https://juce.com), used under its AGPLv3 option. MP3 files are written by [LAME](https://lame.sourceforge.io) 3.100 (LGPL), tracks are slowed down by [Signalsmith Stretch](https://github.com/Signalsmith-Audio/signalsmith-stretch) (MIT, © Geraint Luff / Signalsmith Audio Ltd.). Nuvens runs the [program of the Clouds](https://github.com/pichenettes/eurorack/tree/master/clouds) (MIT, © Emilie Gillet). The drums are the [MuldjordKit](https://drumgizmo.org/wiki/doku.php?id=kits:muldjordkit) by Lars Muldjord and the DrumGizmo team, [CC-BY 4.0](https://creativecommons.org/licenses/by/4.0/), mixed to stereo and shortened. VST and ASIO are registered trademarks of Steinberg Media Technologies GmbH. Fonts: Righteous and Barlow Condensed in the plugin, and those in `render/fonts` in its pictures, all SIL Open Font License. Only Laranja is a font that we drew, under the license of this project.
