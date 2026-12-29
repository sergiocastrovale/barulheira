#pragma once

#include "CircuitStage.h"
#include "FendaReiCircuit.h"

namespace barulheira
{
/** American boutique combo of the nineties with three speakers, after the Fender Vibro-King. See FendaReiCircuit. */
class FendaRei final : public CircuitAmp<dsp::FendaReiCircuit>
{
public:
    FendaRei (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::FendaReiCircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float>& fat, & input;
};
}
