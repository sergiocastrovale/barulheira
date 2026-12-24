#pragma once

#include "CircuitStage.h"
#include "Marechal2203Circuit.h"

namespace barulheira
{
/** British 100 watt head after the Marshall JCM800 2203. See Marechal2203Circuit. */
class Marechal2203 final : public CircuitAmp<dsp::Marechal2203Circuit>
{
public:
    Marechal2203 (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::Marechal2203Circuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float>& low;
};
}
