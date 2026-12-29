#pragma once

#include "CircuitStage.h"
#include "FendaCampeaCircuit.h"

namespace barulheira
{
/** The smallest American combo of the late fifties, after the Fender Champ-Amp 5F1. See FendaCampeaCircuit. */
class FendaCampea final : public CircuitAmp<dsp::FendaCampeaCircuit>
{
public:
    FendaCampea (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::FendaCampeaCircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float>& input;
};
}
