#pragma once

#include "PedalView.h"
#include "SectionBar.h"
#include "TopStrip.h"

namespace barulheira
{
/** The pages for amps and for cabinets: the three slots side by side. Both pages share the chosen slot, which is large
    and has its controls. Left, centre and right never change places. */
class RigView final : public juce::Component
{
public:
    explicit RigView (Plugin&);
    ~RigView() override;

    /** Shows the amps and cabinets that are loaded now. */
    void update();
    /** Amps or cabinets. */
    void setSection (Section);
    /** Makes a slot large. */
    void choose (int slot);
    int getChosen() const                                       { return chosen; }
    /** Updates lights and microphones. */
    void refresh();

    /** Opens the list of amps or cabinets for a slot. Its text is what is loaded. */
    juce::Button& getList (int slot);
    /** Null for an empty slot. */
    PedalView* getAmp (int slot) const;
    /** Where the picture of a slot is, without its shadow. */
    juce::Rectangle<float> pictureBounds (int slot) const;

    void paint (juce::Graphics&) override;
    void resized() override;
    void mouseMove (const juce::MouseEvent&) override;
    void mouseDown (const juce::MouseEvent&) override;

private:
    struct Slot;
    class List;

    const AmpRig::Choice& choiceOf (int slot) const             { return plugin.getAmps().get()[(size_t) slot]; }
    juce::Rectangle<int> column (int slot) const;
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
    int chosen = AmpRig::centre;
    std::unique_ptr<juce::FileChooser> chooser;
    juce::String message;
    juce::uint32 messageUntil = 0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (RigView)
};
}
