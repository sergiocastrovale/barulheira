#pragma once

#include "CircuitStage.h"
#include "BomSilvaCircuit.h"

namespace barulheira
{
/** American 80 watt head after the Bogner Shiva. See BomSilvaCircuit. */
class BomSilva final : public CircuitAmp<dsp::BomSilvaCircuit>
{
public:
    BomSilva (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::BomSilvaCircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float> &lead, &bright, &leadBright, &shift;
};
}
