#pragma once

#include "CircuitStage.h"
#include "MarechalJVMCircuit.h"

namespace barulheira
{
/** British 100 watt head with four channels of three modes each, after the Marshall JVM410H. See MarechalJVMCircuit. */
class MarechalJVM final : public CircuitAmp<dsp::MarechalJVMCircuit>
{
public:
    MarechalJVM (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::MarechalJVMCircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::array<const std::atomic<float>*, 4> modes;
    const std::atomic<float> &channel, &second;
};
}
