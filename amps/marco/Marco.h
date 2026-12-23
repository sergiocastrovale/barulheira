#pragma once

#include "CircuitStage.h"
#include "MarcoCircuit.h"

namespace barulheira
{
/** American 100 watt head after the Mesa/Boogie Mark IIC+. See MarcoCircuit. */
class Marco final : public CircuitAmp<dsp::MarcoCircuit>
{
public:
    Marco (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::MarcoCircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float> &lead, &bright, &trebleShift, &bassShift, &deep, &leadBright, &equalizer;
};
}
