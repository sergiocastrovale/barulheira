#include "Stage.h"

namespace barulheira
{
Stage::Stage (ParameterState& state, juce::String group, const juce::String& powerID, WhenOff off)
    : params (state), prefix (std::move (group)), power (*state.getRawParameterValue (powerID)), whenOff (off)
{
}

void Stage::prepare (double newSampleRate, int newMaximumBlock, int newChannels)
{
    sampleRate = newSampleRate;
    maximumBlock = juce::jmax (1, newMaximumBlock);
    channels = juce::jmax (1, newChannels);

    dry.setSize (channels, maximumBlock);
    latency = 0;
    prepareEffect();

    dryDelay.setMaximumDelayInSamples (juce::jmax (1, latency));
    dryDelay.prepare ({ sampleRate, (juce::uint32) maximumBlock, (juce::uint32) channels });
    dryDelay.setDelay ((float) latency);
    reset();
}

void Stage::reset()
{
    dryDelay.reset();
    resetEffect();
    wetness.prepare (sampleRate, power > 0.5f);
    asleep = false;
}

void Stage::process (juce::AudioBuffer<float>& block, const Transport& position)
{
    transport = position;
    const auto length = block.getNumSamples(), used = block.getNumChannels();
    jassert (length <= maximumBlock && used <= channels);

    wetness.set (power > 0.5f);
    const auto silent = ! wetness.isFading() && wetness.current() <= 0.0f;

    if (silent && whenOff == WhenOff::mute)
    {
        asleep = true;
        block.clear();
        return;
    }

    if (silent && latency == 0)
    {
        asleep = true;
        return;
    }

    if (whenOff == WhenOff::mute)
    {
        dry.clear();
    }
    else
    {
        for (int ch = 0; ch < used; ++ch)
            dry.copyFrom (ch, 0, block, ch, 0, length);
    }

    if (latency > 0 && whenOff == WhenOff::pass)
    {
        for (int ch = 0; ch < used; ++ch)
        {
            for (int i = 0; i < length; ++i)
            {
                dryDelay.pushSample (ch, dry.getSample (ch, i));
                dry.setSample (ch, i, dryDelay.popSample (ch));
            }
        }
    }

    if (silent)
    {
        asleep = true;

        for (int ch = 0; ch < used; ++ch)
            block.copyFrom (ch, 0, dry, ch, 0, length);

        return;
    }

    if (std::exchange (asleep, false))
        resetEffect();

    processEffect (block);

    // Should an effect ever break down, drop that block and start over instead of staying broken forever.
    if (! isFinite (block))
    {
        resetEffect();
        block.clear();
        return;
    }

    if (! wetness.isFading() && wetness.current() >= 1.0f)
        return;

    for (int i = 0; i < length; ++i)
    {
        const auto wet = wetness.next();

        for (int ch = 0; ch < used; ++ch)
        {
            const auto d = dry.getSample (ch, i);
            block.setSample (ch, i, d + wet * (block.getSample (ch, i) - d));
        }
    }
}
}
