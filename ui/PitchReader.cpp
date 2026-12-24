#include "PitchReader.h"

namespace barulheira
{
PitchReader::PitchReader (Plugin& p) : plugin (p)
{
}

void PitchReader::start()
{
    while (plugin.tuner.pull (samples.data(), (int) samples.size()) > 0) {}
    hz = 0.0;
    detectorRate = 0.0;
}

bool PitchReader::refresh()
{
    if (const auto rate = plugin.getSampleRate(); rate > 0.0 && ! juce::exactlyEqual (rate, detectorRate))
    {
        detectorRate = rate;
        detector.prepare (rate);
    }

    if (detectorRate <= 0.0)
        return false;

    while (const auto count = plugin.tuner.pull (samples.data(), (int) samples.size()))
        detector.push (samples.data(), count);

    if (++ticks % 2 != 0)
        return false;

    const auto before = hz;

    if (const auto pitch = detector.detect())
    {
        // Follow a new note at once, and calm down small wobbles of the same one.
        const auto sameNote = hz > 0.0 && std::abs (std::log2 (pitch->hz / hz)) < 0.03;
        hz = sameNote ? hz + 0.35 * (pitch->hz - hz) : pitch->hz;
        silentTicks = 0;
    }
    else if (++silentTicks > 12)
    {
        hz = 0.0;
    }

    return ! juce::exactlyEqual (before, hz);
}
}
