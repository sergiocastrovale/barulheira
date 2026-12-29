#pragma once

#include "CircuitStage.h"
#include "Prateado1484Circuit.h"

namespace barulheira
{
/** American head with two channels, spring reverb and tremolo, after the Silvertone 1484. See Prateado1484Circuit. */
class Prateado1484 final : public CircuitAmp<dsp::Prateado1484Circuit>
{
public:
    Prateado1484 (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::Prateado1484Circuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float>& input;
};
}
