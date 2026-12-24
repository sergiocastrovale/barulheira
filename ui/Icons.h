#pragma once

#include "Look.h"

namespace barulheira
{
enum class Icon { pedals, amps, cabs, tuner, mono, stereo, eye, undo, redo, star, fullStar };

/** Draws an icon as lines in the current colour. */
void drawIcon (juce::Graphics&, Icon, juce::Rectangle<float> area);

/** An icon that lights up while it is on. A star is filled then. The name is shown as a tooltip and read by screen readers. */
class IconButton final : public juce::Button
{
public:
    IconButton (Icon, const juce::String& name, const juce::String& tooltip);
    void paintButton (juce::Graphics&, bool highlighted, bool down) override;

private:
    const Icon icon;
};

/** A round button with a chevron, for going to what is before (-1) or after (1). */
class ArrowButton final : public juce::Button
{
public:
    static constexpr int size = 40;

    ArrowButton (int direction, const juce::String& name);
    void paintButton (juce::Graphics&, bool highlighted, bool down) override;
    bool hitTest (int x, int y) override;

private:
    const float direction;
};
}
