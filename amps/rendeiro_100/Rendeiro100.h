#pragma once

#include "CircuitStage.h"
#include "Rendeiro100Circuit.h"

namespace barulheira
{
/** American 120 watt transistor head after the Randall RG100ES. See Rendeiro100Circuit. */
class Rendeiro100 final : public CircuitAmp<dsp::Rendeiro100Circuit>
{
public:
    Rendeiro100 (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::Rendeiro100Circuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float>& channel;
    const std::atomic<float>& boost;
};
}
