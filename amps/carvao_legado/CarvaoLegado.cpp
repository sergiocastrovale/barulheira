#include "CarvaoLegado.h"
#include "CarvaoLegadoAssets.h"
#include "CarvaoLegadoLayout.h"

namespace barulheira
{
CarvaoLegado::CarvaoLegado (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "drive", "volume", "bass", "middle", "treble", "presence", "clean_volume", "clean_bass", "clean_middle", "clean_treble", "reverb" }),
      cleanPresence (raw ("clean_presence")), lead (raw ("lead"))
{
}

AmpType CarvaoLegado::type()
{
    return { "carvao_legado", "Carvão Legado", juce::Colour (0xffc8322c), "v30_4x12",
             [] (ParameterList& p)
             {
                 p.percent ("drive",          "Drive",          60.0f);
                 p.percent ("volume",         "Volume",         45.0f);
                 p.percent ("bass",           "Bass",           50.0f);
                 p.percent ("middle",         "Middle",         60.0f);
                 p.percent ("treble",         "Treble",         55.0f);
                 p.percent ("presence",       "Presence",       50.0f);
                 p.onOff   ("lead",           "Lead",           true);
                 p.percent ("clean_volume",   "Clean Volume",   50.0f);
                 p.percent ("clean_bass",     "Clean Bass",     45.0f);
                 p.percent ("clean_middle",   "Clean Middle",   50.0f);
                 p.percent ("clean_treble",   "Clean Treble",   55.0f);
                 p.onOff   ("clean_presence", "Clean Presence", false);
                 p.percent ("reverb",         "Reverb",         15.0f);
             },
             []() -> PedalLayout
             {
                 namespace at = carvao_legado_layout;

                 return { .enclosure = Artwork (CarvaoLegadoAssets::getNamedResource, "enclosure.png"),
                          .knobs = { { "drive", at::drive }, { "volume", at::volume }, { "bass", at::bass }, { "middle", at::middle }, { "treble", at::treble }, { "presence", at::presence },
                                     { "clean_volume", at::clean_volume }, { "clean_bass", at::clean_bass }, { "clean_middle", at::clean_middle }, { "clean_treble", at::clean_treble },
                                     { "reverb", at::reverb } },
                          .box = at::body,
                          .knobStyle = PedalLayout::KnobStyle::cream,
                          .pictures = Artwork (CarvaoLegadoAssets::getNamedResource, "switches.png"),
                          .painted = { { PedalLayout::powerControl, at::powerArea, at::powerPicture },
                                       { "clean_presence", at::clean_presenceArea, at::clean_presencePicture },
                                       { "lead", at::leadArea, at::leadPicture },
                                       { "lead", at::lightArea, at::lightPicture, PedalLayout::Painted::Kind::light } },
                          .knobSize = at::knobSize };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<CarvaoLegado> (state, slotAndID); },
             "TWO-CHANNEL ROCK HEAD, 100 W" };
}

dsp::CarvaoLegadoCircuit::Controls CarvaoLegado::getControls() const
{
    return { knob (0), knob (1), knob (2), knob (3), knob (4), knob (5), knob (6), knob (7), knob (8), knob (9), cleanPresence > 0.5f,
             knob (10), lead > 0.5f, getSpeaker() };
}

int CarvaoLegado::getSwitches() const
{
    return 4 * getSpeakerChanges() + (cleanPresence > 0.5f ? 2 : 0) + (lead > 0.5f ? 1 : 0);
}
}
