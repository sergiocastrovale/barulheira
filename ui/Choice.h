#pragma once

#include "Look.h"

namespace barulheira
{
/** One of a few texts, side by side. */
class Choice final : public juce::Component
{
public:
    Choice (const juce::String& title, const juce::StringArray& texts, const juce::StringArray& tooltips);

    std::function<void (int)> onChange;
    void setChosen (int);
    juce::TextButton& getButton (int index)                     { return *buttons[(size_t) index]; }
    /** As wide as the texts need. In a wider place it stays at the left. */
    int getNeededWidth (int height) const;
    void resized() override;

private:
    std::vector<std::unique_ptr<juce::TextButton>> buttons;
};
}
