#pragma once

#include "CircuitStage.h"
#include "Galego800Circuit.h"

namespace barulheira
{
/** American 300 + 100 watt bass head after the Gallien-Krueger 800RB. See Galego800Circuit. */
class Galego800 final : public CircuitAmp<dsp::Galego800Circuit>
{
public:
    Galego800 (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    dsp::Galego800Circuit::Controls getControls() const override;
    int getSwitches() const override;

    std::array<const std::atomic<float>*, 5> switches;
};
}
