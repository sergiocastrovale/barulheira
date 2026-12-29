# Presets

The factory presets, folder by folder. Several amps play side by side: the first left, the second right, a third in the middle.

## Write one

1. Set the sound up in the plugin and export it. The exported file has the ID and value of every control.
2. Add it to the file of its folder in [presets](../presets), in the form of its neighbours: only the controls that differ from their default. `BarulheiraTests --ranges` prints all controls with their ranges.
3. Run `scripts/preset_docs.py`, which writes this page.
4. Run the tests "Presets" and "Preset levels" with the name of the folder behind it. They check names, controls, ranges and loudness.

Names must be there only once. A name cannot change after a release, because projects remember it.

## Clean

| Preset | For | Amps | Pedals |
|---|---|---|---|
| Glass Clean | country, pop | [Fenda Dupla](amps/fenda_dupla.md) |  |
| Slow Tide | blues, surf | [Fenda Vibrante](amps/fenda_vibrante.md) |  |
| Night Sky | pop, ballad | [Banco Estrelado](amps/banco_estrelado.md) | [Saudade](pedals/saudade.md) |
| Woodcut Clean | jazz, blues | [Feiticeiro 002](amps/feiticeiro_002.md) |  |
| Black Ice | new wave, pop | [Orlando JC-120](amps/orlando_jc_120.md) |  |
| Bell And Glass | indie | [Voz 30](amps/voz_30.md) and [Fenda Dupla](amps/fenda_dupla.md) | [Fado](pedals/fado.md) |
| Jazz Club Corner | jazz | [Orlando JC-120](amps/orlando_jc_120.md) | [Aperto](pedals/aperto.md) |
| Archtop At Midnight | jazz | [Fenda Dupla](amps/fenda_dupla.md) |  |
| Smoky Trio | jazz | [Feiticeiro 002](amps/feiticeiro_002.md) |  |
| Chord Melody | jazz | [Fenda Príncipe](amps/fenda_principe.md) | [Aperto](pedals/aperto.md) |
| Bossa Terrace | bossa nova | [Fenda Vibrante](amps/fenda_vibrante.md) | [Aperto](pedals/aperto.md) |
| Funk Scratch | funk | [Fenda Dupla](amps/fenda_dupla.md) | [Aperto](pedals/aperto.md) |
| Tight Sixteenths | funk | [Orlando JC-120](amps/orlando_jc_120.md) | [Aperto](pedals/aperto.md) |
| Slow Phase Funk | funk | [Fenda Dupla](amps/fenda_dupla.md) | [Aperto](pedals/aperto.md), [Espiral](pedals/espiral.md) |
| Lagos Nights | afrobeat | [Fenda Príncipe](amps/fenda_principe.md) | [Aperto](pedals/aperto.md) |
| Highlife Sparkle | highlife | [Voz 30](amps/voz_30.md) | [Aperto](pedals/aperto.md), [Saudade](pedals/saudade.md) |
| Interlocking Tenor | afrobeat | [Orlando JC-120](amps/orlando_jc_120.md) | [Aperto](pedals/aperto.md) |
| Pop Shimmer | pop | [Fenda Dupla](amps/fenda_dupla.md) | [Aperto](pedals/aperto.md), [Saudade](pedals/saudade.md), [Neblina](pedals/neblina.md) |
| Radio Chorus | pop | [Orlando JC-120](amps/orlando_jc_120.md) | [Aperto](pedals/aperto.md), [Neblina](pedals/neblina.md) |
| Stadium Morning | worship | [Voz 30](amps/voz_30.md) | [Aperto](pedals/aperto.md), [Saudade](pedals/saudade.md), [Neblina](pedals/neblina.md) |
| Indie Jangle | indie | [Voz 30](amps/voz_30.md) | [Aperto](pedals/aperto.md) |
| Bedroom Window | indie | [Fenda Vibrante](amps/fenda_vibrante.md) | [Saudade](pedals/saudade.md) |
| Telegraph Twang | country | [Fenda Dupla](amps/fenda_dupla.md) | [Aperto](pedals/aperto.md), [Saudade](pedals/saudade.md) |
| Slapback Diner | rockabilly | [Fenda Príncipe](amps/fenda_principe.md) | [Saudade](pedals/saudade.md) |
| Surf Report | surf | [Fenda Vibrante](amps/fenda_vibrante.md) | [Neblina](pedals/neblina.md) |
| Sunday Soul | soul, gospel | [Banco Estrelado](amps/banco_estrelado.md) | [Aperto](pedals/aperto.md) |
| Fusion Glass | fusion | [Feiticeiro 002](amps/feiticeiro_002.md) | [Aperto](pedals/aperto.md), [Saudade](pedals/saudade.md), [Neblina](pedals/neblina.md) |
| Math Tapping | math rock | [Voz 30](amps/voz_30.md) and [Fenda Dupla](amps/fenda_dupla.md) | [Aperto](pedals/aperto.md) |
| Eighties Rack Clean | new wave | [Orlando JC-120](amps/orlando_jc_120.md) and [Helena 5150-3](amps/helena_5150_3.md) | [Aperto](pedals/aperto.md), [Saudade](pedals/saudade.md) |
| Island Skank | reggae | [Fenda Dupla](amps/fenda_dupla.md) | [Aperto](pedals/aperto.md), [Saudade](pedals/saudade.md) |
| Ballad Room | ballad | [Bom Silva](amps/bom_silva.md) and [Feiticeiro 002](amps/feiticeiro_002.md) | [Neblina](pedals/neblina.md) |
| Before The Storm | metal | [Helena 5150-3](amps/helena_5150_3.md) | [Aperto](pedals/aperto.md), [Turbina](pedals/turbina.md), [Saudade](pedals/saudade.md), [Neblina](pedals/neblina.md) |
| Capo On Five | indie, folk | [Voz 30](amps/voz_30.md) | Transpose +5, [Aperto](pedals/aperto.md) |
| Tiny Wing | 1967 rhythm and lead | [Fenda Dupla](amps/fenda_dupla.md) | [Careta](pedals/careta.md), [Neblina](pedals/neblina.md) |
| Private Detective | 1971 funk, move the wah | [Fenda Príncipe](amps/fenda_principe.md) | [Birra](pedals/birra.md) |
| Slow Diamonds | 1975 progressive rock | [Voz 30](amps/voz_30.md) | [Noventa](pedals/noventa.md), [Saudade](pedals/saudade.md) |
| Rainy Manchester | 1984 indie | [Fenda Dupla](amps/fenda_dupla.md) | [Crista](pedals/crista.md), [Coro](pedals/coro.md) |
| Breathe Out | 1973 progressive rock | [Fenda Dupla](amps/fenda_dupla.md) | [Remoinho](pedals/remoinho.md), [Neblina](pedals/neblina.md) |
| Quiff And Slapback | 1956 rockabilly | [Fenda Baixista](amps/fenda_baixista.md) | [Órbita](pedals/orbita.md) |
| Kitchen Session | 1957 country | [Fenda Tweed](amps/fenda_tweed.md) | [Neblina](pedals/neblina.md) |
| Porch Light | 1965 country soul | [Fenda Luxo](amps/fenda_luxo.md) |  |
| Dark Side of the Valley | 1973 progressive rock | [Altivo 103](amps/altivo_103.md) | [Remoinho](pedals/remoinho.md), [Órbita](pedals/orbita.md) |

## Dirty

