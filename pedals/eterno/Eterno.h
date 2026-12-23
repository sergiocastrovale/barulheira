#pragma once

#include "HeldSound.h"
#include "Pedal.h"

namespace barulheira
{
/** Holds the present sound while you play over it, after the Electro-Harmonix Freeze.

    The clean signal always passes. FAST and SLOW hold while the switch is on. In LATCH every press holds what is
    heard at that moment instead of what was held before, and two quick ones end it.
*/
class Eterno final : public Pedal
{
public:
    explicit Eterno (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    enum Mode { fast, slow, latch };

    void prepareEffect() override;
    void processEffect (juce::AudioBuffer<float>&) override;
    void resetEffect() override;

    void listenToSwitch();
    void holdNow();
    void leave (double seconds);
    float levelGain() const                                 { return 2.0f * juce::square (level * 0.01f); }

    const std::atomic<float>& level = raw ("level");
    const std::atomic<float>& mode  = raw ("mode");
    const std::atomic<float>& hold  = raw ("hold");

    std::unique_ptr<HeldSound::Tools> tools;
    std::array<HeldSound, 4> sounds;                        // the present one, and older ones that fade out
    std::array<dsp::Ring, 2> past;
    juce::SmoothedValue<float> wetGain;
    bool wasOn = false, waiting = false;
    juce::int64 sincePress = 0;
    std::atomic<bool> sounding { false };
};
}
