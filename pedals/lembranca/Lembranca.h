#pragma once

#include "CircuitStage.h"
#include "LembrancaCircuit.h"

namespace barulheira
{
/** Digital delay after the TC Electronic Flashback. See LembrancaCircuit. */
class Lembranca final : public CircuitPedal<LembrancaCircuit>
{
public:
    explicit Lembranca (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    LembrancaCircuit::Controls getControls() const override;
    int getSwitches() const override;
    double secondsOfEchoes() const override;

    static int chosen (const std::atomic<float>& control)       { return juce::roundToInt (control.load()); }
    bool follows() const                                        { return sync > 0.5f && transport.beatsPerMinute > 0.0; }

    const std::atomic<float> &character = raw ("type"), &notes = raw ("notes"), &sync = raw ("sync");
};
}
