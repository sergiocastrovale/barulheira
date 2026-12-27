#pragma once

#include "core/dsp/BucketBrigade.h"
#include "core/dsp/Ring.h"

namespace barulheira
{
/** A digital delay with ten characters, like the TC Electronic Flashback. TC has not published how theirs are calculated, so all of
    this is ours, after what the manual says about each type. The guitar itself always passes unchanged. Volts in, volts out. */
class LembrancaCircuit
{
public:
    enum Type { digital, analog, tape, lofi, dynamic, modulated, pingPong, slap, reverse, loop };
    enum Notes { quarter, dottedEighth, both };

    struct Controls
    {
        double seconds, feedback, level;        // of a quarter note, and knobs 0...1
        int type, notes;
        bool mono;                              // then both sides of Ping-Pong come out together
    };

    static constexpr double wantedRate = 44100.0;       // nothing here needs more than the rate of the song
    static constexpr bool neverRests = true;
    static constexpr double shortest = 0.020, longest = 7.0, longestSlap = 0.300;

    static double secondsAt (double knob, int type)     { return shortest * std::pow ((type == slap ? longestSlap : longest) / shortest, knob); }
    static double levelAt (double knob)                 { return 2.0 * knob * knob; }
    static double feedbackAt (double knob)              { return 1.02 * knob; }

    void prepare (double sampleRate, const Controls& c)
    {
        rate = sampleRate;
        for (auto& side : sides)
            side.memory.prepare ((int) (rate * (longest + 0.1)));
        reset (c);
    }

    void reset (const Controls& c)
    {
        for (auto& side : sides)
            side = Side { std::move (side.memory) };
        for (auto& side : sides)
            side.memory.reset();
        controls = c;
        type = c.type;
        presence = 1.0;
        frozen = type == loop ? 1.0 : 0.0;
        level = levelAt (c.level);
        time = before = target();
        fade = 1.0;
        turned = turnLength = 0.0;
        envelope = swing = 0.0;
        tune();
    }

    void setControls (const Controls& c)                { controls = c; }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)
    {
        std::array<double, 2> in;
        volts.store (in.data());
        advance (in);

        std::array<double, 2> heard, fed;
        for (size_t s = 0; s < 2; ++s)
        {
            const auto main = read (sides[s], s, 1.0);
            const auto dotted = type != reverse && controls.notes != quarter ? read (sides[s], s, 0.75) : 0.0;
            fed[s] = controls.notes == dottedEighth && type != reverse ? dotted : main;
            heard[s] = controls.notes == both && type != reverse ? main + dotted : fed[s];
        }

        const auto gain = feedbackAt (controls.feedback) * presence;
        for (size_t s = 0; s < 2; ++s)
        {
            const auto fresh = type == pingPong ? (s == 0 ? 0.5 * (in[0] + in[1]) : 0.0) + gain * fed[1 - s] : in[s] + gain * fed[s];
            const auto written = colour (sides[s], fresh);
            sides[s].memory.push ((float) (written + frozen * (sides[s].memory.read (time - 1.0) - written)));
        }

        if (type == pingPong && controls.mono)
            heard[0] = heard[1] = heard[0] + heard[1];

        const auto wet = level * presence * (type == dynamic ? 1.0 - 0.88 * envelope / (envelope + 0.03) : 1.0);
        for (size_t s = 0; s < 2; ++s)
            in[s] += wet * heard[s];
        return dsp::circuit::Pair::load (in.data());
    }

    template <typename Function>
    void forAll (Function&&)                            {}

private:
    struct Side
    {
        dsp::Ring memory;
        std::array<double, 4> dark {};                  // two filters of two poles each
        double bass = 0.0, held = 0.0, clock = 0.0;
    };

    bool isTape() const                                 { return type == tape || type == slap; }
    bool bends() const                                  { return isTape() || type == analog; }

    /** Samples. A loop played backwards needs twice its length. */
    double target() const                               { return rate * juce::jlimit (shortest, type == reverse ? 0.5 * longest : longest, controls.seconds); }
    double onePole (double hertz) const                 { return 1.0 - std::exp (-juce::MathConstants<double>::twoPi * hertz / rate); }

    void tune()
    {
        const auto treble = type == analog ? 2600.0 : type == tape ? 5500.0 : type == slap ? 7500.0 : 3200.0;
        darkness = onePole (juce::jmin (treble * 1.55, 0.4 * rate));      // two equal poles are 3 dB down at 0.64 of each
        bassLoss = onePole (type == lofi ? 220.0 : 60.0);
    }

