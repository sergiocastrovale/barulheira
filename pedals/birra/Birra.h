#pragma once

#include "BirraCircuit.h"
#include "CircuitStage.h"

namespace barulheira
{
/** Wah after the Vox V846 and the Cry Baby. See BirraCircuit. */
class Birra final : public CircuitPedal<BirraCircuit>
{
public:
    explicit Birra (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    BirraCircuit::Controls getControls() const override;
    int getSwitches() const override                            { return 10 * juce::roundToInt (version.load()) + juce::roundToInt (source.load()); }

    const std::atomic<float>& version = raw ("version");
    const std::atomic<float>& source = raw ("source");
};
}
