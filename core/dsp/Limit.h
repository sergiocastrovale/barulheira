#pragma once

#include "Pair.h"

namespace barulheira::dsp::circuit
{
/** An amplifier that reaches the end of its supply: a clean middle and short bends. */
inline Pair limited (Pair x, double limit)
{
    const auto r = x * Pair (1.0 / limit), r2 = r * r, r4 = r2 * r2;
    return x / sqrt (sqrt (sqrt (Pair (1.0) + r4 * r4)));
}
}
