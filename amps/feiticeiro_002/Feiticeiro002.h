#pragma once

#include "CircuitStage.h"
#include "Feiticeiro002Circuit.h"

namespace barulheira
{
/** American 100 watt head after the Dumble Steel String Singer. See Feiticeiro002Circuit. */
class Feiticeiro002 final : public CircuitAmp<dsp::Feiticeiro002Circuit>
{
public:
    Feiticeiro002 (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::Feiticeiro002Circuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float> &high, &low, &bright, &deep, &microphone, &mid;
};
}
