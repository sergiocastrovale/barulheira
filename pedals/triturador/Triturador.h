#pragma once

#include "CircuitStage.h"
#include "TrituradorCircuit.h"

namespace barulheira
{
/** High gain distortion after the Marshall Shredmaster. See TrituradorCircuit. */
class Triturador final : public CircuitPedal<TrituradorCircuit>
{
public:
    explicit Triturador (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    TrituradorCircuit::Controls getControls() const override       { return { knob (0), knob (1), knob (2), knob (3), knob (4) }; }
};
}
