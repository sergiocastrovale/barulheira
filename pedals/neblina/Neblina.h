#pragma once

#include "Pedal.h"
#include "Reverb.h"

namespace barulheira
{
/** Reverb with the controls of the Strymon blueSky V2. See Reverb. */
class Neblina final : public Pedal
{
public:
    explicit Neblina (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    void prepareEffect() override;
    void processEffect (juce::AudioBuffer<float>&) override;
    void resetEffect() override;
    double secondsOfEchoes() const override                     { return 20.0; }

    Reverb::Settings settings() const;
    void setMix (bool atOnce);

    const std::atomic<float>& decay    = raw ("decay");
    const std::atomic<float>& preDelay = raw ("predelay");
    const std::atomic<float>& mix      = raw ("mix");
    const std::atomic<float>& low      = raw ("low");
    const std::atomic<float>& high     = raw ("high");
    const std::atomic<float>& shimmer  = raw ("shimmer");
    const std::atomic<float>& verb     = raw ("verb");
    const std::atomic<float>& mod      = raw ("mod");

    Reverb reverb;
    juce::AudioBuffer<float> wet;
    juce::SmoothedValue<float> dryGain, wetGain;
};
}
