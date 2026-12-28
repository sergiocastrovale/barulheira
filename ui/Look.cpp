#include "Look.h"
#include "UiAssets.h"

namespace barulheira
{
juce::Image makeBackdrop (int width, int height)
{
    // A little noise hides the
    // steps between so few shades of dark grey.
    juce::Image backdrop (juce::Image::RGB, juce::jmax (1, width), juce::jmax (1, height), false, juce::SoftwareImageType());
    juce::Image::BitmapData pixels (backdrop, juce::Image::BitmapData::writeOnly);
    juce::Random random (1);

    const auto red = colour::floor.getRed(), green = colour::floor.getGreen(), blue = colour::floor.getBlue();

    for (int y = 0; y < pixels.height; ++y)
    {
        auto* line = reinterpret_cast<juce::PixelRGB*> (pixels.getLinePointer (y));

        for (int x = 0; x < pixels.width; ++x)
        {
            const auto dx = ((float) x / (float) pixels.width - 0.5f) / 0.55f, dy = ((float) y / (float) pixels.height - 0.35f) / 1.25f;
            const auto light = 11.0f * juce::jmax (0.0f, 1.0f - std::sqrt (dx * dx + dy * dy)) + random.nextFloat();
            const auto shade = [light] (juce::uint8 base) { return (juce::uint8) ((float) base + light); };
            line[x].setARGB (255, shade (red), shade (green), shade (blue));
        }
    }

    return backdrop;
}

void drawBackdrop (juce::Graphics& g, juce::Image& backdrop, juce::Rectangle<int> area)
{
    if (backdrop.getWidth() != area.getWidth() || backdrop.getHeight() != area.getHeight())
        backdrop = makeBackdrop (area.getWidth(), area.getHeight());

    g.drawImage (backdrop, area.toFloat());
}

Look::Look()
{
    setDefaultSansSerifTypeface (label (16.0f).getTypefacePtr());

    setColour (juce::BubbleComponent::backgroundColourId,       colour::raised);
    setColour (juce::BubbleComponent::outlineColourId,          colour::line);
    setColour (juce::TooltipWindow::textColourId,               colour::text);
    setColour (juce::PopupMenu::backgroundColourId,             colour::raised);
    setColour (juce::PopupMenu::textColourId,                   colour::text);
    setColour (juce::PopupMenu::headerTextColourId,             colour::dim);
    setColour (juce::PopupMenu::highlightedBackgroundColourId,  colour::accent);
    setColour (juce::PopupMenu::highlightedTextColourId,        colour::floor);
    setColour (juce::TextButton::textColourOffId,               colour::text);
    setColour (juce::TextButton::textColourOnId,                colour::accent);
    setColour (juce::Slider::thumbColourId,                     colour::accent);
    setColour (juce::Slider::trackColourId,                     colour::line.brighter (0.2f));
    setColour (juce::Slider::backgroundColourId,                colour::line.brighter (0.2f));
    setColour (juce::Slider::textBoxTextColourId,               colour::text);
    setColour (juce::Slider::textBoxOutlineColourId,            juce::Colours::transparentBlack);
    setColour (juce::Label::textWhenEditingColourId,            colour::text);
    setColour (juce::TextEditor::backgroundColourId,            colour::floor);
    setColour (juce::TextEditor::textColourId,                  colour::text);
    setColour (juce::TextEditor::highlightColourId,             colour::accent.withAlpha (0.45f));
    setColour (juce::TextEditor::highlightedTextColourId,       colour::text);
    setColour (juce::TextEditor::outlineColourId,               colour::line);
    setColour (juce::TextEditor::focusedOutlineColourId,        colour::accent);
    setColour (juce::CaretComponent::caretColourId,             colour::accent);
}

juce::Font Look::label (float height)
{
    static const auto face = juce::Typeface::createSystemTypefaceFor (UiAssets::BarlowCondensedSemiBold_ttf, UiAssets::BarlowCondensedSemiBold_ttfSize);
    return juce::Font (juce::FontOptions (face).withHeight (height)).withExtraKerningFactor (0.03f);
}

juce::Font Look::brand (float height)
{
    static const auto face = juce::Typeface::createSystemTypefaceFor (UiAssets::RighteousRegular_ttf, UiAssets::RighteousRegular_ttfSize);
    return juce::Font (juce::FontOptions (face).withHeight (height));
}

void Look::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height, float position, float startAngle, float endAngle, juce::Slider& slider)
{
    const auto area = juce::Rectangle<int> (x, y, width, height).toFloat();
    const auto centre = area.getCentre();
    const auto radius = juce::jmin (area.getWidth(), area.getHeight()) * 0.5f - 3.0f;
    const auto angle = startAngle + position * (endAngle - startAngle);
    const auto active = slider.isEnabled() && ! slider.getProperties()["dimmed"];

    const auto arc = [&] (float from, float to, juce::Colour c)
    {
        juce::Path path;
        path.addCentredArc (centre.x, centre.y, radius, radius, 0.0f, from, to, true);
        g.setColour (c);
        g.strokePath (path, juce::PathStrokeType (3.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    };

    // A control that goes both ways fills from its middle.
    const auto low = slider.getMinimum(), high = slider.getMaximum();
    const auto origin = juce::approximatelyEqual (low, -high) ? 0.5f * (startAngle + endAngle) : startAngle;

    arc (startAngle, endAngle, colour::line);

    if (std::abs (angle - origin) > 0.01f)
        arc (juce::jmin (origin, angle), juce::jmax (origin, angle), active ? colour::accent : colour::dim.withAlpha (0.5f));

    const auto face = radius - 7.0f;
    g.setGradientFill ({ colour::raised.brighter (0.10f), centre.x, centre.y - face, colour::raised.darker (0.25f), centre.x, centre.y + face, false });
    const auto disc = juce::Rectangle<float> (2.0f * face, 2.0f * face).withCentre (centre);
    g.fillEllipse (disc);

    // A knob with a meter fills from the bottom.
    if (const auto level = (float) slider.getProperties()["level"]; level > 0.0f)
    {
        const juce::Graphics::ScopedSaveState state (g);
        juce::Path circle;
        circle.addEllipse (disc);
        g.reduceClipRegion (circle);
        juce::ColourGradient gradient (colour::good, 0.0f, disc.getBottom(), colour::bad, 0.0f, disc.getY(), false);
        gradient.addColour (0.70, colour::good);
        gradient.addColour (0.88, colour::accent);
        gradient.multiplyOpacity (0.75f);
        g.setGradientFill (gradient);
        g.fillRect (disc.withTop (disc.getBottom() - level * disc.getHeight()));
    }

    if (slider.getProperties()["clipped"])
    {
        g.setColour (colour::bad);
        g.drawEllipse (disc.expanded (1.0f), 2.5f);
    }

    g.setColour (active ? colour::text : colour::dim);
    g.drawLine ({ centre.getPointOnCircumference (face * 0.35f, angle), centre.getPointOnCircumference (face - 2.0f, angle) }, 2.4f);
}

juce::Label* Look::createSliderTextBox (juce::Slider& slider)
{
    auto* box = LookAndFeel_V4::createSliderTextBox (slider);
    box->setFont (label (15.0f));
    box->setColour (juce::Label::outlineColourId, juce::Colours::transparentBlack);
    box->setColour (juce::Label::textColourId, slider.isEnabled() ? colour::text : colour::dim);
    return box;
}

void Look::makeRound (juce::TextEditor& field)
{
    field.getProperties().set ("round", true);
    field.setColour (juce::TextEditor::backgroundColourId, juce::Colours::transparentBlack);    // the corners show what is behind
    field.setColour (juce::TextEditor::highlightColourId, colour::dim.withAlpha (0.45f));
    field.setColour (juce::CaretComponent::caretColourId, colour::text);
}

void Look::fillTextEditorBackground (juce::Graphics& g, int width, int height, juce::TextEditor& field)
{
    if (! field.getProperties()["round"])
        return LookAndFeel_V4::fillTextEditorBackground (g, width, height, field);

    g.setColour (colour::floor);
    g.fillRoundedRectangle (juce::Rectangle<int> (width, height).toFloat().reduced (0.5f), 6.0f);
}

void Look::drawTextEditorOutline (juce::Graphics& g, int width, int height, juce::TextEditor& field)
{
    if (! field.getProperties()["round"])
        return LookAndFeel_V4::drawTextEditorOutline (g, width, height, field);

    g.setColour (field.hasKeyboardFocus (true) ? colour::dim : colour::line);
    g.drawRoundedRectangle (juce::Rectangle<int> (width, height).toFloat().reduced (0.5f), 6.0f, 1.0f);
}

void Look::drawPopupMenuSectionHeader (juce::Graphics& g, const juce::Rectangle<int>& area, const juce::String& name)
{
    g.setFont (label (14.0f));
    g.setColour (findColour (juce::PopupMenu::headerTextColourId));
    g.drawText (name.toUpperCase(), area.withTrimmedLeft (12), juce::Justification::centredLeft);
}

void ChosenRowLook::drawPopupMenuItem (juce::Graphics& g, const juce::Rectangle<int>& area, bool isSeparator, bool isActive, bool isHighlighted, bool isTicked,
                                       bool hasSubMenu, const juce::String& text, const juce::String& shortcut, const juce::Drawable* icon, const juce::Colour* textColour)
{
    if (isTicked)
    {
        g.setColour (colour::dim.brighter (0.3f));
        g.fillRect (area.reduced (1, 0));
        textColour = &colour::floor;
        isHighlighted = false;                          // it stays grey under the mouse
    }

    Look::drawPopupMenuItem (g, area, isSeparator, isActive, isHighlighted, false, hasSubMenu, text, shortcut, icon, textColour);
}

void Look::drawButtonBackground (juce::Graphics& g, juce::Button& button, const juce::Colour&, bool highlighted, bool down)
{
    const auto area = button.getLocalBounds().toFloat().reduced (0.5f);

    if (button.isEnabled() && (highlighted || down))
    {
        g.setColour (colour::raised.brighter (down ? 0.15f : 0.0f));
        g.fillRoundedRectangle (area, 6.0f);
    }

    g.setColour (button.getToggleState() ? colour::accent : colour::line);
    g.drawRoundedRectangle (area, 6.0f, 1.0f);
}

int Look::widthFor (const juce::String& text, int height)
{
    constexpr auto padding = 10;
    return juce::GlyphArrangement::getStringWidthInt (buttonFont (height), text) + 1 + 2 * padding;
}

void Look::drawButtonText (juce::Graphics& g, juce::TextButton& button, bool, bool)
{
    g.setFont (getTextButtonFont (button, button.getHeight()));
    g.setColour (button.findColour (button.getToggleState() ? juce::TextButton::textColourOnId : juce::TextButton::textColourOffId).withMultipliedAlpha (button.isEnabled() ? 1.0f : 0.5f));
    g.drawFittedText (button.getButtonText(), button.getLocalBounds().reduced (4, 0), juce::Justification::centred, 1);
}

namespace
{
constexpr float tooltipPadX = 16.0f, tooltipPadY = 11.0f, tooltipWidth = 380.0f;       // the text gets this wide at most

juce::TextLayout layoutTooltip (const juce::String& tip)
{
    juce::AttributedString text;
    text.setJustification (juce::Justification::topLeft);
    text.setLineSpacing (3.0f);
    text.append (tip, Look::label (18.0f), colour::text);
    juce::TextLayout layout;
    layout.createLayoutWithBalancedLineLengths (text, tooltipWidth);
    return layout;
}
}

juce::Rectangle<int> Look::getTooltipBounds (const juce::String& tip, juce::Point<int> position, juce::Rectangle<int> parentArea)
{
    const auto text = layoutTooltip (tip);
    const auto width = (int) std::ceil (text.getWidth() + 2.0f * tooltipPadX), height = (int) std::ceil (text.getHeight() + 2.0f * tooltipPadY);

    // Beside the mouse, on the side with more room.
    return juce::Rectangle<int> (position.x > parentArea.getCentreX() ? position.x - width - 12 : position.x + 20,
                                 position.y > parentArea.getCentreY() ? position.y - height - 8 : position.y + 14, width, height)
               .constrainedWithin (parentArea.reduced (4));
}

void Look::drawTooltip (juce::Graphics& g, const juce::String& tip, int width, int height)
{
    const auto area = juce::Rectangle<int> (width, height).toFloat();
    g.setColour (colour::raised);
    g.fillRoundedRectangle (area, 6.0f);
    g.setColour (colour::dim.withAlpha (0.45f));
    g.drawRoundedRectangle (area.reduced (0.5f), 6.0f, 1.0f);
    layoutTooltip (tip).draw (g, area.reduced (tooltipPadX, tooltipPadY));
}
}
