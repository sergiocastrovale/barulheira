#include "Protesto.h"
#include "ProtestoAssets.h"
#include "ProtestoLayout.h"

namespace barulheira
{
Protesto::Protesto (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "volume", "bass", "treble", "gain", "boost_volume", "boost_treble", "boost_middle", "boost_bass", "master", "reverb", "presence" }), boost (raw ("boost"))
{
}

AmpType Protesto::type()
{
    return { "protesto", "Protesto", juce::Colour (0xffb0282c), "g12m_4x12",
             [] (ParameterList& p)
             {
                 p.percent ("volume",       "Volume",       50.0f);
                 p.percent ("bass",         "Bass",         50.0f);
                 p.percent ("treble",       "Treble",       50.0f);
                 p.percent ("gain",         "Boost Gain",   60.0f);
                 p.percent ("boost_volume", "Boost Volume", 65.0f);
                 p.percent ("boost_treble", "Boost Treble", 60.0f);
                 p.percent ("boost_middle", "Boost Middle", 60.0f);
                 p.percent ("boost_bass",   "Boost Bass",   50.0f);
                 p.percent ("master",       "Master",       70.0f);
                 p.percent ("reverb",       "Reverb",       10.0f);
                 p.percent ("presence",     "Presence",     40.0f);
                 p.onOff   ("boost",        "Boost", true);
             },
             []() -> PedalLayout
             {
                 namespace at = protesto_layout;

                 return { juce::ImageCache::getFromMemory (ProtestoAssets::enclosure_png, ProtestoAssets::enclosure_pngSize),
                          { { "gain", at::gain }, { "boost_volume", at::boost_volume }, { "boost_bass", at::boost_bass }, { "boost_middle", at::boost_middle }, { "boost_treble", at::boost_treble }, { "reverb", at::reverb },
                            { "volume", at::volume }, { "bass", at::bass }, { "treble", at::treble }, { "master", at::master }, { "presence", at::presence } },
                          {},
                          { { PedalLayout::powerControl, at::powerToggle }, { "boost", at::boostToggle } },
                          { { at::lampLight, [] { return 1.0f; } } },
                          at::body };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<Protesto> (state, slotAndID); } };
}

dsp::ProtestoCircuit::Controls Protesto::getControls() const
{
    return { knob (0), knob (1), knob (2), knob (3), knob (4), knob (5), knob (6), knob (7), knob (8), knob (9), knob (10), boost > 0.5f, getSpeaker() };
}

int Protesto::getSwitches() const
{
    return 2 * getSpeakerChanges() + (boost > 0.5f ? 1 : 0);
}
}
