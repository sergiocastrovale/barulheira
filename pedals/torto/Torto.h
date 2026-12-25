#pragma once

#include "CircuitStage.h"
#include "TortoCircuit.h"

namespace barulheira
{
/** Fuzz after the Sola Sound Tone Bender Professional MkII. See TortoCircuit. */
class Torto final : public CircuitPedal<TortoCircuit>
{
public:
    explicit Torto (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    TortoCircuit::Controls getControls() const override;
    int getSwitches() const override                            { return juce::roundToInt (source.load()); }

    const std::atomic<float>& source = raw ("source");
};
}
