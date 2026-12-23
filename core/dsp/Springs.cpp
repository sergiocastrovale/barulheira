#include "Springs.h"

#include <tuple>

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr float slope = 0.62f;                                  // of the allpass filters: how far apart lows and highs arrive
constexpr std::array<double, 2> springSeconds { 0.0333, 0.0411 };   // one way through each spring
constexpr double decaySeconds = 4.4;                            // with the losses below about 3 seconds in the middle: "long" is 2.75 to 4
constexpr double voltsPerAmpere = 0.155;                        // of a steady tone between 150 Hz and 4.5 kHz, on average
constexpr double loudness = 0.70;                               // of the springs before that, measured

/** Hammond 1750A, sold as the replacement for Fender's 125A20B, with a coil of 8 ohms at 1 kHz as the load. */
constexpr double coilRatio2 = 25000.0 / 8.0, mainHenries = 31.0, leakHenries = 39.09e-3, primaryOhms = 157.0;
constexpr double coilOhms = (0.966 + 0.8) * coilRatio2, coilHenries = 8.0 / (juce::MathConstants<double>::twoPi * 1000.0) * coilRatio2;
}

void SpringTank::Smoother::prepare (double hertz, double sampleRate)
{
    // Butterworth
    const auto w = std::tan (juce::MathConstants<double>::pi * hertz / sampleRate), w2 = w * w;

    for (size_t i = 0; i < stages.size(); ++i)
    {
        const auto damping = 2.0 * std::cos (juce::MathConstants<double>::pi * (2.0 * (double) i + 1.0) / 16.0), scale = 1.0 / (1.0 + damping * w + w2);
        stages[i] = { Pair (w2 * scale), Pair (2.0 * w2 * scale), Pair (w2 * scale), Pair (2.0 * (w2 - 1.0) * scale), Pair ((1.0 - damping * w + w2) * scale) };
    }
}

void SpringTank::Smoother::reset()
{
    for (auto& s : stages)
        s.x = s.y = Pair (0.0);
}

Pair SpringTank::Smoother::process (Pair in)
{
    for (auto& s : stages)
    {
        const auto out = s.b0 * in + s.x;
        s.x = s.b1 * in - s.a1 * out + s.y;
        s.y = s.b2 * in - s.a2 * out;
        in = out;
    }

    return in;
}

void SpringTank::prepare (double rate)
{
    ratio = juce::jmax (1, juce::roundToInt (rate / 9600.0));
    const auto slowRate = rate / ratio;
    down.prepare (0.42 * slowRate, rate);
    up.prepare (0.42 * slowRate, rate);

    // The filters already delay low notes by this many samples each.
    constexpr auto perFilter = (1.0f - slope) / (1.0f + slope);

    for (size_t i = 0; i < 2; ++i)
    {
        firstLength[i] = (float) (springSeconds[i] * slowRate) - 50.0f * perFilter;
        tripLength[i] = (float) (2.0 * springSeconds[i] * slowRate) - 100.0f * perFilter;
        tripGain[i] = (float) std::pow (0.001, 2.0 * springSeconds[i] / decaySeconds);
    }

    for (auto* rings : { &firstTrip, &trip })
        for (auto& r : *rings)
            r.prepare ((int) (0.12 * slowRate));

    lowPole = 1.0f - (float) std::exp (-juce::MathConstants<double>::twoPi * 60.0 / slowRate);
    reset();
}

void SpringTank::reset()
{
    down.reset();
    up.reset();
    wayIn.reset();
    roundTrip.reset();

    for (auto* rings : { &firstTrip, &trip })
        for (auto& r : *rings)
            r.reset();

    lowState = highState = {};
    phase = 0;
}

/** One step at the low rate. */
std::array<float, 2> SpringTank::springs (float first, float second)
{
    Lanes x { first, first, second, second }, back;
    wayIn.process (x, slope);

    for (size_t i = 0; i < 4; ++i)
    {
        // Every trip loses some of the highest and lowest notes.
        highState[i] += 0.75f * (trip[i].read (tripLength[i & 1]) - highState[i]);
        lowState[i] += lowPole * (highState[i] - lowState[i]);
        back[i] = -tripGain[i & 1] * (highState[i] - lowState[i]);
        firstTrip[i].push (x[i]);
    }

    // Both springs hang on the same coils and pass some of their movement on.
    for (size_t i = 0; i < 4; i += 2)
    {
        const auto a = back[i], b = back[i + 1];
        back[i] = 0.9f * a + 0.43589f * b;
        back[i + 1] = 0.9f * b - 0.43589f * a;
    }

    for (size_t i = 0; i < 4; ++i)
        x[i] = firstTrip[i].read (firstLength[i & 1]) + back[i];

    const std::array<float, 2> out { x[0] - x[1], x[2] - x[3] };
    roundTrip.process (x, slope);

    for (size_t i = 0; i < 4; ++i)
        trip[i].push (x[i]);

    return out;
}

Pair SpringTank::process (Pair amperes)
{
    const auto in = down.process (amperes);
    auto out = Pair (0.0);

    if (phase == 0)
    {
        std::array<double, 2> x;
        in.store (x.data());
        const auto y = springs ((float) x[0], (float) x[1]);
        x = { y[0], y[1] };
        out = Pair::load (x.data()) * Pair ((double) ratio * voltsPerAmpere * loudness);
    }

    phase = phase + 1 == ratio ? 0 : phase + 1;
    return up.process (out);
}

