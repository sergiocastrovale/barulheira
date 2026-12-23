#include "Controls.h"
#include "UiAssets.h"

namespace barulheira
{
namespace
{
juce::Image halved (const juce::Image& source)
{
    const auto w = source.getWidth() / 2, h = source.getHeight() / 2;
    juce::Image result (juce::Image::ARGB, w, h, false);

    const juce::Image::BitmapData in (source, juce::Image::BitmapData::readOnly);
    juce::Image::BitmapData out (result, juce::Image::BitmapData::writeOnly);

    // Both images hold premultiplied ARGB, so averaging the raw bytes is correct at soft edges.
    for (int y = 0; y < h; ++y)
    {
        const auto* top    = in.getLinePointer (y * 2);
        const auto* bottom = in.getLinePointer (y * 2 + 1);
        auto* destination  = out.getLinePointer (y);

        for (int x = 0; x < w; ++x)
            for (int c = 0; c < 4; ++c)
                destination[x * out.pixelStride + c] = (juce::uint8) ((top   [x * 2 * in.pixelStride + c] + top   [(x * 2 + 1) * in.pixelStride + c]
                                                                     + bottom[x * 2 * in.pixelStride + c] + bottom[(x * 2 + 1) * in.pixelStride + c] + 2) / 4);
    }

    return result;
}

juce::Image load (const char* data, int size)
{
    return juce::ImageFileFormat::loadFrom (data, (size_t) size);
}

bool insideCircle (const juce::Component& c, int x, int y, float fraction)
{
    const auto centre = c.getLocalBounds().toFloat().getCentre();
    return centre.getDistanceFrom ({ (float) x, (float) y }) < fraction * (float) juce::jmin (c.getWidth(), c.getHeight());
}

juce::Point<int> halfSize (const MipImage& image, int columns = 1, int rows = 1)
{
    return { image.getWidth() / columns / 2, image.getHeight() / rows / 2 };
}
}

//==============================================================================
MipImage::MipImage (juce::Image fullSize)
{
    jassert (fullSize.isValid());
    levels.push_back (fullSize.convertedToFormat (juce::Image::ARGB));

    for (int i = 0; i < 2; ++i)
        levels.push_back (halved (levels.back()));
}

void MipImage::draw (juce::Graphics& g, juce::Rectangle<int> source, juce::Rectangle<int> destination) const
{
    const auto physical = (float) destination.getWidth() * g.getInternalContext().getPhysicalPixelScaleFactor();
    size_t level = 0;

    while (level + 1 < levels.size() && (float) (source.getWidth() >> (level + 1)) >= physical * 0.98f)
        ++level;

    const auto shift = (int) level;
    g.setImageResamplingQuality (juce::Graphics::highResamplingQuality);
    g.drawImage (levels[level],
                 destination.getX(), destination.getY(), destination.getWidth(), destination.getHeight(),
                 source.getX() >> shift, source.getY() >> shift, source.getWidth() >> shift, source.getHeight() >> shift);
}

SharedArtwork::SharedArtwork()
    : knob       (load (UiAssets::knob_png,        UiAssets::knob_pngSize)),
      switchUp   (load (UiAssets::switch_up_png,   UiAssets::switch_up_pngSize)),
      switchDown (load (UiAssets::switch_down_png, UiAssets::switch_down_pngSize)),
      toggleUp   (load (UiAssets::toggle_up_png,   UiAssets::toggle_up_pngSize)),
      toggleMiddle (load (UiAssets::toggle_middle_png, UiAssets::toggle_middle_pngSize)),
      toggleDown (load (UiAssets::toggle_down_png, UiAssets::toggle_down_pngSize)),
      fader      (load (UiAssets::fader_png,       UiAssets::fader_pngSize)),
      ledOff     (load (UiAssets::led_off_png,     UiAssets::led_off_pngSize)),
      ledOn      (load (UiAssets::led_on_png,      UiAssets::led_on_pngSize))
{
}

//==============================================================================
Knob::Knob (const SharedArtwork& artwork)
    : juce::Slider (juce::Slider::RotaryVerticalDrag, juce::Slider::NoTextBox), art (artwork)
{
    setMouseDragSensitivity (220);
    setVelocityModeParameters (0.4, 1, 0.09, false);
    setMouseCursor (juce::MouseCursor::UpDownResizeCursor);
}

juce::Point<int> Knob::frameSize() const
{
    return halfSize (art.knob, SharedArtwork::knobColumns, (SharedArtwork::knobFrames + SharedArtwork::knobColumns - 1) / SharedArtwork::knobColumns);
}

void Knob::paint (juce::Graphics& g)
{
    const auto size  = frameSize() * 2;
    const auto frame = juce::roundToInt (valueToProportionOfLength (getValue()) * (SharedArtwork::knobFrames - 1));

    art.knob.draw (g,
                   { (frame % SharedArtwork::knobColumns) * size.x, (frame / SharedArtwork::knobColumns) * size.y, size.x, size.y },
                   getLocalBounds());
}

bool Knob::hitTest (int x, int y)
{
    return insideCircle (*this, x, y, 0.42f);
}

//==============================================================================
Footswitch::Footswitch (const SharedArtwork& artwork) : juce::Button ({}), art (artwork)
{
    setClickingTogglesState (true);
    setTriggeredOnMouseDown (true);
    setMouseCursor (juce::MouseCursor::PointingHandCursor);
}

juce::Point<int> Footswitch::frameSize() const
{
    return halfSize (art.switchUp);
}

void Footswitch::paintButton (juce::Graphics& g, bool, bool down)
{
    const auto& image = down ? art.switchDown : art.switchUp;
    image.draw (g, { image.getWidth(), image.getHeight() }, getLocalBounds());
}

bool Footswitch::hitTest (int x, int y)
{
    return insideCircle (*this, x, y, 0.46f);
}

//==============================================================================
Toggle::Toggle (const SharedArtwork& artwork) : juce::Button ({}), art (artwork)
{
    setClickingTogglesState (true);
    setTriggeredOnMouseDown (true);
    setMouseCursor (juce::MouseCursor::PointingHandCursor);
}

juce::Point<int> Toggle::frameSize() const
{
    return halfSize (art.toggleUp);
}

void Toggle::paintButton (juce::Graphics& g, bool, bool)
{
    const auto& image = getToggleState() ? art.toggleUp : art.toggleDown;
    image.draw (g, { image.getWidth(), image.getHeight() }, getLocalBounds());
}

bool Toggle::hitTest (int x, int y)
{
    return insideCircle (*this, x, y, 0.42f);
}

//==============================================================================
Selector::Selector (const SharedArtwork& artwork)
    : juce::Slider (juce::Slider::LinearVertical, juce::Slider::NoTextBox), art (artwork)
{
    setMouseCursor (juce::MouseCursor::PointingHandCursor);
}

juce::Point<int> Selector::frameSize() const
{
    return halfSize (art.toggleUp);
}

void Selector::paint (juce::Graphics& g)
{
    const std::array<const MipImage*, 3> images { &art.toggleUp, &art.toggleMiddle, &art.toggleDown };
    const auto& image = *images[(size_t) juce::jlimit (0, 2, juce::roundToInt (getValue()))];
    image.draw (g, { image.getWidth(), image.getHeight() }, getLocalBounds());
}

bool Selector::hitTest (int x, int y)
{
    return insideCircle (*this, x, y, 0.48f);
}

/** The lever goes where the mouse points: to the upper, middle or lower third of the switch. */
void Selector::mouseDown (const juce::MouseEvent& e)
{
    // The lever covers the middle half of its picture.
    const auto along = (e.position.y / (float) getHeight() - 0.25f) / 0.5f;
    const auto choice = juce::jlimit (0, 2, (int) std::floor (along * 3.0f));

    if (choice != juce::roundToInt (getValue()))
    {
        const ScopedDragNotification gesture (*this);
        setValue (choice, juce::sendNotificationSync);
    }
}

void Selector::mouseDrag (const juce::MouseEvent& e)
{
    mouseDown (e);
}

void Selector::mouseWheelMove (const juce::MouseEvent& e, const juce::MouseWheelDetails& wheel)
{
    auto reversed = wheel;      // the first choice is at the top
    reversed.deltaX = -wheel.deltaX;
    reversed.deltaY = -wheel.deltaY;
    juce::Slider::mouseWheelMove (e, reversed);
}

//==============================================================================
Fader::Fader (const SharedArtwork& artwork, float way, float scale)
    : juce::Slider (juce::Slider::RotaryVerticalDrag, juce::Slider::NoTextBox), art (artwork), travel (way)
{
    setMouseDragSensitivity (juce::roundToInt (travel * scale));    // the cap stays under the mouse
    setMouseCursor (juce::MouseCursor::UpDownResizeCursor);
}

juce::Point<int> Fader::frameSize() const
{
    const auto cap = halfSize (art.fader);
    return { cap.x, cap.y + juce::roundToInt (travel) };
}

juce::Rectangle<int> Fader::capBounds()
{
    const auto way = (float) (getHeight() - getWidth());
    return { 0, juce::roundToInt ((1.0 - valueToProportionOfLength (getValue())) * way), getWidth(), getWidth() };
}

void Fader::paint (juce::Graphics& g)
{
    art.fader.draw (g, { art.fader.getWidth(), art.fader.getHeight() }, capBounds());
}

bool Fader::hitTest (int x, int y)
{
    return std::abs (x - getWidth() / 2) < getWidth() / 3 && y > getWidth() / 6 && y < getHeight() - getWidth() / 6;
}

//==============================================================================
Led::Led (const SharedArtwork& artwork) : art (artwork)
{
    setInterceptsMouseClicks (false, false);
}

juce::Point<int> Led::frameSize() const
{
    return halfSize (art.ledOff);
}

void Led::setBrightness (float newBrightness)
{
    const auto clamped = juce::jlimit (0.0f, 1.0f, newBrightness);

    const auto justOff = clamped <= 0.0f && brightness > 0.0f;

    if (justOff || std::abs (clamped - brightness) > 0.004f)
    {
        brightness = clamped;
        repaint();
    }
}

void Led::paint (juce::Graphics& g)
{
    const juce::Rectangle<int> source (art.ledOff.getWidth(), art.ledOff.getHeight());
    art.ledOff.draw (g, source, getLocalBounds());

    if (brightness > 0.0f)
    {
        g.setOpacity (brightness);
        art.ledOn.draw (g, source, getLocalBounds());
    }
}
}
