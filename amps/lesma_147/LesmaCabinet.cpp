#include "LesmaCabinet.h"

namespace barulheira::dsp
{
using circuit::Pair;

namespace
{
constexpr double pi = juce::MathConstants<double>::pi;
constexpr double speedOfSound = 344.0;

// Metres. The horn: from its measured impulse responses, whose sound arrives 1.05 ms later when it points away than when it points here.
constexpr double hornRadius = 0.18, drumRadius = 0.19;
constexpr double halfWidth = 0.371, halfDepth = 0.262;          // of the cabinet
constexpr double distance = 0.50;                               // of the microphones from the axis. Ours
constexpr double apart = 0.25 * pi;                             // each of two stands that far from the middle. Ours
constexpr double backWall = 0.5, sideWall = 0.35;               // what they send back between the louvres. Ours

/** How loud the horn with its deflector is in the direction of every 15 degrees from its axis, in dB: around 2 and around 5 kHz.
    Below 1.3 kHz it is the same everywhere. */
constexpr std::array<double, 13> around2k { 0.0, -1.3, -3.0, -7.5, -10.6, -10.5, -10.0, -10.5, -11.0, -6.5, -4.0, -2.5, -2.0 };
constexpr std::array<double, 13> around5k { 0.0, -4.0, -5.5, -3.8, -2.6, -2.8, -3.0, -2.4, -1.8, -2.0, -0.8, -5.0, -2.6 };

double loudness (const std::array<double, 13>& table, double angle)
{
    const auto place = std::abs (std::remainder (angle, 2.0 * pi)) * 12.0 / pi;
    const auto i = (size_t) juce::jlimit (0, 11, (int) place);
    return std::pow (10.0, (table[i] + (table[i + 1] - table[i]) * (place - (double) i)) / 20.0);
}
}

LesmaCabinet::LesmaCabinet() : horn { 44.0 / 60.0, 402.0 / 60.0, 1.8, 2.4 }, drum { 42.0 / 60.0, 372.0 / 60.0, 7.0, 5.5 }
{
}

void LesmaCabinet::Filter::set (std::array<double, 3> above, std::array<double, 3> below)
{
    // s becomes 2 (z - 1) / (z + 1)
    const auto digital = [] (std::array<double, 3> p) { return std::array { 4.0 * p[0] + 2.0 * p[1] + p[2], 2.0 * p[2] - 8.0 * p[0], 4.0 * p[0] - 2.0 * p[1] + p[2] }; };
    const auto top = digital (above), bottom = digital (below);
    b = { top[0] / bottom[0], top[1] / bottom[0], top[2] / bottom[0] };
    a = { bottom[1] / bottom[0], bottom[2] / bottom[0] };
}

void LesmaCabinet::prepare (double sampleRate, const Controls& c)
{
    rate = sampleRate;

    enum Kind { low, high, peak };
    const auto make = [this] (Filter& f, Kind kind, double hz, double quality, double decibels = 0.0)
    {
        // Its frequency is moved so that it is right after the change to steps.
        const auto w = 2.0 * std::tan (pi * hz / rate), square = 1.0 / (w * w), slope = 1.0 / (w * quality), root = std::pow (10.0, decibels / 40.0);
        const std::array poles { square, kind == peak ? slope / root : slope, 1.0 };
        f.set (kind == low ? std::array { 0.0, 0.0, 1.0 } : kind == high ? std::array { square, 0.0, 0.0 } : std::array { square, slope * root, 1.0 }, poles);
    };

    make (toDrum[0], low, 800.0, 0.7071);
    make (toDrum[1], high, 50.0, 0.8);                          // the speaker in its box. Ours
    make (crossover, high, 800.0, 0.7071);
    // Fitted to the measured response of the horn with its deflector, 1.5 dB of difference on average.
    make (toHorn[0], high, 925.5, 0.472);
    make (toHorn[1], low, 5024.0, 0.3);
    make (toHorn[2], low, 5024.0, 0.3);
    make (toHorn[3], peak, 2447.6, 0.601, 12.0);
    make (toHorn[4], peak, 10406.0, 3.295, 18.0);

    // The way that sound always has to go is left out. So the drum, in the middle, is as late as the horn on average.
    drumDelay = (size_t) juce::roundToInt (hornRadius / speedOfSound * rate) + 1;

    const auto pole = [this] (double hz) { return 1.0 - std::exp (-2.0 * pi * hz / rate); };
    omni.share = pole (200.0);
    lows.share = pole (1300.0);
    mids.share = pole (3300.0);
    reset (c);
}

void LesmaCabinet::reset (const Controls& c)
{
    wanted = c;

    for (auto* filters : { &toDrum[0], &toDrum[1], &crossover, &toHorn[0], &toHorn[1], &toHorn[2], &toHorn[3], &toHorn[4] })
        filters->reset();

    for (auto* smoother : { &omni, &lows, &mids })
        smoother->state = Pair (0.0);

    for (auto* rotor : { &horn, &drum })
    {
        rotor->speed = c.fast ? rotor->fast : rotor->slow;
        rotor->turn = 0.0;
    }

    for (auto& moment : line)
        moment = {};

    at = 0;
    turnRotors (true);
}

/** A motor pulls harder the further the rotor is from its speed. Near enough after three time constants. */
void LesmaCabinet::Rotor::move (bool toFast, double seconds)
{
    speed += ((toFast ? fast : slow) - speed) * (1.0 - std::exp (-3.0 * seconds / (toFast ? rise : fall)));
    turn += speed * seconds;
    turn -= std::floor (turn);
}

/** Looks where everything will be after the next steps, and how it gets there. */
void LesmaCabinet::turnRotors (bool jump)
{
    const auto seconds = interval / rate;
    horn.move (wanted.fast, seconds);
    drum.move (wanted.fast, seconds);

    // Both start pointing at the front, and turn against each other.
    const auto hornAngle = 2.0 * pi * horn.turn, drumAngle = -2.0 * pi * drum.turn;
    const auto x = hornRadius * std::sin (hornAngle), y = hornRadius * std::cos (hornAngle);

    for (size_t m = 0; m < microphones; ++m)
    {
        const auto aim = wanted.oneMicrophone ? 0.0 : m == 0 ? -apart : apart;
        bearing[m] = jump ? aim : bearing[m] + (aim - bearing[m]) * juce::jmin (1.0, seconds / 0.03);
        const auto micX = distance * std::sin (bearing[m]), micY = distance * std::cos (bearing[m]);

        const std::array<std::array<double, 3>, ways> places { { { micX, micY, 1.0 },
                                                                 { micX, -2.0 * halfDepth - micY, backWall },
                                                                 { 2.0 * halfWidth - micX, micY, sideWall },
                                                                 { -2.0 * halfWidth - micX, micY, sideWall } } };

        for (size_t w = 0; w < ways; ++w)
        {
            const auto dx = places[w][0] - x, dy = places[w][1] - y, far = std::hypot (dx, dy), angle = std::atan2 (dx, dy) - hornAngle;
            const auto gain = places[w][2] * distance / far;
            const Way next { 1.0 + (far - (distance - hornRadius)) / speedOfSound * rate, { gain, gain * loudness (around2k, angle), gain * loudness (around5k, angle) } };

            auto &from = now[m][w], &by = step[m][w];
            if (jump)
                from = next;

            by.delay = (next.delay - from.delay) / interval;
            for (size_t r = 0; r < ranges; ++r)
                by.gain[r] = (next.gain[r] - from.gain[r]) / interval;
        }

        const auto next = distance / std::hypot (micX - drumRadius * std::sin (drumAngle), micY - drumRadius * std::cos (drumAngle));
        if (jump)
            drumGain[m] = next;
        drumStep[m] = (next - drumGain[m]) / interval;
    }

    untilLook = interval;
}

Pair LesmaCabinet::process (Pair in)
{
    if (untilLook == 0)
        turnRotors (false);

    --untilLook;

    // The drum. What is longer than it is wide goes everywhere.
    auto below = in;
    for (auto& f : toDrum)
        below = f.process (below);

    auto& moment = line[at];
    const auto everywhere = omni.process (below);
    (everywhere + (below - everywhere) * Pair::load (drumGain.data())).store (moment[ofDrum].data());

    // The horn, connected the other way round, as usual with such a crossover.
    auto above = Pair (0.0) - crossover.process (in);
    for (auto& f : toHorn)
        above = f.process (above);

    const auto low = lows.process (above), rest = above - low, middle = mids.process (rest);
    low.store (moment[0].data());
    middle.store (moment[1].data());
    (rest - middle).store (moment[2].data());

    // With this the horn between 1.2 and 3 kHz is as loud as the drum. Ours: nobody has published both.
    constexpr auto hornLevel = 0.95;
    std::array<double, microphones> heard {};
    for (size_t m = 0; m < microphones; ++m)
    {
        for (size_t w = 0; w < ways; ++w)
        {
            auto &way = now[m][w];
            const auto &by = step[m][w];
            way.delay += by.delay;
            const auto whole = (size_t) way.delay;
            const auto part = way.delay - (double) whole;
            const auto &newer = line[(at - whole) % length], &older = line[(at - whole - 1) % length];

            for (size_t r = 0; r < ranges; ++r)
            {
                way.gain[r] += by.gain[r];
                heard[m] += way.gain[r] * (newer[r][m] + part * (older[r][m] - newer[r][m]));
            }
        }

        drumGain[m] += drumStep[m];
    }

    const auto out = Pair::load (line[(at - drumDelay) % length][ofDrum].data());
    at = (at + 1) % length;
    return out + Pair::load (heard.data()) * Pair (hornLevel);
}
}
