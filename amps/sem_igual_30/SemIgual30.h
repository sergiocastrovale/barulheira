#pragma once

#include "CircuitStage.h"
#include "SemIgual30Circuit.h"

namespace barulheira
{
/** American 30 watt head after the Matchless DC-30. See SemIgual30Circuit. */
class SemIgual30 final : public CircuitAmp<dsp::SemIgual30Circuit>
{
public:
    SemIgual30 (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::SemIgual30Circuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float>& tone;
    const std::atomic<float>& first;
    const std::atomic<float>& half;
};
}