| Preset | For | Amps | Pedals |
|---|---|---|---|
| Thunder Crunch | rock | [Marechal 800-2203](amps/marechal_800_2203.md) |  |
| Back Porch | blues | [Fenda Príncipe](amps/fenda_principe.md) |  |
| Church Bell | indie, rock | [Voz 30](amps/voz_30.md) |  |
| Struck Match | rock | [Sem Igual 30](amps/sem_igual_30.md) |  |
| Delta Porch | blues | [Fenda Príncipe](amps/fenda_principe.md) |  |
| Smokestack | blues | [Fenda Vibrante](amps/fenda_vibrante.md) |  |
| Texas Shuffle | blues rock | [Fenda Vibrante](amps/fenda_vibrante.md) | [Fado](pedals/fado.md) |
| Corner Bar Crunch | rock | [Marechal 800-2203](amps/marechal_800_2203.md) |  |
| Garage Weekend | garage rock | [Sem Igual 30](amps/sem_igual_30.md) |  |
| Beat Combo | sixties rock | [Voz 30](amps/voz_30.md) |  |
| Everything On Ten | garage rock | [Fenda Príncipe](amps/fenda_principe.md) |  |
| Indie Grit | indie | [Voz 30](amps/voz_30.md) | [Crista](pedals/crista.md) |
| Thrift Store Fuzz | indie, lo-fi | [Fenda Príncipe](amps/fenda_principe.md) | [Pelo](pedals/pelo.md) |
| Basement Tapes | lo-fi | [Fenda Príncipe](amps/fenda_principe.md) | [Fado](pedals/fado.md) |
| Grunge Verse | grunge | [Fenda Dupla](amps/fenda_dupla.md) | [Ferrugem](pedals/ferrugem.md), [Espiral](pedals/espiral.md) |
| Flannel Shirt | grunge | [Marechal 800-2203](amps/marechal_800_2203.md) | [Ferrugem](pedals/ferrugem.md) |
| Wet Cardboard | sludge, grunge | [Marechal 800-2205](amps/marechal_800_2205.md) | [Pelo](pedals/pelo.md) |
| Three Chords | punk | [Marechal 800-2203](amps/marechal_800_2203.md) |  |
| Skate Park | punk, pop punk | [Marechal 800-2205](amps/marechal_800_2205.md) | [Crista](pedals/crista.md) |
| Rude Boy | ska punk | [Sem Igual 30](amps/sem_igual_30.md) |  |
| Velvet Overdrive | soul, R&B | [Banco Estrelado](amps/banco_estrelado.md) | [Quimera](pedals/quimera.md) |
| Slow Burn | fusion | [Feiticeiro 002](amps/feiticeiro_002.md) | [Fado](pedals/fado.md) |
| Afro Rock Fuzz | afro rock | [Fenda Príncipe](amps/fenda_principe.md) | [Pelo](pedals/pelo.md) |
| Psychedelic Sunday | psychedelic rock | [Fenda Vibrante](amps/fenda_vibrante.md) | [Pelo](pedals/pelo.md), [Espiral](pedals/espiral.md) |
| Alternative Radio | alternative rock | [Frito BE-100](amps/frito_be_100.md) |  |
| Half Stack At Home | classic rock | [Bom Silva](amps/bom_silva.md) |  |
| Split Personality | indie rock | [Voz 30](amps/voz_30.md) and [Marechal 800-2203](amps/marechal_800_2203.md) |  |
| Desert Highway | desert rock | [Sem Igual 30](amps/sem_igual_30.md) | [Ferrugem](pedals/ferrugem.md) |
| Smells Like Rain | grunge | [Fenda Dupla](amps/fenda_dupla.md) | [Brasa](pedals/brasa.md) |
| Band of Travellers | 1970 psychedelic blues rock | [Marechal 1959](amps/marechal_1959.md) | [Careta](pedals/careta.md) |
| First Airship | 1969 hard rock | [Marechal 800-2203](amps/marechal_800_2203.md) | [Torto](pedals/torto.md) |
| Music Television | 1985 rock, wah left half open | [Marechal 800-2203](amps/marechal_800_2203.md) | [Birra](pedals/birra.md) |
| Jumper Cable | 1969 blues rock | [Marechal 1959](amps/marechal_1959.md) |  |
| Chicago After Hours | 1960 Chicago blues | [Fenda Baixista](amps/fenda_baixista.md) |  |
| Barn In A Gale | 1979 ragged folk rock | [Fenda Tweed](amps/fenda_tweed.md) |  |
| Last Bus Home | 1983 Texas blues | [Fenda Luxo](amps/fenda_luxo.md) |  |

## Rhythm

| Preset | For | Amps | Pedals |
|---|---|---|---|
| Two Storms | hard rock | [Marechal 800-2203](amps/marechal_800_2203.md) and [Marechal 800-2203](amps/marechal_800_2203.md) |  |
| March On | hard rock | [Marechal 800-2205](amps/marechal_800_2205.md) |  |
| Red Ballroom | rock | [Bom Silva](amps/bom_silva.md) |  |
| Highway Rhythm | classic rock | [Marechal 800-2203](amps/marechal_800_2203.md) and [Marechal 800-2205](amps/marechal_800_2205.md) |  |
| Arena Eighties | hard rock | [Marechal 800-2203](amps/marechal_800_2203.md) | [Crista](pedals/crista.md), [Neblina](pedals/neblina.md) |
| Hot Rod Strip | hard rock | [Helena 5150-3](amps/helena_5150_3.md) | [Espiral](pedals/espiral.md) |
| Punk Downstrokes | punk | [Marechal 800-2203](amps/marechal_800_2203.md) |  |
| Pop Punk Chorus | pop punk | [Frito BE-100](amps/frito_be_100.md) and [Marechal 800-2205](amps/marechal_800_2205.md) |  |
| Melodic Skate | melodic punk | [Helena 5150-3](amps/helena_5150_3.md) | [Crista](pedals/crista.md) |
| Funk Rock Strut | funk rock | [Marechal 800-2203](amps/marechal_800_2203.md) | [Aperto](pedals/aperto.md), [Quimera](pedals/quimera.md) |
| Indie Strum Wall | indie rock | [Voz 30](amps/voz_30.md) and [Sem Igual 30](amps/sem_igual_30.md) | [Neblina](pedals/neblina.md) |
| Post Punk Drive | post-punk | [Orlando JC-120](amps/orlando_jc_120.md) | [Fado](pedals/fado.md), [Turbina](pedals/turbina.md) |
| Seattle Stack | grunge | [Marechal 800-2203](amps/marechal_800_2203.md) and [Banco Estrelado](amps/banco_estrelado.md) | [Ferrugem](pedals/ferrugem.md) |
| Country Rock Drive | country rock | [Fenda Dupla](amps/fenda_dupla.md) | [Aperto](pedals/aperto.md), [Fado](pedals/fado.md) |
| Blues Rock Backline | blues rock | [Fenda Vibrante](amps/fenda_vibrante.md) and [Fenda Príncipe](amps/fenda_principe.md) |  |
| Fusion Comping | fusion | [Bom Silva](amps/bom_silva.md) | [Aperto](pedals/aperto.md), [Neblina](pedals/neblina.md) |
| Gospel Drive | gospel | [Banco Estrelado](amps/banco_estrelado.md) | [Aperto](pedals/aperto.md), [Quimera](pedals/quimera.md) |
| Afrobeat Engine | afrobeat | [Fenda Príncipe](amps/fenda_principe.md) | [Aperto](pedals/aperto.md), [Fado](pedals/fado.md) |
| Pop Rock Stack | pop rock | [Sem Igual 30](amps/sem_igual_30.md) and [Frito BE-100](amps/frito_be_100.md) |  |
| Thrash Downpicking | thrash metal | [Banco 2C+](amps/banco_2c.md) | [Crista](pedals/crista.md) |
| Leather Jacket | eighties metal | [Marechal 800-2203](amps/marechal_800_2203.md) | [Crista](pedals/crista.md) |
| Nineties Alternative | alternative rock | [Solnado 100](amps/solnado_100.md) |  |
| Odd Meter | progressive rock | [Banco 2C+](amps/banco_2c.md) | [Neblina](pedals/neblina.md) |
| Reggae Rock | reggae rock | [Marechal 800-2205](amps/marechal_800_2205.md) | [Aperto](pedals/aperto.md) |
| Low Rider Groove | stoner rock | [Marechal 800-2203](amps/marechal_800_2203.md) | [Ferrugem](pedals/ferrugem.md) |
| Half Step Down | hard rock | [Marechal 800-2203](amps/marechal_800_2203.md) | Transpose -1 |
| Clavinet Hands | 1973 funk | [Fenda Dupla](amps/fenda_dupla.md) | [Aperto](pedals/aperto.md), [Miau](pedals/miau.md) |
| Schoolboy Shorts | 1979 hard rock | [Marechal 1959](amps/marechal_1959.md) |  |
| Tweed On Ten | 1978 heartland rock | [Fenda Baixista](amps/fenda_baixista.md) |  |
| Three Knobs Is Plenty | 1972 roots rock | [Fenda Tweed](amps/fenda_tweed.md) |  |
| The Dry Channel | 1994 indie rock | [Fenda Luxo](amps/fenda_luxo.md) |  |
| Both Tubes Glowing | 1995 alternative rock | [Banco Duplo](amps/banco_duplo.md) |  |
| Windmill Chords | 1970 British rock | [Altivo 103](amps/altivo_103.md) |  |
| Sweet Leaf Tea | 1992 stoner rock | [Laranja 120](amps/laranja_120.md) | Transpose -4, [Pelo](pedals/pelo.md) |
| Be There Then | 1997 Britpop | [Laranja 120](amps/laranja_120.md) |  |

