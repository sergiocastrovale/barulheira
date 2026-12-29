#pragma once

#include "CircuitStage.h"
#include "FendaGemeaCircuit.h"

namespace barulheira
{
/** American combo of 1959 after the Fender Twin-Amp 5F8-A, the loudest of the tweed ones. See FendaGemeaCircuit. */
class FendaGemea final : public CircuitAmp<dsp::FendaGemeaCircuit>
{
public:
    FendaGemea (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::FendaGemeaCircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float>& input;
};
}
