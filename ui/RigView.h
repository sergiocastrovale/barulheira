#pragma once

#include "IrFolder.h"
#include "PedalView.h"
#include "SectionBar.h"
#include "TopStrip.h"

namespace barulheira
{
/** The pages for amps and for cabinets.

    Each slot has a tab on the page of the amps, where its amp has the whole width. The arrows beside it go through all
    amps. The page of the cabinets has a column for each slot with an amp. Three have no room, so then it has tabs too.
*/
class RigView final : public juce::Component,
                      private juce::Timer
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

    /** Told that the empty place of an amp was clicked. */
    std::function<void()> onAdd;

    /** Below the amp: what it is, and Level and Pan. */
    juce::Rectangle<int> getAboutPanel() const;
    juce::Rectangle<int> getDialsPanel() const;

    /** Brings the tab of a slot to the front. */
    void showSlot (int slot);
    int getShownSlot() const                                    { return shown; }
    /** Loads the amp before (-1) or after (1) into the slot of the tab in front, and slides it in from that side.
        Leaves out the amps of the other slots: loading one of them would copy its settings and its cabinet. */
    void step (int direction);
    /** Ends any movement at once. */
    void finishMoving();

    juce::Button& getTab (int slot);
    /** The arrows beside the amp. */
    juce::Button& getArrow (int direction)                      { return direction < 0 ? previous : next; }
    /** Opens the list of cabinets for a slot. Its text is what is loaded. Only on the page of the cabinets. */
    juce::Button& getList (int slot);
    /** Beside the list on the page of the cabinets. */
    juce::Button& getCabArrow (int slot, int direction);
    /** Loads the cabinet before (-1) or after (1). With an impulse response of the user: the file before or after it in its folder. */
    void stepCab (int slot, int direction);
    /** The files beside the impulse response that is loaded. Hidden if there is none. */
    IrFolder& getFolder (int slot);
    /** Shows the controls of the first (0) or the second (1) microphone. */
    void showMic (int slot, int number);
    /** Null for an empty slot. */
    PedalView* getAmp (int slot) const;
    /** Where the picture of a slot is, without its shadow. Empty if it is not on the page. */
    juce::Rectangle<float> pictureBounds (int slot) const;

    void paint (juce::Graphics&) override;
    void resized() override;
    void mouseMove (const juce::MouseEvent&) override;
    void mouseDown (const juce::MouseEvent&) override;

private:
    struct Slot;
    struct Mic;
    class MicBlend;
    class List;
    class Tab;

    const AmpRig::Choice& choiceOf (int slot) const             { return plugin.getAmps().get()[(size_t) slot]; }
    bool isLoaded (int slot) const                              { return choiceOf (slot).amp.isNotEmpty(); }
    juce::Rectangle<int> column (int slot) const;
    /** On the page of the amps always, on that of the cabinets only if they have no room side by side. */
    bool hasTabs() const                                        { return section == Section::amps || AmpRig::count (plugin.getAmps().get()) > 2; }
    bool isOnPage (int slot) const                              { return hasTabs() ? slot == shown : isLoaded (slot); }
    /** An impulse response of the user instead of a cabinet. */
    bool hasFile (int slot) const                               { return choiceOf (slot).file != nullptr && choiceOf (slot).cab == CabFile::cabID; }
    int emptySlotAt (juce::Point<float>) const;
    void timerCallback() override;
    void arrange();
    void placeAmps();
    void showCabs (int slot);
    void loadFile (int slot);
    void load (int slot, const juce::File&);
    void showMessage (const juce::String&);
    void paintTabRow (juce::Graphics&) const;
    void paintAmpPage (juce::Graphics&) const;
    void paintCabPage (juce::Graphics&) const;
    void paintCab (juce::Graphics&, int slot) const;
    void paintNothing (juce::Graphics&, juce::Rectangle<float>, const juce::String& text) const;

    Plugin& plugin;
    juce::Image backdrop;
    std::vector<Artwork> cabs;             // in the order of CabType::Picture
    std::array<std::unique_ptr<Slot>, AmpRig::slots> slots;
    Section section = Section::amps;
    int shown = 0;                          // the slot of the tab in front

    // An amp that slides in and the one that it pushes out.
    juce::Component stage;                  // nothing is drawn outside of it
    std::unique_ptr<PedalView> leaving;
    int arrowPressed = 0;                   // direction of the arrow that was pressed last, until its amp is there
    float offset = 0.0f, slideStart = 0.0f, leavingBy = 0.0f;       // from its place; at the start; of the other one from this one
    juce::uint32 slideBegan = 0;            // 0: with the next frame
    ArrowButton previous { -1, "Previous amp" }, next { 1, "Next amp" };

    std::array<int, AmpRig::slots + 1> shownPlaces {};      // where the amps play, and how they are connected
    std::unique_ptr<juce::FileChooser> chooser;
    juce::String message;
    juce::uint32 messageUntil = 0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (RigView)
};
}