## Heavy

| Preset | For | Amps | Pedals |
|---|---|---|---|
| Concrete Wall | metal | [Ervilha 5150](amps/ervilha_5150.md) | [Crista](pedals/crista.md) |
| Riot Act | modern metal | [Helena 5150-3](amps/helena_5150_3.md) |  |
| Evil Eye | modern metal | [Frito BE-100](amps/frito_be_100.md) |  |
| Djent Machine | djent | [Helena 5150-3](amps/helena_5150_3.md) | [Crista](pedals/crista.md) |
| Low Tuned Geometry | djent | [Ervilha 5150](amps/ervilha_5150.md) and [Helena 5150-3](amps/helena_5150_3.md) | [Crista](pedals/crista.md) |
| Polyrhythm Engine | djent | [Banco 2C+](amps/banco_2c.md) | [Crista](pedals/crista.md) |
| Eight String Floor | djent | [Frito BE-100](amps/frito_be_100.md) | [Crista](pedals/crista.md) |
| Metalcore Breakdown | metalcore | [Ervilha 5150](amps/ervilha_5150.md) | [Crista](pedals/crista.md) |
| Metalcore Harmony | metalcore | [Frito BE-100](amps/frito_be_100.md) and [Helena 5150-3](amps/helena_5150_3.md) | [Crista](pedals/crista.md) |
| Swedish Saw | death metal | [Marechal 800-2203](amps/marechal_800_2203.md) | [Bruto](pedals/bruto.md) |
| Bay Area Thrash | thrash metal | [Banco 2C+](amps/banco_2c.md) and [Marechal 800-2203](amps/marechal_800_2203.md) | [Crista](pedals/crista.md) |
| Black Frost | black metal | [Orlando JC-120](amps/orlando_jc_120.md) | [Ferrugem](pedals/ferrugem.md), [Neblina](pedals/neblina.md) |
| Doom Procession | doom metal | [Marechal 800-2203](amps/marechal_800_2203.md) | [Pelo](pedals/pelo.md) |
| Sludge Tide | sludge metal | [Ervilha 5150](amps/ervilha_5150.md) | [Ferrugem](pedals/ferrugem.md) |
| Stoner Monolith | stoner metal | [Sem Igual 30](amps/sem_igual_30.md) and [Marechal 800-2203](amps/marechal_800_2203.md) | [Pelo](pedals/pelo.md) |
| Bounce Riff | nu metal | [Banco Estrelado](amps/banco_estrelado.md) and [Ervilha 5150](amps/ervilha_5150.md) |  |
| Industrial Press | industrial metal | [Orlando JC-120](amps/orlando_jc_120.md) | [Bruto](pedals/bruto.md) |
| Two Step | hardcore | [Ervilha 5150](amps/ervilha_5150.md) | [Ferrugem](pedals/ferrugem.md) |
| Deathcore Drop | deathcore | [Ervilha 5150](amps/ervilha_5150.md) and [Frito BE-100](amps/frito_be_100.md) | [Crista](pedals/crista.md) |
| Power Metal Gallop | power metal | [Solnado 100](amps/solnado_100.md) | [Crista](pedals/crista.md) |
| Groove Stomp | groove metal | [Helena 5150-3](amps/helena_5150_3.md) | [Crista](pedals/crista.md) |
| Melodic Death Twins | melodic death metal | [Ervilha 5150](amps/ervilha_5150.md) and [Marechal 800-2203](amps/marechal_800_2203.md) | [Crista](pedals/crista.md) |
| Precision Tools | progressive metal | [Banco 2C+](amps/banco_2c.md) and [Frito BE-100](amps/frito_be_100.md) | [Crista](pedals/crista.md) |
| Leather And Studs | heavy metal | [Marechal 800-2205](amps/marechal_800_2205.md) | [Crista](pedals/crista.md) |
| Post Metal Wall | post-metal | [Frito BE-100](amps/frito_be_100.md) and [Banco Estrelado](amps/banco_estrelado.md) | [Saudade](pedals/saudade.md), [Neblina](pedals/neblina.md) |
| Blast Chamber | grindcore | [Ervilha 5150](amps/ervilha_5150.md) | [Bruto](pedals/bruto.md) |
| Hard Rock Colossus | hard rock | [Bom Silva](amps/bom_silva.md) and [Marechal 800-2203](amps/marechal_800_2203.md) |  |
| Modern Rock Drop | modern rock | [Solnado 100](amps/solnado_100.md) and [Bom Silva](amps/bom_silva.md) | [Crista](pedals/crista.md) |
| Orchestral Metal Bed | symphonic metal | [Solnado 100](amps/solnado_100.md) and [Helena 5150-3](amps/helena_5150_3.md) | [Crista](pedals/crista.md), [Neblina](pedals/neblina.md) |
| Two Steps Lower | metalcore | [Helena 5150-3](amps/helena_5150_3.md) | Transpose -4, [Crista](pedals/crista.md) |
| Six Strings Play Seven | djent | [Ervilha 5150](amps/ervilha_5150.md) | Transpose -5, [Crista](pedals/crista.md) |
| Tightened Screws | metal | [Ervilha 5150](amps/ervilha_5150.md) | [Grito](pedals/grito.md) |
| Left Hand Saw | Swedish death metal | [Marechal 800-2203](amps/marechal_800_2203.md) | [Serra](pedals/serra.md) |
| Detuned In Denim | 1998 nu metal | [Banco Duplo](amps/banco_duplo.md) | Transpose -4 |
| Diamond Plate | 2001 modern metal | [Banco Duplo](amps/banco_duplo.md) | [Grito](pedals/grito.md) |

## Lead

