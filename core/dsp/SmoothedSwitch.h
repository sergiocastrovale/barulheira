#pragma once

#include <juce_audio_basics/juce_audio_basics.h>

namespace barulheira::dsp
{
/** An on/off control that fades between 0 and 1, so toggling it never clicks. */
class SmoothedSwitch
{
public:
    static constexpr double fadeSeconds = 0.010;

    void prepare (double sampleRate, bool on)
    {
        value.reset (sampleRate, fadeSeconds);
        value.setCurrentAndTargetValue (on ? 1.0f : 0.0f);
    }

    void set (bool on)          { value.setTargetValue (on ? 1.0f : 0.0f); }
    float next()                { return value.getNextValue(); }
    float current() const       { return value.getCurrentValue(); }
    bool isFading() const       { return value.isSmoothing(); }

private:
    juce::SmoothedValue<float> value;
};
}
