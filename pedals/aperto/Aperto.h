#pragma once

#include "Pedal.h"
#include "dsp/Compressor.h"
#include "dsp/ToneStack.h"

namespace barulheira
{
/** Compressor and clean boost on separate footswitches, followed by a three-band EQ. */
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

    std::array<float, dsp::ToneStack::numBands> toneSettings() const;

    const std::atomic<float>& compOn  = raw ("comp_on");
    const std::atomic<float>& boostOn = raw ("boost_on");
    const std::atomic<float>& comp    = raw ("comp");
    const std::atomic<float>& blend   = raw ("blend");
    const std::atomic<float>& boost   = raw ("boost");
    const std::atomic<float>& bass    = raw ("bass");
    const std::atomic<float>& mid     = raw ("mid");
    const std::atomic<float>& treble  = raw ("treble");

    dsp::Compressor compressor;
    dsp::ToneStack tone;
    dsp::SmoothedSwitch compSwitch, boostSwitch;
    juce::SmoothedValue<float> amount, mix, boostGain;

    std::atomic<float> reductionDb { 0.0f };
};
}
