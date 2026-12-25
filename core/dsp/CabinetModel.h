#pragma once

#include <array>
#include <optional>
#include <vector>

namespace barulheira::dsp
{
/** A frequency response read off a data sheet: points of hertz and decibels, with straight lines on a logarithmic scale between them. */
struct Curve
{
    struct Point { double hertz, decibels; };

    std::vector<Point> points;

    /** Beyond the ends it stays level. */
    double at (double hertz) const;
};

/** A loudspeaker cabinet with several equal speakers.

    The sound of the speaker is its published curve, taken far away on its axis. What changes close to the cone is
    calculated: the cone is cut into many small sources, and each one reaches the microphone from its own direction
    and with its own delay. Some cabinets are then corrected by recordings of a real one. See docs/cabs/README.md.
*/
struct CabinetModel
{
    struct Resonance { double hertz, quality; };
    struct Place { double across, up; };            // metres from the speaker with the microphone
    struct OpenBack { double edge, around; };       // metres: from the speaker to the edge of the box, and from the back of the cone to that edge

    /** What recordings add to the calculated response, in decibels, with the microphone at one position. */
    struct Recording
    {
        static constexpr double lowest = 60.0;      // Hz of the first value
        static constexpr int perOctave = 12;

        double position;                            // as in Microphone
        std::vector<float> decibels;

        double at (double hertz) const;
    };

    using Recordings = std::array<std::vector<Recording>, 3>;       // for each type of microphone, from the middle of the cone to the edge

    Curve speaker;
    double coneRadius;                              // metres
    double breakUp;                                 // Hz from where only the inner part of the cone still follows the coil
    Resonance measured, inBox;                      // the lower end of the curve as published, and what it should be
    std::vector<Place> neighbours;
    std::optional<OpenBack> openBack {};
    Recordings recordings {};                       // a type of microphone without any uses those of another one
};

struct Microphone
{
    enum Type { dynamic, ribbon, condenser };

    Type type = dynamic;
    double position = 0.4;                          // 0: middle of the cone, 1: its edge
    double distance = 0.025;                        // metres from the front of the cone
};

/** What the microphone picks up after one click at the speaker, without any delay in front.
    All settings come out about equally loud. */
std::vector<float> makeImpulse (const CabinetModel&, const Microphone&, double sampleRate);

/** The factor that makes an impulse response as loud as those of makeImpulse(). */
double loudnessCorrection (const std::vector<float>& impulse, double sampleRate);
}
