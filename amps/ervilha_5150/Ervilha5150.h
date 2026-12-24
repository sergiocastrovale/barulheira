#pragma once

#include "CircuitStage.h"
#include "Ervilha5150Circuit.h"

namespace barulheira
{
/** American 120 watt head after the Peavey 5150. See Ervilha5150Circuit. */
class Ervilha5150 final : public CircuitAmp<dsp::Ervilha5150Circuit>
{
public:
    Ervilha5150 (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::Ervilha5150Circuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float> &leadChannel, &crunch, &bright;
};
}
