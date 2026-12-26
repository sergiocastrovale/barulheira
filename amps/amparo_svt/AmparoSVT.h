#pragma once

#include "CircuitStage.h"
#include "AmparoSVTCircuit.h"

namespace barulheira
{
/** American 300 watt bass amp of 1974 after the Ampeg SVT with a "Black Line" front. See AmparoSVTCircuit. */
class AmparoSVT final : public CircuitAmp<dsp::AmparoSVTCircuit>
{
public:
    AmparoSVT (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::AmparoSVTCircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float> &input, &ultraHigh1, &ultraLow1, &frequency, &ultraHigh2, &ultraLow2;
};
}
