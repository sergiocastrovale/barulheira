#pragma once

#include "Buttons.h"
#include "ControlMenu.h"
#include "Plugin.h"

#include "GearTypes.h"

#include <map>

namespace barulheira
{
/** At the upper edge of the row of icons. It opens the panel below. */
class AddButton final : public juce::Button
{
public:
    static constexpr int width = 100, height = 26;

    AddButton();
    /** With two arrows instead of the plus, for taking something else in its place. */
    void setChanges (bool wanted)                               { if (std::exchange (changes, wanted) != wanted) repaint(); }
    void paintButton (juce::Graphics&, bool highlighted, bool down) override;

private:
    bool changes = false;
};

/** One of several choices, which open as a menu. */
class Dropdown final : public juce::Button
{
public:
    explicit Dropdown (const juce::String& title);

    std::function<void()> onChange;

    void setChoices (const juce::StringArray&);
    void setChosen (int);
    int getChosen() const                                       { return chosen; }
    /** For the longest choice. */
    int getNeededWidth (int height) const;
    juce::PopupMenu createMenu();
    void paintButton (juce::Graphics&, bool highlighted, bool down) override;

private:
    juce::StringArray choices;
    int chosen = 0;
};

/** All pedals or all amps as blocks, over the whole width: a picture of each, its name, and what it is. What is in use stands out.
    A click takes one or gives it back, and the panel stays open for the next. The amps are there twice, once for each slot.
    Typing searches, the arrow keys go through the list, and Enter does the same as a click.
    "Remove all" takes out all pedals or all amps. Reset goes back to what was there when it opened. */
class AddPanel final : public juce::Component,
                       private juce::KeyListener,
                       private juce::Timer
{
public:
    enum class Kind { pedals, amps };
    enum Sort { byName, byType, byLoad };

    explicit AddPanel (Plugin&);
    ~AddPanel() override;

    /** Told what was clicked. */
    std::function<void (const juce::String& id)> onPedal;
    std::function<void (int slot, const juce::String& id)> onAmp;
    /** Told that the x was clicked. */
    std::function<void()> onClose;

    void open (Kind);
    void close();
    Kind getKind() const                                        { return kind; }
    /** Looks again at what is in use, if it is open. */
    void update();
    /** Follows what no change of the board tells: Pan, mono, and whether there is something to reset. */
    void refresh();

    /** One pedal or amp. */
    class Item final : public juce::Button
    {
    public:
        Item (const juce::String& id, const juce::String& name, const juce::String& description, juce::Colour, bool isAmp);
        void paintButton (juce::Graphics&, bool highlighted, bool down) override;

        const juce::String id, description;
        const GearType type;
        const juce::Colour colour;
        const bool isAmp;
        juce::Image picture;                    // empty until somebody could see it
        float pictureDetail = 0.0f;             // its pixels for each one of the layout

        /** Whether it is on the board, or the amp of this slot. */
        void setInUse (bool);
        bool isInUse() const                    { return inUse; }
        /** Whether Enter takes this one. */
        void setPointedAt (bool);
        bool isPointedAt() const                { return pointedAt; }
        void setLoadShown (bool);

    private:
        bool inUse = false, pointedAt = false, loadShown = false;
    };

    /** A grid that scrolls. */
    struct Grid
    {
        int slot = -1;                          // of the amps. -1: pedals
        std::vector<std::unique_ptr<Item>> items;       // first those that are shown, as they are sorted
        int shown = 0, columns = 1;
        juce::Component content;
        juce::Viewport viewport;
    };

    /** The pedals, or the amps of a slot. */
    Grid& getPedals()                                           { return grids[0]; }
    Grid& getAmps (int slot)                                    { return grids[(size_t) slot + 1]; }
    juce::Slider& getPan (int slot)                             { return *pans[(size_t) slot]; }
    /** Takes out the amp of a slot. */
    juce::Button& getRemove (int slot)                          { return removes[(size_t) slot]; }
    /** "Amp 1", and the name of the amp behind it if there is one. */
    juce::String titleOf (int slot) const;
    /** Takes out all pedals, or the amps of all slots. */
    juce::Button& getRemoveAll()                                { return removeAll; }
    juce::Button& getReset()                                    { return reset; }
    juce::Button& getClose()                                    { return cross; }
    Dropdown& getFilter()                                       { return filter; }
    Dropdown& getSort()                                         { return sort; }
    juce::TextEditor& getSearch()                               { return search; }
    void setSearch (const juce::String&);
    /** The one that Enter takes. Null if nothing fits the search. */
    Item* getPointedAt();

    /** Arrows and Enter, and letters if the search does not have the keyboard. */
    bool keyPressed (const juce::KeyPress&) override;

    /** Makes the pictures that can be seen now and are not there yet, at most this many. Returns whether there was one to make. */
    bool makePictures (int count);

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    /** Shared by all windows, because each one takes a moment. */
    /** By the ID, and the pixels for a thousand units of the layout. */
    struct Pictures { std::map<std::pair<juce::String, int>, juce::Image> all; };

    void timerCallback() override                               { makePictures (1); }
    bool isShown (const Grid& grid) const                       { return (grid.slot < 0) == (kind == Kind::pedals); }
    bool isInUse (const juce::String& id, int slot) const;
    /** Whether there is a pedal on the board, or an amp in a slot. */
    bool isAnyInUse() const;
    void takeAllOut();
    void arrange (Grid&);
    /** Looks for what fits the search and the filter, sorts it, and points at the first. */
    void list();
    void pointAt (int gridIndex, int item, bool scrolls = true);
    /** Of the keyboard: whether it was a key that moves or takes. */
    bool move (const juce::KeyPress&);
    bool keyPressed (const juce::KeyPress&, juce::Component*) override;
    int headerHeight() const;
    /** Above the amps of a slot. */
    juce::Rectangle<int> titleBounds (int slot) const;
    /** detail: pixels of the screen for each one of the layout. */
    juce::Image makePicture (const Item&, float detail) const;

    Plugin& plugin;
    juce::SharedResourcePointer<Pictures> pictures;
    Kind kind = Kind::pedals;
    std::array<Grid, AmpRig::slots + 1> grids;
    std::array<std::unique_ptr<juce::Slider>, AmpRig::slots> pans;
    std::array<std::unique_ptr<ParameterState::SliderAttachment>, AmpRig::slots> attachments;
    juce::TextEditor search;
    Dropdown filter { "Filter" }, sort { "Sort by" };
    size_t pointedGrid = 0;                     // and which one of it
    int pointedItem = 0;
    std::array<juce::TextButton, AmpRig::slots> removes;
    juce::TextButton removeAll { "Remove all" }, reset { "Reset" };
    CrossButton cross;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AddPanel)
};
}
