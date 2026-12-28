#pragma once

#include "Icons.h"
#include "Plugin.h"

namespace barulheira
{
/** The pages of the window. */
enum class Section { pedals, amps, cabs, studio };

/** Below the header: the choice between pedals, amps and cabinets. The app also has the Studio. */
class SectionBar final : public juce::Component
{
public:
    explicit SectionBar (Plugin&);

    std::function<void (Section)> onChange;

    void setSection (Section);
    juce::Button& getButton (Section section)                   { return *buttons[(size_t) section]; }
    bool hasStudio() const                                      { return buttons.size() > (size_t) Section::studio; }
    /** Seen from every page. */
    void setRecording (bool);

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    bool hasLine = true;                                        // not above the tabs of the amps, which belong to this row
    std::vector<std::unique_ptr<IconButton>> buttons;           // in the order of Section
};
}
