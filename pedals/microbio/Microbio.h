#pragma once

#include "CircuitStage.h"
#include "MicrobioCircuit.h"

namespace barulheira
{
/** Guitar synthesizer after the Electro-Harmonix Micro Synthesizer. See MicrobioCircuit. */
class Microbio final : public CircuitPedal<MicrobioCircuit>
{
public:
    explicit Microbio (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    MicrobioCircuit::Controls getControls() const override;
    int getSwitches() const override                            { return juce::roundToInt (100.0f * trimmer + 10.0f * version + source); }

    const std::atomic<float>& trimmer = raw ("trimmer");
    const std::atomic<float>& version = raw ("version");
    const std::atomic<float>& source = raw ("source");
};
}
