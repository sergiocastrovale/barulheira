#pragma once

#include "CircuitStage.h"
#include "Solnado100Circuit.h"

namespace barulheira
{
/** American 100 watt head after the Soldano SLO-100. See Solnado100Circuit. */
class Solnado100 final : public CircuitAmp<dsp::Solnado100Circuit>
{
public:
    Solnado100 (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::Solnado100Circuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float> &lead, &crunch, &bright;
};
}
