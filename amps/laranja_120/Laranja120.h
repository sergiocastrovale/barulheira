#pragma once

#include "CircuitStage.h"
#include "Laranja120Circuit.h"

namespace barulheira
{
/** British 120 watt head after the Orange OR120 Graphic Mk II. See Laranja120Circuit. */
class Laranja120 final : public CircuitAmp<dsp::Laranja120Circuit>
{
public:
    Laranja120 (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::Laranja120Circuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float>& fac;
    const std::atomic<float>& input;
};
}
