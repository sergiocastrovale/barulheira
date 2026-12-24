#pragma once

#include "CircuitStage.h"
#include "Banco2CCircuit.h"

namespace barulheira
{
/** American 100 watt head after the Mesa/Boogie Mark IIC+. See Banco2CCircuit. */
class Banco2C final : public CircuitAmp<dsp::Banco2CCircuit>
{
public:
    Banco2C (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::Banco2CCircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float> &lead, &bright, &trebleShift, &bassShift, &deep, &leadBright, &equalizer;
};
}
