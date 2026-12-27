#pragma once

#include <juce_core/juce_core.h>

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>

#if defined (__SSE2__) || defined (_M_X64)
 #if BARULHEIRA_FAST
  #include <immintrin.h>
 #else
  #include <emmintrin.h>
 #endif
#elif defined (__aarch64__) || defined (_M_ARM64)
 #include <arm_neon.h>
#endif

namespace barulheira::dsp::circuit
{
/** Two doubles calculated at once. Compilers differ widely in finding such pairs by themselves,
    and Microsoft's finds almost none, which made the circuit cost twice as much on Windows. */
struct Pair
{
    static constexpr size_t size = 2;

    Pair() = default;

   #if defined (__SSE2__) || defined (_M_X64)
    __m128d v;

    Pair (__m128d x) : v (x) {}
    explicit Pair (double x) : v (_mm_set1_pd (x)) {}
    static Pair load (const double* p)                  { return _mm_loadu_pd (p); }
    void store (double* p) const                        { _mm_storeu_pd (p, v); }
    friend Pair operator+ (Pair a, Pair b)              { return _mm_add_pd (a.v, b.v); }
    friend Pair operator- (Pair a, Pair b)              { return _mm_sub_pd (a.v, b.v); }
    friend Pair operator* (Pair a, Pair b)              { return _mm_mul_pd (a.v, b.v); }
    friend Pair operator/ (Pair a, Pair b)              { return _mm_div_pd (a.v, b.v); }
   #if BARULHEIRA_FAST
    /** a * b + c in one step. */
    friend Pair mulAdd (Pair a, Pair b, Pair c)         { return _mm_fmadd_pd (a.v, b.v, c.v); }
    /** c - a * b in one step. */
    friend Pair mulSub (Pair a, Pair b, Pair c)         { return _mm_fnmadd_pd (a.v, b.v, c.v); }
   #else
    friend Pair mulAdd (Pair a, Pair b, Pair c)         { return a * b + c; }
    friend Pair mulSub (Pair a, Pair b, Pair c)         { return c - a * b; }
   #endif
    friend Pair max (Pair a, Pair b)                    { return _mm_max_pd (a.v, b.v); }
    friend Pair min (Pair a, Pair b)                    { return _mm_min_pd (a.v, b.v); }
    friend Pair abs (Pair a)                            { return _mm_andnot_pd (_mm_set1_pd (-0.0), a.v); }
    friend Pair sqrt (Pair a)                           { return _mm_sqrt_pd (a.v); }
    /** The value must not be negative. */
    friend Pair withSign (Pair value, Pair sign)        { return _mm_or_pd (value.v, _mm_and_pd (_mm_set1_pd (-0.0), sign.v)); }
    double largest() const                              { return _mm_cvtsd_f64 (_mm_max_sd (v, _mm_unpackhi_pd (v, v))); }

    /** Cuts off the fractions, and gives the whole numbers as indices too. Not for negative values. */
    Pair whole (size_t& first, size_t& second) const
    {
        const auto n = _mm_cvttpd_epi32 (v);
        first = (size_t) _mm_cvtsi128_si32 (n);
        second = (size_t) _mm_cvtsi128_si32 (_mm_shuffle_epi32 (n, 1));
        return _mm_cvtepi32_pd (n);
    }

    /** Two neighbours from each of two places: the first ones become a pair, and the second ones. */
    static void loadCrossed (const double* a, const double* b, Pair& firsts, Pair& seconds)
    {
        const auto x = _mm_loadu_pd (a), y = _mm_loadu_pd (b);
        firsts = _mm_unpacklo_pd (x, y);
        seconds = _mm_unpackhi_pd (x, y);
    }

    /** 2^n, where n is the integer in the low bits. Part of fastExp(). */
    Pair lowBitsAsPowerOfTwo() const
    {
        return _mm_castsi128_pd (_mm_add_epi64 (_mm_slli_epi64 (_mm_castpd_si128 (v), 52), _mm_set1_epi64x (0x3ff0000000000000ll)));
    }
   #elif defined (__aarch64__) || defined (_M_ARM64)
    float64x2_t v;

    Pair (float64x2_t x) : v (x) {}
    explicit Pair (double x) : v (vdupq_n_f64 (x)) {}
    static Pair load (const double* p)                  { return vld1q_f64 (p); }
    void store (double* p) const                        { vst1q_f64 (p, v); }
    friend Pair operator+ (Pair a, Pair b)              { return vaddq_f64 (a.v, b.v); }
    friend Pair operator- (Pair a, Pair b)              { return vsubq_f64 (a.v, b.v); }
    friend Pair operator* (Pair a, Pair b)              { return vmulq_f64 (a.v, b.v); }
    friend Pair operator/ (Pair a, Pair b)              { return vdivq_f64 (a.v, b.v); }
    friend Pair mulAdd (Pair a, Pair b, Pair c)         { return vfmaq_f64 (c.v, a.v, b.v); }
    friend Pair mulSub (Pair a, Pair b, Pair c)         { return vfmsq_f64 (c.v, a.v, b.v); }
    friend Pair max (Pair a, Pair b)                    { return vmaxq_f64 (a.v, b.v); }
    friend Pair min (Pair a, Pair b)                    { return vminq_f64 (a.v, b.v); }
    friend Pair abs (Pair a)                            { return vabsq_f64 (a.v); }
    friend Pair sqrt (Pair a)                           { return vsqrtq_f64 (a.v); }
    friend Pair withSign (Pair value, Pair sign)        { return vbslq_f64 (vdupq_n_u64 (0x8000000000000000ull), sign.v, value.v); }
    double largest() const                              { return vmaxvq_f64 (v); }

