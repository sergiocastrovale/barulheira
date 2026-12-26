#pragma once

#include "CircuitStage.h"
#include "Marechal1959Circuit.h"

namespace barulheira
{
/** British 100 watt head after the Marshall 1959 Super Lead, the "Plexi". See Marechal1959Circuit. */
class Marechal1959 final : public CircuitAmp<dsp::Marechal1959Circuit>
{
public:
    Marechal1959 (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::Marechal1959Circuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float>& input;
};
}
