#pragma once

#include "dsp/Ring.h"

#include <array>

namespace barulheira
{
/** The wet channel of Feitio: a cluster of echoes, a delay, or a sampler that plays slower, faster or backwards.
    Time is counted in ticks of the pedal's clock. */
class Ambience
{
public:
    enum Mode { reverb, delay, slip };
    using Frame = std::array<float, 2>;                 // left, right

    struct Settings
    {
        float time, modify;                             // knobs 0...1
        int mode;
        bool on, freeze, spread;
    };

    static constexpr int longestDelay = 32000;          // ticks: 0.5 s at a clock of 64 kHz, 16 s at 2 kHz
    static int delayTicks (float knob)                  { return 400 + juce::roundToInt ((longestDelay - 400) * knob * knob); }

    /** Slip goes from half to double speed in semitones, backwards on the left side of the knob. */
    static double slipSpeed (float knob);

    void prepare();
    void reset (const Settings&);

    /** fade is the length of all cross-fades. */
    void setControls (const Settings&, int fade, double panPerTick);
    Frame tick (Frame);

private:
    void setSize (int wanted);
    Frame readAt (int ticks) const                      { return { ring[0].read (ticks), ring[1].read (ticks) }; }
    Frame cluster (Frame), echo (Frame), slipping (Frame);

    std::array<dsp::Ring, 2> ring;
    Settings settings {}, active {};                    // active follows once the old sound has been faded out
    int fade = 64;
    float level = 0.0f, entry = 0.0f, frozen = 0.0f;    // gains: of what comes out, of what goes in
    bool asleep = false;

    int size = 1000, oldSize = 1000, fading = 0;        // ticks; the old one fades out
    std::array<std::array<dsp::Diffuser, 4>, 2> smear;
    std::array<dsp::Diffuser, 2> blur;

    double age = 2.0, oldAge = 2.0;                     // of the sampler's play head
    int inWindow = 0;
    bool writing = true;
    float writeLevel = 1.0f;
    double panPhase = 0.0, panStep = 0.0;
};
}
