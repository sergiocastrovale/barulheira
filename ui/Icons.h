#pragma once

#include "Look.h"

namespace barulheira
{
enum class Icon { pedals, amps, cabs, tuner, mono, stereo, eye };

/** Draws an icon as lines in the current colour. */
void drawIcon (juce::Graphics&, Icon, juce::Rectangle<float> area);

/** An icon that lights up while it is on. The name is shown as a tooltip and read by screen readers. */
class IconButton final : public juce::Button
{
public:
    IconButton (Icon, const juce::String& name, const juce::String& tooltip);
    void paintButton (juce::Graphics&, bool highlighted, bool down) override;

private:
    const Icon icon;
};
}
