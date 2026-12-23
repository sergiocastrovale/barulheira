#pragma once

#include "CircuitStage.h"
#include "TrovoadaCircuit.h"

namespace barulheira
{
/** British 100 watt head after the Marshall JCM800 2203. See TrovoadaCircuit. */
class Trovoada final : public CircuitAmp<dsp::TrovoadaCircuit>
{
public:
    Trovoada (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::TrovoadaCircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float>& low;
};
}
