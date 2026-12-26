#pragma once

#include "CircuitStage.h"
#include "AmparoB15Circuit.h"

namespace barulheira
{
/** American bass amp of 1965 after the Ampeg B-15NC "Portaflex". See AmparoB15Circuit. */
class AmparoB15 final : public CircuitAmp<dsp::AmparoB15Circuit>
{
public:
    AmparoB15 (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::AmparoB15Circuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float>& input;
};
}
