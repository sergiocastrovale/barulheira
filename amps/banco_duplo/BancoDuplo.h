#pragma once

#include "BancoDuploCircuit.h"
#include "CircuitStage.h"

namespace barulheira
{
/** American 100 watt head with two channels, after the Mesa/Boogie Dual Rectifier Solo Head. See BancoDuploCircuit. */
class BancoDuplo final : public CircuitAmp<dsp::BancoDuploCircuit>
{
public:
    BancoDuplo (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::BancoDuploCircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float> &red, &clean, &style, &rectifier;
};
}
