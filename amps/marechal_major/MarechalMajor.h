#pragma once

#include "CircuitStage.h"
#include "MarechalMajorCircuit.h"

namespace barulheira
{
/** British 200 watt head after the Marshall 1967 "Major". See MarechalMajorCircuit. */
class MarechalMajor final : public CircuitAmp<dsp::MarechalMajorCircuit>
{
public:
    MarechalMajor (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::MarechalMajorCircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float>& input;
};
}
