#pragma once

#include <juce_core/juce_core.h>

#include <array>
#include <atomic>

namespace barulheira
{
/** The tempo and the settings of the metronome. The app has its own tempo, in a DAW it is that of the song.

    For the message thread, except for what is atomic.
*/
class Tempo
{
public:
    static constexpr double slowest = 30.0, fastest = 300.0, initial = 120.0;
    static constexpr int fewestBeats = 1, mostBeats = 12, initialBeats = 4;
    static constexpr float quietestDb = -40.0f, loudestDb = 0.0f, initialDb = -12.0f;

    double get() const                          { return own; }
    void set (double beatsPerMinute)            { own = juce::jlimit (slowest, fastest, beatsPerMinute); }

    /** What is played now: our own tempo, or that of the DAW. 0: it does not tell. */
    double getPlayed() const                    { return played; }

    /** Somebody tapped at this time. The tempo follows the average of the last few gaps, from the second tap on. A longer
        pause starts again. True if the tempo changed. */
    bool tap (double milliseconds)
    {
        if (count > 0 && milliseconds - taps[(size_t) (count - 1)] > longestGapMs)
            count = 0;

        if (count == (int) taps.size())
        {
            std::copy (taps.begin() + 1, taps.end(), taps.begin());
            --count;
        }

        taps[(size_t) count++] = milliseconds;

        if (count < 2)
            return false;

        const auto gap = (taps[(size_t) (count - 1)] - taps[0]) / (count - 1);
        if (gap <= 0.0)
            return false;

        set (60000.0 / gap);
        return true;
    }

    std::atomic<bool> metronome { false };      // not saved: nobody wants to be greeted by it
    std::atomic<int> beatsPerBar { initialBeats };
    std::atomic<float> levelDb { initialDb };

    // Written by the audio thread
    std::atomic<double> played { initial };
    std::atomic<int> beats { 0 };               // goes up by one with each

private:
    static constexpr double longestGapMs = 2000.0;

    std::atomic<double> own { initial };
    std::array<double, 5> taps {};              // four gaps
    int count = 0;
};
}
