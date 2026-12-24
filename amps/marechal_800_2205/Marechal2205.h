#pragma once

#include "CircuitStage.h"
#include "Marechal2205Circuit.h"

namespace barulheira
{
/** British 50 watt head after the Marshall JCM800 2205. See Marechal2205Circuit. */
class Marechal2205 final : public CircuitAmp<dsp::Marechal2205Circuit>
{
public:
    Marechal2205 (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::Marechal2205Circuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float>& boost;
};
}
