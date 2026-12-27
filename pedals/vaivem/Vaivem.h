#pragma once

#include "CircuitStage.h"
#include "VaivemCircuit.h"

namespace barulheira
{
/** Tape echo after the Maestro Echoplex EP-3. See VaivemCircuit. */
class Vaivem final : public CircuitPedal<VaivemCircuit>
{
public:
    explicit Vaivem (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    VaivemCircuit::Controls getControls() const override        { return { knob (0), knob (1), knob (2), delayInTime() }; }
    int getSwitches() const override                            { return follows() ? juce::roundToInt (1000.0 * transport.beatsPerMinute) : 0; }
    double secondsOfEchoes() const override                     { return knob (0) > 0.5 ? 0.0 : 15.0; }     // beyond that they grow by themselves

    bool follows() const                                        { return sync > 0.5f && transport.beatsPerMinute > 0.0; }
    /** Position of the slider, or the closest one that makes the echo a note of the song. */
    double delayInTime() const;

    const std::atomic<float>& sync = raw ("sync");
};
}
