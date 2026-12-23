#pragma once

#include "dsp/Ring.h"

#include <array>

namespace barulheira
{
/** The looper of Feitio. It always records, until it is switched on: then it plays what it heard last.
    Time is counted in ticks of the pedal's clock. */
class MicroLooper
{
public:
    enum Mode { env, tape, stretch };
    using Frame = std::array<float, 2>;                 // left, right

    static constexpr int loopTicks = 64000;             // 1 s at a clock of 64 kHz, 32 s at 2 kHz

    struct Settings
    {
        float length, modify;                           // knobs 0...1
        int mode;
        bool on, overdub, spread;
    };

    /** The knob's speeds and stretches with the ranges of the MIDI manual. Negative is backwards. */
    static double tapeSpeed (float knob);
    static double stretchRate (float knob);             // how fast the slices move through the loop, 0 is stalled
    static bool stretchForwards (float knob)            { return knob * 127.0f >= 60.5f; }

    void prepare();
    void reset();

    /** fade is the length of all cross-fades. */
    void setControls (const Settings&, int fade, double panPerTick);

    /** heard is recorded while the looper is off, and clean is what overdubs take. Playing tells that notes are coming in. */
    Frame tick (Frame heard, Frame clean, bool playing);

private:
    static constexpr int memorySize = 65536, mask = memorySize - 1;         // a little more than the loop, for cross-fades

    float at (size_t side, double position) const;
    float loopAt (size_t side, double position) const;
    void overdub (size_t side, double from, double to, float before, float now);
    void jump (std::array<double, 2> to, int ticks);
    double wrap (double position) const;
    void capture();
    void release();
    void nextSlice (bool playing);

    std::array<std::vector<float>, 2> memory;
    Settings settings {};
    int write = 0, start = 0, fade = 64;
    bool looping = false;
    float level = 0.0f, recordLevel = 1.0f, dubLevel = 0.0f;
    Frame dubbed {};                                    // what overdubbing added last

    // One play head per side. After a jump the old position fades out.
    std::array<double, 2> position {}, old {}, speed {};
    int fading = 0, fadeTicks = 1;
    int region = loopTicks;                             // tape mode plays the last part of the loop

    double inSlice = 0.0, anchor = 0.0;
    float pan = 0.0f, panTarget = 0.0f;
    double panPhase = 0.0, panStep = 0.0;
};
}
