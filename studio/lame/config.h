/* What LAME's configure script would find out, for every system that we build on. Without its code for special processors,
   so it builds the same everywhere. */
#pragma once

#include <stdint.h>

#define PACKAGE "lame"
#define LAME_LIBRARY_BUILD 1
#define PROTOTYPES 1
#define STDC_HEADERS 1
#define HAVE_ERRNO_H 1
#define HAVE_FCNTL_H 1
#define HAVE_LIMITS_H 1
#define HAVE_STDINT_H 1
#define HAVE_STDLIB_H 1
#define HAVE_STRING_H 1
#define HAVE_STRCHR 1
#define HAVE_MEMCPY 1
#define USE_FAST_LOG 1

typedef float ieee754_float32_t;
typedef double ieee754_float64_t;
typedef long double ieee854_float80_t;
