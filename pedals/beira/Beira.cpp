#include "Beira.h"
#include "BeiraAssets.h"
#include "BeiraLayout.h"
#include "NoteLength.h"

namespace barulheira
{
Beira::Beira (ParameterState& state) : CircuitStage (state, "beira", { "level", "delay", "feedback", "intensity", "frequency", "balance" })
{
}

PedalType Beira::type()
{
    return { "beira", "Beira", juce::Colour (0xff3d4f74), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",           "On",             false);
                 p.percent ("level",        "Level",          9.0f);
                 p.percentAs ("delay",      "Delay",          34.0f, "ms", [] (float knob) { return (double) BeiraCircuit::milliseconds (knob); });
                 p.percent ("feedback",     "Feedback",       30.0f);
                 p.onOff   ("feedback_inv", "Invert Feedback", false);
                 p.choice  ("low",          "Low Filter",     { "Flat", "125 Hz", "250 Hz", "500 Hz" }, 0);
                 p.choice  ("high",         "High Filter",    { "Flat", "8 kHz", "4 kHz", "2 kHz" }, 0);
                 p.choice  ("waveform",     "Waveform",       { "Triangle", "Square", "Random", "Envelope" }, 0);
                 p.percent ("intensity",    "Intensity",      0.0f);
                 p.percentAs ("frequency",  "Frequency",      50.0f, "Hz", [] (float knob) { return BeiraCircuit::oscillatorHertz (knob); });
                 p.percent ("balance",      "Balance",        35.0f);
                 p.onOff   ("output_inv",   "Invert Echoes",  false);
                 p.choice  ("attenuator",   "Output Attenuator", { "+4 dB", "-10 dB", "-20 dB" }, 1);
                 p.onOff   ("sync",         "Sync",           false);
                 p.onOff   ("hold",         "Hold",           false);
                 p.onOff   ("stereo",       "Stereo",         false);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Beira> (state); },
             "DIGITAL DELAY" };
}

BeiraCircuit::Controls Beira::getControls() const
{
    return { knob (0), knob (2), knob (3), knob (4), knob (5), secondsAt (knob (1)), chosen (low), chosen (high), chosen (waveform), chosen (attenuator),
             isOn (feedbackInverted), isOn (outputInverted), isOn (hold), isOn (stereo) };
}

/** A new tempo moves the delay like a switch. */
int Beira::getSwitches() const
{
    auto all = 0;
    for (const auto* choice : { &low, &high, &waveform, &attenuator })
        all = 4 * all + chosen (*choice);
    for (const auto* button : { &feedbackInverted, &outputInverted, &hold, &stereo })
        all = 2 * all + (isOn (*button) ? 1 : 0);

    return all + (follows() ? 4096 * juce::roundToInt (100.0 * transport.beatsPerMinute) : 0);
}

double Beira::secondsAt (double position) const
{
    const auto seconds = 0.001 * BeiraCircuit::milliseconds (position);
    if (! follows())
        return seconds;

    // Not in whole milliseconds: that would drift away from the song.
    const auto beat = 60.0 / transport.beatsPerMinute;
    return beat * nearestNote (juce::jmax (0.001, seconds) / beat, 0.0, 0.001 * BeiraCircuit::milliseconds (1.0) / beat);
}

/** Beyond a point the echoes grow by themselves, and what the memory holds would never end. */
double Beira::secondsOfEchoes() const
{
    return isOn (hold) || knob (2) > 0.70 ? 0.0 : 15.0;
}

void Beira::observe (BeiraCircuit& unit)
{
    peak = juce::jmax ((float) unit.takeLevel(), peak.load() * 0.9f);
    swing = unit.swingsUp();
    timed = follows() ? juce::roundToInt (1000.0 * secondsAt (knob (1))) : 0;
}

PedalLayout Beira::createLayout()
{
    namespace at = beira_layout;
    using Kind = PedalLayout::Painted::Kind;
    using Style = PedalLayout::KnobStyle;

    PedalLayout layout { .enclosure = juce::ImageCache::getFromMemory (BeiraAssets::enclosure_png, BeiraAssets::enclosure_pngSize),
                         .knobs = { { "level", at::level, Style::chalk }, { "delay", at::delay }, { "feedback", at::feedback },
                                    { .control = "waveform", .centre = at::waveform, .turn = at::waveformTurn },
                                    { "intensity", at::intensity }, { "frequency", at::frequency }, { "balance", at::balance } },
                         .knobStyle = Style::lemon,
                         .pictures = juce::ImageCache::getFromMemory (BeiraAssets::switches_png, BeiraAssets::switches_pngSize),
                         .painted = { { "feedback_inv", at::feedback_invArea, at::feedback_invPicture },
                                      { "low",  at::lowArea,  at::lowPicture,  Kind::next },
                                      { "high", at::highArea, at::highPicture, Kind::next },
                                      { "output_inv", at::output_invArea, at::output_invPicture },
                                      { "attenuator", at::attenuatorArea, at::attenuatorPicture, Kind::rotary },
                                      { "sync",   at::syncArea,   at::syncPicture,   Kind::foot },
                                      { "hold",   at::holdArea,   at::holdPicture,   Kind::foot },
                                      { "stereo", at::stereoArea, at::stereoPicture, Kind::foot },
                                      { "on",     at::onArea,     at::onPicture,     Kind::foot },
                                      { "sync",   at::syncLightArea,   at::syncLightPicture,   Kind::light },
                                      { "hold",   at::holdLightArea,   at::holdLightPicture,   Kind::light },
                                      { "stereo", at::stereoLightArea, at::stereoLightPicture, Kind::light },
                                      { "on",     at::lightArea,       at::lightPicture,       Kind::light },
                                      { .control = "intensity", .area = at::swingArea, .picture = at::swingPicture, .kind = Kind::light, .brightness = [this] { return swing ? 1.0f : 0.0f; } } },
                         .readouts = { { at::display, 4, juce::Colour (0xffe6e92a), [this] { return timed > 0 ? timed.load() : BeiraCircuit::milliseconds (0.01 * delay); } } } };

    const auto lamp = [&layout] (const juce::String& control, int value, juce::Rectangle<float> area, int picture)
    {
        layout.painted.push_back ({ .control = control, .area = area, .picture = picture, .kind = Kind::light, .values = { { control, value } } });
    };
    lamp ("low", 1, at::low125Area, at::low125Picture);
    lamp ("low", 2, at::low250Area, at::low250Picture);
    lamp ("low", 3, at::low500Area, at::low500Picture);
    lamp ("high", 1, at::high8Area, at::high8Picture);
    lamp ("high", 2, at::high4Area, at::high4Picture);
    lamp ("high", 3, at::high2Area, at::high2Picture);

    // The converters clip 3 dB above the 0 of the meter.
    const auto meter = [this, &layout] (float decibels, juce::Rectangle<float> area, int picture)
    {
        layout.painted.push_back ({ .control = "level", .area = area, .picture = picture, .kind = Kind::light,
                                    .brightness = [this, from = juce::Decibels::decibelsToGain (decibels - 3.0f)] { return peak >= from ? 1.0f : 0.0f; } });
    };
    meter (3.0f,   at::room3Area,  at::room3Picture);
    meter (0.0f,   at::room0Area,  at::room0Picture);
    meter (-5.0f,  at::room5Area,  at::room5Picture);
    meter (-10.0f, at::room10Area, at::room10Picture);
    meter (-15.0f, at::room15Area, at::room15Picture);
    meter (-20.0f, at::room20Area, at::room20Picture);
    return layout;
}
}
