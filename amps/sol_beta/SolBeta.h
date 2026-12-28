#pragma once

#include "CircuitStage.h"
#include "SolBetaCircuit.h"

namespace barulheira
{
/** American transistor head whose distortion comes from logic chips, after the Sunn Beta Lead. See SolBetaCircuit. */
class SolBeta final : public CircuitAmp<dsp::SolBetaCircuit>
{
public:
    SolBeta (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::SolBetaCircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float>& input;
};
}
