#pragma once

#include "CircuitStage.h"
#include "ProtestoCircuit.h"

namespace barulheira
{
/** British 50 watt head after the Marshall JCM800 2205. See ProtestoCircuit. */
class Protesto final : public CircuitAmp<dsp::ProtestoCircuit>
{
public:
    Protesto (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::ProtestoCircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float>& boost;
};
}
