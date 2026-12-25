// The whole program of the module in one piece, for NuvensModule.cpp. Only this file and README.md are ours.
#pragma once

#define _USE_MATH_DEFINES
#define TEST 1                          // plain C++ in place of the instructions of its processor

#if defined (__GNUC__)
 #pragma GCC system_header              // no warnings about code that is not ours
#elif defined (_MSC_VER)
 #pragma warning (push, 0)
 #define __attribute__(x)
#endif

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>

#include "stmlib/dsp/atan.cc"
#include "stmlib/dsp/units.cc"
#include "stmlib/utils/random.cc"
#include "clouds/resources.cc"
#include "clouds/dsp/correlator.cc"
#include "clouds/dsp/mu_law.cc"
#include "clouds/dsp/pvoc/frame_transformation.cc"
#include "clouds/dsp/pvoc/stft.cc"
#include "clouds/dsp/pvoc/phase_vocoder.cc"
#include "clouds/dsp/granular_processor.cc"

#if defined (_MSC_VER) && ! defined (__GNUC__)
 #undef __attribute__
 #pragma warning (pop)
 #pragma warning (disable: 4244 4324)   // its templates are made after this line, and its memory is aligned
#endif

#undef TEST
