#pragma once

#include "CircuitStage.h"
#include "CarvaoLegadoCircuit.h"

namespace barulheira
{
/** American 100 watt head with a lead and a clean channel, after the Carvin Legacy VL100. See CarvaoLegadoCircuit. */
class CarvaoLegado final : public CircuitAmp<dsp::CarvaoLegadoCircuit>
{
public:
    CarvaoLegado (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::CarvaoLegadoCircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float> &cleanPresence, &lead;
};
}
