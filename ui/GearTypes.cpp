#include "GearTypes.h"

#include <map>

namespace barulheira
{
const juce::StringArray& pedalTypeNames()
{
    static const juce::StringArray names { "Compressor", "Boost", "Wah + Filter", "Pitch + Synth", "Overdrive", "Distortion", "Fuzz", "Preamp", "Equalizer",
                                           "Phaser", "Chorus + Vibrato", "Flanger", "Delay", "Reverb", "Ambience" };
    return names;
}

const juce::StringArray& ampTypeNames()
{
    static const juce::StringArray names { "Clean", "Crunch", "High gain", "Bass" };
    return names;
}

// The load is what the tests with "cost" in their name print, on a computer that does nothing else. Of several numbers
// for one pedal, it is the one for usual settings. Amps are without their cabinet. Only the order matters.
const GearType* findGearType (const juce::String& id)
{
    static const std::map<juce::String, GearType> all {
        { "aperto", { { "Compressor", "Boost" }, 1.3f } },
        { "cola", { { "Compressor" }, 4.6f } },
        { "impulso", { { "Boost" }, 2.3f } },
        { "birra", { { "Wah + Filter" }, 3.3f } },
        { "joia", { { "Wah + Filter" }, 2.8f } },
        { "catavento", { { "Fuzz", "Wah + Filter" }, 5.4f } },
        { "miau", { { "Wah + Filter" }, 7.1f } },
        { "careta", { { "Fuzz" }, 7.5f } },
        { "torto", { { "Fuzz" }, 14.3f } },
        { "fabrica", { { "Fuzz" }, 13.2f } },
        { "abismo", { { "Pitch + Synth" }, 2.7f } },
        { "crista", { { "Overdrive" }, 2.9f } },
        { "grito", { { "Overdrive" }, 4.6f } },
        { "faisca", { { "Overdrive" }, 4.8f } },
        { "fagulha", { { "Overdrive" }, 4.8f } },
        { "quimera", { { "Overdrive", "Boost" }, 5.1f } },
        { "quebra", { { "Overdrive" }, 2.7f } },
        { "chefia", { { "Distortion" }, 3.0f } },
        { "triturador", { { "Distortion" }, 3.5f } },
        { "couteiro", { { "Boost" }, 2.0f } },
        { "empurrao", { { "Boost", "Overdrive" }, 3.0f } },
        { "rasga", { { "Overdrive" }, 12.5f } },
        { "fado", { { "Overdrive" }, 9.6f } },
        { "brasa", { { "Distortion" }, 10.6f } },
        { "demais", { { "Distortion" }, 3.3f } },
        { "dado", { { "Overdrive", "Distortion" }, 3.0f } },
        { "labareda", { { "Distortion" }, 10.8f } },
        { "ferrugem", { { "Distortion" }, 3.4f } },
        { "serra", { { "Distortion" }, 12.0f } },
        { "bruto", { { "Distortion" }, 7.6f } },
        { "gravidade", { { "Preamp", "Overdrive" }, 9.3f } },
        { "alicerce", { { "Preamp" }, 14.5f } },
        { "pelo", { { "Fuzz" }, 10.6f } },
        { "mofo", { { "Fuzz" }, 3.0f } },
        { "dezena", { { "Equalizer" }, 3.2f } },
        { "bisturi", { { "Equalizer" }, 3.7f } },
        { "microbio", { { "Pitch + Synth" }, 9.1f } },
        { "campainha", { { "Pitch + Synth" }, 9.2f } },
        { "enxame", { { "Pitch + Synth" }, 3.2f } },
        { "noventa", { { "Phaser" }, 4.9f } },
        { "pedrinha", { { "Phaser" }, 2.0f } },
        { "remoinho", { { "Phaser", "Chorus + Vibrato" }, 7.6f } },
        { "coro", { { "Chorus + Vibrato" }, 3.9f } },
        { "conjunto", { { "Chorus + Vibrato" }, 3.0f } },
        { "mare", { { "Chorus + Vibrato" }, 3.7f } },
        { "dimensao", { { "Chorus + Vibrato" }, 7.0f } },
        { "turbina", { { "Flanger" }, 1.8f } },
        { "ciclone", { { "Flanger" }, 1.8f } },
        { "amor", { { "Flanger" }, 1.1f } },
        { "espiral", { { "Phaser" }, 0.4f } },
        { "saudade", { { "Delay", "Chorus + Vibrato" }, 1.4f } },
        { "orbita", { { "Delay", "Reverb" }, 13.1f } },
        { "vaivem", { { "Delay", "Preamp" }, 4.1f } },
        { "beira", { { "Delay" }, 1.9f } },
        { "repete", { { "Delay" }, 7.0f } },
        { "lembra", { { "Delay" }, 0.2f } },
        { "sosia", { { "Pitch + Synth", "Delay" }, 0.5f } },
        { "nuvens", { { "Ambience", "Pitch + Synth" }, 1.4f } },
        { "neblina", { { "Reverb" }, 0.8f } },
        { "feitio", { { "Ambience" }, 0.6f } },

        { "marechal_800_2203", { { "Crunch" }, 12.4f } },
        { "marechal_800_2205", { { "Crunch" }, 15.9f } },
        { "marechal_800_4140", { { "Clean", "Crunch" }, 12.4f } },
        { "marechal_jubileu", { { "Crunch", "High gain" }, 14.0f } },
        { "marechal_jvm", { { "High gain", "Crunch" }, 16.0f } },
        { "fenda_dupla", { { "Clean" }, 11.4f } },
        { "fenda_vibrante", { { "Clean" }, 11.6f } },
        { "fenda_rei", { { "Clean" }, 8.0f } },
        { "fenda_principe", { { "Clean" }, 9.2f } },
        { "voz_30", { { "Crunch", "Clean" }, 10.1f } },
        { "sem_igual_30", { { "Crunch", "Clean" }, 9.3f } },
        { "solnado_100", { { "High gain" }, 14.0f } },
        { "ervilha_5150", { { "High gain" }, 16.9f } },
        { "helena_5150_3", { { "High gain" }, 14.6f } },
        { "gasoleo_vh4", { { "High gain" }, 16.0f } },
        { "banco_2c", { { "High gain", "Clean" }, 14.6f } },
        { "banco_iii", { { "High gain", "Clean", "Crunch" }, 16.0f } },
        { "banco_estrelado", { { "Clean", "High gain" }, 11.0f } },
        { "feiticeiro_002", { { "Clean" }, 13.6f } },
        { "frito_be_100", { { "High gain" }, 13.8f } },
        { "carvao_legado", { { "High gain" }, 11.3f } },
        { "bom_silva", { { "Clean", "Crunch" }, 13.6f } },
        { "orlando_jc_120", { { "Clean" }, 10.2f } },
        { "fenda_85", { { "Clean", "Crunch" }, 4.8f } },
        { "sol_beta", { { "High gain", "Crunch" }, 9.4f } },
        { "rendeiro_100", { { "High gain", "Clean" }, 8.0f } },
        { "politom_mini", { { "Clean" }, 2.5f } },
        { "lesma_147", { { "Clean" }, 5.2f } },
        { "marechal_1959", { { "Crunch" }, 12.2f } },
        { "marechal_1987", { { "Crunch" }, 11.7f } },
        { "marechal_1992", { { "Clean", "Crunch" }, 12.0f } },
        { "marechal_45", { { "Clean", "Crunch" }, 12.0f } },
        { "marechal_100", { { "Clean", "Crunch" }, 12.0f } },
        { "marechal_major", { { "Clean", "Crunch" }, 13.0f } },
        { "lenha_supergrupo", { { "Crunch" }, 12.2f } },
        { "marechal_tres", { { "Crunch", "High gain" }, 11.2f } },
        { "fenda_baixista", { { "Crunch", "Clean" }, 9.7f } },
        { "fenda_gemea", { { "Crunch", "Clean" }, 9.7f } },
        { "fenda_tweed", { { "Crunch" }, 7.7f } },
        { "fenda_campea", { { "Crunch" }, 5.0f } },
        { "fenda_luxo", { { "Clean" }, 12.6f } },
        { "fenda_palco", { { "Clean" }, 12.0f } },
        { "fenda_baixista100", { { "Clean", "Bass" }, 8.3f } },
        { "prateado_1484", { { "Clean", "Crunch" }, 10.1f } },
        { "supremo_6424", { { "Crunch" }, 7.7f } },
        { "sol_200s", { { "Clean", "Crunch" }, 18.0f } },
        { "galego_800", { { "Clean", "Bass" }, 3.1f } },
        { "banco_duplo", { { "High gain" }, 13.4f } },
        { "banco_quadruplo", { { "High gain", "Crunch", "Clean" }, 20.4f } },
        { "banco_v", { { "High gain", "Clean", "Crunch" }, 16.0f } },
        { "banco_iv", { { "High gain", "Clean", "Crunch" }, 16.0f } },
        { "ida_mp1", { { "High gain", "Clean" }, 16.4f } },
        { "angulo_530", { { "High gain", "Clean" }, 12.4f } },
        { "altivo_103", { { "Clean" }, 11.1f } },
        { "laranja_120", { { "Crunch" }, 14.8f } },
        { "amparo_b15", { { "Bass", "Clean" }, 8.0f } },
        { "amparo_svt", { { "Bass", "Clean" }, 16.3f } },
    };

    const auto found = all.find (id);
    return found != all.end() ? &found->second : nullptr;
}
}
