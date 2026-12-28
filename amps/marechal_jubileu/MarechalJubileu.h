#pragma once

#include "CircuitStage.h"
#include "MarechalJubileuCircuit.h"

namespace barulheira
{
/** British 100 watt head after the Marshall 2555 "Silver Jubilee" of 1987. See MarechalJubileuCircuit. */
class MarechalJubileu final : public CircuitAmp<dsp::MarechalJubileuCircuit>
{
public:
    MarechalJubileu (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::MarechalJubileuCircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float> &lead, &clip, &low;
};
}
