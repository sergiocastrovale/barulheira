#pragma once

#include "CircuitStage.h"
#include "PolitomMiniCircuit.h"

namespace barulheira
{
/** American transistor combo for jazz after the Polytone Mini-Brute II. See PolitomMiniCircuit. */
class PolitomMini final : public CircuitAmp<dsp::PolitomMiniCircuit>
{
public:
    PolitomMini (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::PolitomMiniCircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float>& voice;
    const std::atomic<float>& input;
};
}
