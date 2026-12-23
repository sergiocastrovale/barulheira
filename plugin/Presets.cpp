#include "Presets.h"
#include "Plugin.h"

namespace barulheira
{
namespace
{
constexpr auto rootTag = "BarulheiraPreset", valueTag = "Value", slotTag = "Slot";

struct FactoryPreset
{
    const char* name;
    juce::String board;
    std::map<juce::String, float> values;
    AmpRig::Choices amps {};
};

AmpRig::Choices amps (const char* amp, const char* cab, const char* secondAmp = "", const char* secondCab = "")
{
    return { AmpRig::Choice { amp, cab, nullptr }, AmpRig::Choice { secondAmp, secondCab, nullptr } };
}

// Output levels make them about equally loud, except Solo Lift, which is meant to stand out by 5 dB.
const std::vector<FactoryPreset>& factoryPresets()
{
    static const std::vector<FactoryPreset> presets {
        { Presets::defaultName, Board::withAmps (Board::everyPedal()).joinIntoString (","), {}, AmpRig::ofNewProject() },
        { "Thunder Crunch", "amps", { { "amp1_trovoada_gain", 45.0f }, { "amp1_trovoada_master", 45.0f }, { "amp1_trovoada_middle", 65.0f } }, amps ("trovoada", "v30_4x12") },
        { "Crest Into Thunder", "crista,amps", { { "crista_on", 1.0f }, { "crista_gain", 15.0f }, { "crista_level", 45.0f }, { "amp1_trovoada_gain", 65.0f }, { "amp1_trovoada_bass", 40.0f }, { "amp1_lowcut", 75.0f },
                                                  { "gate_on", 1.0f }, { "gate", -60.0f } }, amps ("trovoada", "v30_4x12") },
        { "Two Storms", "amps", { { "mono", 0.0f }, { "amp1_trovoada_gain", 60.0f }, { "amp1_position", 30.0f }, { "amp2_trovoada_gain", 70.0f }, { "amp2_trovoada_middle", 45.0f }, { "amp2_mic", 1.0f }, { "amp2_position", 25.0f },
                                  { "gate_on", 1.0f }, { "gate", -60.0f }, { "doubler_on", 1.0f }, { "doubler", 14.0f } }, amps ("trovoada", "v30_4x12", "trovoada", "v30_4x12") },
        { "Glass Clean", "amps", { { "amp1_vidro_volume", 40.0f }, { "amp1_vidro_reverb", 30.0f }, { "amp1_vidro_bright", 1.0f }, { "amp1_mic", 2.0f }, { "amp1_level", 2.0f } }, amps ("vidro", "c12n_2x12") },
        { "Slow Tide", "amps", { { "amp1_maresia_volume", 48.0f }, { "amp1_maresia_reverb", 35.0f }, { "amp1_maresia_speed", 30.0f }, { "amp1_maresia_intensity", 60.0f }, { "amp1_mic", 1.0f }, { "amp1_level", 1.5f } }, amps ("maresia", "c15n_1x15") },
        { "Back Porch", "amps", { { "amp1_quintal_volume", 75.0f }, { "amp1_quintal_treble", 60.0f }, { "amp1_quintal_bass", 35.0f }, { "amp1_quintal_reverb", 20.0f } }, amps ("quintal", "c10r_1x10") },
        { "Church Bell", "amps", { { "amp1_sino_volume", 52.0f }, { "amp1_sino_treble", 60.0f }, { "amp1_sino_cut", 25.0f } }, amps ("sino", "blue_2x12") },
        { "Struck Match", "amps", { { "amp1_palito_volume", 62.0f }, { "amp1_palito_bass", 40.0f }, { "amp1_palito_master", 60.0f } }, amps ("palito", "g12h_2x12") },
        { "March On", "amps", { { "amp1_protesto_gain", 75.0f }, { "amp1_protesto_boost_volume", 60.0f }, { "amp1_protesto_boost_middle", 70.0f }, { "amp1_protesto_reverb", 5.0f }, { "amp1_level", 2.0f }, { "amp1_lowcut", 75.0f }, { "gate_on", 1.0f }, { "gate", -60.0f } }, amps ("protesto", "g12m_4x12") },
        { "Molten Lead", "amps,saudade", { { "amp1_lava_overdrive", 65.0f }, { "amp1_lava_middle", 70.0f }, { "saudade_on", 1.0f }, { "saudade_blend", 22.0f }, { "gate_on", 1.0f }, { "gate", -60.0f } }, amps ("lava", "v30_4x12") },
        { "Concrete Wall", "crista,amps", { { "crista_on", 1.0f }, { "crista_gain", 10.0f }, { "crista_level", 55.0f }, { "amp1_bloco_lead", 50.0f }, { "amp1_bloco_lead_post", 62.0f }, { "amp1_bloco_low", 60.0f }, { "amp1_bloco_middle", 40.0f }, { "amp1_lowcut", 75.0f },
                                                { "gate_on", 1.0f }, { "gate", -60.0f } }, amps ("bloco", "v30_4x12") },
        { "Riot Act", "amps", { { "amp1_motim_channel", 2.0f }, { "amp1_motim_gain3", 50.0f }, { "amp1_motim_middle3", 60.0f }, { "amp1_lowcut", 70.0f }, { "gate_on", 1.0f }, { "gate", -60.0f } }, amps ("motim", "evh_4x12") },
        { "Landmark Solo", "amps", { { "amp1_marco_lead_drive", 65.0f }, { "amp1_marco_treble_shift", 1.0f }, { "gate_on", 1.0f }, { "gate", -60.0f } }, amps ("marco", "evm12l_1x12") },
        { "Night Sky", "amps,saudade", { { "amp1_estrela_gain1", 45.0f }, { "amp1_estrela_reverb1", 30.0f }, { "saudade_on", 1.0f }, { "saudade_blend", 18.0f }, { "amp1_mic", 2.0f } }, amps ("estrela", "lead80_2x12") },
        { "Woodcut Clean", "amps", { { "amp1_cordel_volume", 70.0f }, { "amp1_cordel_bright", 1.0f }, { "amp1_cordel_reverb_return", 30.0f }, { "amp1_mic", 1.0f }, { "amp1_level", 6.0f } }, amps ("cordel", "evm12l_1x12") },
        { "Evil Eye", "amps", { { "amp1_olhar_channel", 2.0f }, { "amp1_olhar_gain", 50.0f }, { "amp1_olhar_middle", 65.0f }, { "amp1_olhar_master", 58.0f }, { "amp1_lowcut", 75.0f }, { "gate_on", 1.0f }, { "gate", -60.0f } }, amps ("olhar", "v30_4x12") },
        { "Red Ballroom", "amps", { { "amp1_baile_gain", 60.0f }, { "amp1_baile_lead_bright", 1.0f }, { "amp1_baile_master", 58.0f }, { "gate_on", 1.0f }, { "gate", -60.0f } }, amps ("baile", "v30_2x12") },
        { "Black Ice", "amps", { { "amp1_gelo_volume", 42.0f }, { "amp1_gelo_bright", 1.0f }, { "amp1_gelo_reverb", 25.0f }, { "amp1_mic", 2.0f }, { "amp1_level", 3.0f } }, amps ("gelo", "c12n_2x12") },
        { "Fire And Ice", "amps", { { "mono", 0.0f }, { "amp1_lava_overdrive", 55.0f }, { "amp1_lava_overdrive_master", 38.0f }, { "amp2_gelo_volume", 42.0f }, { "amp2_gelo_reverb", 25.0f }, { "amp2_mic", 2.0f }, { "amp2_level", 3.0f }, { "gate_on", 1.0f }, { "gate", -62.0f } }, amps ("lava", "v30_4x12", "gelo", "c12n_2x12") },
        { "Bell And Glass", "fado,amps", { { "mono", 0.0f }, { "fado_on", 1.0f }, { "fado_gain", 20.0f }, { "fado_tone", 55.0f }, { "fado_level", 45.0f }, { "amp1_sino_volume", 45.0f }, { "amp2_vidro_volume", 42.0f }, { "amp2_vidro_reverb", 30.0f } }, amps ("sino", "blue_2x12", "vidro", "c12n_2x12") },
        { "Clean Squeeze", "aperto", { { "aperto_in", 48.0f }, { "aperto_dry", 20.0f }, { "aperto_bass", -1.5f }, { "aperto_treble", 2.0f } } },
        { "Wide Clean", "aperto", { { "aperto_in", 38.0f }, { "aperto_mid", -2.0f }, { "aperto_treble", 2.5f }, { "doubler_on", 1.0f }, { "doubler", 16.0f } } },
        { "Solo Lift", "aperto", { { "aperto_in", 42.0f }, { "aperto_dry", 30.0f }, { "aperto_boost_on", 1.0f }, { "aperto_boost", 8.0f }, { "aperto_mid", 3.0f }, { "output", -6.0f } } },
        { "Russian Wall", "pelo", { { "pelo_on", 1.0f }, { "pelo_sustain", 85.0f }, { "pelo_tone", 42.0f }, { "gate_on", 1.0f }, { "gate", -62.0f },
                                     { "doubler_on", 1.0f }, { "doubler", 14.0f }, { "output", -8.0f } } },
        { "Open Wicker", "aperto,pelo", { { "aperto_in", 32.0f }, { "pelo_on", 1.0f }, { "pelo_wicker", 1.0f }, { "pelo_sustain", 45.0f }, { "pelo_tone", 55.0f },
                                           { "pelo_mids_on", 1.0f }, { "pelo_mids", 4.0f }, { "pelo_freq", 900.0f }, { "gate_on", 1.0f }, { "gate", -62.0f }, { "output", -7.0f } } },
        { "Bass Grit", "aperto,pelo", { { "aperto_in", 50.0f }, { "aperto_dry", 15.0f }, { "pelo_on", 1.0f }, { "pelo_blend", 50.0f }, { "pelo_sustain", 50.0f },
                                         { "pelo_tone", 40.0f }, { "pelo_mids_on", 1.0f }, { "pelo_mids", 5.0f }, { "pelo_freq", 750.0f }, { "output", -3.0f } } },
        { "Golden Touch", "aperto,quimera", { { "aperto_in", 32.0f }, { "quimera_on", 1.0f }, { "quimera_gain", 22.0f }, { "quimera_treble", 55.0f }, { "quimera_output", 14.0f } } },
        { "Gold Pushes Fado", "quimera,fado", { { "quimera_on", 1.0f }, { "quimera_gain", 15.0f }, { "quimera_treble", 58.0f }, { "quimera_output", 40.0f }, { "fado_on", 1.0f }, { "fado_gain", 45.0f }, { "fado_tone", 50.0f }, { "fado_level", 21.0f } } },
        { "Rusty Nail", "aperto,ferrugem", { { "aperto_in", 32.0f }, { "ferrugem_on", 1.0f }, { "ferrugem_distortion", 62.0f }, { "ferrugem_filter", 45.0f }, { "ferrugem_volume", 42.0f }, { "gate_on", 1.0f }, { "gate", -60.0f } } },
        { "Two Below", "aperto,abismo", { { "aperto_in", 42.0f }, { "aperto_dry", 15.0f }, { "abismo_on", 1.0f }, { "abismo_oct1", 75.0f }, { "abismo_oct2", 45.0f }, { "abismo_direct", 60.0f } } },
        { "Deep Rust", "abismo,ferrugem", { { "abismo_on", 1.0f }, { "abismo_oct1", 60.0f }, { "abismo_direct", 80.0f }, { "ferrugem_on", 1.0f }, { "ferrugem_distortion", 45.0f }, { "ferrugem_filter", 60.0f }, { "ferrugem_volume", 44.0f } } },
        { "Swarm", "aperto,enxame,saudade", { { "aperto_in", 50.0f }, { "enxame_on", 1.0f }, { "enxame_level", 25.0f }, { "saudade_on", 1.0f }, { "saudade_blend", 25.0f }, { "gate_on", 1.0f }, { "gate", -55.0f } } },
        { "Laser Descent", "enxame", { { "enxame_on", 1.0f }, { "enxame_square", 0.0f }, { "enxame_osc", 70.0f }, { "enxame_osc_interval", 3.0f }, { "enxame_sub_interval", 2.0f }, { "enxame_vibrato", 1.0f }, { "enxame_rate", 55.0f }, { "enxame_level", 26.0f },
                                       { "gate_on", 1.0f }, { "gate", -55.0f } } },
        { "Edge of Fado", "aperto,fado", { { "aperto_in", 35.0f }, { "aperto_dry", 30.0f }, { "fado_on", 1.0f }, { "fado_gain", 30.0f }, { "fado_tone", 55.0f }, { "fado_level", 36.0f } } },
        { "Open Crest", "crista", { { "crista_on", 1.0f }, { "crista_gain", 65.0f }, { "crista_tone", 55.0f }, { "crista_clipping", 1.0f }, { "crista_level", 10.0f }, { "output", -9.0f } } },
        { "Brute Riff", "bruto", { { "bruto_on", 1.0f }, { "bruto_gain", 60.0f }, { "bruto_tight", 65.0f }, { "bruto_bass", 55.0f }, { "bruto_volume", 27.0f }, { "gate_on", 1.0f }, { "gate", -58.0f } } },
        { "Stacked Lead", "crista,bruto,aperto", { { "crista_on", 1.0f }, { "crista_gain", 25.0f }, { "crista_level", 55.0f }, { "crista_clipping", 2.0f }, { "bruto_on", 1.0f },
                                                   { "bruto_gain", 50.0f }, { "bruto_tight", 55.0f }, { "bruto_volume", 27.0f }, { "aperto_comp_on", 0.0f }, { "aperto_mid", 2.5f }, { "gate_on", 1.0f }, { "gate", -62.0f } } },
        { "Slow Turbine", "aperto,turbina", { { "aperto_in", 38.0f }, { "turbina_on", 1.0f }, { "turbina_rate", 25.0f }, { "turbina_regen", 65.0f }, { "output", -3.0f } } },
        { "Vintage Swirl", "aperto,espiral", { { "aperto_in", 35.0f }, { "espiral_on", 1.0f }, { "espiral_rate", 42.0f }, { "espiral_depth", 80.0f }, { "espiral_res", 0.0f } } },
        { "Barber Pole", "crista,espiral", { { "crista_on", 1.0f }, { "crista_gain", 35.0f }, { "crista_level", 12.0f }, { "espiral_on", 1.0f }, { "espiral_rate", 35.0f }, { "espiral_depth", 80.0f }, { "espiral_res", 65.0f },
                                             { "espiral_stage", 5.0f }, { "output", -2.0f } } },
        { "Old Echo", "aperto,saudade", { { "aperto_in", 35.0f }, { "saudade_on", 1.0f }, { "saudade_delay", 62.0f }, { "saudade_blend", 38.0f }, { "saudade_feedback", 58.0f }, { "saudade_mod", 1.0f } } },
        { "Morning Fog", "aperto,neblina", { { "aperto_in", 38.0f }, { "neblina_on", 1.0f }, { "neblina_decay", 62.0f }, { "neblina_mix", 62.0f }, { "neblina_shimmer", 65.0f }, { "neblina_mod", 2.0f }, { "neblina_high", 50.0f } } },
        { "Drip", "aperto,neblina", { { "aperto_in", 32.0f }, { "neblina_on", 1.0f }, { "neblina_verb", 2.0f }, { "neblina_decay", 45.0f }, { "neblina_predelay", 0.0f }, { "neblina_mix", 55.0f }, { "neblina_mod", 0.0f } } },
        { "Broken Memory", "crista,saudade,feitio,neblina", { { "crista_on", 1.0f }, { "crista_gain", 25.0f }, { "crista_level", 12.0f }, { "saudade_on", 1.0f }, { "saudade_blend", 30.0f }, { "feitio_on", 1.0f }, { "feitio_wet_mode", 2.0f },
                                                             { "feitio_wet_modify", 88.0f }, { "feitio_time", 45.0f }, { "feitio_clock", 70.0f }, { "feitio_mix", 32.0f }, { "neblina_on", 1.0f }, { "neblina_verb", 1.0f }, { "neblina_mix", 48.0f }, { "output", -3.0f } } } };
    return presets;
}

juce::StringArray splitBoard (const juce::String& text)
{
    return juce::StringArray::fromTokens (text, ",", {});
}
}

juce::File Presets::defaultFolder()
{
   #if JUCE_MAC
    return juce::File ("~/Library/Audio/Presets/Barulheira");
   #else
    return juce::File::getSpecialLocation (juce::File::userApplicationDataDirectory).getChildFile ("Barulheira/Presets");
   #endif
}

Presets::Presets (Plugin& p, juce::File f) : plugin (p), folder (std::move (f))
{
}

juce::Array<juce::RangedAudioParameter*> Presets::storedParameters (const AmpRig::Choices& choices) const
{
    juce::StringArray left { "input", "bypass" };
    if (AmpRig::count (choices) < 2)
        left.add ("mono");

    juce::Array<juce::RangedAudioParameter*> result;

    for (auto* p : plugin.getParameters())
        if (auto* parameter = dynamic_cast<juce::RangedAudioParameter*> (p))
            if (! left.contains (parameter->getParameterID()))
                result.add (parameter);

    return result;
}

std::vector<Presets::Entry> Presets::getEntries() const
{
    std::vector<Entry> entries;

    for (const auto& preset : factoryPresets())
        entries.push_back ({ preset.name, {} });

    auto files = folder.findChildFiles (juce::File::findFiles, false, juce::String ("*") + fileExtension);
    files.sort();

    for (const auto& file : files)
        entries.push_back ({ file.getFileNameWithoutExtension(), file });

    return entries;
}

std::optional<Presets::Entry> Presets::find (const juce::String& name) const
{
    for (const auto& entry : getEntries())
        if (entry.name.equalsIgnoreCase (name))
            return entry;

    return {};
}

//==============================================================================
void Presets::updateNames (juce::XmlElement& xml)
{
    // Pelo was called Hairy before version 1.0 was released.
    auto board = juce::StringArray::fromTokens (xml.getStringAttribute ("board"), ",", {});
    if (const auto at = board.indexOf ("hairy"); at >= 0)
    {
        board.set (at, "pelo");
        xml.setAttribute ("board", board.joinIntoString (","));
    }

    for (auto* child : xml.getChildIterator())
        if (const auto id = child->getStringAttribute ("id"); id.startsWith ("hairy_"))
            child->setAttribute ("id", "pelo_" + id.fromFirstOccurrenceOf ("_", false, false));

    // Amps had three slots before version 1.0 was released: left, centre and right. The first two in use are kept.
    juce::StringArray used;
    for (const juce::String slot : { "left", "centre", "right" })
        if (const auto* child = xml.getChildByAttribute ("name", slot); xml.getStringAttribute (slot + "_amp").isNotEmpty() || (child != nullptr && child->hasTagName (slotTag)))
            used.add (slot);

    for (int i = 0; i < juce::jmin (AmpRig::slots, used.size()); ++i)
    {
        const auto now = AmpRig::slotID (i);

        for (const auto* what : { "_amp", "_cab", "_file", "_sound" })
            if (xml.hasAttribute (used[i] + what))
                xml.setAttribute (now + what, xml.getStringAttribute (used[i] + what));

        for (auto* child : xml.getChildIterator())
        {
            if (child->hasTagName (slotTag) && child->getStringAttribute ("name") == used[i])
                child->setAttribute ("name", now);
            else if (const auto id = child->getStringAttribute ("id"); id.startsWith (used[i] + "_"))
                child->setAttribute ("id", now + id.substring (used[i].length()));
        }
    }

    // Two of them always played side by side, which now takes stereo.
    if (used.size() > 1)
    {
        auto* mono = xml.getChildByAttribute ("id", "mono");

        if (mono == nullptr)
        {
            mono = xml.createNewChildElement (xml.hasTagName (rootTag) ? valueTag : "PARAM");
            mono->setAttribute ("id", "mono");
        }

        mono->setAttribute ("value", 0.0);
    }
}

juce::Result Presets::read (const juce::File& file, Preset& preset)
{
    const auto xml = juce::parseXML (file);

    if (xml == nullptr || ! xml->hasTagName (rootTag))
        return juce::Result::fail ("\"" + file.getFileName() + "\" is not a Barulheira preset, or it is damaged.");

    updateNames (*xml);
    preset.board = splitBoard (xml->getStringAttribute ("board"));

    for (const auto* child : xml->getChildWithTagNameIterator (valueTag))
        if (const auto value = child->getDoubleAttribute ("value"); std::isfinite (value))
            preset.values[child->getStringAttribute ("id")] = (float) value;

    for (const auto* child : xml->getChildWithTagNameIterator (slotTag))
    {
        for (int slot = 0; slot < AmpRig::slots; ++slot)
        {
            if (child->getStringAttribute ("name") != AmpRig::slotID (slot))
                continue;

            auto& choice = preset.amps[(size_t) slot];
            choice = { child->getStringAttribute ("amp"), child->getStringAttribute ("cab"), nullptr };

            if (choice.cab == CabFile::cabID)
            {
                const auto path = child->getStringAttribute ("file");
                juce::String why;
                choice.file = juce::File::isAbsolutePath (path) ? CabFile::read (juce::File (path), why) : nullptr;

                // Without a cabinet an amp only sounds harsh, so it gets the one that goes with it.
                if (choice.file == nullptr)
                {
                    preset.missingFile = path;
                    const auto* type = findAmpType (choice.amp);
                    choice.cab = type != nullptr ? type->cab : juce::String();
                }
            }
        }
    }

    return juce::Result::ok();
}

juce::Result Presets::read (const Entry& entry, Preset& preset) const
{
    if (! entry.isFactory())
        return read (entry.file, preset);

    for (const auto& factory : factoryPresets())
    {
        if (entry.name == factory.name)
        {
            preset = { splitBoard (factory.board), factory.values, factory.amps };
            return juce::Result::ok();
        }
    }

    return juce::Result::fail ("There is no preset called \"" + entry.name + "\".");
}

Presets::Preset Presets::capture() const
{
    Preset preset { plugin.getBoard().getOrder(), {}, plugin.getAmps().get() };

    for (const auto* p : storedParameters (preset.amps))
        preset.values[p->getParameterID()] = p->convertFrom0to1 (p->getValue());

    return preset;
}

juce::Result Presets::write (const juce::File& file) const
{
    const auto preset = capture();
    juce::XmlElement xml (rootTag);
    xml.setAttribute ("version", 1);
    xml.setAttribute ("board", preset.board.joinIntoString (","));

    for (int slot = 0; slot < AmpRig::slots; ++slot)
    {
        if (const auto& choice = preset.amps[(size_t) slot]; choice.amp.isNotEmpty())
        {
            auto* child = xml.createNewChildElement (slotTag);
            child->setAttribute ("name", AmpRig::slotID (slot));
            child->setAttribute ("amp", choice.amp);
            child->setAttribute ("cab", choice.cab);
            if (choice.file != nullptr)
                child->setAttribute ("file", choice.file->path);
        }
    }

    for (const auto& [id, value] : preset.values)
    {
        auto* child = xml.createNewChildElement (valueTag);
        child->setAttribute ("id", id);
        child->setAttribute ("value", value);
    }

    if (const auto made = file.getParentDirectory().createDirectory(); made.failed())
        return made;

    return xml.writeTo (file) ? juce::Result::ok() : juce::Result::fail ("Cannot write \"" + file.getFullPathName() + "\".");
}

//==============================================================================
juce::Result Presets::load (const Entry& entry)
{
    Preset preset;

    if (const auto result = read (entry, preset); result.failed())
        return result;

    for (auto* p : storedParameters (preset.amps))
    {
        const auto stored = preset.values.find (p->getParameterID());
        const auto value = stored != preset.values.end() ? p->convertTo0to1 (stored->second) : p->getDefaultValue();

        if (! juce::approximatelyEqual (value, p->getValue()))
            turn (*p, value);
    }

    if (preset.board != plugin.getBoard().getOrder() || preset.amps != plugin.getAmps().get())
        plugin.setBoard (preset.board, preset.amps);

    const auto missing = preset.missingFile;

    currentName = entry.name;
    current = std::move (preset);
    plugin.sendChangeMessage();
    return missing.isEmpty() ? juce::Result::ok()
                             : juce::Result::fail ("The preset is loaded, but \"" + missing + "\" is missing. The usual cabinet of the amp takes its place.");
}

juce::Result Presets::step (int direction)
{
    const auto entries = getEntries();
    const auto count = (int) entries.size();
    auto at = direction > 0 ? -1 : 0;

    for (int i = 0; i < count; ++i)
        if (entries[(size_t) i].name.equalsIgnoreCase (currentName))
            at = i;

    return load (entries[(size_t) ((at + direction + count) % count)]);
}

juce::Result Presets::save (const juce::String& wantedName, bool replace)
{
    const auto name = juce::File::createLegalFileName (wantedName.trim()).substring (0, 60).trim();

    if (name.isEmpty())
        return juce::Result::fail ("Please type a name.");

    if (const auto existing = find (name))
    {
        if (existing->isFactory())
            return juce::Result::fail ("\"" + existing->name + "\" is a factory preset. Please choose another name.");

        if (! replace)
            return juce::Result::fail ("\"" + existing->name + "\" already exists.");
    }

    if (const auto result = write (folder.getChildFile (name + fileExtension)); result.failed())
        return result;

    currentName = name;
    current = capture();
    plugin.sendChangeMessage();
    return juce::Result::ok();
}

juce::Result Presets::remove (const Entry& entry)
{
    if (entry.isFactory())
        return juce::Result::fail ("Factory presets cannot be deleted.");

    // To the recycle bin, so a slip of the mouse can be undone.
    if (! entry.file.moveToTrash() && ! entry.file.deleteFile())
        return juce::Result::fail ("Cannot delete \"" + entry.file.getFullPathName() + "\".");

    if (entry.name == currentName)
        current.reset();

    plugin.sendChangeMessage();
    return juce::Result::ok();
}

juce::Result Presets::import (const juce::File& file)
{
    Preset preset;

    if (const auto result = read (file, preset); result.failed())
        return result;

    auto name = file.getFileNameWithoutExtension();

    if (find (name))
        name = folder.getNonexistentChildFile (name + " imported", fileExtension).getFileNameWithoutExtension();

    const auto copy = folder.getChildFile (name + fileExtension);

    if (const auto made = folder.createDirectory(); made.failed())
        return made;

    if (! file.copyFileTo (copy))
        return juce::Result::fail ("Cannot write \"" + copy.getFullPathName() + "\".");

    return load ({ name, copy });
}

juce::Result Presets::exportTo (const juce::File& file)
{
    return write (file.withFileExtension (fileExtension));
}

//==============================================================================
bool Presets::isModified() const
{
    if (! current)
        return true;

    if (current->board != plugin.getBoard().getOrder() || current->amps != plugin.getAmps().get())
        return true;

    for (const auto* p : storedParameters (current->amps))
    {
        const auto stored = current->values.find (p->getParameterID());
        const auto value = stored != current->values.end() ? p->convertTo0to1 (stored->second) : p->getDefaultValue();

        if (std::abs (value - p->getValue()) > 0.0015f)
            return true;
    }

    return false;
}

void Presets::setCurrentByName (const juce::String& name)
{
    currentName = name;
    current.reset();

    if (const auto entry = find (name))
        if (Preset preset; read (*entry, preset).wasOk())
            current = std::move (preset);
}
}
