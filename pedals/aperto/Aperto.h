#pragma once

#include "Pedal.h"
#include "StackedCompressor.h"
#include "dsp/ToneStack.h"

namespace barulheira
{
/** Two compressors in a row and a clean boost on separate footswitches, followed by a three-band EQ. */
class Aperto final : public Pedal
{
public:
    explicit Aperto (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    void prepareEffect() override;
    void processEffect (juce::AudioBuffer<float>&) override;
    void resetEffect() override;

    void compress (juce::AudioBuffer<float>&);
    std::array<float, dsp::ToneStack::numBands> toneSettings() const;
    std::array<double, 4> levelSettings() const;

    const std::atomic<float>& compOn  = raw ("comp_on");
    const std::atomic<float>& boostOn = raw ("boost_on");
    const std::atomic<float>& in      = raw ("in");
    const std::atomic<float>& times1  = raw ("attrel1");
    const std::atomic<float>& thru    = raw ("thru");
    const std::atomic<float>& times2  = raw ("attrel2");
    const std::atomic<float>& dry     = raw ("dry");
    const std::atomic<float>& out     = raw ("out");
    const std::atomic<float>& boost   = raw ("boost");
    const std::atomic<float>& bass    = raw ("bass");
    const std::atomic<float>& mid     = raw ("mid");
    const std::atomic<float>& treble  = raw ("treble");

    StackedCompressor compressor;
    std::unique_ptr<juce::dsp::Oversampling<float>> oversampling;
    std::array<juce::SmoothedValue<double>, 4> levels;          // in, thru, dry, out at the oversampled rate
    juce::AudioBuffer<float> compressed;
    juce::dsp::DelayLine<float, juce::dsp::DelayLineInterpolationTypes::None> cleanDelay { 1 };

    dsp::ToneStack tone;
    dsp::SmoothedSwitch compSwitch, boostSwitch;
    juce::SmoothedValue<float> boostGain;

    std::array<std::atomic<float>, 2> reductionDb {};           // for the lights
};
}
