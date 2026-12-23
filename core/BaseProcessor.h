#pragma once

#include "PedalLayout.h"
#include "dsp/SmoothedSwitch.h"

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>

namespace barulheira
{
/** Shared plugin plumbing: buses, parameters, click-free host bypass, saved state, editor.

    A pedal implements prepareEffect(), processEffect(), resetEffect() and createLayout().
*/
class BaseProcessor : public juce::AudioProcessor
{
public:
    using ParameterLayout = juce::AudioProcessorValueTreeState::ParameterLayout;

    BaseProcessor (juce::String pluginName, ParameterLayout parameters);

    virtual PedalLayout createLayout() = 0;

    juce::AudioProcessorValueTreeState params;

    float getUiScale() const;
    void setUiScale (float);

    void prepareToPlay (double sampleRate, int maximumBlockSize) final;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) final;
    using juce::AudioProcessor::processBlock;
    void reset() final;
    void releaseResources() final {}

    juce::AudioProcessorEditor* createEditor() final;
    bool hasEditor() const final                                { return true; }
    juce::AudioProcessorParameter* getBypassParameter() const final;

    const juce::String getName() const final                    { return name; }
    bool isBusesLayoutSupported (const BusesLayout&) const final;
    bool acceptsMidi() const final                              { return false; }
    bool producesMidi() const final                             { return false; }
    double getTailLengthSeconds() const override                { return 0.0; }

    int getNumPrograms() final                                  { return 1; }
    int getCurrentProgram() final                               { return 0; }
    void setCurrentProgram (int) final                          {}
    const juce::String getProgramName (int) final               { return "Default"; }
    void changeProgramName (int, const juce::String&) final     {}

    void getStateInformation (juce::MemoryBlock&) final;
    void setStateInformation (const void*, int) final;

    static std::unique_ptr<juce::RangedAudioParameter> makeSwitch (const juce::String& id, const juce::String& label, bool on);
    static std::unique_ptr<juce::RangedAudioParameter> makePercent (const juce::String& id, const juce::String& label, float defaultPercent);
    static std::unique_ptr<juce::RangedAudioParameter> makeDecibels (const juce::String& id, const juce::String& label, float low, float high, float defaultDb);
    static std::unique_ptr<juce::RangedAudioParameter> makeHertz (const juce::String& id, const juce::String& label, float low, float high, float defaultHz);

protected:
    virtual void prepareEffect (double sampleRate) = 0;
    virtual void processEffect (juce::AudioBuffer<float>&) = 0;
    virtual void resetEffect() = 0;

    /** Call from prepareEffect() if the effect delays the signal. Bypass is delayed to match. */
    void setEffectLatency (int samples);

    /** Real-time safe read of a parameter in its own units. */
    const std::atomic<float>& raw (const char* id) const        { return *params.getRawParameterValue (id); }

private:
    const juce::String name;
    dsp::SmoothedSwitch effectOn;
    juce::AudioBuffer<float> dry;
    juce::dsp::DelayLine<float, juce::dsp::DelayLineInterpolationTypes::None> dryDelay { 1 };
    int latency = 0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BaseProcessor)
};
}
