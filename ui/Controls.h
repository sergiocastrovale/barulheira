#pragma once

#include "ControlMenu.h"
#include "PedalLayout.h"

#include <array>
#include <map>
#include <optional>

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
    /** The same for a place between the pixels. The source has to start and end at multiples of four. */
    void draw (juce::Graphics&, juce::Rectangle<int> source, juce::Rectangle<float> destination) const;

private:
    size_t levelFor (juce::Graphics&, int sourceWidth, float width) const;

    std::vector<juce::Image> levels;
};

/** Artwork used by every pedal. Loaded once and shared by all open editors. */
struct SharedArtwork
{
    SharedArtwork();

    static constexpr int knobFrames = 101, knobColumns = 10;

    MipImage switchUp, switchDown, toggleUp, toggleMiddle, toggleDown, fader, faderDark, faderLit, faderIvory, faderBlock, ledOff, ledOn;

    /** All positions of a knob. Loaded when the first pedal or amp needs it. */
    const MipImage& knob (PedalLayout::KnobStyle);

private:
    std::map<PedalLayout::KnobStyle, MipImage> knobs;
};

class Knob final : public WithMenu<juce::Slider>
{
public:
    /** turn: see PedalLayout::Knob. */
    explicit Knob (const MipImage& allPositions, std::pair<float, float> turn = { 0.0f, 1.0f });

    juce::Point<int> frameSize() const;     // unscaled UI pixels
    void paint (juce::Graphics&) override;
    bool hitTest (int x, int y) override;

private:
    const MipImage& art;
    const std::pair<float, float> turn;
};

class Footswitch final : public WithMenu<juce::Button>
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
class Toggle final : public WithMenu<juce::Button>
{
public:
    explicit Toggle (const SharedArtwork&);

    juce::Point<int> frameSize() const;
    void paintButton (juce::Graphics&, bool highlighted, bool down) override;
    bool hitTest (int x, int y) override;

private:
    const SharedArtwork& art;
};

/** A switch of a real amp. The enclosure has it switched off, and this puts the picture of it switched on in its place. */
class PaintedSwitch final : public WithMenu<juce::Button>
{
public:
    /** source: in the pictures. place: in the amp. reach: the part of it that can be clicked. */
    PaintedSwitch (const MipImage&, juce::Rectangle<int> source, juce::Rectangle<float> place, juce::Rectangle<float> reach, PedalLayout::Painted::Kind);

    void paintButton (juce::Graphics&, bool highlighted, bool down) override;
    /** Of two jacks only the free one can be clicked. */
    bool hitTest (int x, int y) override;

private:
    const MipImage& pictures;
    const juce::Rectangle<int> source;
    const juce::Rectangle<float> place, reach;
    const PedalLayout::Painted::Kind kind;
};

/** A lever with three positions. The first choice is up. On a real amp it can also be a knob, which has the first choice at the left. */
class Selector final : public juce::Slider
{
public:
    explicit Selector (const SharedArtwork&);
    /** Of a real amp. The enclosure shows the first position, and the pictures of the others are beside each other. */
    Selector (const MipImage& pictures, juce::Rectangle<int> source, juce::Rectangle<float> place, bool sideways);

    juce::Point<int> frameSize() const;
    void paint (juce::Graphics&) override;
    bool hitTest (int x, int y) override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;
    void mouseUp (const juce::MouseEvent&) override             {}
    void mouseWheelMove (const juce::MouseEvent&, const juce::MouseWheelDetails&) override;

private:
    std::array<const MipImage*, 3> positions;       // none where the enclosure shows it
    const juce::Rectangle<int> source;
    const juce::Rectangle<float> place;             // empty: wherever this is
    const bool sideways;
};

/** The cap of a slider in its slot. The slot itself belongs to the panel. The lit style has a second picture of the cap, for
    while its light is on. */
class Fader final : public WithMenu<juce::Slider>
{
public:
    /** travel: way of the cap in unscaled UI pixels. sideways: from left to right instead of up. scale: of the panel. */
    Fader (const SharedArtwork&, PedalLayout::FaderStyle, float travel, bool sideways, float scale);

    juce::Point<int> frameSize() const;
    void setLit (bool);
    /** Where the cap is now. */
    juce::Rectangle<int> capBounds();
    void paint (juce::Graphics&) override;
    bool hitTest (int x, int y) override;

private:
    static const MipImage& cap (const SharedArtwork&, PedalLayout::FaderStyle, bool lit);

    const MipImage &dark, &light;
    const float travel;
    const bool level;
    bool lit = false;
};

/** The place where a treadle is dragged up, which brings the toe down, or down. The picture of it belongs to the enclosure, see TreadleArt. */
class Treadle final : public WithMenu<juce::Slider>
{
public:
    explicit Treadle (int height);
    void paint (juce::Graphics&) override                       {}
};

/** The switch under the toe. One does not see it. */
class ToeSwitch final : public WithMenu<juce::Button>
{
public:
    ToeSwitch();
    void paintButton (juce::Graphics&, bool, bool) override     {}
};

/** Puts the treadle into the picture of its pedal. */
class TreadleArt
{
public:
    TreadleArt (const juce::Image& enclosure, const PedalLayout::Treadle&);

    /** position: 0 = heel down, 1 = toe down. Returns nothing if the picture already shows that. */
    std::optional<MipImage> at (double position);

private:
    juce::Image pedal, positions;
    const juce::Rectangle<int> area;        // in rendered pixels
    const int count;
    int shown = -1;
};

class Led final : public juce::Component
{
public:
    explicit Led (const SharedArtwork&);
    /** A light of a real amp, which the enclosure shows dark. source: in the pictures. place: in the amp. */
    Led (const MipImage& pictures, juce::Rectangle<int> source, juce::Rectangle<float> place);

    juce::Point<int> frameSize() const;
    void setBrightness (float);
    void paint (juce::Graphics&) override;

private:
    const MipImage* const off;
    const MipImage& on;
    const juce::Rectangle<int> source;
    const juce::Rectangle<float> place;         // empty: wherever this is
    float brightness = 0.0f;
};

/** The needle of a meter. */
class Needle final : public juce::Component
{
public:
    Needle (const PedalLayout::Needle&, float scale);

    /** From 0 at the left to 1 at the right. */
    void setPosition (float);
    void paint (juce::Graphics&) override;

private:
    const juce::Point<float> axis;              // in the pedal
    const juce::Rectangle<float> window;
    const float length, swing, thickness;
    float position = 0.0f;
};

/** A number of glowing segments behind a window. */
class Readout final : public juce::Component
{
public:
    Readout (const PedalLayout::Readout&, float scale);

    /** Nothing: all of it is dark. */
    void show (std::optional<int> number);
    std::optional<int> shown() const                { return number; }
    void paint (juce::Graphics&) override;

private:
    const juce::Rectangle<float> window;            // in the pedal
    const int digits, decimals;
    const juce::Colour colour;
    std::optional<int> number;
};
}
