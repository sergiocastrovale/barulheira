#pragma once

#include "CircuitStage.h"
#include "CordelCircuit.h"

namespace barulheira
{
/** American 100 watt head after the Dumble Steel String Singer. See CordelCircuit. */
class Cordel final : public CircuitAmp<dsp::CordelCircuit>
{
public:
    Cordel (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::CordelCircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float> &high, &low, &bright, &deep, &microphone, &mid;
};
}
