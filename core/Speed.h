#pragma once

#include <type_traits>

/** Whether this program has every circuit twice. See Fast.h. */
#if defined (__x86_64__) || defined (_M_X64)
 #define BARULHEIRA_HAS_FAST 1
#else
 #define BARULHEIRA_HAS_FAST 0
#endif

namespace barulheira
{
/** Whether new pedals and amps get the circuits for newer processors. At first, that is what this processor can run.
    Only tests change it. */
bool& useFastCircuits();

/** Makes a pedal or an amp in one of two versions. */
template <typename Function>
struct Maker
{
    Function plain = nullptr, fast = nullptr;

    Maker() = default;

    /** From a lambda without captures. */
    template <typename Lambda> requires std::is_convertible_v<Lambda, Function>
    Maker (Lambda lambda) : plain (lambda) {}

    template <typename... Args>
    auto operator() (Args&&... args) const      { return (fast != nullptr && useFastCircuits() ? fast : plain) (args...); }
};
}
