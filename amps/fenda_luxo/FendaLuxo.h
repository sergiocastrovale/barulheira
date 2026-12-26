#pragma once

#include "CircuitStage.h"
#include "Blackfaces.h"

namespace barulheira
{
/** American 22 watt combo with both of its channels, after the Fender Deluxe Reverb. See FendaLuxoCircuit. */
class FendaLuxo final : public CircuitAmp<dsp::FendaLuxoCircuit>
{
public:
    FendaLuxo (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::FendaLuxoCircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float>& input;
};
}
