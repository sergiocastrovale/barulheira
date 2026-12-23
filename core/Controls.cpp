#include "Controls.h"
#include "CoreAssets.h"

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
    : knob       (load (CoreAssets::knob_png,        CoreAssets::knob_pngSize)),
      switchUp   (load (CoreAssets::switch_up_png,   CoreAssets::switch_up_pngSize)),
      switchDown (load (CoreAssets::switch_down_png, CoreAssets::switch_down_pngSize)),
      toggleUp   (load (CoreAssets::toggle_up_png,   CoreAssets::toggle_up_pngSize)),
      toggleDown (load (CoreAssets::toggle_down_png, CoreAssets::toggle_down_pngSize)),
      ledOff     (load (CoreAssets::led_off_png,     CoreAssets::led_off_pngSize)),
      ledOn      (load (CoreAssets::led_on_png,      CoreAssets::led_on_pngSize))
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
