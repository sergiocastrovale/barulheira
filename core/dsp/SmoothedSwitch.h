#pragma once

#include <juce_audio_basics/juce_audio_basics.h>

namespace barulheira
{
/** False if any sample is infinite or not a number. */
inline bool isFinite (const juce::AudioBuffer<float>& block)
{
    auto sum = 0.0f;

    for (int ch = 0; ch < block.getNumChannels(); ++ch)
        for (int i = 0; i < block.getNumSamples(); ++i)
            sum += block.getSample (ch, i) * 0.0f;

    return std::isfinite (sum);
}
}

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
