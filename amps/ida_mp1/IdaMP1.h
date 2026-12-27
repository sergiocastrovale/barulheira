#pragma once

#include "CircuitStage.h"
#include "IdaMP1Circuit.h"

namespace barulheira
{
/** American rack preamp with programs after the ADA MP-1, with the power amp Mesa/Boogie 2:90. See IdaMP1Circuit. */
class IdaMP1 final : public CircuitAmp<dsp::IdaMP1Circuit>
{
public:
    IdaMP1 (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::IdaMP1Circuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float>& voicing;
};
}
