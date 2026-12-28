#pragma once

#include "CircuitStage.h"
#include "LenhaSupergrupoCircuit.h"

namespace barulheira
{
/** British 100 watt head after the Laney Supergroup of 1969. See LenhaSupergrupoCircuit. */
class LenhaSupergrupo final : public CircuitAmp<dsp::LenhaSupergrupoCircuit>
{
public:
    LenhaSupergrupo (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::LenhaSupergrupoCircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float>& input;
};
}
