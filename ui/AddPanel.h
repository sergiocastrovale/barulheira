#pragma once

#include "Plugin.h"

#include <map>

namespace barulheira
{
/** At the upper edge of the row of icons. It opens the panel below. */
class AddButton final : public juce::Button
{
public:
    static constexpr int width = 132, height = 26;

    AddButton();
    void paintButton (juce::Graphics&, bool highlighted, bool down) override;
};

/** All pedals or all amps as blocks, over the whole width: a picture of each, its name, and what it is. What is in use stands out.
    A click takes one or gives it back, and the panel stays open for the next. The amps are there twice, once for each slot.
    Reset goes back to what was there when it opened. */
class AddPanel final : public juce::Component,
                       private juce::Timer
{
public:
    enum class Kind { pedals, amps };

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
        const juce::Colour colour;
        const bool isAmp;
        juce::Image picture;                    // empty until somebody could see it

        /** Whether it is on the board, or the amp of this slot. */
        void setInUse (bool);
        bool isInUse() const                    { return inUse; }

    private:
        bool inUse = false;
    };

    /** A grid that scrolls. */
    struct Grid
    {
        int slot = -1;                          // of the amps. -1: pedals
        std::vector<std::unique_ptr<Item>> items;
        juce::Component content;
        juce::Viewport viewport;
    };

    /** The pedals, or the amps of a slot. */
    Grid& getPedals()                                           { return grids[0]; }
    Grid& getAmps (int slot)                                    { return grids[(size_t) slot + 1]; }
    juce::Slider& getPan (int slot)                             { return *pans[(size_t) slot]; }
    juce::Button& getReset()                                    { return reset; }
    juce::Button& getClose()                                    { return cross; }

    /** Makes the pictures that can be seen now and are not there yet, at most this many. Returns whether there was one to make. */
    bool makePictures (int count);

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    struct Cross final : public juce::Button
    {
        Cross() : juce::Button ("Close") {}
        void paintButton (juce::Graphics&, bool highlighted, bool down) override;
    };

    /** Shared by all windows, because each one takes a moment. */
    struct Pictures { std::map<juce::String, juce::Image> all; };

    void timerCallback() override                               { makePictures (1); }
    bool isShown (const Grid& grid) const                       { return (grid.slot < 0) == (kind == Kind::pedals); }
    bool isInUse (const juce::String& id, int slot) const;
    void arrange (Grid&);
    /** Above the amps of a slot. */
    juce::Rectangle<int> titleBounds (int slot) const;
    juce::Image makePicture (const Item&) const;

    Plugin& plugin;
    juce::SharedResourcePointer<Pictures> pictures;
    Kind kind = Kind::pedals;
    std::array<Grid, AmpRig::slots + 1> grids;
    std::array<std::unique_ptr<juce::Slider>, AmpRig::slots> pans;
    std::array<std::unique_ptr<ParameterState::SliderAttachment>, AmpRig::slots> attachments;
    juce::TextButton reset { "Reset" };
    Cross cross;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AddPanel)
};
}
