#pragma once

#include "CircuitStage.h"
#include "Blackfaces.h"

namespace barulheira
{
/** American 85 watt combo after the Fender Twin Reverb. See FendaDuplaCircuit. */
class FendaDupla final : public CircuitAmp<dsp::FendaDuplaCircuit>
{
public:
    FendaDupla (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::FendaDuplaCircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float>& bright;
};
}
