#pragma once

#include "CircuitStage.h"
#include "Sol200SCircuit.h"

namespace barulheira
{
/** American 60 watt head for bass and guitar after the Sunn 200S. See Sol200SCircuit. */
class Sol200S final : public CircuitAmp<dsp::Sol200SCircuit>
{
public:
    Sol200S (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::Sol200SCircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float>& lowBoost;
    const std::atomic<float>& highBoost;
};
}
