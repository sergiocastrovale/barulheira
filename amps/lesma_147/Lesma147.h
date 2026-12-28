#pragma once

#include "CircuitStage.h"
#include "Lesma147Circuit.h"

namespace barulheira
{
/** Rotating speaker with its own 40 watts, after the Leslie 147. See Lesma147Circuit. */
class Lesma147 final : public CircuitAmp<dsp::Lesma147Circuit>
{
public:
    Lesma147 (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::Lesma147Circuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float> &fast, &stereo;
};
}
