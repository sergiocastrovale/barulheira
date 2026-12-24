#pragma once

#include "Look.h"
#include "studio/Studio.h"

namespace barulheira
{
/** What was played in the last few seconds, moving to the left: the sound, and behind it the dry guitar. Red: recorded. */
class LiveWave final : public juce::Component,
                       public juce::SettableTooltipClient
{
public:
    explicit LiveWave (Studio&);

    /** Call about 30 times a second, also while it is hidden, or it would show what is long gone. */
    void refresh();
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    Studio& studio;
    std::vector<Studio::Column> fresh = std::vector<Studio::Column> (512), shown;       // one for each pixel, the oldest first
};

/** The track from start to end. A click goes there, dragging over a part repeats it. */
class TrackWave final : public juce::Component,
                        public juce::SettableTooltipClient
{
public:
    explicit TrackWave (Studio&);

    void refresh();
    void paint (juce::Graphics&) override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;
    void mouseUp (const juce::MouseEvent&) override;

    float xOf (double seconds) const;
    double secondsAt (float x) const;

private:
    Studio& studio;
    float cursor = 0.0f;                    // where it was painted
    int revision = -1;
};
}
