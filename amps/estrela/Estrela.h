#pragma once

#include "CircuitStage.h"
#include "EstrelaCircuit.h"

namespace barulheira
{
/** American 100 watt head after the Mesa/Boogie Lone Star. See EstrelaCircuit. */
class Estrela final : public CircuitAmp<dsp::EstrelaCircuit>
{
public:
    Estrela (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::EstrelaCircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float> &second, &driveOn, &thick, &half1, &half2;
};
}
