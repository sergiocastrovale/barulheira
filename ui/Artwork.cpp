#include "Artwork.h"

namespace barulheira
{
namespace
{
/** What sizes.py writes into a picture: its scale, before the first pixels. */
void readHeader (Artwork::Set& set, int& height)
{
    const auto number = [&set] (int at) { return (int) juce::ByteOrder::bigEndianInt (set.data + at); };

    if (set.size < 33 || std::memcmp (set.data + 1, "PNG", 3) != 0)
        return;

    set.width = number (16);
    height = number (20);

    // Each part has its length, a name of four letters, and a checksum at the end.
    for (int at = 8; at + 12 <= set.size && std::memcmp (set.data + at + 4, "IDAT", 4) != 0; at += 12 + number (at))
    {
        constexpr char key[] = "barulheira";
        if (std::memcmp (set.data + at + 4, "tEXt", 4) == 0 && std::memcmp (set.data + at + 8, key, sizeof (key)) == 0)
            set.factor = juce::String::fromUTF8 (set.data + at + 8 + sizeof (key), number (at) - (int) sizeof (key)).getDoubleValue();
    }
}

/** The platform's own scaling of the whole window, which its components do not know. */
float windowScale (const juce::Component& window)
{
    if (const auto* peer = window.getPeer())
        return (float) peer->getPlatformScaleFactor() * window.getDesktopScaleFactor();

    return 1.0f;
}
}

Artwork::Artwork (Find find, const juce::String& file)
{
    const auto add = [&] (const juce::String& ending)
    {
        Set set { nullptr, 0 };
        set.data = find ((file.upToLastOccurrenceOf (".", false, false) + ending + "_" + file.fromLastOccurrenceOf (".", false, false)).toRawUTF8(), set.size);
        jassert (set.data != nullptr);      // no pictures for the sizes of the window: python3 render/sizes.py

        if (set.data != nullptr)
        {
            readHeader (set, height);
            sets.push_back (set);
        }
    };

    for (const auto* percent : { "_75", "_100", "_125", "_150", "" })      // geometry.py has the same
        add (percent);

    if (! sets.empty())
    {
        width = sets.back().width;
        sets.back().factor = 1.0;
    }

    images = std::make_shared<std::vector<juce::Image>> (sets.size());
}

const juce::Image& Artwork::load (size_t set) const
{
    auto& image = (*images)[set];

    if (image.isNull())
        image = juce::ImageCache::getFromMemory (sets[set].data, sets[set].size);

    return image;
}

size_t Artwork::choose (double detail) const
{
    size_t set = 0;
    while (set + 1 < sets.size() && sets[set].factor < 0.995 * detail)
        ++set;

    return set;
}

// The same as on_grid() and in_row() in geometry.py
juce::Rectangle<int> Artwork::onGrid (juce::Rectangle<int> box, double factor)
{
    const auto low = [factor] (int v) { return (int) std::floor (v * factor + 1.0e-3); };
    const auto high = [factor] (int v) { return (int) std::ceil (v * factor - 1.0e-3); };
    return juce::Rectangle<int>::leftTopRightBottom (low (box.getX()), low (box.getY()), high (box.getRight()), high (box.getBottom()));
}

int Artwork::inRow (int left, double factor)
{
    return juce::exactlyEqual (factor, 1.0) ? left : (int) std::floor (left * (factor + 1.0 / 32.0) + 1.0e-3);
}

void Artwork::drawPart (juce::Graphics& g, juce::Rectangle<int> box, int left, float scale) const
{
    if (! isValid())
        return;

    const auto set = choose (scale * g.getInternalContext().getPhysicalPixelScaleFactor());
    const auto factor = sets[set].factor;
    const auto place = onGrid (box, factor);
    drawAt (g, load (set).getClippedImage (place.withPosition (inRow (left, factor), 0)), place.getPosition(), factor, scale);
}

void Artwork::drawAt (juce::Graphics& g, const juce::Image& image, juce::Point<int> at, double factor, float scale)
{
    const auto pixel = 1.0f / g.getInternalContext().getPhysicalPixelScaleFactor();
    const auto unit = scale / (float) factor;
    const auto isSame = std::abs (unit / pixel - 1.0f) < 0.001f;

    g.setImageResamplingQuality (isSame ? juce::Graphics::lowResamplingQuality : juce::Graphics::highResamplingQuality);
    g.drawImageTransformed (image, juce::AffineTransform::translation (at.toFloat()).scaled (isSame ? pixel : unit));
}

void Artwork::drawFrame (juce::Graphics& g, juce::Rectangle<float> area, int columns, int rows, int frame) const
{
    if (! isValid())
        return;

    constexpr auto near = 1.6f;         // pixels. Nobody sees that a knob is so much smaller or larger
    const auto detail = g.getInternalContext().getPhysicalPixelScaleFactor(), wanted = area.getWidth() * detail;
    const auto widthOf = [this, columns] (size_t i) { return sets[i].width / columns; };

    size_t set = 0;
    while (set + 1 < sets.size() && (float) widthOf (set) < wanted - near)
        ++set;

    const auto& image = load (set);
    const auto w = widthOf (set), h = image.getHeight() / rows;
    const auto picture = image.getClippedImage ({ (frame % columns) * w, (frame / columns) * h, w, h });

    if (std::abs ((float) w - wanted) <= near)
    {
        const auto corner = area.getCentre() * detail - juce::Point<float> ((float) w, (float) h) * 0.5f;
        g.setImageResamplingQuality (juce::Graphics::lowResamplingQuality);
        g.drawImageTransformed (picture, juce::AffineTransform::translation (corner.roundToInt().toFloat()).scaled (1.0f / detail));
        return;
    }

    g.setImageResamplingQuality (juce::Graphics::highResamplingQuality);
    g.drawImage (picture, area);
}

//==============================================================================
juce::Point<float> toWholePixel (const juce::Component& component, juce::Point<float> place)
{
    const auto* window = component.getTopLevelComponent();
    const auto scale = windowScale (*window);
    const auto pixel = (window->getLocalPoint (&component, place) * scale).roundToInt().toFloat();
    return component.getLocalPoint (window, pixel / scale);
}

void placeOnPixel (juce::Component& component, juce::Point<float> topLeft)
{
    const auto* parent = component.getParentComponent();
    const auto wanted = parent != nullptr ? toWholePixel (*parent, topLeft) : topLeft;
    const auto whole = wanted.roundToInt();
    component.setTopLeftPosition (whole);
    component.setTransform (juce::AffineTransform::translation (wanted - whole.toFloat()));
}

float pixelsPerUnit (const juce::Component& component)
{
    // JUCE counts the scale of the desktop already.
    const auto* peer = component.getPeer();
    return juce::Component::getApproximateScaleFactorForComponent (&component) * (peer != nullptr ? (float) peer->getPlatformScaleFactor() : 1.0f);
}
}
