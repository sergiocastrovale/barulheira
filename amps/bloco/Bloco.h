#pragma once

#include "CircuitStage.h"
#include "BlocoCircuit.h"

namespace barulheira
{
/** American 120 watt head after the Peavey 5150. See BlocoCircuit. */
class Bloco final : public CircuitAmp<dsp::BlocoCircuit>
{
public:
    Bloco (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::BlocoCircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float> &leadChannel, &crunch, &bright;
};
}