//==============================================================================
SpringReverb::SpringReverb (const Parts& p) : parts (p), driver (Triode (*p.driver)), recovery (Triode (TriodeType::ecc83()))
{
    {
        auto& n = driver.net;
        const auto in = n.input(), supply = n.input();
        const auto before = n.node(), grid = n.node(), cathode = n.node(), plate = n.node(), winding = n.node(), coil = n.node();
        const auto high = p.supplyOhms > 0.0 ? n.node() : supply;
        if (p.supplyOhms > 0.0)
            n.resistor (supply, high, p.supplyOhms);

        n.resistor (in, before, juce::jmax (1.0, p.source));
        n.capacitor (before, grid, p.coupling);
        n.resistor (grid, n.ground, p.leak);
        n.resistor (cathode, n.ground, p.cathode);
        n.capacitor (cathode, n.ground, p.driverBypass);
        n.capacitor (grid, plate, p.driver == &TriodeType::twoEcc81() ? 4.0e-12 : 2.3e-12);
        n.capacitor (plate, cathode, juce::jmax (1.0e-12, p.plateToCathode));

        n.resistor (winding, plate, primaryOhms);
        n.inductor (high, winding, mainHenries);
        n.inductor (winding, coil, leakHenries + coilHenries);
        n.resistor (coil, high, coilOhms);

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.output (coil, high);
        driver.highVoltage = true;
        driver.tolerance = 2.0e-2;
    }

    {
        auto& n = recovery.net;
        const auto grid = n.input(), high = n.input();
        const auto cathode = n.node(), plate = n.node(), after = n.node(), top = n.node();
        n.resistor (cathode, n.ground, p.recoveryCathode);
        n.capacitor (cathode, n.ground, juce::jmax (1.0e-12, p.recoveryBypass));
        n.resistor (high, plate, p.recoveryPlate);
        n.capacitor (plate, after, p.out);

        if (p.intoWiper)
        {
            const auto wiper = n.node();
            n.resistor (after, wiper, p.series);
            knobTop = n.resistor (top, wiper, 0.5 * p.knob);
            knobBottom = n.resistor (wiper, n.ground, 0.5 * p.knob);
            n.resistor (top, n.ground, p.load);
            n.output (top);
        }
        else
        {
            const auto wiper = n.node();
            n.resistor (after, top, juce::jmax (1.0, p.series));
            knobTop = n.resistor (top, wiper, 0.5 * p.knob);
            knobBottom = n.resistor (wiper, n.ground, 0.5 * p.knob);
            n.resistor (wiper, n.ground, p.load);
            n.output (wiper);
        }

        n.port (grid, cathode);
        n.port (plate, cathode);
        recovery.highVoltage = true;
        recovery.tolerance = 2.0e-3;
    }
}

double SpringReverb::sourceOhms (double knob) const
{
    if (! parts.intoWiper)
        return 0.0;                                 // the load is already part of the output

    constexpr auto plate = 40.0e3;                  // of the tube with its resistor
    const auto below = knob * parts.knob, behind = plate + parts.series;
    return (1.0 - knob) * parts.knob + below * behind / (below + behind);
}

void SpringReverb::turn (double knob)
{
    recovery.setOhms (knobTop, parts.knob * (1.0 - knob));
    recovery.setOhms (knobBottom, parts.knob * knob);
}

void SpringReverb::setKnob (double knob)
{
    turn (knob);
    recovery.refresh();
}

void SpringReverb::prepare (double sampleRate, Pair send, Pair driverSupply, Pair recoverySupply, double knob)
{
    const auto rate = sampleRate / slowdown, zero = 0.0;
    turn (knob);
    const auto usual = std::pair (driver.tolerance, recovery.tolerance);
    driver.tolerance = recovery.tolerance = 1.0e-9;         // what is missing here would be heard as a thump
    driver.prepare (rate, { send, driverSupply });
    recovery.prepare (rate, { Pair (zero), recoverySupply });
    std::tie (driver.tolerance, recovery.tolerance) = usual;
    restingDrivers = driver.portCurrent (1);
    restingRecoveries = recovery.portCurrent (1);
    tank.prepare (rate);
    reset();
}

void SpringReverb::reset()
{
    driver.reset();
    recovery.reset();
    tank.reset();
    collected = now = step = Pair (0.0);
    drivers = restingDrivers;
    recoveries = restingRecoveries;
    phase = 0;
}

Pair SpringReverb::process (Pair send, Pair driverSupply, Pair recoverySupply)
{
    collected = collected + send;
    now = now + step;

    if (++phase == slowdown)
    {
        phase = 0;
        const auto amperes = driver.process ({ collected * Pair (1.0 / slowdown), driverSupply })[0] * Pair (std::sqrt (coilRatio2) / coilOhms);
        const auto after = recovery.process ({ tank.process (amperes), recoverySupply })[0];
        step = (after - now) * Pair (1.0 / slowdown);
        collected = Pair (0.0);
        drivers = driver.portCurrent (1);
        recoveries = recovery.portCurrent (1);
    }

    return now;
}
}
