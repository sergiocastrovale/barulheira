#pragma once

#include "CircuitStage.h"
#include "Fenda85Circuit.h"

namespace barulheira
{
/** American transistor combo with two channels after the Fender Eighty-Five. See Fenda85Circuit. */
class Fenda85 final : public CircuitAmp<dsp::Fenda85Circuit>
{
public:
    Fenda85 (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::Fenda85Circuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float>& overdrive;
    const std::atomic<float>& boost;
    const std::atomic<float>& input;
};
}
