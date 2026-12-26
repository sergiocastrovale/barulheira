#pragma once

#include "CircuitStage.h"
#include "MarechalTresCircuit.h"

namespace barulheira
{
/** British 100 watt head after a Marshall Super Lead with the "3-in-1" modification. See MarechalTresCircuit. */
class MarechalTres final : public CircuitAmp<dsp::MarechalTresCircuit>
{
public:
    MarechalTres (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::MarechalTresCircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float> &boost, &jump;
};
}
