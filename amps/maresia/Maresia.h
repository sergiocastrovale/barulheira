#pragma once

#include "CircuitStage.h"
#include "Blackfaces.h"

namespace barulheira
{
/** American 40 watt combo after the Fender Vibroverb. See MaresiaCircuit. */
class Maresia final : public CircuitAmp<dsp::MaresiaCircuit>
{
public:
    Maresia (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::MaresiaCircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float>& bright;
};
}
