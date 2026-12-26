#pragma once

#include "Plugin.h"

#include <map>

namespace barulheira
{
/** All pedals and amps, at the right side of the window: the name of each, what it is, and a picture. What is in use stands out.
    With two amps there is no room for another, and the list has only those.
    It leaves the rest of the window usable. A click adds one. */
class AddPanel final : public juce::Component,
                       private juce::Timer
{
public:
    static constexpr int width = 392;

    explicit AddPanel (Plugin&);
    ~AddPanel() override;

    /** Told what was clicked. */
    std::function<void (const juce::String& id)> onPedal, onAmp;

    void setOpen (bool);
    /** Looks again at what is in use, if it is open. */
    void update();

    /** One pedal or amp. Its description is below its name. */
    class Item final : public juce::Button
    {
    public:
        Item (const juce::String& id, const juce::String& name, const juce::String& description, juce::Colour, bool isAmp);
        void paintButton (juce::Graphics&, bool highlighted, bool down) override;

        const juce::String id, description;
        const juce::Colour colour;
        const bool isAmp;
        juce::Image picture;                    // empty until somebody could see it

        /** Whether it is on the board, or loaded as an amp. */
        void setInUse (bool);
        bool isInUse() const                    { return inUse; }

    private:
        bool inUse = false;
    };

    const std::vector<std::unique_ptr<Item>>& getItems() const  { return items; }
    juce::Viewport& getViewport()                               { return viewport; }

    /** Makes the pictures that can be seen now and are not there yet, at most this many. Returns whether there was one to make. */
    bool makePictures (int count);

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    struct List final : public juce::Component
    {
        void paint (juce::Graphics&) override;
        std::vector<std::pair<juce::String, juce::Rectangle<int>>> titles;
    };

    /** Shared by all windows, because each one takes a moment. */
    struct Pictures { std::map<juce::String, juce::Image> all; };

    void timerCallback() override               { makePictures (1); }
    void arrange();
    void showInUse();
    bool isInUse (const juce::String& id, bool isAmp) const;
    juce::Image makePicture (const Item&) const;

    Plugin& plugin;
    juce::SharedResourcePointer<Pictures> pictures;
    List list;
    std::vector<std::unique_ptr<Item>> items;
    juce::Viewport viewport;
    juce::TextButton close { "Close" };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AddPanel)
};
}
