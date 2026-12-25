#include "CabinetModel.h"

#include <juce_dsp/juce_dsp.h>

#include <complex>

namespace barulheira::dsp
{
namespace
{
using Complex = std::complex<double>;

constexpr auto pi = juce::MathConstants<double>::pi;
constexpr double speedOfSound = 343.0;
constexpr double impulseSeconds = 0.045;
constexpr double shadowHertz = 500.0;       // above it, little of the sound behind an open box bends around to the front

/** Typical for each kind, far away on the axis. Not one certain model. */
const Curve& responseOf (Microphone::Type type)
{
    static const Curve dynamic { { { 40, -12 }, { 60, -8 }, { 100, -4 }, { 200, -0.5 }, { 400, 0 }, { 1500, 0 }, { 2500, 1.5 }, { 4000, 4 }, { 5500, 5.5 }, { 7000, 4.5 },
                                   { 10000, 3.5 }, { 12500, 1 }, { 15000, -5 }, { 20000, -14 } } };
    static const Curve ribbon { { { 20, -2 }, { 40, 0 }, { 5000, 0 }, { 8000, -1.5 }, { 12000, -4 }, { 16000, -8 }, { 20000, -13 } } };
    static const Curve condenser { { { 20, -1 }, { 50, 0 }, { 4000, 0 }, { 8000, 2 }, { 12000, 3 }, { 16000, 1.5 }, { 20000, -2 } } };
    return type == Microphone::ribbon ? ribbon : type == Microphone::condenser ? condenser : dynamic;
}

/** Response of a speaker around its resonance, in a closed box or without one. */
double highPass (const CabinetModel::Resonance& r, double hertz)
{
    const auto x = hertz / r.hertz, x2 = x * x;
    return x2 / std::sqrt ((1.0 - x2) * (1.0 - x2) + x2 / (r.quality * r.quality));
}

/** Pressure at the microphone, against that of the same speaker one metre away on its axis with everything in step. */
double closeUp (const CabinetModel& cab, const Microphone& mic, double hertz)
{
    constexpr int rings = 14, slices = 16;
    const auto k = juce::MathConstants<double>::twoPi * hertz / speedOfSound;
    const auto moving = cab.coneRadius / std::sqrt (1.0 + std::pow (hertz / cab.breakUp, 2.0));

    // How much of a sound from the side a microphone hears. Close to a source, those that feel the difference in
    // pressure between front and back get more bass.
    const auto front = mic.type == Microphone::ribbon ? 1.0 : 0.5;
    const auto pickUp = [&] (double distance, double cosine) { return (1.0 - front) + front * cosine * (1.0 + 1.0 / Complex (0.0, k * distance)); };

    Complex sum;
    double area = 0.0;

    for (int i = 0; i < rings; ++i)
    {
        const auto r = cab.coneRadius * (i + 0.5) / rings, weight = r * std::exp (-0.5 * std::pow (r / moving, 4.0));

        for (int j = 0; j < slices; ++j)
        {
            const auto angle = pi * (j + 0.5) / slices;             // the other half is a mirror image
            const auto x = r * std::cos (angle) - mic.position * cab.coneRadius, y = r * std::sin (angle);
            const auto distance = std::sqrt (x * x + y * y + mic.distance * mic.distance);
            sum += weight * std::polar (1.0 / distance, -k * distance) * pickUp (distance, mic.distance / distance);
            area += weight;
        }
    }

    sum /= area;

    // The other speakers of the cabinet only reach over with their low notes.
    const auto beam = 1.0 / (1.0 + std::pow (0.5 * k * moving, 2.0));

    for (const auto& n : cab.neighbours)
    {
        const auto x = n.across - mic.position * cab.coneRadius, distance = std::sqrt (x * x + n.up * n.up + mic.distance * mic.distance);
        sum += beam * std::polar (1.0 / distance, -k * distance) * pickUp (distance, mic.distance / distance);
    }

    // The back of every cone pushes while its front pulls.
    if (cab.openBack)
    {
        const auto toMic = std::hypot (cab.openBack->edge, mic.distance), distance = cab.openBack->around + toMic;
        const auto shadow = (1.0 + (double) cab.neighbours.size()) / (1.0 + std::pow (hertz / shadowHertz, 2.0));
        sum -= shadow * std::polar (1.0 / distance, -k * distance) * pickUp (distance, mic.distance / toMic);
    }

    return std::abs (sum);
}

/** Decibels that recordings add: straight lines between their positions, and level beyond the first and the last one. */
double recorded (const CabinetModel& cab, const Microphone& mic, double hertz)
{
    const auto* all = &cab.recordings[(size_t) mic.type];

    for (const auto& other : cab.recordings)
        if (all->empty())
            all = &other;

    if (all->empty())
        return 0.0;

    const auto after = std::find_if (all->begin(), all->end(), [&] (const auto& r) { return r.position >= mic.position; });

    if (after == all->begin() || after == all->end())
        return (after == all->end() ? all->back() : all->front()).at (hertz);

    const auto &a = *std::prev (after), &b = *after;
    const auto share = (mic.position - a.position) / (b.position - a.position);
    return (1.0 - share) * a.at (hertz) + share * b.at (hertz);
}

/** Mean power over the range of a guitar, every octave counting the same. */
template <typename Magnitude>
double loudness (Magnitude&& magnitudeAt)
{
    constexpr int steps = 160;
    double power = 0.0;

    for (int i = 0; i < steps; ++i)
    {
        const auto m = magnitudeAt (80.0 * std::pow (6000.0 / 80.0, (i + 0.5) / steps));
        power += m * m / steps;
    }

    return std::sqrt (power);
}
}

double Curve::at (double hertz) const
{
    if (hertz <= points.front().hertz)
        return points.front().decibels;

    for (size_t i = 1; i < points.size(); ++i)
    {
        if (hertz <= points[i].hertz)
        {
            const auto &a = points[i - 1], &b = points[i];
            return a.decibels + (b.decibels - a.decibels) * std::log (hertz / a.hertz) / std::log (b.hertz / a.hertz);
        }
    }

    return points.back().decibels;
}

double CabinetModel::Recording::at (double hertz) const
{
    const auto x = juce::jlimit (0.0, (double) decibels.size() - 1.001, perOctave * std::log2 (hertz / lowest));
    const auto i = (size_t) x;
    return decibels[i] + (x - (double) i) * (decibels[i + 1] - decibels[i]);
}

std::vector<float> makeImpulse (const CabinetModel& cab, const Microphone& mic, double sampleRate)
{
    // The curve above the last point is not known. It keeps falling, so higher sample rates get no hiss.
    const auto top = cab.speaker.points.back().hertz;
    const auto magnitude = [&] (double hertz)
    {
        const auto f = juce::jmax (hertz, 10.0), beyond = 24.0 * std::log2 (juce::jmax (1.0, f / top));
        const auto db = cab.speaker.at (f) - 100.0 + responseOf (mic.type).at (f) + recorded (cab, mic, f) - beyond;
        return juce::Decibels::decibelsToGain (db, -200.0) * highPass (cab.inBox, f) / highPass (cab.measured, f) * closeUp (cab, mic, juce::jmin (f, 24000.0));
    };

    // Calculated at points evenly spaced in pitch, which is enough for smooth curves, and faster.
    constexpr int perOctave = 48;
    const auto octaves = std::log2 (sampleRate / 2.0 / 10.0);
    std::vector<double> log ((size_t) (octaves * perOctave) + 2);
    for (size_t i = 0; i < log.size(); ++i)
        log[i] = std::log (magnitude (10.0 * std::exp2 ((double) i / perOctave)));

    const auto logAt = [&] (double hertz)
    {
        const auto x = juce::jlimit (0.0, (double) log.size() - 1.001, std::log2 (juce::jmax (hertz, 10.0) / 10.0) * perOctave);
        const auto i = (size_t) x;
        return log[i] + (x - (double) i) * (log[i + 1] - log[i]);
    };

    // From magnitude to the response that reacts as early as possible (minimum phase), by way of the cepstrum.
    const auto order = juce::roundToInt (std::ceil (std::log2 (sampleRate * impulseSeconds * 6.0)));
    const juce::dsp::FFT fft (order);
    const auto size = (size_t) fft.getSize();
    std::vector<juce::dsp::Complex<float>> a (size), b (size);

    for (size_t i = 0; i <= size / 2; ++i)
        a[i] = a[(size - i) % size] = { (float) logAt ((double) i * sampleRate / (double) size), 0.0f };

    fft.perform (a.data(), b.data(), true);

    for (size_t i = 1; i < size / 2; ++i)
    {
        b[i] *= 2.0f;
        b[size - i] = 0.0f;
    }

    fft.perform (b.data(), a.data(), false);

    for (auto& x : a)
        x = std::exp (x);

    fft.perform (a.data(), b.data(), true);

    std::vector<float> impulse ((size_t) (sampleRate * impulseSeconds));
    const auto fade = impulse.size() / 4;
    const auto scale = 1.0 / loudness ([&] (double hertz) { return std::exp (logAt (hertz)); });

    for (size_t i = 0; i < impulse.size(); ++i)
    {
        const auto left = (double) (impulse.size() - i) / (double) fade;
        impulse[i] = (float) (scale * b[i].real() * (left < 1.0 ? 0.5 - 0.5 * std::cos (pi * left) : 1.0));
    }

    return impulse;
}

double loudnessCorrection (const std::vector<float>& impulse, double sampleRate)
{
    const auto level = loudness ([&] (double hertz)
    {
        Complex sum;
        const auto step = std::polar (1.0, -juce::MathConstants<double>::twoPi * hertz / sampleRate);
        auto turn = Complex (1.0);

        for (const auto x : impulse)
        {
            sum += (double) x * turn;
            turn *= step;
        }

        return std::abs (sum);
    });

    return level > 1.0e-9 ? 1.0 / level : 0.0;
}
}
