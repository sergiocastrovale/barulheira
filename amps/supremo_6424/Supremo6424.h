#pragma once

#include "CircuitStage.h"
#include "Supremo6424Circuit.h"

namespace barulheira
{
/** Small American combo with two channels and tremolo, after the Supro S6424. See Supremo6424Circuit. */
class Supremo6424 final : public CircuitAmp<dsp::Supremo6424Circuit>
{
public:
    Supremo6424 (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::Supremo6424Circuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float>& input;
};
}