| Preset | For | Amps | Pedals |
|---|---|---|---|
| Crest Into Thunder | hard rock | [Marechal 800-2203](amps/marechal_800_2203.md) | [Crista](pedals/crista.md) |
| Molten Lead | rock, metal | [Solnado 100](amps/solnado_100.md) | [Saudade](pedals/saudade.md) |
| Landmark Solo | fusion, metal | [Banco 2C+](amps/banco_2c.md) |  |
| Fire And Ice | metal, progressive rock | [Solnado 100](amps/solnado_100.md) and [Orlando JC-120](amps/orlando_jc_120.md) |  |
| Blues Crier | blues | [Fenda Vibrante](amps/fenda_vibrante.md) | [Fado](pedals/fado.md) |
| Lone Star Lead | blues rock | [Fenda Dupla](amps/fenda_dupla.md) | [Fado](pedals/fado.md) |
| Soul Bend | soul | [Banco Estrelado](amps/banco_estrelado.md) | [Quimera](pedals/quimera.md) |
| Fusion Legato | fusion | [Feiticeiro 002](amps/feiticeiro_002.md) | [Aperto](pedals/aperto.md), [Fado](pedals/fado.md), [Saudade](pedals/saudade.md) |
| Liquid Lines | fusion | [Banco 2C+](amps/banco_2c.md) | [Saudade](pedals/saudade.md), [Neblina](pedals/neblina.md) |
| Velvet Lounge Lead | smooth jazz | [Bom Silva](amps/bom_silva.md) | [Aperto](pedals/aperto.md), [Quimera](pedals/quimera.md), [Saudade](pedals/saudade.md), [Neblina](pedals/neblina.md) |
| Shred Academy | shred | [Solnado 100](amps/solnado_100.md) | [Crista](pedals/crista.md), [Saudade](pedals/saudade.md), [Neblina](pedals/neblina.md) |
| Candlelight Run | neoclassical metal | [Marechal 800-2203](amps/marechal_800_2203.md) | [Crista](pedals/crista.md), [Saudade](pedals/saudade.md), [Neblina](pedals/neblina.md) |
| Hair Metal Solo | glam metal | [Marechal 800-2205](amps/marechal_800_2205.md) | [Saudade](pedals/saudade.md), [Neblina](pedals/neblina.md) |
| Arena Solo | classic rock | [Marechal 800-2203](amps/marechal_800_2203.md) and [Solnado 100](amps/solnado_100.md) | [Saudade](pedals/saudade.md) |
| Rainy City Solo | grunge | [Marechal 800-2203](amps/marechal_800_2203.md) | [Pelo](pedals/pelo.md), [Saudade](pedals/saudade.md) |
| Garage Fuzz Solo | garage rock | [Voz 30](amps/voz_30.md) | [Pelo](pedals/pelo.md) |
| Psychedelic Flight | psychedelic rock | [Fenda Dupla](amps/fenda_dupla.md) | [Pelo](pedals/pelo.md), [Espiral](pedals/espiral.md), [Saudade](pedals/saudade.md), [Neblina](pedals/neblina.md) |
| Indie Hook | indie | [Voz 30](amps/voz_30.md) | [Crista](pedals/crista.md), [Saudade](pedals/saudade.md), [Neblina](pedals/neblina.md) |
| Eight Bar Pop Solo | pop | [Bom Silva](amps/bom_silva.md) | [Aperto](pedals/aperto.md), [Quimera](pedals/quimera.md), [Saudade](pedals/saudade.md), [Neblina](pedals/neblina.md) |
| Metalcore Lead | metalcore | [Helena 5150-3](amps/helena_5150_3.md) | [Crista](pedals/crista.md), [Saudade](pedals/saudade.md), [Neblina](pedals/neblina.md) |
| Cloud Solo | djent | [Banco 2C+](amps/banco_2c.md) | [Aperto](pedals/aperto.md), [Saudade](pedals/saudade.md), [Neblina](pedals/neblina.md) |
| Thrash Solo | thrash metal | [Ervilha 5150](amps/ervilha_5150.md) | [Crista](pedals/crista.md), [Saudade](pedals/saudade.md) |
| Chicken Lead | country | [Fenda Dupla](amps/fenda_dupla.md) | [Aperto](pedals/aperto.md), [Fado](pedals/fado.md), [Saudade](pedals/saudade.md) |
| Horn Section Solo | afrobeat | [Fenda Príncipe](amps/fenda_principe.md) | [Aperto](pedals/aperto.md), [Fado](pedals/fado.md), [Espiral](pedals/espiral.md) |
| Funk Lead | funk | [Bom Silva](amps/bom_silva.md) | [Aperto](pedals/aperto.md), [Quimera](pedals/quimera.md), [Espiral](pedals/espiral.md) |
| Prog Ballad Solo | progressive rock | [Feiticeiro 002](amps/feiticeiro_002.md) | [Aperto](pedals/aperto.md), [Pelo](pedals/pelo.md), [Saudade](pedals/saudade.md), [Neblina](pedals/neblina.md) |
| Flood Warning | texas blues | [Fenda Vibrante](amps/fenda_vibrante.md) | [Grito](pedals/grito.md) |
| Orange Sunrise | instrumental rock | [Marechal 800-2203](amps/marechal_800_2203.md) | [Brasa](pedals/brasa.md), [Saudade](pedals/saudade.md) |
| Turned Away | 1980s arena rock | [Fenda Dupla](amps/fenda_dupla.md) | [Serra](pedals/serra.md), [Saudade](pedals/saudade.md), [Neblina](pedals/neblina.md) |
| Eruptive Youth | 1978 hard rock | [Marechal 800-2203](amps/marechal_800_2203.md) | [Noventa](pedals/noventa.md), [Neblina](pedals/neblina.md) |
| Comfortable Distance | 1980 progressive rock | [Fenda Dupla](amps/fenda_dupla.md) | [Pelo](pedals/pelo.md), [Coro](pedals/coro.md), [Saudade](pedals/saudade.md), [Neblina](pedals/neblina.md) |
| Automatic Rifle | 1970 psychedelic blues rock | [Marechal 800-2203](amps/marechal_800_2203.md) | [Careta](pedals/careta.md), [Remoinho](pedals/remoinho.md) |
| Prophet In Seven | 1977 jam band | [Fenda Dupla](amps/fenda_dupla.md) | [Miau](pedals/miau.md), [Neblina](pedals/neblina.md) |
| Doorbell Solo | 1970 heavy metal | [Marechal 800-2203](amps/marechal_800_2203.md) | [Careta](pedals/careta.md), [Campainha](pedals/campainha.md) |
| Brown Stripes | 1978 hard rock | [Marechal 1959](amps/marechal_1959.md) | [Noventa](pedals/noventa.md), [Órbita](pedals/orbita.md) |
| Pigs Over London | 1977 progressive rock | [Altivo 103](amps/altivo_103.md) | [Pelo](pedals/pelo.md), [Turbina](pedals/turbina.md), [Saudade](pedals/saudade.md) |
| Green Mandarin | 1970 British blues | [Laranja 120](amps/laranja_120.md) | [Saudade](pedals/saudade.md) |

## Ambient

