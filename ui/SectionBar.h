#pragma once

#include "Icons.h"

namespace barulheira
{
/** What the board and the row below it show. */
enum class Section { pedals, amps, cabs };

/** Below the header: chooses between pedals, amps and cabinets. */
class SectionBar final : public juce::Component
{
public:
    SectionBar();

    std::function<void (Section)> onChange;

    void setSection (Section);
    juce::Button& getButton (Section section)                   { return *buttons[(size_t) section]; }

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    std::array<std::unique_ptr<IconButton>, 3> buttons;         // in the order of Section
};
}
