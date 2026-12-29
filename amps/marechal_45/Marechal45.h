#pragma once

#include "CircuitStage.h"
#include "Marechal45Circuit.h"

namespace barulheira
{
/** British head after the Marshall JTM45 with KT66 tubes. See Marechal45Circuit. */
class Marechal45 final : public CircuitAmp<dsp::Marechal45Circuit>
{
public:
    Marechal45 (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::Marechal45Circuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float>& input;
};
}