| Preset | For | Amps | Pedals |
|---|---|---|---|
| Cathedral Swell | ambient, worship | [Fenda Dupla](amps/fenda_dupla.md) | [Aperto](pedals/aperto.md), [Saudade](pedals/saudade.md), [Neblina](pedals/neblina.md) |
| Shoegaze Wall | shoegaze | [Voz 30](amps/voz_30.md) and [Orlando JC-120](amps/orlando_jc_120.md) | [Pelo](pedals/pelo.md), [Saudade](pedals/saudade.md), [Neblina](pedals/neblina.md) |
| Dream Pop Haze | dream pop | [Orlando JC-120](amps/orlando_jc_120.md) | [Aperto](pedals/aperto.md), [Saudade](pedals/saudade.md), [Neblina](pedals/neblina.md) |
| Post Rock Dawn | post-rock | [Fenda Príncipe](amps/fenda_principe.md) | [Aperto](pedals/aperto.md), [Saudade](pedals/saudade.md), [Neblina](pedals/neblina.md) |
| Post Rock Crescendo | post-rock | [Sem Igual 30](amps/sem_igual_30.md) and [Voz 30](amps/voz_30.md) | [Crista](pedals/crista.md), [Saudade](pedals/saudade.md), [Neblina](pedals/neblina.md) |
| Slow Motion Loop | ambient | [Fenda Dupla](amps/fenda_dupla.md) | [Aperto](pedals/aperto.md), [Feitio](pedals/feitio.md), [Neblina](pedals/neblina.md) |
| Frozen Lake | ambient | [Orlando JC-120](amps/orlando_jc_120.md) | [Aperto](pedals/aperto.md), [Feitio](pedals/feitio.md), [Neblina](pedals/neblina.md) |
| Shimmer Choir | ambient, worship | [Voz 30](amps/voz_30.md) | [Aperto](pedals/aperto.md), [Saudade](pedals/saudade.md), [Neblina](pedals/neblina.md) |
| Tape Memories | lo-fi, ambient | [Fenda Príncipe](amps/fenda_principe.md) | [Fado](pedals/fado.md), [Saudade](pedals/saudade.md), [Neblina](pedals/neblina.md) |
| Northern Lights | ambient | [Feiticeiro 002](amps/feiticeiro_002.md) | [Aperto](pedals/aperto.md), [Espiral](pedals/espiral.md), [Saudade](pedals/saudade.md), [Neblina](pedals/neblina.md) |
| Blue Hour Jazz | ambient jazz | [Feiticeiro 002](amps/feiticeiro_002.md) | [Aperto](pedals/aperto.md), [Saudade](pedals/saudade.md), [Neblina](pedals/neblina.md) |
| Film Score Pad | cinematic | [Fenda Dupla](amps/fenda_dupla.md) | [Aperto](pedals/aperto.md), [Saudade](pedals/saudade.md), [Feitio](pedals/feitio.md), [Neblina](pedals/neblina.md) |
| Vapour Trail Chords | shoegaze | [Fenda Vibrante](amps/fenda_vibrante.md) | [Fado](pedals/fado.md), [Turbina](pedals/turbina.md), [Neblina](pedals/neblina.md) |
| Sunken Cathedral | ambient | [Orlando JC-120](amps/orlando_jc_120.md) | [Aperto](pedals/aperto.md), [Espiral](pedals/espiral.md), [Neblina](pedals/neblina.md) |
| Baritone Dusk | cinematic, ambient | [Fenda Vibrante](amps/fenda_vibrante.md) | Transpose -5, [Aperto](pedals/aperto.md), [Saudade](pedals/saudade.md), [Neblina](pedals/neblina.md) |
| Bow On Strings | 1969 psychedelic rock | [Voz 30](amps/voz_30.md) | [Torto](pedals/torto.md), [Saudade](pedals/saudade.md), [Neblina](pedals/neblina.md) |
| Homesick Astronaut | 1997 alternative rock | [Voz 30](amps/voz_30.md) | [Aperto](pedals/aperto.md), [Órbita](pedals/orbita.md) |
| Fretless Violin | 1980 art rock | [Fenda Dupla](amps/fenda_dupla.md) | [Aperto](pedals/aperto.md), [Micróbio](pedals/microbio.md), [Saudade](pedals/saudade.md), [Neblina](pedals/neblina.md) |
| Temple Bells | 1972 jazz fusion | [Fenda Dupla](amps/fenda_dupla.md) | [Aperto](pedals/aperto.md), [Campainha](pedals/campainha.md), [Saudade](pedals/saudade.md), [Neblina](pedals/neblina.md) |
| Fog Machine | 2015 modular ambient | [Fenda Dupla](amps/fenda_dupla.md) | [Aperto](pedals/aperto.md), [Nuvens](pedals/nuvens.md) |
| Stained Glass Organ | 2016 soundtrack | [Voz 30](amps/voz_30.md) | [Nuvens](pedals/nuvens.md) |

## Weird

| Preset | For | Amps | Pedals |
|---|---|---|---|
| Broken Radio | lo-fi | [Fenda Príncipe](amps/fenda_principe.md) | [Bruto](pedals/bruto.md), [Feitio](pedals/feitio.md) |
| Robot Bass Line | synthwave | [Fenda Dupla](amps/fenda_dupla.md) | [Aperto](pedals/aperto.md), [Enxame](pedals/enxame.md), [Saudade](pedals/saudade.md) |
| Eight Bit Arcade | chiptune | [Orlando JC-120](amps/orlando_jc_120.md) | [Aperto](pedals/aperto.md), [Enxame](pedals/enxame.md), [Feitio](pedals/feitio.md) |
| Haunted Carousel | horror score | [Orlando JC-120](amps/orlando_jc_120.md) | [Aperto](pedals/aperto.md), [Saudade](pedals/saudade.md), [Neblina](pedals/neblina.md) |
| Insect Swarm | experimental | [Voz 30](amps/voz_30.md) | [Aperto](pedals/aperto.md), [Enxame](pedals/enxame.md), [Turbina](pedals/turbina.md), [Neblina](pedals/neblina.md) |
| Ring The Alarm | noise rock | [Marechal 800-2203](amps/marechal_800_2203.md) | [Ferrugem](pedals/ferrugem.md), [Saudade](pedals/saudade.md), [Neblina](pedals/neblina.md) |
| Backwards Street | psychedelic | [Fenda Vibrante](amps/fenda_vibrante.md) | [Aperto](pedals/aperto.md), [Feitio](pedals/feitio.md), [Neblina](pedals/neblina.md) |
| Seasick Surf | surf | [Orlando JC-120](amps/orlando_jc_120.md) | [Neblina](pedals/neblina.md) |
| Octave Monster | experimental metal | [Ervilha 5150](amps/ervilha_5150.md) | [Abismo](pedals/abismo.md), [Pelo](pedals/pelo.md) |
| Alien Funk | funk | [Fenda Dupla](amps/fenda_dupla.md) | [Aperto](pedals/aperto.md), [Espiral](pedals/espiral.md), [Turbina](pedals/turbina.md) |
| Glitch Garden | electronica | [Fenda Dupla](amps/fenda_dupla.md) | [Aperto](pedals/aperto.md), [Feitio](pedals/feitio.md), [Saudade](pedals/saudade.md), [Neblina](pedals/neblina.md) |
| Falling Forever | psychedelic | [Fenda Vibrante](amps/fenda_vibrante.md) | [Fado](pedals/fado.md), [Espiral](pedals/espiral.md), [Turbina](pedals/turbina.md), [Neblina](pedals/neblina.md) |
| Toy Organ | lo-fi pop | [Fenda Príncipe](amps/fenda_principe.md) | [Aperto](pedals/aperto.md), [Abismo](pedals/abismo.md), [Neblina](pedals/neblina.md) |
| Time Machine | experimental | [Sem Igual 30](amps/sem_igual_30.md) | [Crista](pedals/crista.md), [Feitio](pedals/feitio.md), [Saudade](pedals/saudade.md), [Neblina](pedals/neblina.md) |
| Toy Mandolin | folk, experimental | [Fenda Dupla](amps/fenda_dupla.md) | Transpose +12, [Aperto](pedals/aperto.md), [Saudade](pedals/saudade.md) |
| Kingston Basement | 1975 dub reggae | [Fenda Dupla](amps/fenda_dupla.md) | [Órbita](pedals/orbita.md) |
| Rubber Robot | 1979 synth funk | [Fenda Dupla](amps/fenda_dupla.md) | [Micróbio](pedals/microbio.md) |
| Pepper Pot Robot | 1963 space television | [Fenda Dupla](amps/fenda_dupla.md) | [Campainha](pedals/campainha.md) |
| Broken Music Box | 2002 glitch electronica | [Fenda Príncipe](amps/fenda_principe.md) | [Aperto](pedals/aperto.md), [Nuvens](pedals/nuvens.md) |

