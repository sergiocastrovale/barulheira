#pragma once

#include "CircuitStage.h"
#include "GeloCircuit.h"

namespace barulheira
{
/** Japanese transistor combo with two amplifiers and a chorus, after the Roland JC-120. See GeloCircuit. */
class Gelo final : public CircuitAmp<dsp::GeloCircuit>
{
public:
    Gelo (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::GeloCircuit::Controls getControls() const override;
    int getSwitches() const override;

    const std::atomic<float> &effectChannel, &normalBright, &bright, &low, &effect;
};
}
