#pragma once

#include "AbracoCircuit.h"
#include "CircuitStage.h"

namespace barulheira
{
/** Compressor after the Xotic SP. See AbracoCircuit. */
class Abraco final : public CircuitPedal<AbracoCircuit>
{
public:
    explicit Abraco (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    AbracoCircuit::Controls getControls() const override;
    int getSwitches() const override;

    static int chosen (const std::atomic<float>& control)       { return juce::roundToInt (control.load()); }

    const std::atomic<float> &sustain = raw ("sustain"), &speed = raw ("speed"), &highCut = raw ("high_cut"), &pad = raw ("pad"), &source = raw ("source");
};
}
