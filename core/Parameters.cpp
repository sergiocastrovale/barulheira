#include "Parameters.h"

namespace barulheira
{
ParameterList::ParameterList (juce::String groupID, juce::String groupName)
    : prefix (std::move (groupID)), title (std::move (groupName)),
      group (std::make_unique<juce::AudioProcessorParameterGroup> (prefix.isEmpty() ? juce::String ("main") : prefix,
                                                                  title.isEmpty() ? juce::String ("Main") : title, "|"))
{
}

void ParameterList::onOff (const juce::String& id, const juce::String& label, bool on)
{
    group->addChild (std::make_unique<juce::AudioParameterBool> (idFor (id), nameFor (label), on));
}

void ParameterList::choice (const juce::String& id, const juce::String& label, const juce::StringArray& choices, int defaultIndex)
{
    group->addChild (std::make_unique<juce::AudioParameterChoice> (idFor (id), nameFor (label), choices, defaultIndex));
}

void ParameterList::number (const juce::String& id, const juce::String& label, juce::NormalisableRange<float> range, float defaultValue,
                            const juce::String& unit, std::function<juce::String (float)> toText)
{
    group->addChild (std::make_unique<juce::AudioParameterFloat> (
        idFor (id), nameFor (label), std::move (range), defaultValue,
        juce::AudioParameterFloatAttributes()
            .withLabel (unit)
            .withStringFromValueFunction ([toText = std::move (toText)] (float v, int) { return toText (v); })));
}

void ParameterList::percent (const juce::String& id, const juce::String& label, float defaultPercent)
{
    number (id, label, { 0.0f, 100.0f, 0.1f }, defaultPercent, "%", [] (float v) { return juce::String (juce::roundToInt (v)); });
}

void ParameterList::decibels (const juce::String& id, const juce::String& label, float low, float high, float defaultDb)
{
    number (id, label, { low, high, 0.1f }, defaultDb, "dB", [] (float v)
    {
        const auto rounded = std::abs (v) < 0.05f ? 0.0f : v;
        return (rounded > 0.0f ? "+" : "") + juce::String (rounded, 1);
    });
}

void ParameterList::hertz (const juce::String& id, const juce::String& label, float low, float high, float defaultHz)
{
    // Equal knob travel per octave.
    number (id, label,
            { low, high,
              [] (float a, float b, float x) { return a * std::pow (b / a, x); },
              [] (float a, float b, float v) { return std::log (v / a) / std::log (b / a); } },
            defaultHz, "Hz", [] (float v) { return juce::String (juce::roundToInt (v)); });
}

void ParameterList::milliseconds (const juce::String& id, const juce::String& label, float low, float high, float defaultMs)
{
    number (id, label, { low, high, 0.1f }, defaultMs, "ms", [] (float v) { return juce::String (v, 1); });
}
}
