#pragma once

#include "CircuitStage.h"
#include "RemoinhoCircuit.h"

namespace barulheira
{
/** Phaser and vibrato after the Shin-ei Uni-Vibe. See RemoinhoCircuit. */
class Remoinho final : public CircuitPedal<RemoinhoCircuit>
{
public:
    explicit Remoinho (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    RemoinhoCircuit::Controls getControls() const override;
    int getSwitches() const override                            { return 10 * juce::roundToInt (mode.load()) + juce::roundToInt (source.load()); }

    const std::atomic<float>& mode = raw ("mode");
    const std::atomic<float>& source = raw ("source");
};
}
