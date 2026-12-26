#include "Feitio.h"
#include "FeitioAssets.h"
#include "FeitioLayout.h"

namespace barulheira
{
Feitio::Feitio (ParameterState& state) : Pedal (state, "feitio")
{
}

PedalType Feitio::type()
{
    return { "feitio", "Feitio", juce::Colour (0xffb06cc0), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",          "On",          false);
                 p.percent ("time",        "Time",        55.0f);
                 p.percent ("mix",         "Mix",         45.0f);
                 p.percent ("length",      "Length",      100.0f);
                 p.percent ("wet_modify",  "Wet Modify",  45.0f);
                 p.percentAs ("clock",     "Clock",       80.0f, "kHz", [] (float knob) { return 0.001 * clockRate (knob); });
                 p.percent ("loop_modify", "Loop Modify", 72.0f);
                 p.choice  ("wet_mode",    "Wet Mode",    { "Reverb", "Delay", "Slip" }, 0);
                 p.choice  ("routing",     "Routing",     { "In", "In + Loop", "Loop" }, 0);
                 p.choice  ("loop_mode",   "Loop Mode",   { "Env", "Tape", "Stretch" }, 1);
                 p.onOff   ("freeze",      "Freeze",      false);
                 p.onOff   ("spread",      "Spread",      true);
                 p.onOff   ("overdub",     "Overdub",     false);
                 p.onOff   ("wet_on",      "Wet On",      true);
                 p.onOff   ("loop_on",     "Loop On",     false);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Feitio> (state); },
             "AMBIENCE + MICRO-LOOPER" };
}

double Feitio::clockRate (float knob)
{
    // The last MIDI value of every step, and thousands of ticks per second.
    static constexpr std::array<std::pair<int, int>, 11> steps { { { 4, 2 }, { 16, 3 }, { 28, 4 }, { 40, 6 }, { 53, 8 }, { 69, 12 }, { 83, 16 }, { 95, 24 }, { 109, 32 }, { 121, 48 }, { 127, 64 } } };

    for (auto [last, thousands] : steps)
        if (juce::roundToInt (knob * 127.0f) <= last)
            return 1000.0 * thousands;

    return 64000.0;
}

Ambience::Settings Feitio::wetSettings() const
{
    return { time * 0.01f, wetModify * 0.01f, juce::roundToInt (wetMode.load()), wetOn > 0.5f, freeze > 0.5f, spread > 0.5f };
}

MicroLooper::Settings Feitio::loopSettings() const
{
    return { length * 0.01f, loopModify * 0.01f, juce::roundToInt (loopMode.load()), loopOn > 0.5f, overdub > 0.5f, spread > 0.5f };
}

/** Gives both channels their controls, and the times that do not depend on the clock. */
void Feitio::setClock()
{
    hertz = clockRate (clock * 0.01f);
    const auto fade = juce::jmax (16, juce::roundToInt (0.006 * hertz));
    ambience.setControls (wetSettings(), fade, 0.23 / hertz);
    looper.setControls (loopSettings(), fade, 0.17 / hertz);
}

void Feitio::prepareEffect()
{
    ambience.prepare();
    looper.prepare();
    dryGain.reset (sampleRate, 0.030);
    wetGain.reset (sampleRate, 0.030);
}

void Feitio::resetEffect()
{
    ambience.reset (wetSettings());
    looper.reset();
    setClock();
    phase = 0.0;
    result = lastResult = fromWet = fromLoop = rumble = {};
    history = {};
    envelope = 0.0f;

    const auto route = juce::roundToInt (routing.load());
    toWet = route == loopOnly ? 0.0f : 1.0f;
    inWet = route == input ? 0.0f : 1.0f;
    direct = route == input || wetOn < 0.5f ? 1.0f : 0.0f;
    dryGain.setCurrentAndTargetValue (juce::jmin (1.0f, 2.0f - 0.02f * mix));
    wetGain.setCurrentAndTargetValue (juce::jmin (1.0f, 0.02f * mix));
}

Feitio::Frame Feitio::tick (Frame clean, bool playing)
{
    // A loop that goes through the wet channel is only heard through it.
    const auto route = juce::roundToInt (routing.load());
    const auto step = (float) (1.0 / (0.006 * hertz));
    const auto follow = [step] (float& gain, bool open) { gain = juce::jlimit (0.0f, 1.0f, gain + (open ? step : -step)); };
    follow (toWet, route != loopOnly);
    follow (inWet, route != input);
    follow (direct, route == input || wetOn < 0.5f);

    // The looper also records the wet channel, whatever the routing.
    fromLoop = looper.tick ({ clean[0] + fromWet[0], clean[1] + fromWet[1] }, clean, playing);
    fromWet = ambience.tick ({ toWet * clean[0] + inWet * fromLoop[0], toWet * clean[1] + inWet * fromLoop[1] });

    return { fromWet[0] + direct * fromLoop[0], fromWet[1] + direct * fromLoop[1] };
}

