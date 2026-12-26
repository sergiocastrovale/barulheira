#include "Nuvens.h"
#include "NuvensAssets.h"
#include "NuvensLayout.h"

namespace barulheira
{
Nuvens::Nuvens (ParameterState& state)
    : Pedal (state, "nuvens"),
      knobs { &raw ("position"), &raw ("size"), &raw ("pitch"), &raw ("gain"), &raw ("density"), &raw ("texture"), &raw (jobs[0]), &raw (jobs[1]), &raw (jobs[2]), &raw (jobs[3]) }
{
}

PedalType Nuvens::type()
{
    return { "nuvens", "Nuvens", juce::Colour (0xff1f9aa0), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",        "On",            false);
                 p.onOff   ("freeze",    "Freeze",        false);
                 p.percent ("position",  "Position",      25.0f);
                 p.percent ("size",      "Size",          60.0f);
                 p.percentAs ("pitch",   "Pitch",         50.0f, "st", [] (float knob) { return nuvens::Module::semitones (knob); });
                 p.percentAs ("gain",    "In Gain",       65.0f, "dB", [] (float knob) { return juce::Decibels::gainToDecibels (nuvens::Module::amplification (knob)); });
                 p.percent ("density",   "Density",       70.0f);
                 p.percent ("texture",   "Texture",       70.0f);
                 p.percent ("blend",     "Dry/Wet",       50.0f);
                 p.percent ("spread",    "Stereo Spread", 50.0f);
                 p.percent ("feedback",  "Feedback",      20.0f);
                 p.percent ("reverb",    "Reverb",        30.0f);
                 p.choice  ("function",  "Blend Knob",    { "Dry/Wet", "Stereo Spread", "Feedback", "Reverb" }, 0);
                 p.choice  ("mode",      "Mode",          { "Granular", "Stretch", "Looping Delay", "Spectral" }, 0);
                 p.choice  ("quality",   "Memory",        { "1 s Stereo", "2 s Mono", "4 s Stereo Lo-Fi", "8 s Mono Lo-Fi" }, 0);
                 p.choice  ("trigger",   "Trigger",       { "Nothing", "Every 4 Beats", "Every 2 Beats", "Every Beat", "Every Half Beat", "Every Quarter Beat" }, 0);
                 p.choice  ("random",    "Random Position", { "Nothing", "A Little", "A Lot" }, 0);
                 p.choice  ("level",     "Level",         { "Guitar", "Synthesizer" }, 0);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Nuvens> (state); },
             "TEXTURE SYNTHESIZER" };
}

nuvens::Module::Controls Nuvens::getControls() const
{
    const auto at = [this] (size_t i) { return knobs[i]->load() * 0.01; };
    return { at (0), at (1), at (2), at (3), at (4), at (5), at (6), at (7), at (8), at (9), freeze > 0.5f,
             (nuvens::Module::Mode) juce::roundToInt (mode.load()), (nuvens::Module::Quality) juce::roundToInt (quality.load()), level < 0.5f,
             std::array { 0.0, 0.04, 0.25 }[(size_t) juce::roundToInt (random.load())] };
}

void Nuvens::prepareEffect()
{
    module.prepare (sampleRate, getControls());
    setEffectLatency (module.getDelay());
}

void Nuvens::resetEffect()
{
    module.reset (getControls());
    beat = 0.0;
    lastPulse = -1.0;
}

/** Frozen, or with a lot of feedback, it never ends. */
double Nuvens::secondsOfEchoes() const
{
    return freeze > 0.5f || knobs[8]->load() > 85.0f ? 0.0 : 20.0;
}

/** Whether a note of the clock in the socket TRIG starts with this sample. */
bool Nuvens::isTrigger (double beatsPerSample)
{
    constexpr std::array<double, 6> beats { 0.0, 4.0, 2.0, 1.0, 0.5, 0.25 };
    const auto length = beats[(size_t) juce::roundToInt (clock.load())];
    const auto here = beat + 0.5 * beatsPerSample;
    beat += beatsPerSample;

    if (length <= 0.0)
        return false;

    const auto note = std::floor (here / length);
    return ! juce::exactlyEqual (std::exchange (lastPulse, note), note);
}

