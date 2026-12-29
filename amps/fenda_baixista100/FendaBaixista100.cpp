#include "FendaBaixista100.h"
#include "FendaBaixista100Assets.h"
#include "FendaBaixista100Layout.h"

namespace barulheira
{
FendaBaixista100::FendaBaixista100 (ParameterState& state, const juce::String& slotAndID)
    : CircuitStage (state, slotAndID, { "volume", "treble", "middle", "bass", "bass_volume", "bass_treble", "bass_bass", "master" }),
      bright (raw ("bright")), deep (raw ("deep")), input (raw ("input"))
{
}

AmpType FendaBaixista100::type()
{
    return { "fenda_baixista100", "Fenda Baixista 100", juce::Colour (0xff35a0c8), "g12m_4x12",
             [] (ParameterList& p)
             {
                 p.percent ("volume",      "Volume",        45.0f);
                 p.percent ("treble",      "Treble",        60.0f);
                 p.percent ("middle",      "Middle",        50.0f);
                 p.percent ("bass",        "Bass",          40.0f);
                 p.onOff   ("bright",      "Bright",        false);
                 p.percent ("bass_volume", "Bass Volume",   45.0f);
                 p.percent ("bass_treble", "Bass Treble",   60.0f);
                 p.percent ("bass_bass",   "Bass Bass",     40.0f);
                 p.onOff   ("deep",        "Deep",          false);
                 p.percent ("master",      "Master Volume", 80.0f);
                 p.choice  ("input",       "Input", { "Bass 1", "Bass 2", "Normal 1", "Normal 2" }, dsp::FendaBaixista100Circuit::normal1);
             },
             []() -> PedalLayout
             {
                 namespace at = fenda_baixista100_layout;
                 using Kind = PedalLayout::Painted::Kind;
                 using Circuit = dsp::FendaBaixista100Circuit;

                 return { .enclosure = Artwork (FendaBaixista100Assets::getNamedResource, "enclosure.png"),
                          .knobs = { { "bass_volume", at::bass_volume }, { "bass_treble", at::bass_treble }, { "bass_bass", at::bass_bass },
                                     { "volume", at::volume }, { "treble", at::treble }, { "middle", at::middle }, { "bass", at::bass },
                                     { "master", at::master } },
                          .box = at::body,
                          .knobStyle = PedalLayout::KnobStyle::skirt,
                          .pictures = Artwork (FendaBaixista100Assets::getNamedResource, "switches.png"),
                          .painted = { { PedalLayout::powerControl, at::powerArea, at::powerPicture },
                                       { "deep", at::deepArea, at::deepPicture },
                                       { "bright", at::brightArea, at::brightPicture },
                                       { "input", at::bass1Area, at::bass1Picture, Kind::button, { { "input", Circuit::bass1 } }, at::bass1Reach },
                                       { "input", at::bass2Area, at::bass2Picture, Kind::button, { { "input", Circuit::bass2 } }, at::bass2Reach },
                                       { "input", at::normal1Area, at::normal1Picture, Kind::button, { { "input", Circuit::normal1 } }, at::normal1Reach },
                                       { "input", at::normal2Area, at::normal2Picture, Kind::button, { { "input", Circuit::normal2 } }, at::normal2Reach } },
                          .knobSize = at::knobSize };
             },
             [] (ParameterState& state, const juce::String& slotAndID) -> std::unique_ptr<Amp> { return std::make_unique<FendaBaixista100> (state, slotAndID); },
             "TWO-CHANNEL BASS HEAD, 100 W" };
}

dsp::FendaBaixista100Circuit::Controls FendaBaixista100::getControls() const
{
    // The Bass channel has no Middle knob. A resistor is in its place.
    return { { knob (0), knob (1), knob (2), knob (3) }, { knob (4), knob (5), 0.0, knob (6) }, bright > 0.5f, deep > 0.5f, knob (7),
             juce::roundToInt (input.load()), getSpeaker() };
}

int FendaBaixista100::getSwitches() const
{
    return 16 * getSpeakerChanges() + (bright > 0.5f ? 8 : 0) + (deep > 0.5f ? 4 : 0) + juce::roundToInt (input.load());
}
}
