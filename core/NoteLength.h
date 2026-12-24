#pragma once

#include <cmath>
#include <limits>

namespace barulheira
{
/** The note length closest to a time, both in beats. Dotted notes count too. Only notes between the limits are
    considered, which have to be far enough apart for one. */
inline double nearestNote (double beats, double shortest = 0.0, double longest = std::numeric_limits<double>::infinity())
{
    auto best = 0.0;

    for (auto note = 1.0 / 32.0; note < 100.0; note *= 2.0)
        for (const auto length : { note, 1.5 * note })
            if (length >= shortest && length <= longest && (best <= 0.0 || std::abs (std::log (length / beats)) < std::abs (std::log (best / beats))))
                best = length;

    return best;
}
}
