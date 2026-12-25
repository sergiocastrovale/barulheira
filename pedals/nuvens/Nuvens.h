#pragma once

#include "NuvensModule.h"
#include "Pedal.h"

namespace barulheira
{
/** Clouds of sound after the Mutable Instruments Clouds. See nuvens::Module. */
class Nuvens final : public Pedal
{
public:
    explicit Nuvens (ParameterState&);
    static PedalType type();

    PedalLayout createLayout() override;

private:
    /** What the knob Blend does, one after the other. */
    static constexpr std::array<const char*, 4> jobs { "blend", "spread", "feedback", "reverb" };

    void prepareEffect() override;
    void processEffect (juce::AudioBuffer<float>&) override;
    void resetEffect() override;
    double secondsOfEchoes() const override;

    nuvens::Module::Controls getControls() const;
    bool isTrigger (double beatsPerSample);

    /** The four lamps, as the module lights them. For the editor. */
    struct Lamps
    {
        std::array<float, 4> values {};
        int job = -1;
        enum { level, chosen, amounts } show = level;
        juce::uint32 since = 0;
    };

    enum class Light { green, other };
    float brightness (int lamp, Light);

    double knob (const char* control) const                     { return raw (control) * 0.01; }

    const std::atomic<float> &freeze = raw ("freeze"), &function = raw ("function"), &mode = raw ("mode"), &quality = raw ("quality"),
                             &clock = raw ("trigger"), &level = raw ("level"), &random = raw ("random");
    std::array<const std::atomic<float>*, 10> knobs;
    nuvens::Module module;
    double beat = 0.0, lastPulse = -1.0;
    Lamps lamps;
};
}
