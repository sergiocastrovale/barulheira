#pragma once

#include "CircuitStage.h"
#include "RepeteCircuit.h"

namespace barulheira
{
/** Digital delay after the Boss DD-2. See RepeteCircuit. */
class Repete final : public CircuitPedal<RepeteCircuit>
{
public:
    explicit Repete (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    RepeteCircuit::Controls getControls() const override    { return { knob (0), knob (1), getDelay(), getMode(), hold > 0.5f, hasTwoCables() }; }
    /** A new tempo moves the delay like a switch. */
    int getSwitches() const override
    {
        return getMode() + (hold > 0.5f ? 4 : 0) + (hasTwoCables() ? 8 : 0) + (follows() ? 16 * juce::roundToInt (1000.0 * transport.beatsPerMinute) : 0);
    }

    /** Near the end of the knob the echoes grow by themselves, and what it holds stays too. */
    double secondsOfEchoes() const override                 { return knob (1) > 0.85 || getMode() == 3 ? 0.0 : 20.0; }

    int getMode() const                                     { return juce::roundToInt (mode.load()); }
    /** On a mono track there is only one place to go. */
    bool hasTwoCables() const                               { return stereo > 0.5f && channels > 1; }
    bool follows() const                                    { return sync > 0.5f && transport.beatsPerMinute > 0.0; }
    /** Seconds, or the closest note of the song that the mode can make. */
    double getDelay() const;

    const std::atomic<float> &mode = raw ("mode"), &hold = raw ("hold"), &sync = raw ("sync"), &stereo = raw ("stereo");
};
}
