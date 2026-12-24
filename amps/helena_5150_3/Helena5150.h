#pragma once

#include "CircuitStage.h"
#include "Helena5150Circuit.h"

namespace barulheira
{
/** American 100 watt head after the EVH 5150 III. See Helena5150Circuit. */
class Helena5150 final : public CircuitAmp<dsp::Helena5150Circuit>
{
public:
    Helena5150 (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::Helena5150Circuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float> &channel;
};
}
