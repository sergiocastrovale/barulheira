#pragma once

#include "CircuitStage.h"
#include "BancoQuadruploCircuit.h"

namespace barulheira
{
/** American rack preamp with two channels and four modes after the Mesa/Boogie Quad Preamp, with the power amp Mesa/Boogie 2:90.
    See BancoQuadruploCircuit. */
class BancoQuadruplo final : public CircuitAmp<dsp::BancoQuadruploCircuit>
{
public:
    BancoQuadruplo (ParameterState&, const juce::String& slotAndID);
    static AmpType type();

private:
    /** The switches of one channel. */
    struct Switches { const std::atomic<float> &bright, &trebleShift, &bassShift, &deep, &leadBright, &equalizer; };

    dsp::BancoQuadruploCircuit::Controls getControls() const override;
    int getSwitches() const override;
    Switches switchesOf (const juce::String& channel);

    const std::array<Switches, 2> switches;
    const std::atomic<float>& mode;
};
}
