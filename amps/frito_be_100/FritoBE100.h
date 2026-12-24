#pragma once

#include "CircuitStage.h"
#include "FritoBE100Circuit.h"

namespace barulheira
{
/** American 100 watt head after the Friedman BE-100. See FritoBE100Circuit. */
class FritoBE100 final : public CircuitAmp<dsp::FritoBE100Circuit>
{
public:
    FritoBE100 (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::FritoBE100Circuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float> &channel, &bright, &voice, &fat, &c45, &saturation;
};
}
