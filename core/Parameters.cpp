#include "Parameters.h"

namespace barulheira
{
void turn (juce::RangedAudioParameter& parameter, float value)
{
    parameter.beginChangeGesture();
    parameter.setValueNotifyingHost (value);
    parameter.endChangeGesture();
}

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

void ParameterList::percentAs (const juce::String& id, const juce::String& label, float defaultPercent, const juce::String& unit, double (*toNumber) (float))
{
    const auto toText = [toNumber] (float v, int)
    {
        const auto x = toNumber (0.01f * v), size = std::abs (x);
        return std::isfinite (x) ? juce::String (x, size > 0.0 && size < 0.995 ? 2 : size < 9.95 ? 1 : 0) : juce::String ("off");
    };

    // The closest position of the knob, wherever that is.
    const auto toValue = [toNumber] (const juce::String& text)
    {
        const auto wanted = text.getDoubleValue();
        const auto distance = [&] (float percent) { return std::abs (toNumber (0.01f * percent) - wanted); };
        auto best = 0.0f;

        if (! text.containsIgnoreCase ("off"))
            for (int i = 1; i <= 1000; ++i)
                if (distance (0.1f * (float) i) < distance (best))
                    best = 0.1f * (float) i;

        return best;
    };

    group->addChild (std::make_unique<juce::AudioParameterFloat> (
        idFor (id), nameFor (label), juce::NormalisableRange<float> (0.0f, 100.0f, 0.1f), defaultPercent,
        juce::AudioParameterFloatAttributes().withLabel (unit).withStringFromValueFunction (toText).withValueFromStringFunction (toValue)));
}

void ParameterList::decibels (const juce::String& id, const juce::String& label, float low, float high, float defaultDb)
{
    number (id, label, { low, high, 0.1f }, defaultDb, "dB", [] (float v)
    {
        const auto rounded = std::abs (v) < 0.05f ? 0.0f : v;
        return (rounded > 0.0f ? "+" : "") + juce::String (rounded, 1);
    });
}

namespace
{
/** Equal knob travel per octave. */
juce::NormalisableRange<float> octaves (float low, float high)
{
    return { low, high,
             [] (float a, float b, float x) { return a * std::pow (b / a, x); },
             [] (float a, float b, float v) { return std::log (v / a) / std::log (b / a); } };
}
}

void ParameterList::hertz (const juce::String& id, const juce::String& label, float low, float high, float defaultHz)
{
    number (id, label, octaves (low, high), defaultHz, "Hz", [] (float v) { return juce::String (juce::roundToInt (v)); });
}

void ParameterList::centimetres (const juce::String& id, const juce::String& label, float low, float high, float defaultCm)
{
    number (id, label, octaves (low, high), defaultCm, "cm", [] (float v) { return juce::String (v, 1); });
}

void ParameterList::milliseconds (const juce::String& id, const juce::String& label, float low, float high, float defaultMs)
{
    number (id, label, { low, high, 0.1f }, defaultMs, "ms", [] (float v) { return juce::String (v, 1); });
}

void ParameterList::semitones (const juce::String& id, const juce::String& label, int low, int high, int defaultValue)
{
    number (id, label, { (float) low, (float) high, 1.0f }, (float) defaultValue, "st", [] (float v)
    {
        const auto whole = juce::roundToInt (v);
        return (whole > 0 ? "+" : "") + juce::String (whole);
    });
}

void ParameterList::pan (const juce::String& id, const juce::String& label)
{
    const auto toText = [] (float v, int)
    {
        const auto percent = juce::roundToInt (v);
        return percent == 0 ? juce::String ("C") : juce::String (std::abs (percent)) + (percent < 0 ? " L" : " R");
    };
    const auto toValue = [] (const juce::String& text)
    {
        const auto number = text.retainCharacters ("-.0123456789").getFloatValue();
        return text.containsIgnoreCase ("l") ? -std::abs (number) : number;
    };

    group->addChild (std::make_unique<juce::AudioParameterFloat> (
        idFor (id), nameFor (label), juce::NormalisableRange<float> (-100.0f, 100.0f, 1.0f), 0.0f,
        juce::AudioParameterFloatAttributes().withStringFromValueFunction (toText).withValueFromStringFunction (toValue)));
}
}
