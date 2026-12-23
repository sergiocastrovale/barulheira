#pragma once

#include "CircuitStage.h"
#include "LavaCircuit.h"

namespace barulheira
{
/** American 100 watt head after the Soldano SLO-100. See LavaCircuit. */
class Lava final : public CircuitAmp<dsp::LavaCircuit>
{
public:
    Lava (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::LavaCircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float> &lead, &crunch, &bright;
};
}
