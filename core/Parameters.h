#pragma once

#include <juce_audio_processors/juce_audio_processors.h>

namespace barulheira
{
using ParameterState = juce::AudioProcessorValueTreeState;

/** Moves a parameter as a hand would, so the DAW hears about it. The value is from 0 to 1. */
void turn (juce::RangedAudioParameter&, float value);

/** Declares the parameters of one pedal, or of the plugin itself.

    IDs become "<group>_<id>" and names "<Group> <Name>", so a DAW shows "Pelo Sustain".
    IDs are part of every saved project. Never change one after a release.
*/
class ParameterList
{
public:
    /** An empty group gives plain IDs and names. */
    ParameterList (juce::String groupID, juce::String groupName);

    void onOff (const juce::String& id, const juce::String& label, bool on);
    void choice (const juce::String& id, const juce::String& label, const juce::StringArray& choices, int defaultIndex);
    void percent (const juce::String& id, const juce::String& label, float defaultPercent);

    /** Stored as percent, but shown and typed as what it stands for, like milliseconds. toNumber gets 0...1.
        Infinity is shown as "off". */
    void percentAs (const juce::String& id, const juce::String& label, float defaultPercent, const juce::String& unit, double (*toNumber) (float));
    void decibels (const juce::String& id, const juce::String& label, float low, float high, float defaultDb);
    void hertz (const juce::String& id, const juce::String& label, float low, float high, float defaultHz);
    void centimetres (const juce::String& id, const juce::String& label, float low, float high, float defaultCm);
    void milliseconds (const juce::String& id, const juce::String& label, float low, float high, float defaultMs);

    /** Whole ones. */
    void semitones (const juce::String& id, const juce::String& label, int low, int high, int defaultValue);

    /** From -100, left, to 100, right. Shown as "30 L", "C" and "30 R". */
    void pan (const juce::String& id, const juce::String& label);

    std::unique_ptr<juce::AudioProcessorParameterGroup> take()      { return std::move (group); }

private:
    juce::ParameterID idFor (const juce::String& id) const          { return { prefix.isEmpty() ? id : prefix + "_" + id, 1 }; }
    juce::String nameFor (const juce::String& label) const          { return (title + " " + label).trim(); }
    void number (const juce::String& id, const juce::String& label, juce::NormalisableRange<float>, float defaultValue,
                 const juce::String& unit, std::function<juce::String (float)> toText);

    juce::String prefix, title;
    std::unique_ptr<juce::AudioProcessorParameterGroup> group;
};
}
