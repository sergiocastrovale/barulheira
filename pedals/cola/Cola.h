#pragma once

#include "ColaCircuit.h"
#include "CircuitStage.h"

namespace barulheira
{
/** Compressor after the Xotic SP. See ColaCircuit. */
class Cola final : public CircuitPedal<ColaCircuit>
{
public:
    explicit Cola (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    ColaCircuit::Controls getControls() const override;
    int getSwitches() const override;

    static int chosen (const std::atomic<float>& control)       { return juce::roundToInt (control.load()); }

    const std::atomic<float> &sustain = raw ("sustain"), &speed = raw ("speed"), &highCut = raw ("high_cut"), &pad = raw ("pad"), &source = raw ("source");
};
}