## Classic

Full rigs of famous records, with invented names. What was on the record, and what we changed: [classic presets](classic-presets.md).

| Preset | For | Amps | Pedals |
|---|---|---|---|
| Drag Me Down | Jon Petruchio, Pictures and Phrases, 1992 | [Banco Quádruplo](amps/banco_quadruplo.md) and [Orlando JC-120](amps/orlando_jc_120.md) | [Beira](pedals/beira.md), [Neblina](pedals/neblina.md) |
| The Looking Glass | Jon Petruchio, Roused, 1994 | [Banco 2C+](amps/banco_2c.md) and [Banco Duplo](amps/banco_duplo.md) | [Beira](pedals/beira.md), [Neblina](pedals/neblina.md) |
| First Chapter | Devon Townsgate, Telepath, 2019 | [Banco Duplo](amps/banco_duplo.md) | [Grito](pedals/grito.md), [Saudade](pedals/saudade.md), [Neblina](pedals/neblina.md) |
| Scarlet | Rupert Fripley, Scarlet, 1974 | [Altivo 103](amps/altivo_103.md) | [Birra](pedals/birra.md), [Torto](pedals/torto.md), [Órbita](pedals/orbita.md) |
| The Curtain Drops | Mikkel Oakfield, Darkwater Gardens, 2001 | [Ângulo 530](amps/angulo_530.md) |  |
| For the Sake of Heaven | Stevie Vale, Ardor and Combat, 1990 | [Ida MP-1](amps/ida_mp1.md) | [Brasa](pedals/brasa.md), [Sósia](pedals/sosia.md), [Beira](pedals/beira.md), [Neblina](pedals/neblina.md) |
| Skating With the Martian | Joey Satrino, Skating With the Martian, 1987 | [Marechal 1959](amps/marechal_1959.md) | [Birra](pedals/birra.md), [Rasga](pedals/rasga.md), [Sósia](pedals/sosia.md) |
| Bluffs of Calais | Erik Jonson, Oh Via Sonicom, 1990 | [Marechal 1959](amps/marechal_1959.md) | [Rasga](pedals/rasga.md), [Vaivém](pedals/vaivem.md), [Neblina](pedals/neblina.md) |
| Sprint With the Demon | Al di Miele, Graceful Wanderer, 1977 | [Marechal 1987](amps/marechal_1987.md) | [Órbita](pedals/orbita.md) |
| Lord of Marionettes | Jamie Heathfield, Lord of Marionettes, 1986 | [Banco 2C+](amps/banco_2c.md) | [Bisturi](pedals/bisturi.md) |
| Grim But Real | Jamie Heathfield, The Dark Record, 1991 | [Banco 2C+](amps/banco_2c.md) and [Ida MP-1](amps/ida_mp1.md) | [Bisturi](pedals/bisturi.md) |
| Not My Mutt | Jamie Heathfield, Cargo, 1996 | [Marechal Três-em-Um](amps/marechal_tres.md) |  |
| Lord of Marionettes Solo | Kurt Hamnett, Lord of Marionettes, 1986 | [Banco 2C+](amps/banco_2c.md) | [Birra](pedals/birra.md), [Grito](pedals/grito.md), [Bisturi](pedals/bisturi.md), [Neblina](pedals/neblina.md) |
| Cyclone of Ghosts | Morty Freeman, Corrode in Peace, 1990 | [Marechal 800-2203](amps/marechal_800_2203.md) |  |
| Done With Weeping | Zeke Wilder, Done With Weeping, 1991 | [Marechal 800-2203](amps/marechal_800_2203.md) and [Marechal 800-2203](amps/marechal_800_2203.md) | [Faísca](pedals/faisca.md), [Maré](pedals/mare.md) |
| Lunatic Express | Randall Roads, Snowstorm of Oz, 1980 | [Marechal 1959](amps/marechal_1959.md) | [Demais](pedals/demais.md), [Dezena](pedals/dezena.md) |
| Sensible Stare | Frode Thorndal, Zilch, 2002 | [Banco Duplo](amps/banco_duplo.md) |  |
| Frenzy | Max Bellamo, Exoneration, 2003 | [Gasóleo VH4](amps/gasoleo_vh4.md) |  |
| Not Speaking of Romance | Eddy van Dalen, Van Dalen, 1978 | [Marechal 1959](amps/marechal_1959.md) | [Noventa](pedals/noventa.md), [Ciclone](pedals/ciclone.md), [Vaivém](pedals/vaivem.md), [Neblina](pedals/neblina.md) |
| Out Along the Lighthouse | Jimmy Hendry, Electric Fairyland, 1968 | [Marechal 1959](amps/marechal_1959.md) | [Birra](pedals/birra.md), [Careta](pedals/careta.md), [Aperto](pedals/aperto.md), [Neblina](pedals/neblina.md) |
| Dark Hound | Jamie Paige, Tin Airship IV, 1971 |  | [Aperto](pedals/aperto.md) |
| Greetings From the Swamp | Slice, Hunger for Demolition, 1987 | [Marechal Três-em-Um](amps/marechal_tres.md) | [Beira](pedals/beira.md) |
| Heavens Chimes | Agnus Old, Return in Grey, 1980 | [Marechal 800-2203](amps/marechal_800_2203.md) |  |
| Where the Roads Lose Their Name | The Ledge, The Jericho Tree, 1987 | [Voz 30](amps/voz_30.md) | [Aperto](pedals/aperto.md), [Beira](pedals/beira.md) |
| Proud and Merry | Stewie Ray Vance, Dallas Downpour, 1983 | [Fenda Vibrante](amps/fenda_vibrante.md) | [Grito](pedals/grito.md) |
| Scent of Teen Soul | Curt Cobalt, Whatever, 1991 | [Banco Quádruplo](amps/banco_quadruplo.md) | [Brasa](pedals/brasa.md), [Conjunto](pedals/conjunto.md) |
| Seraph Rock | Willy Corrigan, Burmese Dream, 1993 | [Marechal 800-2203](amps/marechal_800_2203.md) | [Demais](pedals/demais.md), [Mofo](pedals/mofo.md) |
| Steel Fellow | Tonio Yommi, Suspicious, 1970 | [Lenha Supergrupo](amps/lenha_supergrupo.md) | [Couteiro](pedals/couteiro.md) |
| Crimson Roadster | Alec Livesong, Shifting Images, 1981 | [Marechal 800-4140](amps/marechal_800_4140.md) and [Altivo 103](amps/altivo_103.md) | [Demais](pedals/demais.md), [Conjunto](pedals/conjunto.md) |
| Dana Nevada | Juan Frisante, Arena Arcadia, 2006 | [Marechal Major](amps/marechal_major.md) and [Marechal Jubileu](amps/marechal_jubileu.md) | [Birra](pedals/birra.md), [Conjunto](pedals/conjunto.md), [Labareda](pedals/labareda.md) |
| Glow On Strange Gem | Dexter Gilmoor, Hope You Were Near, 1975 | [Altivo 103](amps/altivo_103.md) and [Lesma 147](amps/lesma_147.md) | [Empurrão](pedals/empurrao.md), [Noventa](pedals/noventa.md) |
| Arctic Mantra | Stefan Howard, Near the Brink, 1972 | [Fenda Palco](amps/fenda_palco.md) and [Fenda Palco](amps/fenda_palco.md) |  |
| Rift | Abel Johns, Literalis, 2001 | [Marechal 1959](amps/marechal_1959.md) and [Gasóleo VH4](amps/gasoleo_vh4.md) and [Sol Beta](amps/sol_beta.md) | [Birra](pedals/birra.md), [Dezena](pedals/dezena.md), [Turbina](pedals/turbina.md), [Beira](pedals/beira.md) |
| Darn Sure Blue | Bobby Gale, Darn Sure I Feel Blue, 1991 | [Fenda Baixista](amps/fenda_baixista.md) |  |
| Hoodoo Kid | Stewie Ray Vance, Hold Back the Rain, 1984 | [Feiticeiro 002](amps/feiticeiro_002.md) and [Fenda Vibrante](amps/fenda_vibrante.md) | [Grito](pedals/grito.md) |
| Mustang Swing | Stewie Ray Vance, Hold Back the Rain, 1984 | [Orlando JC-120](amps/orlando_jc_120.md) |  |
| La Granja | Billy Ribbons, Dos Compadres, 1973 | [Marechal 1959](amps/marechal_1959.md) |  |
| Plush | Billy Ribbons, Flamenco!, 1975 | [Marechal 1959](amps/marechal_1959.md) |  |
| Dime Store Shades | Billy Ribbons, Desafio, 1979 | [Marechal Major](amps/marechal_major.md) | [Campainha](pedals/campainha.md), [Lembra](pedals/lembra.md) |
| Coin Laundry | Corey Gallaway, Corey Gallaway, 1971 | [Voz 30](amps/voz_30.md) | [Couteiro](pedals/couteiro.md) |
| Bridge of Yawns | Robert Tower, Bridge of Yawns, 1974 | [Marechal 1959](amps/marechal_1959.md) | [Impulso](pedals/impulso.md), [Remoinho](pedals/remoinho.md), [Vaivém](pedals/vaivem.md), [Aperto](pedals/aperto.md) |
| Waltz in a House on Fire | Johnny Meier, Perpetuum, 2006 | [Fenda Luxo](amps/fenda_luxo.md) and [Feiticeiro 002](amps/feiticeiro_002.md) and [Marechal 45](amps/marechal_45.md) |  |
| Levity | Johnny Meier, Perpetuum, 2006 | [Feiticeiro 002](amps/feiticeiro_002.md) and [Fenda Luxo](amps/fenda_luxo.md) |  |
| Someone Else Like You | Johnny Meier, Perpetuum, 2006 | [Feiticeiro 002](amps/feiticeiro_002.md) and [Fenda Luxo](amps/fenda_luxo.md) |  |
| Final Tram Home | Johnny Meier, Tear Pop, 2021 | [Feiticeiro 002](amps/feiticeiro_002.md) and [Orlando JC-120](amps/orlando_jc_120.md) and [Fenda Luxo](amps/fenda_luxo.md) | [Conjunto](pedals/conjunto.md) |
| Your Own Doing | Johnny Redwood, The Curves, 1995 | [Fenda Dupla](amps/fenda_dupla.md) | [Sósia](pedals/sosia.md), [Quebra-Mágoas](pedals/quebra.md) |
| Underground Lonely Martian | Johnny Redwood, Fine Laptop, 1997 | [Voz 30](amps/voz_30.md) | [Órbita](pedals/orbita.md), [Neblina](pedals/neblina.md) |
| Pane of Glass | Mikkel Oakfield, Perdition, 2003 | [Fenda Dupla](amps/fenda_dupla.md) |  |
| The Demon's Grove | Mikkel Oakfield, Legacy, 2011 | [Marechal 800-2203](amps/marechal_800_2203.md) and [Fenda Luxo](amps/fenda_luxo.md) | [Fado](pedals/fado.md) |
| Brink of Forever | Frederik Oakson, Faint Sacrament, 2014 | [Marechal 1959](amps/marechal_1959.md) |  |
| Hand on Heart | Frederik Oakson, In Fundo Mel, 2019 | [Frito BE-100](amps/frito_be_100.md) and [Marechal 1959](amps/marechal_1959.md) |  |
| First Clause | Frederik Oakson, The Final Codicil, 2024 | [Frito BE-100](amps/frito_be_100.md) and [Marechal 1959](amps/marechal_1959.md) | [Fagulha](pedals/fagulha.md) |
| Edinburgh Hug | Jon Petruchio, Frozen Motion, 2005 | [Banco 2C+](amps/banco_2c.md) |  |
| Beneath the Shroud | Jon Petruchio, Dream Cinema, 2013 | [Banco 2C+](amps/banco_2c.md) |  |
| Hour of Treason | Jon Petruchio, The Astounding, 2016 | [Banco 2C+](amps/banco_2c.md) |  |
| Unleashed Cherub | Jon Petruchio, Speed over Distance, 2019 | [Banco 2C+](amps/banco_2c.md) |  |
| Night Panic | Jon Petruchio, Hypersomnia, 2025 | [Banco 2C+](amps/banco_2c.md) and [Banco 2C+](amps/banco_2c.md) and [Orlando JC-120](amps/orlando_jc_120.md) |  |
| Prophecies | Brett Hines, Break the Heavens, 2009 | [Marechal 800-2203](amps/marechal_800_2203.md) and [Marechal 1959](amps/marechal_1959.md) and [Fenda Dupla](amps/fenda_dupla.md) |  |
| Twist of the Knot | Bill Kellerman, The Trapper, 2011 | [Marechal 800-2205](amps/marechal_800_2205.md) |  |
| Marooned | Joel Duplanier, Lava, 2016 | [Helena 5150-3](amps/helena_5150_3.md) | [Sósia](pedals/sosia.md) |
| The Bottomless Eye | Morten Hagstad, Unalterable, 2022 | [Helena 5150-3](amps/helena_5150_3.md) and [Orlando JC-120](amps/orlando_jc_120.md) | [Grito](pedals/grito.md) |
| Gaze of an Outsider | Chris DeCarmo, Project: Thoughtcrime, 1988 | [Marechal 800-2203](amps/marechal_800_2203.md) | [Maré](pedals/mare.md), [Lembra](pedals/lembra.md) |
| Fluorescein | Stellan Wilton, The Crow That Would Not Croak, 2013 | [Voz 30](amps/voz_30.md) and [Marechal 1959](amps/marechal_1959.md) | [Lembra](pedals/lembra.md) |
| Purgatorio | Michel Juliet, The Voyage, 2002 | [Banco Duplo](amps/banco_duplo.md) |  |
| Jumbo | Abel Johns, 10,001 Nights, 2006 | [Marechal 1992](amps/marechal_1992.md) and [Gasóleo VH4](amps/gasoleo_vh4.md) and [Banco Duplo](amps/banco_duplo.md) |  |
| Numa | Abel Johns, Fear Outnumbered, 2019 | [Marechal 1992](amps/marechal_1992.md) and [Gasóleo VH4](amps/gasoleo_vh4.md) and [Lesma 147](amps/lesma_147.md) | [Impulso](pedals/impulso.md) |
| Glimmer of Your Love | Derek Clapham, Churchill Cogs, 1967 | [Marechal 45/100](amps/marechal_100.md) |  |
| Hideout | Derek Clapham, Blues Shakers, 1966 | [Marechal 45](amps/marechal_45.md) |  |
| Crib Rock | Corey Gallaway, Tattooed, 1973 | [Fenda Gêmea](amps/fenda_gemea.md) | [Couteiro](pedals/couteiro.md) |
| Blues of Exasperation | Joe Bonanza, Blues of Exasperation, 2016 | [Fenda Gêmea](amps/fenda_gemea.md) |  |
| Lyla | Derek Clapham, Dirk and the Dominoes, 1970 | [Fenda Campeã](amps/fenda_campea.md) |  |
| When the Ferry Pulls In | Barry Lark Jr., Red and Blu, 2012 | [Fenda Rei](amps/fenda_rei.md) | [Careta](pedals/careta.md), [Quebra-Mágoas](pedals/quebra.md), [Birra](pedals/birra.md) |
| Next in Line | Mikkel Oakfield, Divide, 2008 | [Marechal JVM410](amps/marechal_jvm.md) |  |
| Always Got These Blues | Barry Moor, Always Got These Blues, 1990 | [Marechal 45](amps/marechal_45.md) | [Chefia](pedals/chefia.md), [Dimensão](pedals/dimensao.md) |
| Seat Belt | Johnny Redwood, Fine Laptop, 1997 | [Voz 30](amps/voz_30.md) and [Fenda Dupla](amps/fenda_dupla.md) | [Triturador](pedals/triturador.md) |
| Steel Ribcage | Johnny Redwood, The Curves, 1995 | [Fenda 85](amps/fenda_85.md) | [Sósia](pedals/sosia.md), [Triturador](pedals/triturador.md) |
| Weirdo | Johnny Redwood, Paolo Syrup, 1993 | [Fenda 85](amps/fenda_85.md) | [Triturador](pedals/triturador.md) |
| Worried Robot | Johnny Redwood, Fine Laptop, 1997 | [Voz 30](amps/voz_30.md) | [Pedrinha](pedals/pedrinha.md), [Triturador](pedals/triturador.md), [Miau](pedals/miau.md) |
| On the Wings of Cherubs | Jon Petruchio, A Theatrical Twist of Fate, 2011 | [Banco V](amps/banco_v.md) |  |
| The Rival Within | Jon Petruchio, Dream Cinema, 2013 | [Banco V](amps/banco_v.md) |  |
| Such as I Am | Jon Petruchio, Chain of Ideas, 2003 | [Banco Duplo](amps/banco_duplo.md) |  |
| Endless Movement | Jon Petruchio, Methodical Mayhem, 2007 | [Banco IV](amps/banco_iv.md) |  |

