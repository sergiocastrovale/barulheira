#pragma once

#include "CircuitStage.h"
#include "FendaTweedCircuit.h"

namespace barulheira
{
/** Small American combo of 1955 after the Fender Deluxe 5E3. See FendaTweedCircuit. */
class FendaTweed final : public CircuitAmp<dsp::FendaTweedCircuit>
{
public:
    FendaTweed (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::FendaTweedCircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float>& input;
};
}
