#pragma once

#include "CircuitStage.h"
#include "GasoleoVH4Circuit.h"

namespace barulheira
{
/** German 100 watt head with four channels after the Diezel VH4. See GasoleoVH4Circuit. */
class GasoleoVH4 final : public CircuitAmp<dsp::GasoleoVH4Circuit>
{
public:
    GasoleoVH4 (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::GasoleoVH4Circuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float> &bright1, &bright2, &channel;
};
}
