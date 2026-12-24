#pragma once

#include "CircuitStage.h"
#include "FendaPrincipeCircuit.h"

namespace barulheira
{
/** American 12 watt combo after the Fender Princeton Reverb. See FendaPrincipeCircuit. */
class FendaPrincipe final : public CircuitAmp<dsp::FendaPrincipeCircuit>
{
public:
    FendaPrincipe (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::FendaPrincipeCircuit::Controls getControls() const override;
    int getSwitches() const override                    { return getSpeakerChanges(); }
};
}
