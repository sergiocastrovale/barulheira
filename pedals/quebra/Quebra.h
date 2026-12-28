#pragma once

#include "CircuitStage.h"
#include "QuebraCircuit.h"

namespace barulheira
{
/** Soft overdrive after the first Marshall Bluesbreaker pedal. See QuebraCircuit. */
class Quebra final : public CircuitPedal<QuebraCircuit>
{
public:
    explicit Quebra (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    QuebraCircuit::Controls getControls() const override       { return { knob (0), knob (1), knob (2), (QuebraCircuit::Version) getSwitches() }; }
    int getSwitches() const override                            { return juce::roundToInt (version.load()); }

    const std::atomic<float>& version = raw ("version");
};
}
