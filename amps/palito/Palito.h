#pragma once

#include "CircuitStage.h"
#include "PalitoCircuit.h"

namespace barulheira
{
/** American 30 watt head after the Matchless DC-30. See PalitoCircuit. */
class Palito final : public CircuitAmp<dsp::PalitoCircuit>
{
public:
    Palito (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::PalitoCircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float>& tone;
    const std::atomic<float>& first;
    const std::atomic<float>& half;
};
}
