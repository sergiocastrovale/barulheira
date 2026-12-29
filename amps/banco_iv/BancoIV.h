#pragma once

#include "BancoIVCircuit.h"
#include "CircuitStage.h"

namespace barulheira
{
/** American 85 watt head with two rhythm modes, a lead mode and a graphic equalizer, after the Mesa/Boogie Mark IV. See BancoIVCircuit. */
class BancoIV final : public CircuitAmp<dsp::BancoIVCircuit>
{
public:
    BancoIV (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::BancoIVCircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float> &mode, &bright1, &fat2, &shift2, &leadFat, &leadBright, &shift3, &midGain, &equalizer, &pentode, &classA;
};
}
