#pragma once

#include "Voices.h"

namespace barulheira
{
/** The whole EarthQuaker Devices Data Corrupter: Squarer, Voices for each side, and the mixer. Volts in, volts out. */
class EnxameCircuit
{
public:
    static constexpr double wantedRate = 192000.0;
    struct Controls { double square, sub, osc, level; Voices::Controls voices; };       // knobs 0...1

    void prepare (double sampleRate, const Controls& c)
    {
        stepsPerSecond = sampleRate;
        squarer.prepare (sampleRate);
        for (auto& v : voices)
            v.prepare (sampleRate);
        reset (c);
    }

    void reset (const Controls& c)
    {
        setControls (c);
        squarer.reset();
        for (auto& v : voices)
            v.reset (squarer.getRestingInput());

        // The coupling capacitors are charged already.
        auto first = voices[0];
        const auto [square, oscillator, sub] = first.process (squarer.getRestingInput());
        charges = { dsp::circuit::Pair (square * parts[0].share), dsp::circuit::Pair (sub * parts[1].share), dsp::circuit::Pair (oscillator * parts[2].share) };
        mixed = blocked = dsp::circuit::Pair (0.0);
        lastMixed.fill (0.0);
    }

    void setControls (const Controls& c)
    {
        for (auto& v : voices)
            v.set (c.voices);

        const auto part = [] (double knob) { return Part { knob, 1.0 / (100.0e3 * knob * (1.0 - knob) + 10.0e3) }; };
        parts = { part (c.square), part (c.sub), part (c.osc) };
        level = dsp::circuit::audioTaper (c.level);
    }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)
    {
        using dsp::circuit::Pair;
        std::array<double, 2> amplified, squares, oscillators, subs;
        squarer.process (volts);
        squarer.getLastInput().store (amplified.data());

        for (size_t side = 0; side < 2; ++side)
        {
            const auto out = voices[side].process (amplified[side]);
            squares[side] = out.square;
            oscillators[side] = out.oscillator;
            subs[side] = out.sub;
        }

        // Three pots, each with 1 uF and 10k into an amplifier that turns the sum upside down (IC1B).
        const std::array<Pair, 3> in { Pair::load (squares.data()), Pair::load (subs.data()), Pair::load (oscillators.data()) };
        auto amps = Pair (0.0);

        for (size_t i = 0; i < 3; ++i)
        {
            const auto current = (in[i] * Pair (parts[i].share) - charges[i]) * Pair (parts[i].siemens);
            charges[i] = charges[i] + current * Pair (1.0 / (1.0e-6 * stepsPerSecond));                 // C9, C10, C11
            amps = amps + current;
        }

        mixed = mixed + (Pair (0.0) - amps * Pair (10.0e3) - mixed) * Pair (juce::jmin (1.0, 1.0 / (10.0e3 * 470.0e-12 * stepsPerSecond)));     // R18, C12
        const auto loud = clip (mixed);
        blocked = blocked + (loud - blocked) * Pair (1.0 / (101.0e3 * 1.0e-6 * stepsPerSecond));       // C13
        return (loud - blocked) * Pair (level);
    }

    template <typename Function>
    void forAll (Function&& f)                          { squarer.forAll (f); }

private:
    struct Part { double share, siemens; };

    /** The amplifier cannot go beyond its supply. This takes the average on the way from the last step to this one,
        because the edges are so steep that single values would alias. */
    dsp::circuit::Pair clip (dsp::circuit::Pair volts)
    {
        const auto area = [] (double v) { const auto x = std::abs (v); return x < rail ? 0.5 * x * x : rail * (x - 0.5 * rail); };
        std::array<double, 2> now;
        volts.store (now.data());

        for (size_t side = 0; side < 2; ++side)
        {
            const auto x = now[side], before = std::exchange (lastMixed[side], x), way = x - before;
            now[side] = std::abs (way) > 1.0e-6 ? (area (x) - area (before)) / way : juce::jlimit (-rail, rail, x);
        }

        return dsp::circuit::Pair::load (now.data());
    }

    static constexpr double rail = 3.3;                 // volts that a TL072 can swing with a supply of 9 V

    Squarer squarer;
    std::array<Voices, 2> voices;
    std::array<Part, 3> parts {};
    std::array<dsp::circuit::Pair, 3> charges { dsp::circuit::Pair (0.0), dsp::circuit::Pair (0.0), dsp::circuit::Pair (0.0) };
    dsp::circuit::Pair mixed { 0.0 }, blocked { 0.0 };
    std::array<double, 2> lastMixed {};
    double stepsPerSecond = 192000.0, level = 0.0;
};
}
