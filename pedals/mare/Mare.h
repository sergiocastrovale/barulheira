#pragma once

#include "CircuitStage.h"
#include "MareCircuit.h"

namespace barulheira
{
/** Stereo chorus after the Boss CH-1 Super Chorus. See MareCircuit. */
class Mare final : public CircuitPedal<MareCircuit>
{
public:
    explicit Mare (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    MareCircuit::Controls getControls() const override      { return { knob (0), knob (1), knob (2), knob (3), hasTwoCables() }; }
    int getSwitches() const override                        { return hasTwoCables(); }

    /** On a mono track there is only one place to go. */
    bool hasTwoCables() const                               { return stereo > 0.5f && channels > 1; }

    const std::atomic<float>& stereo;
};
}
