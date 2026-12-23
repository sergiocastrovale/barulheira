#pragma once

#include "Pedal.h"
#include "Phaser.h"

namespace barulheira
{
/** Phaser with the controls of the Boss PH-3. See Phaser. */
class Espiral final : public Pedal
{
public:
    explicit Espiral (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

    /** The note length closest to a time, in beats. Dotted notes count too. */
    static double nearestNote (double beats);

private:
    void prepareEffect() override               { phaser.prepare (sampleRate); }
    void processEffect (juce::AudioBuffer<float>&) override;
    void resetEffect() override                 { phaser.reset (settings()); }

    Phaser::Settings settings() const;

    const std::atomic<float>& rate  = raw ("rate");
    const std::atomic<float>& depth = raw ("depth");
    const std::atomic<float>& res   = raw ("res");
    const std::atomic<float>& stage = raw ("stage");
    const std::atomic<float>& sync  = raw ("sync");

    Phaser phaser;
};
}
