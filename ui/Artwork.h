#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

#include <memory>
#include <vector>

namespace barulheira
{
/** A picture at its full size, and the same one made for each size of the window, see render/sizes.py. What is drawn at one of
    those sizes is copied pixel for pixel. Everything else is made from the next larger one.

    Copies are cheap, and nothing is decoded before it is drawn. */
class Artwork
{
public:
    /** Gives the bytes of a file, like the function of this name that JUCE makes for all files of a pedal. */
    using Find = const char* (*) (const char* name, int& size);

    /** file: of the full size, like "enclosure.png". */
    Artwork (Find, const juce::String& file);
    Artwork() = default;

    /** One of the pictures. */
    struct Set
    {
        const char* data;
        int size;
        int width = 0;                          // of the picture. Only known for PNG, like all below
        double factor = 0.0;                    // its pixels for each one of the full size
    };

    bool isValid() const                        { return ! sets.empty(); }
    /** Of the full size. */
    int getWidth() const                        { return width; }
    int getHeight() const                       { return height; }
    /** From the smallest to the full size. */
    const std::vector<Set>& getSets() const     { return sets; }
    /** Decodes it at the first call, and keeps it. */
    const juce::Image& load (size_t set) const;

    /** The smallest set that has enough pixels. detail: pixels of the screen for each one of the full size. */
    size_t choose (double detail) const;

    /** The pixels of a set that a box in the full size touches. */
    static juce::Rectangle<int> onGrid (juce::Rectangle<int>, double factor);
    /** Where a picture of a switch starts in the row of a set. */
    static int inRow (int left, double factor);

    /** Draws a part of something that starts at 0, 0, like an enclosure or a switch on it. So everything on an enclosure falls on the
        same pixels as the enclosure itself.

        box: where it belongs in the whole, in pixels of the full size. left: where it starts in this picture.
        scale: units of the graphics for each pixel of the full size. */
    void drawPart (juce::Graphics&, juce::Rectangle<int> box, int left, float scale) const;
    /** The same with another picture instead of a set, which has this many pixels for each one of the full size. */
    static void drawAt (juce::Graphics&, const juce::Image&, juce::Point<int> at, double factor, float scale);

    /** Draws one frame of a sheet, or all of a picture that has only one. It goes to whole pixels of the screen, counted from the
        origin of the graphics, so the size may differ from the wanted one by a pixel. */
    void drawFrame (juce::Graphics&, juce::Rectangle<float>, int columns = 1, int rows = 1, int frame = 0) const;

private:
    std::vector<Set> sets;
    std::shared_ptr<std::vector<juce::Image>> images;           // empty until drawn. All copies share them
    int width = 0, height = 0;
};

/** The place next to this one that lies on a whole pixel of the screen. Both are in the component. */
juce::Point<float> toWholePixel (const juce::Component&, juce::Point<float>);
/** Moves a component there, as far as its picture goes. Its bounds have whole numbers, which are not whole pixels at every size. */
void placeOnPixel (juce::Component&, juce::Point<float> topLeft);
/** Pixels of the screen for each unit of the component. */
float pixelsPerUnit (const juce::Component&);
}