void Nuvens::processEffect (juce::AudioBuffer<float>& buffer)
{
    module.setControls (getControls());

    // It follows the song, and goes on in the same tempo when that stands still.
    const auto beatsPerSample = (transport.beatsPerMinute > 0.0 ? transport.beatsPerMinute : 120.0) / 60.0 / sampleRate;
    if (transport.playing)
        beat = transport.beat;

    auto* left = buffer.getWritePointer (0);
    auto* right = buffer.getNumChannels() > 1 ? buffer.getWritePointer (1) : nullptr;

    for (int i = 0; i < buffer.getNumSamples(); ++i)
    {
        if (isTrigger (beatsPerSample))
            module.trigger();

        std::array<double, 2> volts { left[i], right != nullptr ? right[i] : left[i] };
        module.process (volts[0], right != nullptr ? &volts[1] : nullptr);
        left[i] = (float) volts[0];
        if (right != nullptr)
            right[i] = (float) volts[1];
    }
}

/** They show the level: green, green, yellow, red. For three seconds after a push on the button the chosen job of the knob Blend, and
    for three seconds after a turn of the knob how far each of the four is up. In silence the module leaves them dark, but here the chosen
    job stays lit. */
float Nuvens::brightness (int lamp, Light light)
{
    const auto now = juce::Time::getMillisecondCounter();
    std::array<float, 4> values;
    for (size_t i = 0; i < values.size(); ++i)
        values[i] = (float) knob (jobs[i]);
    const auto job = juce::roundToInt (function.load());

    if (lamps.job < 0)
        lamps = { values, job };
    if (lamps.values != values)
        lamps = { values, job, Lamps::amounts, now };
    if (lamps.job != job)
        lamps = { values, job, Lamps::chosen, now };
    if (now - lamps.since > 3000)
        lamps.show = Lamps::level;

    const auto green = light == Light::green;

    if (lamps.show == Lamps::amounts)
        return green ? values[(size_t) lamp] : 0.0f;

    const auto meter = lamps.show == Lamps::level ? module.getMeter() : 0.0f;
    if (meter <= 0.0f)
        return green && lamp == job ? 1.0f : 0.0f;

    return green == (lamp < 2) ? juce::jlimit (0.0f, 1.0f, 4.0f * meter - (float) lamp) : 0.0f;
}

PedalLayout Nuvens::createLayout()
{
    namespace at = nuvens_layout;
    using Kind = PedalLayout::Painted::Kind;
    using Style = PedalLayout::KnobStyle;

    // The third and the fourth lamp have two colours, whose pictures are beside each other.
    const auto lamp = [this] (int number, juce::Rectangle<float> area, int picture, Light light)
    {
        const auto next = light == Light::green ? 0 : 2 * juce::roundToInt (area.getWidth()) + 8;
        return PedalLayout::Painted { .control = "function", .area = area, .picture = picture + next, .kind = Kind::light,
                                      .brightness = [this, number, light] { return brightness (number, light); } };
    };

    return { .enclosure = juce::ImageCache::getFromMemory (NuvensAssets::enclosure_png, NuvensAssets::enclosure_pngSize),
             .knobs = { { "position", at::position, Style::magenta }, { "size", at::size, Style::teal }, { "pitch", at::pitch, Style::pearl },
                        { "gain", at::gain, Style::smallMagenta }, { "density", at::density, Style::smallMagenta }, { "texture", at::texture, Style::smallTeal },
                        { jobs[0], at::blend, Style::smallPearl, "function", 0 }, { jobs[1], at::blend, Style::smallPearl, "function", 1 },
                        { jobs[2], at::blend, Style::smallPearl, "function", 2 }, { jobs[3], at::blend, Style::smallPearl, "function", 3 } },
             .pictures = juce::ImageCache::getFromMemory (NuvensAssets::switches_png, NuvensAssets::switches_pngSize),
             .painted = { { "freeze", at::freezeArea, at::freezePicture },
                          lamp (0, at::lamp1Area, at::lamp1Picture, Light::green), lamp (1, at::lamp2Area, at::lamp2Picture, Light::green),
                          lamp (2, at::lamp3Area, at::lamp3Picture, Light::green), lamp (2, at::lamp3Area, at::lamp3Picture, Light::other),
                          lamp (3, at::lamp4Area, at::lamp4Picture, Light::green), lamp (3, at::lamp4Area, at::lamp4Picture, Light::other),
                          { "function", at::nextArea, at::nextPicture, Kind::next },
                          { "on", at::onArea, at::onPicture } },
             .choices = { { "mode", "Mode" }, { "quality", "Memory" }, { "trigger", "Clock in the socket TRIG" }, { "random", "Random voltage in the socket POS" }, { "level", "Level that it gets" } } };
}
}