## Bass

For bass guitar.

| Preset | For | Amps | Pedals |
|---|---|---|---|
| Motown Thumb | 1965 soul bass, flat strings | [Amparo B-15](amps/amparo_b15.md) | [Aperto](pedals/aperto.md) |
| Slap Shine | funk, slap bass | [Feiticeiro 002](amps/feiticeiro_002.md) | [Aperto](pedals/aperto.md) |
| Pick And Growl | rock bass | [Marechal 800-2205](amps/marechal_800_2205.md) | [Aperto](pedals/aperto.md), [Fado](pedals/fado.md) |
| Fuzz Bass Blend | indie, stoner bass | [Fenda Dupla](amps/fenda_dupla.md) | [Aperto](pedals/aperto.md), [Pelo](pedals/pelo.md) |
| Sub Synth | electronic bass | [Feiticeiro 002](amps/feiticeiro_002.md) | [Aperto](pedals/aperto.md), [Enxame](pedals/enxame.md) |
| Dub Foundation | reggae, dub bass | [Fenda Vibrante](amps/fenda_vibrante.md) | [Aperto](pedals/aperto.md) |
| Clank And Roll | metal bass | [Ervilha 5150](amps/ervilha_5150.md) and [Feiticeiro 002](amps/feiticeiro_002.md) | [Aperto](pedals/aperto.md), [Bruto](pedals/bruto.md) |
| Shrine Groove | afrobeat bass | [Fenda Príncipe](amps/fenda_principe.md) | [Aperto](pedals/aperto.md) |
| Guitar Plays Bass | bass on a guitar | [Fenda Dupla](amps/fenda_dupla.md) | Transpose -12, [Aperto](pedals/aperto.md) |
| Straight To The Desk | modern rock bass |  | [Aperto](pedals/aperto.md), [Alicerce](pedals/alicerce.md) |
| Grudge On Four Strings | 1990s alternative metal bass, picked |  | [Alicerce](pedals/alicerce.md) |
| Twelve Foot Pedals | 1977 progressive rock | [Feiticeiro 002](amps/feiticeiro_002.md) | [Micróbio](pedals/microbio.md) |
| Star Shaped Bass | 1976 space funk | [Feiticeiro 002](amps/feiticeiro_002.md) | [Miau](pedals/miau.md) |
| Fat Tweed Bass | 1959 rhythm and blues | [Fenda Baixista](amps/fenda_baixista.md) |  |
| Dock Of The Bass | 1967 Memphis soul bass | [Amparo B-15](amps/amparo_b15.md) |  |
| Flip Top Growl | 1969 rock bass, amp turned up | [Amparo B-15](amps/amparo_b15.md) |  |
| Stadium Low End | 1972 stadium rock bass with a pick | [Amparo SVT](amps/amparo_svt.md) |  |
| Three Hundred Watts | Heavy rock bass, amp turned far up | [Amparo SVT](amps/amparo_svt.md) |  |
| Scooped Giant | Slap and funk bass, Ultra Lo and Ultra Hi | [Amparo SVT](amps/amparo_svt.md) | [Aperto](pedals/aperto.md) |

