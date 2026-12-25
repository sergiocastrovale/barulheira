#pragma once

#include <juce_core/juce_core.h>

namespace barulheira
{
/** Starts slowly and gets faster by itself: a song by its speed, the metronome and the drums by their tempo. */
struct Trainer
{
    bool on = false;

    double fromSpeed = 0.7, toSpeed = 1.0, speedStep = 0.05;
    int rounds = 2;                             // of the loop or the song, before the next step

    double fromTempo = 80.0, toTempo = 120.0, tempoStep = 5.0;
    int bars = 4;

    static constexpr int mostRounds = 32, mostBars = 64;

    bool operator== (const Trainer&) const = default;

    static double next (double now, double step, double goal)       { return juce::jmin (goal, std::round ((now + step) * 1.0e6) * 1.0e-6); }
    double nextSpeed (double now) const                             { return next (now, speedStep, toSpeed); }

    juce::var toVar() const
    {
        auto* object = new juce::DynamicObject();
        const juce::var all (object);
        object->setProperty ("on", on);
        object->setProperty ("fromSpeed", fromSpeed);
        object->setProperty ("toSpeed", toSpeed);
        object->setProperty ("speedStep", speedStep);
        object->setProperty ("rounds", rounds);
        object->setProperty ("fromTempo", fromTempo);
        object->setProperty ("toTempo", toTempo);
        object->setProperty ("tempoStep", tempoStep);
        object->setProperty ("bars", bars);
        return all;
    }

    /** What is missing or makes no sense gets its default. */
    static Trainer fromVar (const juce::var& all)
    {
        Trainer t;

        if (! all.isObject())
            return t;

        const auto number = [&all] (const char* name, double fallback, double lowest, double highest) { return juce::jlimit (lowest, highest, (double) all.getProperty (name, fallback)); };
        t.on = all.getProperty ("on", t.on);
        t.fromSpeed = number ("fromSpeed", t.fromSpeed, 0.5, 1.0);
        t.toSpeed = juce::jmax (t.fromSpeed, number ("toSpeed", t.toSpeed, 0.5, 1.0));
        t.speedStep = number ("speedStep", t.speedStep, 0.01, 0.5);
        t.rounds = (int) number ("rounds", t.rounds, 1, mostRounds);
        t.fromTempo = number ("fromTempo", t.fromTempo, 30.0, 300.0);
        t.toTempo = juce::jmax (t.fromTempo, number ("toTempo", t.toTempo, 30.0, 300.0));
        t.tempoStep = number ("tempoStep", t.tempoStep, 0.5, 100.0);
        t.bars = (int) number ("bars", t.bars, 1, mostBars);
        return t;
    }
};
}
