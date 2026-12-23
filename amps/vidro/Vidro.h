#pragma once

#include "CircuitStage.h"
#include "Blackfaces.h"

namespace barulheira
{
/** American 85 watt combo after the Fender Twin Reverb. See VidroCircuit. */
class Vidro final : public CircuitAmp<dsp::VidroCircuit>
{
public:
    Vidro (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::VidroCircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float>& bright;
};
}
