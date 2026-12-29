#pragma once

#include <juce_core/juce_core.h>
#include <map>

namespace barulheira
{
/** What the page of the amps tells about an amp. */
struct AmpNote
{
    const char* about;
    const char* genres;
};

/** Empty text for an amp that is not listed. */
inline AmpNote noteOn (const juce::String& amp)
{
    static const std::map<juce::String, AmpNote> notes {
        { "marechal_800_2203", { "The British stack of the 1980s: one channel, tight and raspy when turned up.",
            "Hard rock, classic metal, punk" } },
        { "marechal_800_2205", { "The same family with a clean and a lead channel, and a spring reverb.",
            "Hard rock, glam metal" } },
        { "marechal_800_4140", { "A 100 W combo with two channels and reverb, cleaner than its famous relatives.",
            "Country, blues, rock" } },
        { "marechal_jubileu", { "Anniversary model whose lead sound is shaped by diodes. Fat and singing.",
            "Hard rock, blues rock" } },
        { "marechal_1959", { "The Super Lead \"Plexi\": no master volume, it breaks up as it gets loud.",
            "Classic rock, blues rock, hard rock" } },
        { "marechal_1987", { "Half a Super Lead with two big American 6550 tubes: firm, and clean for longer.",
            "Classic rock, hard rock, jazz fusion" } },
        { "marechal_major", { "A huge amp with four KT88 tubes, very loud and firm.",
            "Hard rock, heavy rock of the 1970s" } },
        { "lenha_supergrupo", { "An early British 100 W head, darker and heavier than its rivals.",
            "Doom, early heavy metal" } },
        { "marechal_tres", { "A Super Lead with an extra gain tube, modified for more saturation.",
            "Hard rock, glam metal" } },
        { "fenda_baixista", { "A tweed bass amp that guitarists took over: fat, with a bite.",
            "Blues, rock and roll, country" } },
        { "fenda_tweed", { "A small combo that growls early and compresses softly.",
            "Blues, roots rock, garage" } },
        { "fenda_campea", { "A tiny practice amp with one knob that sounds huge in front of a microphone.",
            "Blues, rock and roll, seventies rock leads" } },
        { "fenda_luxo", { "Sparkling clean with spring reverb and tremolo, at a moderate volume.",
            "Blues, country, surf, soul" } },
        { "fenda_palco", { "A loud clean head for big stages, with tremolo.",
            "Surf, country, funk" } },
        { "fenda_baixista100", { "A silver 100 W head for bass that guitarists use as well: loud, firm and clean for long.",
            "Rock, country, doom, pedal platforms" } },
        { "prateado_1484", { "A department store amp that growls early, with a dark spring reverb and a deep tremolo.",
            "Garage rock, blues, indie, surf" } },
        { "supremo_6424", { "A small blue combo that turns gritty early and roars when it is open, with tremolo.",
            "Blues, garage rock, hard rock in the studio" } },
        { "sol_200s", { "A hifi power amp behind a tube preamp: clean, tight and very loud, with a growl when it is open.",
            "Bass, sixties rock, stoner, doom" } },
        { "galego_800", { "A transistor bass head: fast, clear and punchy, with a growl from Boost.",
            "Rock, funk, metal, slap bass" } },
        { "fenda_dupla", { "Very loud, bright and clean. A classic base for pedals.",
            "Country, surf, funk, jazz" } },
        { "fenda_vibrante", { "A warm clean combo with tremolo that breaks up when pushed.",
            "Blues, rock and roll" } },
        { "fenda_rei", { "A loud boutique combo with a deep spring reverb in front of the amp, and tremolo.",
            "Blues, surf, roots rock, soul" } },
        { "fenda_principe", { "A small clean combo with reverb, easy to drive in a studio.",
            "Blues, country, indie" } },
        { "voz_30", { "The chiming British combo, bright and crunchy when turned up.",
            "British pop, indie, classic rock" } },
        { "sem_igual_30", { "A boutique amp with a rich, touch-sensitive chime.",
            "Indie, pop, blues rock" } },
        { "altivo_103", { "Big, firm and clean even at high volume.",
            "Progressive rock, classic rock" } },
        { "laranja_120", { "Thick and warm, turning fuzzy when pushed.",
            "Stoner, doom, 1970s rock" } },
        { "amparo_b15", { "A small studio bass amp with a warm, round sound.",
            "Soul, Motown, jazz, pop" } },
        { "amparo_svt", { "The big stage bass head: huge, with a bite.",
            "Rock, metal, punk bass" } },
        { "solnado_100", { "A saturated, liquid lead sound, with a separate clean channel.",
            "Hard rock, metal, fusion" } },
        { "ervilha_5150", { "Very high gain with a thick low end.",
            "Metal, hardcore" } },
        { "helena_5150_3", { "Tight modern gain in three channels.",
            "Modern metal, hard rock" } },
        { "gasoleo_vh4", { "Four channels, with a dense and precise high gain.",
            "Modern metal, progressive metal" } },
        { "frito_be_100", { "A modded British head: more gain, still open and punchy.",
            "Hard rock, modern rock, metal" } },
        { "carvao_legado", { "A thick, singing lead sound, and a clean channel with a spring reverb.",
            "Instrumental rock, hard rock, fusion" } },
        { "banco_2c", { "A compact lead amp with a graphic equaliser: focused, with long sustain.",
            "Metal, fusion, rock" } },
        { "banco_estrelado", { "Warm cleans and a smooth singing lead.",
            "Fusion, blues, pop" } },
        { "banco_duplo", { "Scooped, tight and heavy modern gain.",
            "Nu metal, modern rock, metal" } },
        { "banco_quadruplo", { "A tube preamp in a rack with four sounds.",
            "Metal, rock of the 1990s" } },
        { "ida_mp1", { "A programmable tube preamp of the eighties, smooth and processed.",
            "Glam metal, arena rock" } },
        { "angulo_530", { "A German rack preamp with precise high gain.",
            "Metal, hard rock" } },
        { "bom_silva", { "Loud clean headroom and a singing lead.",
            "Fusion, gospel, pop rock" } },
        { "feiticeiro_002", { "A very clean, dynamic boutique amp that answers to every touch.",
            "Blues, fusion, pop" } },
        { "orlando_jc_120", { "Solid state stereo clean with its famous chorus.",
            "Jazz, new wave, pop, funk" } },
        { "sol_beta", { "A transistor head that fuzzes from logic chips.",
            "Stoner, doom, noise rock" } },
        { "rendeiro_100", { "A transistor head with a tight, dry high gain and a hard clean.",
            "Thrash, groove metal" } },
        { "politom_mini", { "A small transistor combo with a warm, round clean, and a distortion beside it.",
            "Jazz, funk, soul, acoustic guitars" } },
        { "lesma_147", { "A rotating speaker cabinet: a horn and a drum that turn.",
            "Psychedelic rock, soul, gospel" } },
    };
    const auto found = notes.find (amp);
    return found != notes.end() ? found->second : AmpNote { "", "" };
}
}
