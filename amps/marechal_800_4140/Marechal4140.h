#pragma once

#include "CircuitStage.h"
#include "Marechal4140Circuit.h"

namespace barulheira
{
/** British 100 watt combo after the Marshall 4140 "Club and Country" of 1981. See Marechal4140Circuit. */
class Marechal4140 final : public CircuitAmp<dsp::Marechal4140Circuit>
{
public:
    Marechal4140 (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::Marechal4140Circuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float> &input, &bright, &boost;
};
}
