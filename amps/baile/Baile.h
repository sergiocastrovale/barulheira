#pragma once

#include "CircuitStage.h"
#include "BaileCircuit.h"

namespace barulheira
{
/** American 80 watt head after the Bogner Shiva. See BaileCircuit. */
class Baile final : public CircuitAmp<dsp::BaileCircuit>
{
public:
    Baile (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::BaileCircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float> &lead, &bright, &leadBright, &shift;
};
}
