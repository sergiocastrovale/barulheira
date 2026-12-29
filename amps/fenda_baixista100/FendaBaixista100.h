#pragma once

#include "CircuitStage.h"
#include "FendaBaixista100Circuit.h"

namespace barulheira
{
/** American 100 watt bass head with two channels, after the Fender Bassman 100. See FendaBaixista100Circuit. */
class FendaBaixista100 final : public CircuitAmp<dsp::FendaBaixista100Circuit>
{
public:
    FendaBaixista100 (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::FendaBaixista100Circuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float> &bright, &deep, &input;
};
}
