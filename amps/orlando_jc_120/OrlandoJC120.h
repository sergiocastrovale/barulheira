#pragma once

#include "CircuitStage.h"
#include "OrlandoJC120Circuit.h"

namespace barulheira
{
/** Japanese transistor combo with two amplifiers and a chorus, after the Roland JC-120. See OrlandoJC120Circuit. */
class OrlandoJC120 final : public CircuitAmp<dsp::OrlandoJC120Circuit>
{
public:
    OrlandoJC120 (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::OrlandoJC120Circuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float> &effectChannel, &normalBright, &bright, &low, &effect;
};
}
