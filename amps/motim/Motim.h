#pragma once

#include "CircuitStage.h"
#include "MotimCircuit.h"

namespace barulheira
{
/** American 100 watt head after the EVH 5150 III. See MotimCircuit. */
class Motim final : public CircuitAmp<dsp::MotimCircuit>
{
public:
    Motim (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::MotimCircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float> &channel;
};
}
