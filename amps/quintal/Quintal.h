#pragma once

#include "CircuitStage.h"
#include "QuintalCircuit.h"

namespace barulheira
{
/** American 12 watt combo after the Fender Princeton Reverb. See QuintalCircuit. */
class Quintal final : public CircuitAmp<dsp::QuintalCircuit>
{
public:
    Quintal (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::QuintalCircuit::Controls getControls() const override;
    int getSwitches() const override                    { return getSpeakerChanges(); }
};
}
