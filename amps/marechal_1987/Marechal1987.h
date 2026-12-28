#pragma once

#include "CircuitStage.h"
#include "Marechal1987Circuit.h"

namespace barulheira
{
/** British 50 watt head after the Marshall 1987 Lead Mark II with 6550 tubes. See Marechal1987Circuit. */
class Marechal1987 final : public CircuitAmp<dsp::Marechal1987Circuit>
{
public:
    Marechal1987 (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::Marechal1987Circuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float>& input;
};
}
