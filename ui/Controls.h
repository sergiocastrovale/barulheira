#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

#include <vector>

namespace barulheira
{
/** An image with pre-halved copies, so shrinking it stays smooth instead of shimmering. */
class MipImage
{
public:
    explicit MipImage (juce::Image fullSize);

    int getWidth() const    { return levels.front().getWidth(); }
    int getHeight() const   { return levels.front().getHeight(); }

    /** Draws a region given in full-size pixels. */
    void draw (juce::Graphics&, juce::Rectangle<int> source, juce::Rectangle<int> destination) const;

private:
    std::vector<juce::Image> levels;
};

/** Artwork used by every pedal. Loaded once and shared by all open editors. */
struct SharedArtwork
{
    SharedArtwork();

    static constexpr int knobFrames = 101, knobColumns = 10;

    MipImage knob, switchUp, switchDown, toggleUp, toggleMiddle, toggleDown, fader, ledOff, ledOn;
};

class Knob final : public juce::Slider
{
public:
    explicit Knob (const SharedArtwork&);

    juce::Point<int> frameSize() const;     // unscaled UI pixels
    void paint (juce::Graphics&) override;
    bool hitTest (int x, int y) override;

private:
    const SharedArtwork& art;
};

class Footswitch final : public juce::Button
{
public:
    explicit Footswitch (const SharedArtwork&);

    juce::Point<int> frameSize() const;
    void paintButton (juce::Graphics&, bool highlighted, bool down) override;
    bool hitTest (int x, int y) override;

private:
    const SharedArtwork& art;
};

/** A small lever switch: up is on, down is off. */
class Toggle final : public juce::Button
{
public:
    explicit Toggle (const SharedArtwork&);

    juce::Point<int> frameSize() const;
    void paintButton (juce::Graphics&, bool highlighted, bool down) override;
    bool hitTest (int x, int y) override;

private:
    const SharedArtwork& art;
};

/** The same lever with three positions. The first choice is up. */
class Selector final : public juce::Slider
{
public:
    explicit Selector (const SharedArtwork&);

    juce::Point<int> frameSize() const;
    void paint (juce::Graphics&) override;
    bool hitTest (int x, int y) override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;
    void mouseUp (const juce::MouseEvent&) override             {}
    void mouseWheelMove (const juce::MouseEvent&, const juce::MouseWheelDetails&) override;

private:
    const SharedArtwork& art;
};

/** The cap of a slider in its slot. The slot itself belongs to the panel. */
class Fader final : public juce::Slider
{
public:
    /** travel: way of the cap in unscaled UI pixels. scale: of the panel. */
    Fader (const SharedArtwork&, float travel, float scale);

    juce::Point<int> frameSize() const;
    void paint (juce::Graphics&) override;
    bool hitTest (int x, int y) override;

private:
    juce::Rectangle<int> capBounds();

    const SharedArtwork& art;
    const float travel;
};

class Led final : public juce::Component
{
public:
    explicit Led (const SharedArtwork&);

    juce::Point<int> frameSize() const;
    void setBrightness (float);
    void paint (juce::Graphics&) override;

private:
    const SharedArtwork& art;
    float brightness = 0.0f;
};
}
