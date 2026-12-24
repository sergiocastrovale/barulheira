#pragma once

#include "Plugin.h"
#include "dsp/PitchDetector.h"

namespace barulheira
{
/** Follows the pitch of what the plugin gives to the tuner. Only one at a time can do that. */
class PitchReader
{
public:
    explicit PitchReader (Plugin&);

    /** Call before the plugin gives anything: what is left from the last time is of no use. */
    void start();
    /** Call about 30 times a second. True if the pitch has changed. */
    bool refresh();
    /** 0 without a note. */
    double getHz() const                                        { return hz; }

private:
    Plugin& plugin;
    dsp::PitchDetector detector;
    std::vector<float> samples = std::vector<float> (8192);
    double detectorRate = 0.0, hz = 0.0;
    int ticks = 0, silentTicks = 0;
};
}