## Pedals Only

Without amps, for use in front of a real amp or another amp plugin.

| Preset | For | Amps | Pedals |
|---|---|---|---|
| Clean Squeeze | any |  | [Aperto](pedals/aperto.md) |
| Wide Clean | pop |  | [Aperto](pedals/aperto.md) |
| Solo Lift | any |  | [Aperto](pedals/aperto.md) |
| Russian Wall | grunge, stoner rock |  | [Pelo](pedals/pelo.md) |
| Open Wicker | indie, garage rock |  | [Aperto](pedals/aperto.md), [Pelo](pedals/pelo.md) |
| Bass Grit | rock bass |  | [Aperto](pedals/aperto.md), [Pelo](pedals/pelo.md) |
| Golden Touch | blues, rock |  | [Aperto](pedals/aperto.md), [Quimera](pedals/quimera.md) |
| Gold Pushes Fado | blues rock |  | [Quimera](pedals/quimera.md), [Fado](pedals/fado.md) |
| Rusty Nail | punk, rock |  | [Aperto](pedals/aperto.md), [Ferrugem](pedals/ferrugem.md) |
| Two Below | experimental |  | [Aperto](pedals/aperto.md), [Abismo](pedals/abismo.md) |
| Deep Rust | sludge metal |  | [Abismo](pedals/abismo.md), [Ferrugem](pedals/ferrugem.md) |
| Swarm | experimental |  | [Aperto](pedals/aperto.md), [Enxame](pedals/enxame.md), [Saudade](pedals/saudade.md) |
| Laser Descent | experimental |  | [Enxame](pedals/enxame.md) |
| Edge of Fado | blues |  | [Aperto](pedals/aperto.md), [Fado](pedals/fado.md) |
| Open Crest | rock |  | [Crista](pedals/crista.md) |
| Brute Riff | metal |  | [Bruto](pedals/bruto.md) |
| Stacked Lead | hard rock |  | [Crista](pedals/crista.md), [Bruto](pedals/bruto.md), [Aperto](pedals/aperto.md) |
| Slow Turbine | psychedelic rock |  | [Aperto](pedals/aperto.md), [Turbina](pedals/turbina.md) |
| Vintage Swirl | psychedelic, soul |  | [Aperto](pedals/aperto.md), [Espiral](pedals/espiral.md) |
| Barber Pole | psychedelic rock |  | [Crista](pedals/crista.md), [Espiral](pedals/espiral.md) |
| Old Echo | indie, dub |  | [Aperto](pedals/aperto.md), [Saudade](pedals/saudade.md) |
| Morning Fog | ambient |  | [Aperto](pedals/aperto.md), [Neblina](pedals/neblina.md) |
| Drip | surf |  | [Aperto](pedals/aperto.md), [Neblina](pedals/neblina.md) |
| Broken Memory | ambient, experimental |  | [Crista](pedals/crista.md), [Saudade](pedals/saudade.md), [Feitio](pedals/feitio.md), [Neblina](pedals/neblina.md) |