    Pair whole (size_t& first, size_t& second) const
    {
        const auto n = vcvtq_s64_f64 (v);
        first = (size_t) vgetq_lane_s64 (n, 0);
        second = (size_t) vgetq_lane_s64 (n, 1);
        return vcvtq_f64_s64 (n);
    }

    static void loadCrossed (const double* a, const double* b, Pair& firsts, Pair& seconds)
    {
        const auto x = vld1q_f64 (a), y = vld1q_f64 (b);
        firsts = vtrn1q_f64 (x, y);
        seconds = vtrn2q_f64 (x, y);
    }

    Pair lowBitsAsPowerOfTwo() const
    {
        return vreinterpretq_f64_s64 (vaddq_s64 (vshlq_n_s64 (vreinterpretq_s64_f64 (v), 52), vdupq_n_s64 (0x3ff0000000000000ll)));
    }
   #else
    double v[2];

    Pair (double a, double b) : v { a, b } {}
    explicit Pair (double x) : v { x, x } {}
    static Pair load (const double* p)                  { return { p[0], p[1] }; }
    void store (double* p) const                        { p[0] = v[0]; p[1] = v[1]; }
    friend Pair operator+ (Pair a, Pair b)              { return { a.v[0] + b.v[0], a.v[1] + b.v[1] }; }
    friend Pair operator- (Pair a, Pair b)              { return { a.v[0] - b.v[0], a.v[1] - b.v[1] }; }
    friend Pair operator* (Pair a, Pair b)              { return { a.v[0] * b.v[0], a.v[1] * b.v[1] }; }
    friend Pair operator/ (Pair a, Pair b)              { return { a.v[0] / b.v[0], a.v[1] / b.v[1] }; }
    friend Pair mulAdd (Pair a, Pair b, Pair c)         { return a * b + c; }
    friend Pair mulSub (Pair a, Pair b, Pair c)         { return c - a * b; }
    friend Pair max (Pair a, Pair b)                    { return { std::max (a.v[0], b.v[0]), std::max (a.v[1], b.v[1]) }; }
    friend Pair min (Pair a, Pair b)                    { return { std::min (a.v[0], b.v[0]), std::min (a.v[1], b.v[1]) }; }
    friend Pair abs (Pair a)                            { return { std::abs (a.v[0]), std::abs (a.v[1]) }; }
    friend Pair sqrt (Pair a)                           { return { std::sqrt (a.v[0]), std::sqrt (a.v[1]) }; }
    friend Pair withSign (Pair value, Pair sign)        { return { std::copysign (value.v[0], sign.v[0]), std::copysign (value.v[1], sign.v[1]) }; }
    double largest() const                              { return std::max (v[0], v[1]); }

    Pair whole (size_t& first, size_t& second) const
    {
        first = (size_t) v[0];
        second = (size_t) v[1];
        return { (double) first, (double) second };
    }

    static void loadCrossed (const double* a, const double* b, Pair& firsts, Pair& seconds)
    {
        firsts = { a[0], b[0] };
        seconds = { a[1], b[1] };
    }

    Pair lowBitsAsPowerOfTwo() const
    {
        const auto power = [] (double x) { return std::bit_cast<double> ((std::bit_cast<juce::uint64> (x) << 52) + 0x3ff0000000000000ull); };
        return { power (v[0]), power (v[1]) };
    }
   #endif
};

/** exp() accurate to 2e-10. */
inline Pair fastExp (Pair x)
{
    const Pair log2e (1.4426950408889634), ln2 (0.6931471805599453), shifter (6755399441055744.0);      // 1.5 * 2^52
    const auto c = [] (double value) { return Pair (value); };

    const auto shifted = x * log2e + shifter;
    const auto r = mulSub (shifted - shifter, ln2, x);
    const auto r2 = r * r, r4 = r2 * r2;
    const auto low = mulAdd (r2, mulAdd (r, c (1.0 / 6.0), c (0.5)), c (1.0) + r);
    const auto high = mulAdd (r4, c (1.0 / 40320.0), mulAdd (r2, mulAdd (r, c (1.0 / 5040.0), c (1.0 / 720.0)), mulAdd (r, c (1.0 / 120.0), c (1.0 / 24.0))));
    const auto p = mulAdd (r4, high, low);
    return p * shifted.lowBitsAsPowerOfTwo();
}

/** The same for many values at once. */
template <size_t N>
void fastExp (std::array<double, N>& values)
{
    static_assert (N % Pair::size == 0);

    for (size_t i = 0; i < N; i += Pair::size)
        fastExp (Pair::load (values.data() + i)).store (values.data() + i);
}

/** The first channel of one and the second of the other. */
inline Pair crossed (Pair left, Pair right)
{
    std::array<double, Pair::size> l, r;
    left.store (l.data());
    right.store (r.data());
    l[1] = r[1];
    return Pair::load (l.data());
}
}
