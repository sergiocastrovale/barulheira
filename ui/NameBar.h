#pragma once

#include "Icons.h"

namespace barulheira
{
/** The last row of the window: the name, and the way to the source code. */
class NameBar final : public juce::Component
{
public:
    static constexpr auto address = "https://github.com/sergiocastrovale/barulheira";

    NameBar();

    void paint (juce::Graphics&) override;
    void resized() override;

    IconButton github { Icon::github, "GitHub", "Barulheira on GitHub: news, help and source code" };
};
}
