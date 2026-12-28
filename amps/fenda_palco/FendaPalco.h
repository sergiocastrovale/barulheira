#pragma once

#include "CircuitStage.h"
#include "FendaPalcoCircuit.h"

namespace barulheira
{
/** American 85 watt head with two channels, after the Fender Dual Showman. See FendaPalcoCircuit. */
class FendaPalco final : public CircuitAmp<dsp::FendaPalcoCircuit>
{
public:
    FendaPalco (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::FendaPalcoCircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float> &bright, &normalBright, &input;
};
}
