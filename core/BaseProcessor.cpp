#include "BaseProcessor.h"
#include "PedalEditor.h"

namespace barulheira
{
namespace
{
constexpr auto bypassID  = "bypass";
constexpr auto uiScaleID = "uiScale";

BaseProcessor::ParameterLayout withBypass (BaseProcessor::ParameterLayout layout)
{
    layout.add (BaseProcessor::makeSwitch (bypassID, "Bypass", false));
    return layout;
}
}

BaseProcessor::BaseProcessor (juce::String pluginName, ParameterLayout parameters)
    : AudioProcessor (BusesProperties().withInput  ("Input",  juce::AudioChannelSet::stereo())
                                       .withOutput ("Output", juce::AudioChannelSet::stereo())),
      params (*this, nullptr, "Barulheira", withBypass (std::move (parameters))),
      name (std::move (pluginName))
{
}

//==============================================================================
std::unique_ptr<juce::RangedAudioParameter> BaseProcessor::makeSwitch (const juce::String& id, const juce::String& label, bool on)
{
    return std::make_unique<juce::AudioParameterBool> (juce::ParameterID { id, 1 }, label, on);
}

std::unique_ptr<juce::RangedAudioParameter> BaseProcessor::makePercent (const juce::String& id, const juce::String& label, float defaultPercent)
{
    return std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { id, 1 }, label, juce::NormalisableRange<float> (0.0f, 100.0f, 0.1f), defaultPercent,
        juce::AudioParameterFloatAttributes()
            .withLabel ("%")
            .withStringFromValueFunction ([] (float v, int) { return juce::String (juce::roundToInt (v)); }));
}

std::unique_ptr<juce::RangedAudioParameter> BaseProcessor::makeDecibels (const juce::String& id, const juce::String& label, float low, float high, float defaultDb)
{
    return std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { id, 1 }, label, juce::NormalisableRange<float> (low, high, 0.1f), defaultDb,
        juce::AudioParameterFloatAttributes()
            .withLabel ("dB")
            .withStringFromValueFunction ([] (float v, int)
            {
                const auto rounded = std::abs (v) < 0.05f ? 0.0f : v;
                return (rounded > 0.0f ? "+" : "") + juce::String (rounded, 1);
            }));
}

std::unique_ptr<juce::RangedAudioParameter> BaseProcessor::makeHertz (const juce::String& id, const juce::String& label, float low, float high, float defaultHz)
{
    // Equal knob travel per octave.
    const juce::NormalisableRange<float> range (low, high,
        [] (float a, float b, float x) { return a * std::pow (b / a, x); },
        [] (float a, float b, float v) { return std::log (v / a) / std::log (b / a); });

    return std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { id, 1 }, label, range, defaultHz,
        juce::AudioParameterFloatAttributes()
            .withLabel ("Hz")
            .withStringFromValueFunction ([] (float v, int) { return juce::String (juce::roundToInt (v)); }));
}

juce::AudioProcessorParameter* BaseProcessor::getBypassParameter() const
{
    return params.getParameter (bypassID);
}

//==============================================================================
bool BaseProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto in  = layouts.getMainInputChannelSet();
    const auto out = layouts.getMainOutputChannelSet();
    const auto mono = juce::AudioChannelSet::mono(), stereo = juce::AudioChannelSet::stereo();

    return (in == mono || in == stereo) && (out == in || (in == mono && out == stereo));
}

void BaseProcessor::prepareToPlay (double sampleRate, int maximumBlockSize)
{
    dry.setSize (juce::jmax (1, getTotalNumOutputChannels()), juce::jmax (1, maximumBlockSize));
    effectOn.prepare (sampleRate, raw (bypassID) < 0.5f);
    latency = 0;
    prepareEffect (sampleRate);

    dryDelay.setMaximumDelayInSamples (juce::jmax (1, latency));
    dryDelay.prepare ({ sampleRate, (juce::uint32) dry.getNumSamples(), (juce::uint32) dry.getNumChannels() });
    dryDelay.setDelay ((float) latency);
    setLatencySamples (latency);
}

void BaseProcessor::setEffectLatency (int samples)
{
    latency = samples;
}

void BaseProcessor::reset()
{
    dryDelay.reset();
    resetEffect();
}

void BaseProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    const juce::ScopedNoDenormals noDenormals;
    const auto channels = getTotalNumOutputChannels();

    for (int ch = getTotalNumInputChannels(); ch < channels; ++ch)
        buffer.copyFrom (ch, 0, buffer, 0, 0, buffer.getNumSamples());

    effectOn.set (raw (bypassID) < 0.5f);

    // Hosts may send more samples than announced, so work in chunks that fit the dry buffer.
    for (int start = 0; start < buffer.getNumSamples(); start += dry.getNumSamples())
    {
        const auto length = juce::jmin (dry.getNumSamples(), buffer.getNumSamples() - start);
        juce::AudioBuffer<float> block (buffer.getArrayOfWritePointers(), channels, start, length);

        for (int ch = 0; ch < channels; ++ch)
            dry.copyFrom (ch, 0, block, ch, 0, length);

        if (latency > 0)
        {
            for (int ch = 0; ch < channels; ++ch)
            {
                for (int i = 0; i < length; ++i)
                {
                    dryDelay.pushSample (ch, dry.getSample (ch, i));
                    dry.setSample (ch, i, dryDelay.popSample (ch));
                }
            }
        }

        processEffect (block);

        // A host can feed us NaN or infinity. Drop that block instead of staying broken forever.
        auto sum = 0.0f;
        for (int ch = 0; ch < channels; ++ch)
            for (int i = 0; i < length; ++i)
                sum += block.getSample (ch, i) * 0.0f;

        if (! std::isfinite (sum))
        {
            resetEffect();
            block.clear();
            continue;
        }

        if (! effectOn.isFading() && effectOn.current() >= 1.0f)
            continue;

        for (int i = 0; i < length; ++i)
        {
            const auto wet = effectOn.next();

            for (int ch = 0; ch < channels; ++ch)
            {
                const auto d = dry.getSample (ch, i);
                block.setSample (ch, i, d + wet * (block.getSample (ch, i) - d));
            }
        }
    }
}

//==============================================================================
juce::AudioProcessorEditor* BaseProcessor::createEditor()
{
    return new PedalEditor (*this);
}

float BaseProcessor::getUiScale() const
{
    return (float) params.state.getProperty (uiScaleID, 1.0f);
}

void BaseProcessor::setUiScale (float scale)
{
    params.state.setProperty (uiScaleID, scale, nullptr);
}

void BaseProcessor::getStateInformation (juce::MemoryBlock& destination)
{
    if (const auto xml = params.copyState().createXml())
        copyXmlToBinary (*xml, destination);
}

void BaseProcessor::setStateInformation (const void* data, int size)
{
    if (const auto xml = getXmlFromBinary (data, size))
        if (xml->hasTagName (params.state.getType()))
            params.replaceState (juce::ValueTree::fromXml (*xml));
}
}