void Feitio::processEffect (juce::AudioBuffer<float>& buffer)
{
    const auto used = buffer.getNumChannels();
    setClock();
    dryGain.setTargetValue (juce::jmin (1.0f, 2.0f - 0.02f * mix));
    wetGain.setTargetValue (juce::jmin (1.0f, 0.02f * mix));

    const auto advance = hertz / sampleRate;
    const auto steady = (float) (1.0 - std::exp (-juce::MathConstants<double>::twoPi * 12.0 / sampleRate));
    const auto attack = (float) (1.0 - std::exp (-1.0 / (0.002 * sampleRate))), release = (float) (1.0 - std::exp (-1.0 / (0.080 * sampleRate)));
    const auto threshold = juce::Decibels::decibelsToGain (-10.0f - 0.5f * loopModify);

    for (int i = 0; i < buffer.getNumSamples(); ++i)
    {
        auto loudest = 0.0f;

        for (int side = 0; side < 2; ++side)
        {
            // Loops that go on for ever must not collect an offset.
            const auto x = buffer.getSample (juce::jmin (side, used - 1), i);
            auto& offset = rumble[(size_t) side];
            offset += steady * (x - offset);
            auto& past = history[(size_t) side];
            past = { x - offset, past[0], past[1], past[2] };
            loudest = juce::jmax (loudest, std::abs (past[0]));
        }

        envelope += (loudest > envelope ? attack : release) * (loudest - envelope);
        phase += advance;

        while (phase >= 1.0)
        {
            phase -= 1.0;
            const auto since = (float) (phase / advance);           // in samples, between the last two but one
            const auto sampled = [&] (const std::array<float, 4>& h) { return dsp::Ring::between (h[0], h[1], h[2], h[3], since); };
            lastResult = result;
            result = tick ({ sampled (history[0]), sampled (history[1]) }, envelope > threshold);
        }

        const auto clean = dryGain.getNextValue(), wet = wetGain.getNextValue();
        Frame out;
        for (size_t side = 0; side < 2; ++side)
            out[side] = lastResult[side] + (float) phase * (result[side] - lastResult[side]);

        if (used == 1)
            out[0] = 0.5f * (out[0] + out[1]);

        for (int ch = 0; ch < used; ++ch)
            buffer.setSample (ch, i, clean * buffer.getSample (ch, i) + wet * out[(size_t) ch]);
    }
}

PedalLayout Feitio::createLayout()
{
    namespace at = feitio_layout;
    using Kind = PedalLayout::Painted::Kind;

    return { .enclosure = juce::ImageCache::getFromMemory (FeitioAssets::enclosure_png, FeitioAssets::enclosure_pngSize),
             .knobs = { { "time",       at::time },       { "mix",   at::mix },   { "length",      at::length },
                        { "wet_modify", at::wet_modify }, { "clock", at::clock }, { "loop_modify", at::loop_modify } },
             .knobStyle = PedalLayout::KnobStyle::lilac,
             .pictures = juce::ImageCache::getFromMemory (FeitioAssets::switches_png, FeitioAssets::switches_pngSize),
             .painted = { { "wet_mode",  at::wet_modeArea,  at::wet_modePicture,  Kind::rotary },
                          { "routing",   at::routingArea,   at::routingPicture,   Kind::rotary },
                          { "loop_mode", at::loop_modeArea, at::loop_modePicture, Kind::rotary },
                          { "freeze",  at::freezeArea,  at::freezePicture },
                          { "spread",  at::spreadArea,  at::spreadPicture },
                          { "overdub", at::overdubArea, at::overdubPicture },
                          { "wet_on",  at::wet_onArea,  at::wet_onPicture,  Kind::foot },
                          { "loop_on", at::loop_onArea, at::loop_onPicture, Kind::foot },
                          { "wet_on",  at::wetLightArea,    at::wetLightPicture,    Kind::light },
                          { "freeze",  at::freezeLightArea, at::freezeLightPicture, Kind::light },
                          { "loop_on", at::loopLightArea,   at::loopLightPicture,   Kind::light } } };
}
}
