#pragma once

#include "CircuitStage.h"
#include "Medida3Circuit.h"

namespace barulheira
{
/** lead sound of a rack preamp after the Custom Audio Electronics 3+ SE, with the power amp Mesa/Boogie 2:90. See Medida3Circuit. */
class Medida3 final : public CircuitAmp<dsp::Medida3Circuit>
{
public:
    Medida3 (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::Medida3Circuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float>& bright;
};
}
