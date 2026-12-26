#pragma once

#include "Altivo103Circuit.h"
#include "CircuitStage.h"

namespace barulheira
{
/** British 100 watt head after the Hiwatt DR103 with four inputs. See Altivo103Circuit. */
class Altivo103 final : public CircuitAmp<dsp::Altivo103Circuit>
{
public:
    Altivo103 (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::Altivo103Circuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float>& input;
};
}
