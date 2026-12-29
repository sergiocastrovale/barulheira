#pragma once

#include "CircuitStage.h"
#include "Marechal100Circuit.h"

namespace barulheira
{
/** British 100 watt head after the Marshall JTM45/100 of 1966 with KT66 tubes. See Marechal100Circuit. */
class Marechal100 final : public CircuitAmp<dsp::Marechal100Circuit>
{
public:
    Marechal100 (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::Marechal100Circuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float>& input;
};
}
