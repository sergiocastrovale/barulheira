#pragma once

#include "Rows.h"

namespace barulheira
{
/** The sound files of one folder, to listen to one impulse response after the other. A click on a file loads it, a click
    on a folder opens it. */
class IrFolder final : public juce::Component
{
public:
    static constexpr auto endings = "wav;aif;aiff;flac";

    IrFolder();

    std::function<void (const juce::File&)> onChoose;

    /** The file that is loaded now. Another one than before also opens its folder. */
    void setLoaded (const juce::String& path);
    /** Looks at the disk again. */
    void update();
    void open (const juce::File& folder);

    /** Chooses the file before (-1) or after (1), going round at the ends. False if there is none. */
    bool step (int direction);

    /** False if the folder of the file is not on this computer. */
    bool isUsable() const                                       { return folder != juce::File(); }
    const juce::File& getFolder() const                         { return folder; }
    /** Folders come before files. */
    juce::StringArray getNames() const;
    /** Like "3 / 87", or how many there are if the loaded one is not here. */
    juce::String getPlace() const;
    void click (int row);

    /** Up and down choose the neighbours. */
    bool keyPressed (const juce::KeyPress&) override;
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    struct Item
    {
        enum class Kind { up, folder, sound };
        Kind kind;
        juce::File file;
    };

    void choose (const Item&);
    int indexOf (const juce::File&) const;
    juce::String nameOf (int row) const;
    void drawRow (juce::Graphics&, int row, juce::Rectangle<int>) const;

    juce::File folder, loaded, last;            // last: chosen last, also if it could not be loaded
    std::vector<Item> items;
    int firstSound = 0;
    Rows list { "Impulse responses" };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (IrFolder)
};
}
