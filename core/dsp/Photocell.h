#pragma once

#include "Section.h"

namespace barulheira::dsp::circuit
{
/** A light and a photocell of cadmium sulphide in one case. The curve is that of Hamamatsu's P873-13: 280k at 0.1 mA, 21k at
    1 mA, 2k at 20 mA. The more light, the faster it follows: 4.4 ms at 2k. */
struct Photocell
{
    /** What the cell would conduct, in siemens, if the light stayed at so many amperes. dark: without any. */
    static Pair settled (Pair amperes, double dark = 1.0e-7)
    {
        std::array<double, Pair::size> i;
        amperes.store (i.data());

        for (auto& a : i)
        {
            const auto decades = std::log10 (500.0 * (a + std::sqrt (a * a + 1.0e-12)));
            const auto kiloohms = decades < -1.0 ? 2.462 - 1.326 * (decades + 1.0) : 1.302 + decades * (0.166 * decades - 0.994);
            a = 1.0e-3 * std::pow (10.0, -kiloohms) + dark;
        }

        return Pair::load (i.data());
    }

    void move (Pair target, double seconds)     { siemens = siemens + (target * target - siemens * siemens) * Pair (speed * seconds); }

    static constexpr double speed = 454545.0;
    Pair siemens { 0.0 };
};
}