    /** Everything that both sides share: levels, the time, and the turning of what turns. */
    void advance (const std::array<double, 2>& in)
    {
        const auto step = 1.0 / (0.010 * rate);

        // A new type fades in after the old one has faded out. What the memory holds stays.
        if (type != controls.type)
        {
            presence -= step;
            if (presence <= 0.0)
            {
                presence = 0.0;
                type = controls.type;
                time = before = target();
                fade = 1.0;
                turned = turnLength = 0.0;
                tune();
            }
        }
        else
        {
            presence = juce::jmin (1.0, presence + step);
        }

        frozen = juce::jlimit (0.0, 1.0, frozen + (controls.type == loop && type == loop ? step : -step));
        level += onePole (30.0) * (levelAt (controls.level) - level);

        // Tape and buckets change their speed, which bends the pitch. The others fade from one place in the memory to another.
        const auto wanted = target();
        if (bends())
        {
            time += juce::jlimit (-0.8, 0.5, (wanted - time) / (0.12 * rate));
            if (std::abs (wanted - time) < 1.0e-3)
                time = wanted;
        }
        else if (fade < 1.0)
        {
            fade = juce::jmin (1.0, fade + 0.5 * step);
        }
        else if (std::abs (time - wanted) > 0.5)
        {
            before = std::exchange (time, wanted);
            fade = 0.0;
        }

        if (type == reverse && ++turned >= turnLength)
        {
            turnedBefore = turned;
            turned = 0.0;
            turnLength = time;
        }

        const auto loud = juce::jmax (std::abs (in[0]), std::abs (in[1]));
        envelope += (loud > envelope ? onePole (60.0) : onePole (2.5)) * (loud - envelope);
        swing += 1.0 / rate;
        if (swing >= 100.0)                             // all oscillators turn a whole number of times in it
            swing -= 100.0;
    }

    static double wave (double hertz, double seconds, double phase = 0.0)
    {
        return std::sin (juce::MathConstants<double>::twoPi * (hertz * seconds + phase));
    }

    double read (const Side& side, size_t index, double share) const
    {
        const auto at = [&] (double samples) { return (double) side.memory.read (juce::jmax (1.0, samples - 1.0)); };

        if (type == reverse)
        {
            // Each piece ends while the next one begins.
            const auto in = juce::jmin (1.0, turned / (0.010 * rate));
            const auto now = at (2.0 * turned + 2.0);
            return in >= 1.0 ? now : in * now + (1.0 - in) * at (2.0 * (turnedBefore + turned) + 2.0);
        }

        if (type == modulated)
        {
            const auto shift = 0.25 * (double) index;
            const auto voice = [&] (double hertz, double phase) { return at (share * lengthNow() + 0.0011 * rate * (1.0 + wave (hertz, swing, phase + shift))); };
            const auto all = (voice (0.53, 0.0) + voice (0.71, 0.33) + voice (0.89, 0.67)) / 3.0;
            return all;
        }

        if (isTape())
            return at (share * time + rate * (0.00055 * (1.0 + wave (0.61, swing)) + 0.00003 * (1.0 + wave (6.30, swing))));

        return fade >= 1.0 ? at (share * time) : fade * at (share * time) + (1.0 - fade) * at (share * before);
    }

    double lengthNow() const                            { return before + fade * (time - before); }

    /** What is lost on the way into the memory, so on every round again. */
    double colour (Side& side, double x) const
    {
        const auto smooth = [&] (double value, size_t first)
        {
            side.dark[first] += darkness * (value - side.dark[first]);
            return side.dark[first + 1] += darkness * (side.dark[first] - side.dark[first + 1]);
        };

        if (bends() || type == lofi)
        {
            x -= side.bass += bassLoss * (x - side.bass);
            const auto limit = type == analog ? 1.0 : isTape() ? 0.8 : 0.45;
            const auto r = x / limit;
            x = smooth (x / std::sqrt (std::sqrt (1.0 + r * r * r * r)), 0);
        }

        if (type == lofi)
        {
            // 7 kHz and 8 bits.
            side.clock += 7000.0 / rate;
            if (side.clock >= 1.0)
            {
                side.clock -= 1.0;
                side.held = std::round (128.0 * x) / 128.0;
            }
            return smooth (side.held, 2);
        }

        return juce::jlimit (-4.0, 4.0, x);
    }

    std::array<Side, 2> sides;                          // left and right
    Controls controls {};
    int type = digital;
    double rate = 48000.0, time = 1.0, before = 1.0, fade = 1.0, level = 0.0, presence = 1.0, frozen = 0.0;
    double turned = 0.0, turnedBefore = 0.0, turnLength = 0.0, envelope = 0.0, swing = 0.0, darkness = 1.0, bassLoss = 0.0;
};
}
