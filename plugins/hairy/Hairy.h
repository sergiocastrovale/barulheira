#pragma once

#include "BaseProcessor.h"
#include "FuzzCore.h"
#include "MidsEq.h"
#include "NoiseGate.h"

namespace barulheira
{
/** Russian-style four-transistor fuzz with blend, gate and parametric mids.

    Signal path: fuzz circuit, mids, blend with the clean input, volume, gate.
*/
class Hairy final : public BaseProcessor
{
public:
    Hairy();

    PedalLayout createLayout() override;

    static constexpr double fullScaleVolts = 1.0;   // what 0 dBFS means to the circuit
    static constexpr float cleanGain = 4.0f;        // the clean path is at unity with Volume at 25%

private:
    void prepareEffect (double sampleRate) override;
    void processEffect (juce::AudioBuffer<float>&) override;
    void resetEffect() override;

    void updateCircuit();
    void runCircuit (juce::dsp::AudioBlock<float>);

    using Smoothed = juce::SmoothedValue<float>;
    static constexpr int controlInterval = 128;     // oversampled samples between knob updates

    const std::atomic<float>& volume    = raw ("volume");
    const std::atomic<float>& blend     = raw ("blend");
    const std::atomic<float>& tone      = raw ("tone");
    const std::atomic<float>& sustain   = raw ("sustain");
    const std::atomic<float>& gate      = raw ("gate");
    const std::atomic<float>& mids      = raw ("mids");
    const std::atomic<float>& freq      = raw ("freq");
    const std::atomic<float>& wicker    = raw ("wicker");
    const std::atomic<float>& highQ     = raw ("high_q");
    const std::atomic<float>& midsOn    = raw ("mids_on");

    std::array<FuzzCore, 2> circuits;
    std::unique_ptr<juce::dsp::Oversampling<float>> oversampling;
    juce::dsp::DelayLine<float, juce::dsp::DelayLineInterpolationTypes::None> cleanDelay { 1 };
    juce::AudioBuffer<float> clean;

    Smoothed sustainKnob, toneKnob, trebleCut;      // at the oversampled rate
    Smoothed volumeKnob, blendKnob;
    dsp::SmoothedSwitch midsSwitch;
    MidsEq midsEq;
    NoiseGate noiseGate;

    double circuitRate = 0.0;
    int untilControl = 0;
    bool channelsIdentical = true;
};
}
