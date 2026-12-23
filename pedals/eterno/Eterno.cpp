#include "Eterno.h"
#include "EternoAssets.h"
#include "EternoLayout.h"

namespace barulheira
{
namespace
{
    constexpr auto quickly = 0.010, slowIn = 0.200, slowOut = 1.0, across = 0.050, doubleTap = 0.4;         // seconds
}

Eterno::Eterno (ParameterState& state) : Pedal (state, "eterno")
{
}

PedalType Eterno::type()
{
    return { "eterno", "Eterno", juce::Colour (0xff8fa0a8), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",    "On",    false);
                 p.percent ("level", "Level", 60.0f);
                 p.choice  ("mode",  "Mode",  { "Fast", "Slow", "Latch" }, 2);
                 p.onOff   ("hold",  "Hold",  false);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Eterno> (state); } };
}

void Eterno::prepareEffect()
{
    tools = std::make_unique<HeldSound::Tools> (sampleRate);
    for (auto& s : sounds)
        s.prepare (*tools);
    for (auto& p : past)
        p.prepare (tools->memory());
    wetGain.reset (sampleRate, 0.030);
}

void Eterno::resetEffect()
{
    for (auto& s : sounds)
        s.stop();
    for (auto& p : past)
        p.reset();

    // A switch that is on already does not count as a press: there is nothing to hold yet.
    wasOn = hold > 0.5f;
    waiting = false;
    sounding = false;
    sincePress = std::numeric_limits<int>::max();
    wetGain.setCurrentAndTargetValue (levelGain());
}

void Eterno::leave (double seconds)
{
    waiting = false;
    for (auto& s : sounds)
        if (s.isBusy())
            s.leave ((float) (seconds * sampleRate));
}

/** Holds the present sound with the first place that is free. If there is none, the quietest one has to hurry. */
void Eterno::holdNow()
{
    const auto free = std::find_if (sounds.begin(), sounds.end(), [] (const HeldSound& s) { return ! s.isBusy(); });
    waiting = free == sounds.end();

    if (waiting)
        std::min_element (sounds.begin(), sounds.end(), [] (const HeldSound& a, const HeldSound& b) { return a.getGain() < b.getGain(); })->leave ((float) (quickly * sampleRate));
    else
        free->hold (past, (float) ((juce::roundToInt (mode.load()) == slow ? slowIn : juce::roundToInt (mode.load()) == latch ? across : quickly) * sampleRate));
}

void Eterno::listenToSwitch()
{
    const auto isOn = hold > 0.5f, pressed = isOn != wasOn;
    const auto current = juce::roundToInt (mode.load());
    wasOn = isOn;

    if (current == latch)
    {
        if (! pressed)
            return;

        leave (across);
        const auto twice = (double) sincePress < doubleTap * sampleRate;
        sincePress = twice ? std::numeric_limits<int>::max() : 0;
        if (! twice)
            holdNow();
    }
    else if (! isOn)
        leave (current == slow ? slowOut : quickly);
    else if (pressed)
        holdNow();
}

void Eterno::processEffect (juce::AudioBuffer<float>& buffer)
{
    listenToSwitch();
    wetGain.setTargetValue (levelGain());
    const auto used = buffer.getNumChannels();

    for (int i = 0; i < buffer.getNumSamples(); ++i)
    {
        if (waiting)
            holdNow();

        std::array<float, 2> held {};
        for (auto& s : sounds)
            if (s.isBusy())
            {
                const auto [left, right] = s.next();
                held[0] += left;
                held[1] += right;
            }

        const auto gain = wetGain.getNextValue();
        for (int side = 0; side < 2; ++side)
            past[(size_t) side].push (buffer.getSample (juce::jmin (side, used - 1), i));
        for (int ch = 0; ch < used; ++ch)
            buffer.addSample (ch, i, gain * held[(size_t) ch]);
    }

    sincePress = juce::jmin (sincePress + buffer.getNumSamples(), (juce::int64) std::numeric_limits<int>::max());
    sounding = std::any_of (sounds.begin(), sounds.end(), [] (const HeldSound& s) { return s.isBusy(); });
}

PedalLayout Eterno::createLayout()
{
    namespace at = eterno_layout;

    return { juce::ImageCache::getFromMemory (EternoAssets::enclosure_png, EternoAssets::enclosure_pngSize),
             { { "level", at::level } },
             { { "on", at::bypassSwitch, at::bypassLed, [] { return 1.0f; } }, { "hold", at::holdSwitch, at::holdLed, [this] { return sounding ? 1.0f : 0.0f; } } },
             { { "mode", at::modeToggle } } };
}
}
