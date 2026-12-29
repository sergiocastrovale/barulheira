#pragma once

#include "CircuitStage.h"
#include "Marechal1992Circuit.h"

namespace barulheira
{
/** British 100 watt head after the Marshall 1992 Super Bass. See Marechal1992Circuit. */
class Marechal1992 final : public CircuitAmp<dsp::Marechal1992Circuit>
{
public:
    Marechal1992 (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::Marechal1992Circuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float>& input;
};
}
