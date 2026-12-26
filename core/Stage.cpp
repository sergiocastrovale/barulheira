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

    onTheWay.setSize (channels, latency);
    reset();
}

void Stage::reset()
{
    onTheWay.clear();
    resetEffect();
    wetness.prepare (sampleRate, power > 0.5f);
    asleep = ringing = false;
}

void Stage::process (juce::AudioBuffer<float>& block, const Transport& position)
{
    transport = position;
    const auto length = block.getNumSamples(), used = block.getNumChannels();
    jassert (length <= maximumBlock && used <= channels);

    wetness.set (power > 0.5f);
    const auto silent = ! wetness.isFading() && wetness.current() <= 0.0f;

    if (ringsOn && secondsOfEchoes() >= 0.0)
    {
        if (! silent || ringing)
            return processRinging (block);
    }
    else
    {
        ringing = false;
    }

    if (silent && whenOff == WhenOff::mute)
    {
        asleep = true;
        block.clear();
        return;
    }

    if (silent)
    {
        asleep = true;
        delay (block, used, length);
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

    if (whenOff == WhenOff::pass)
        delay (dry, used, length);

    if (std::exchange (asleep, false))
        resetEffect();

    processEffect (block);

    if (startsOver (block))
        return;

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

/** Should an effect ever break down, drop that block and start over instead of staying broken forever. A circuit whose
    solver has lost its way may still give numbers, but none that any gear could reach. */
bool Stage::startsOver (juce::AudioBuffer<float>& block)
{
    static constexpr float impossible = 1.0e6f;      // +120 dB. Aperto with everything at full reaches +100

    if (isFinite (block) && block.getMagnitude (0, block.getNumSamples()) < impossible)
        return false;

    ++breakdowns;
    resetEffect();
    block.clear();
    return true;
}

void Stage::delay (juce::AudioBuffer<float>& audio, int used, int length)
{
    for (int ch = 0; latency > 0 && ch < used; ++ch)
    {
        auto *samples = audio.getWritePointer (ch), *waiting = onTheWay.getWritePointer (ch);

        // The end of the block changes places with what was waiting, or the whole block does if it is shorter.
        if (length >= latency)
        {
            std::rotate (samples, samples + length - latency, samples + length);
            std::swap_ranges (samples, samples + latency, waiting);
        }
        else
        {
            std::swap_ranges (samples, samples + length, waiting);
            std::rotate (waiting, waiting + length, waiting + latency);
        }
    }
}

/** Switched off, the effect hears nothing more, but goes on until its echoes are gone. */
void Stage::processRinging (juce::AudioBuffer<float>& block)
{
    static constexpr double fadeOutSeconds = 2.0, fadeInSeconds = 0.010, quietSeconds = 2.0;    // no echo takes longer than that to come
    static constexpr float quietLevel = 2.0e-5f;

    jassert (whenOff == WhenOff::pass);
    const auto length = block.getNumSamples(), used = block.getNumChannels();

    if (std::exchange (asleep, false))
        resetEffect();

    if (! std::exchange (ringing, true))
        echoes = 1.0f;

    const auto on = power > 0.5f, always = on && ! wetness.isFading() && echoes >= 1.0f;

    if (on)
        sinceOff = quiet = 0;

    // The part of the signal that goes past the effect
    if (always)
    {
        dry.clear();
    }
    else
    {
        for (int i = 0; i < length; ++i)
        {
            const auto in = wetness.next();

            for (int ch = 0; ch < used; ++ch)
            {
                const auto x = block.getSample (ch, i);
                block.setSample (ch, i, in * x);
                dry.setSample (ch, i, x - in * x);
            }
        }
    }

    delay (dry, used, length);
    processEffect (block);

    if (startsOver (block))
        return;

    if (always)
    {
        // Something may still be on its way.
        for (int ch = 0; latency > 0 && ch < used; ++ch)
            block.addFrom (ch, 0, dry, ch, 0, length);

        return;
    }

    const auto loudest = block.getMagnitude (0, length);
    const auto fades = ! on && sinceOff > secondsOfEchoes() * sampleRate;
    const auto step = (float) (on ? 1.0 / (fadeInSeconds * sampleRate) : fades ? -1.0 / (fadeOutSeconds * sampleRate) : 0.0);

    for (int i = 0; i < length; ++i)
    {
        echoes = juce::jlimit (0.0f, 1.0f, echoes + step);

        for (int ch = 0; ch < used; ++ch)
            block.setSample (ch, i, dry.getSample (ch, i) + echoes * block.getSample (ch, i));
    }

    if (! on)
    {
        sinceOff = juce::jmin (sinceOff + length, std::numeric_limits<int>::max() / 2);
        quiet = loudest < quietLevel ? quiet + length : 0;

        if (echoes <= 0.0f || quiet > quietSeconds * sampleRate)
        {
            ringing = false;
            asleep = true;
        }
    }
}
}
