#pragma once

#include "CircuitStage.h"
#include "DimensaoCircuit.h"

namespace barulheira
{
/** Stereo chorus after the Boss DC-2 Dimension C: two delays that move against each other, and four buttons. See DimensaoCircuit. */
class Dimensao final : public CircuitPedal<DimensaoCircuit>
{
public:
    explicit Dimensao (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    DimensaoCircuit::Controls getControls() const override  { return { juce::roundToInt (mode.load()), hasTwoCables() }; }
    int getSwitches() const override                        { return 2 * juce::roundToInt (mode.load()) + (hasTwoCables() ? 1 : 0); }

    /** On a mono track there is only one place to go. */
    bool hasTwoCables() const                               { return stereo > 0.5f && channels > 1; }

    const std::atomic<float> &mode, &stereo;
};
}
