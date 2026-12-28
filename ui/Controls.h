#pragma once

#include "ControlMenu.h"
#include "PedalLayout.h"

#include <array>
#include <map>
#include <optional>

namespace barulheira
{
/** Where a picture of a switch or a light is in its row, and where it belongs on the enclosure. */
struct PaintedPlace
{
    juce::Rectangle<int> box;       // on the enclosure, in rendered pixels
    int left;                       // in the row
    float scale;                    // of the view, for each rendered pixel

    juce::Rectangle<float> inView() const       { return box.toFloat() * scale; }
    /** For a component that draws it. With room for pixels that it only touches. */
    juce::Rectangle<int> bounds() const         { return inView().getSmallestIntegerContainer().expanded (1); }
    /** number: of the pictures of the same switch, which are beside each other. */
    void draw (juce::Graphics&, const juce::Component&, const Artwork& pictures, int number = 0) const;
};

/** Artwork used by every pedal. Loaded once and shared by all open editors. */
struct SharedArtwork
{
    SharedArtwork();

    static constexpr int knobFrames = 101, knobColumns = 10;

    Artwork switchUp, switchDown, toggleUp, toggleMiddle, toggleDown, fader, faderDark, faderLit, faderIvory, faderBlock, ledOff, ledOn;

    /** All positions of a knob. Loaded when the first pedal or amp needs it. */
    const Artwork& knob (PedalLayout::KnobStyle);

private:
    std::map<PedalLayout::KnobStyle, Artwork> knobs;
};

class Knob final : public WithMenu<juce::Slider>
{
public:
    /** turn: see PedalLayout::Knob. */
    explicit Knob (const Artwork& allPositions, std::pair<float, float> turn = { 0.0f, 1.0f });

    juce::Point<int> frameSize() const;     // unscaled UI pixels
    void paint (juce::Graphics&) override;
    bool hitTest (int x, int y) override;

private:
    const Artwork& art;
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
    /** reach: the part of it that can be clicked. */
    PaintedSwitch (const Artwork&, const PaintedPlace&, juce::Rectangle<float> reach, PedalLayout::Painted::Kind);

    void paintButton (juce::Graphics&, bool highlighted, bool down) override;
    /** Of two jacks only the free one can be clicked. */
    bool hitTest (int x, int y) override;

private:
    const Artwork& pictures;
    const PaintedPlace place;
    const juce::Rectangle<float> reach;
    const PedalLayout::Painted::Kind kind;
};

/** A lever with three positions. The first choice is up. On a real amp it can also be a knob, which has the first choice at the left. */
class Selector final : public juce::Slider
{
public:
    explicit Selector (const SharedArtwork&);
    /** Of a real amp. The enclosure shows the first position, and the pictures of the others are beside each other. */
    Selector (const Artwork& pictures, const PaintedPlace&, bool sideways);

    juce::Point<int> frameSize() const;
    void paint (juce::Graphics&) override;
    bool hitTest (int x, int y) override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;
    void mouseUp (const juce::MouseEvent&) override             {}
    void mouseWheelMove (const juce::MouseEvent&, const juce::MouseWheelDetails&) override;

private:
    std::array<const Artwork*, 3> positions;       // none where the enclosure shows it
    const std::optional<PaintedPlace> place;        // none: wherever this is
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
    static const Artwork& cap (const SharedArtwork&, PedalLayout::FaderStyle, bool lit);

    const Artwork &dark, &light;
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
    TreadleArt (const Artwork& enclosure, const PedalLayout::Treadle&);

    /** position: 0 = heel down, 1 = toe down. Returns whether the picture has to be drawn again. */
    bool setPosition (double);
    /** The enclosure of this set with the treadle. */
    const juce::Image& getPicture (size_t set);

private:
    const Artwork enclosure, colours, opacity;
    const juce::Rectangle<int> area;        // in rendered pixels
    const int count;
    juce::Image pedal, positions;           // of one set
    std::optional<size_t> loaded;
    int wanted = 0, shown = -1;
};

class Led final : public juce::Component
{
public:
    explicit Led (const SharedArtwork&);
    /** A light of a real amp, which the enclosure shows dark. */
    Led (const Artwork& pictures, const PaintedPlace&);

    juce::Point<int> frameSize() const;
    void setBrightness (float);
    void paint (juce::Graphics&) override;

private:
    const Artwork* const off;
    const Artwork& on;
    const std::optional<PaintedPlace> place;    // none: wherever this is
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
