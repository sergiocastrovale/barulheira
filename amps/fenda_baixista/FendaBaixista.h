#pragma once

#include "CircuitStage.h"
#include "FendaBaixistaCircuit.h"

namespace barulheira
{
/** American combo of 1958 after the Fender Bassman 5F6-A, for bass and loved by guitarists. See FendaBaixistaCircuit. */
class FendaBaixista final : public CircuitAmp<dsp::FendaBaixistaCircuit>
{
public:
    FendaBaixista (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::FendaBaixistaCircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float>& input;
};
}
