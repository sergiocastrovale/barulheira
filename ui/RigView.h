#pragma once

#include "PedalView.h"
#include "SectionBar.h"
#include "TopStrip.h"

namespace barulheira
{
/** The pages for amps and for cabinets, with a column for each of the two slots.

    Beside a single amp the empty slot is a small column, where the second one can be added. Cabinets follow the amps,
    so on their page a slot without an amp has no column.
*/
class RigView final : public juce::Component
{
public:
    explicit RigView (Plugin&);
    ~RigView() override;

    /** Shows the amps and cabinets that are loaded now. */
    void update();
    /** Amps or cabinets. */
    void setSection (Section);
    /** Updates lights, microphones and how the amps are connected. */
    void refresh();

    /** Opens the list of amps or cabinets for a slot. Its text is what is loaded. Hidden if the slot has no column. */
    juce::Button& getList (int slot);
    /** Null for an empty slot. */
    PedalView* getAmp (int slot) const;
    /** Where the picture of a slot is, without its shadow. Empty if it has no column. */
    juce::Rectangle<float> pictureBounds (int slot) const;

    void paint (juce::Graphics&) override;
    void resized() override;
    void mouseMove (const juce::MouseEvent&) override;
    void mouseDown (const juce::MouseEvent&) override;

private:
    struct Slot;
    class List;

    const AmpRig::Choice& choiceOf (int slot) const             { return plugin.getAmps().get()[(size_t) slot]; }
    bool isLoaded (int slot) const                              { return choiceOf (slot).amp.isNotEmpty(); }
    juce::Rectangle<int> column (int slot) const;
    int emptySlotAt (juce::Point<float>) const;
    void arrange();
    void showAmps (int slot);
    void showCabs (int slot);
    void loadFile (int slot);
    void showMessage (const juce::String&);
    void paintCab (juce::Graphics&, int slot) const;
    void paintNothing (juce::Graphics&, juce::Rectangle<float>, const juce::String& text) const;

    Plugin& plugin;
    juce::Image backdrop;
    std::vector<MipImage> cabs;             // in the order of CabType::Picture
    std::array<std::unique_ptr<Slot>, AmpRig::slots> slots;
    Section section = Section::amps;
    AmpRig::Wiring shownWiring {};
    std::unique_ptr<juce::FileChooser> chooser;
    juce::String message;
    juce::uint32 messageUntil = 0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (RigView)
};
}
