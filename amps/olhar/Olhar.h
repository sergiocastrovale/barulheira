#pragma once

#include "CircuitStage.h"
#include "OlharCircuit.h"

namespace barulheira
{
/** American 100 watt head after the Friedman BE-100. See OlharCircuit. */
class Olhar final : public CircuitAmp<dsp::OlharCircuit>
{
public:
    Olhar (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::OlharCircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float> &channel, &bright, &voice, &fat, &c45, &saturation;
};
}
