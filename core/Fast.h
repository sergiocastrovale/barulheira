#pragma once

/** Compiles the circuits a second time, for processors with AVX2 and FMA (Intel since 2013, AMD since 2015).

    CMake writes one small file for each source file of a pedal or an amp. It includes this one and then the source file.
    From the end of this file on

    - the namespace barulheira is called barulheira_fast, so both versions fit into one program,
    - Pair multiplies and adds in one step,
    - the compiler may use the new instructions. Microsoft's uses them for Pair without being asked.

    Everything that both versions share has to be included before that. Otherwise the linker could take the fast copy of
    a shared function for the whole program, and that would crash on an older processor. scripts/check_fast.py looks for that.
*/

#include "Amp.h"
#include "Pedal.h"

#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_core/juce_core.h>
#include <juce_dsp/juce_dsp.h>
#include <juce_graphics/juce_graphics.h>

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <complex>
#include <concepts>
#include <cstdint>
#include <numbers>
#include <optional>
#include <tuple>
#include <utility>
#include <vector>

#if BARULHEIRA_HAS_FAST
 #include <immintrin.h>

 #define BARULHEIRA_FAST 1

namespace barulheira_fast
{
using namespace barulheira;

namespace dsp
{
    using namespace barulheira::dsp;

    namespace circuit
    {
        using namespace barulheira::dsp::circuit;
    }
}
}

 #define barulheira barulheira_fast

 #if defined (__clang__)
  #pragma clang attribute push (__attribute__ ((target ("avx2,fma"))), apply_to = function)
  #define BARULHEIRA_FAST_END _Pragma ("clang attribute pop")
 #elif defined (__GNUC__)
  #pragma GCC target ("avx2,fma")
 #endif
#endif

#ifndef BARULHEIRA_FAST_END
 #define BARULHEIRA_FAST_END
#endif
