#pragma once

#include "BancoIIICircuit.h"
#include "CircuitStage.h"

namespace barulheira
{
/** American 85 watt head with two rhythm modes, a lead mode and a graphic equalizer, after the last Mesa/Boogie Mark III. See BancoIIICircuit. */
class BancoIII final : public CircuitAmp<dsp::BancoIIICircuit>
{
public:
    BancoIII (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::BancoIIICircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float> &rhythmTwo, &lead, &bright, &trebleShift, &bassShift, &deep, &leadBright, &equalizer, &fullPower;
};
}
