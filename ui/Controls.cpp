#include "Controls.h"
#include "UiAssets.h"

namespace barulheira
{
namespace
{
bool insideCircle (const juce::Component& c, int x, int y, float fraction)
{
    const auto centre = c.getLocalBounds().toFloat().getCentre();
    return centre.getDistanceFrom ({ (float) x, (float) y }) < fraction * (float) juce::jmin (c.getWidth(), c.getHeight());
}

/** The part of a component in which it draws something that lies here in its parent. */
juce::Rectangle<float> inside (const juce::Component& c, juce::Rectangle<float> placeInParent)
{
    return placeInParent - c.getPosition().toFloat();
}

juce::Point<int> halfSize (const Artwork& image, int columns = 1, int rows = 1)
{
    return { image.getWidth() / columns / 2, image.getHeight() / rows / 2 };
}

/** Draws from the corner of the pedal or amp, which lies on a whole pixel. That of a control may lie between two. */
void fromParent (juce::Graphics& g, const juce::Component& c)
{
    g.setOrigin (-c.getPosition());
}
}

//==============================================================================
void PaintedPlace::draw (juce::Graphics& g, const juce::Component& c, const Artwork& pictures, int number) const
{
    const juce::Graphics::ScopedSaveState state (g);
    fromParent (g, c);
    pictures.drawPart (g, box, left + number * (box.getWidth() + 8), scale);
}

SharedArtwork::SharedArtwork()
    : switchUp   (UiAssets::getNamedResource, "switch_up.png"),
      switchDown (UiAssets::getNamedResource, "switch_down.png"),
      toggleUp   (UiAssets::getNamedResource, "toggle_up.png"),
      toggleMiddle (UiAssets::getNamedResource, "toggle_middle.png"),
      toggleDown (UiAssets::getNamedResource, "toggle_down.png"),
      fader      (UiAssets::getNamedResource, "fader.png"),
      faderIvory (UiAssets::getNamedResource, "fader_ivory.png"),
      faderBlock (UiAssets::getNamedResource, "fader_block.png"),
      ledOff     (UiAssets::getNamedResource, "led_off.png"),
      ledOn      (UiAssets::getNamedResource, "led_on.png")
{
}

const Artwork& SharedArtwork::knob (PedalLayout::KnobStyle style)
{
    const auto found = knobs.find (style);

    if (found != knobs.end())
        return found->second;

    const auto* file = [style]
    {
        switch (style)
        {
            case PedalLayout::KnobStyle::gold:      return "knob_gold.png";
            case PedalLayout::KnobStyle::silver:    return "knob_silver.png";
            case PedalLayout::KnobStyle::skirt:     return "knob_skirt.png";
            case PedalLayout::KnobStyle::dial:      return "knob_dial.png";
            case PedalLayout::KnobStyle::pointer:   return "knob_pointer.png";
            case PedalLayout::KnobStyle::chicken:   return "knob_chicken.png";
            case PedalLayout::KnobStyle::cream:     return "knob_cream.png";
            case PedalLayout::KnobStyle::round:     return "knob_round.png";
            case PedalLayout::KnobStyle::metal:     return "knob_metal.png";
            case PedalLayout::KnobStyle::midget:    return "knob_midget.png";
            case PedalLayout::KnobStyle::knurled:   return "knob_knurled.png";
            case PedalLayout::KnobStyle::grip:      return "knob_grip.png";
            case PedalLayout::KnobStyle::flange:    return "knob_flange.png";
            case PedalLayout::KnobStyle::fluted:    return "knob_fluted.png";
            case PedalLayout::KnobStyle::ribbed:    return "knob_ribbed.png";
            case PedalLayout::KnobStyle::peg:       return "knob_peg.png";
            case PedalLayout::KnobStyle::hat:       return "knob_hat.png";
            case PedalLayout::KnobStyle::beak:      return "knob_beak.png";
            case PedalLayout::KnobStyle::tyre:      return "knob_tyre.png";
            case PedalLayout::KnobStyle::turned:    return "knob_turned.png";
            case PedalLayout::KnobStyle::selector:  return "knob_selector.png";
            case PedalLayout::KnobStyle::rimmed:    return "knob_rimmed.png";
            case PedalLayout::KnobStyle::magenta:   return "knob_magenta.png";
            case PedalLayout::KnobStyle::teal:      return "knob_teal.png";
            case PedalLayout::KnobStyle::pearl:     return "knob_pearl.png";
            case PedalLayout::KnobStyle::smallMagenta: return "knob_small_magenta.png";
            case PedalLayout::KnobStyle::smallTeal: return "knob_small_teal.png";
            case PedalLayout::KnobStyle::smallPearl: return "knob_small_pearl.png";
            case PedalLayout::KnobStyle::saucer:    return "knob_saucer.png";
            case PedalLayout::KnobStyle::stud:      return "knob_stud.png";
            case PedalLayout::KnobStyle::fin:       return "knob_fin.png";
            case PedalLayout::KnobStyle::ridge:     return "knob_ridge.png";
            case PedalLayout::KnobStyle::brassFlange: return "knob_brass_flange.png";
            case PedalLayout::KnobStyle::brassRibbed: return "knob_brass_ribbed.png";
            case PedalLayout::KnobStyle::frost:      return "knob_frost.png";
            case PedalLayout::KnobStyle::domed:      return "knob_domed.png";
            case PedalLayout::KnobStyle::machined:   return "knob_machined.png";
            case PedalLayout::KnobStyle::gilded:     return "knob_gilded.png";
            case PedalLayout::KnobStyle::lobed:      return "knob_lobed.png";
            case PedalLayout::KnobStyle::oxblood:    return "knob_oxblood.png";
            case PedalLayout::KnobStyle::lilac:      return "knob_lilac.png";
            case PedalLayout::KnobStyle::snow:       return "knob_snow.png";
            case PedalLayout::KnobStyle::smooth:     return "knob_smooth.png";
            case PedalLayout::KnobStyle::drum:       return "knob_drum.png";
            case PedalLayout::KnobStyle::barrel:     return "knob_barrel.png";
            case PedalLayout::KnobStyle::ruby:       return "knob_ruby.png";
            case PedalLayout::KnobStyle::jet:        return "knob_jet.png";
            case PedalLayout::KnobStyle::bar:        return "knob_bar.png";
            case PedalLayout::KnobStyle::trimmer:    return "knob_trimmer.png";
            case PedalLayout::KnobStyle::lemon:      return "knob_lemon.png";
            case PedalLayout::KnobStyle::chalk:      return "knob_chalk.png";
            case PedalLayout::KnobStyle::pebble:     return "knob_pebble.png";
            case PedalLayout::KnobStyle::canary:     return "knob_canary.png";
            case PedalLayout::KnobStyle::lagoon:     return "knob_lagoon.png";
            case PedalLayout::KnobStyle::azure:      return "knob_azure.png";
            case PedalLayout::KnobStyle::pewter:     return "knob_pewter.png";
            case PedalLayout::KnobStyle::amber:      return "knob_amber.png";
            case PedalLayout::KnobStyle::scarlet:    return "knob_scarlet.png";
            case PedalLayout::KnobStyle::onyx:       return "knob_onyx.png";
            case PedalLayout::KnobStyle::nib:        return "knob_nib.png";
            case PedalLayout::KnobStyle::notched:    return "knob_notched.png";
            case PedalLayout::KnobStyle::engraved:   return "knob_engraved.png";
            case PedalLayout::KnobStyle::ember:      return "knob_ember.png";
            case PedalLayout::KnobStyle::cherry:     return "knob_cherry.png";
            case PedalLayout::KnobStyle::ivory:      return "knob_ivory.png";
            case PedalLayout::KnobStyle::wheel:      return "knob_wheel.png";
            case PedalLayout::KnobStyle::ferrule:    return "knob_ferrule.png";
            case PedalLayout::KnobStyle::hoop:       return "knob_hoop.png";
            case PedalLayout::KnobStyle::crown:      return "knob_crown.png";
            case PedalLayout::KnobStyle::collar:     return "knob_collar.png";
            case PedalLayout::KnobStyle::pin:        return "knob_pin.png";
            case PedalLayout::KnobStyle::pedal:     break;
        }

        return "knob.png";
    }();

    return knobs.emplace (style, Artwork (UiAssets::getNamedResource, file)).first->second;
}

//==============================================================================
Knob::Knob (const Artwork& artwork, std::pair<float, float> ends)
    : WithMenu (juce::Slider::RotaryVerticalDrag, juce::Slider::NoTextBox), art (artwork), turn (ends)
{
    setMouseDragSensitivity (220);
    setVelocityModeParameters (0.4, 1, 0.09, false);
    setMouseCursor (juce::MouseCursor::UpDownResizeCursor);
}

juce::Point<int> Knob::frameSize() const
{
    return halfSize (art, SharedArtwork::knobColumns, (SharedArtwork::knobFrames + SharedArtwork::knobColumns - 1) / SharedArtwork::knobColumns);
}

void Knob::paint (juce::Graphics& g)
{
    constexpr auto columns = SharedArtwork::knobColumns, rows = (SharedArtwork::knobFrames + columns - 1) / columns;
    const auto along = (float) valueToProportionOfLength (getValue());
    const auto frame = juce::roundToInt (juce::jmap (along, turn.first, turn.second) * (float) (SharedArtwork::knobFrames - 1));

    fromParent (g, *this);
    art.drawFrame (g, getBounds().toFloat(), columns, rows, frame);
}

bool Knob::hitTest (int x, int y)
{
    return insideCircle (*this, x, y, 0.42f);
}

//==============================================================================
Footswitch::Footswitch (const SharedArtwork& artwork) : WithMenu (juce::String()), art (artwork)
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
    fromParent (g, *this);
    image.drawFrame (g, getBounds().toFloat());
}

bool Footswitch::hitTest (int x, int y)
{
    return insideCircle (*this, x, y, 0.46f);
}

//==============================================================================
Toggle::Toggle (const SharedArtwork& artwork) : WithMenu (juce::String()), art (artwork)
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
    fromParent (g, *this);
    image.drawFrame (g, getBounds().toFloat());
}

bool Toggle::hitTest (int x, int y)
{
    return insideCircle (*this, x, y, 0.42f);
}

//==============================================================================
PaintedSwitch::PaintedSwitch (const Artwork& artwork, const PaintedPlace& where, juce::Rectangle<float> clickable, PedalLayout::Painted::Kind what)
    : WithMenu (juce::String()), pictures (artwork), place (where), reach (clickable), kind (what)
{
    setBounds (place.bounds().getUnion (reach.getSmallestIntegerContainer()));
    setClickingTogglesState (true);
    setTriggeredOnMouseDown (true);
    setMouseCursor (juce::MouseCursor::PointingHandCursor);
}

void PaintedSwitch::paintButton (juce::Graphics& g, bool, bool down)
{
    if (kind == PedalLayout::Painted::Kind::foot || kind == PedalLayout::Painted::Kind::next ? down : getToggleState())
        place.draw (g, *this, pictures);
}

bool PaintedSwitch::hitTest (int x, int y)
{
    if (! reach.contains (juce::Point<int> (x, y).toFloat() + getPosition().toFloat()))
        return false;

    return kind != PedalLayout::Painted::Kind::jacks || (y < getHeight() / 2) == getToggleState();
}

//==============================================================================
Selector::Selector (const SharedArtwork& art)
    : juce::Slider (juce::Slider::LinearVertical, juce::Slider::NoTextBox), positions { &art.toggleUp, &art.toggleMiddle, &art.toggleDown }, sideways (false)
{
    setMouseCursor (juce::MouseCursor::PointingHandCursor);
}

Selector::Selector (const Artwork& pictures, const PaintedPlace& where, bool turns)
    : juce::Slider (juce::Slider::LinearVertical, juce::Slider::NoTextBox), positions { nullptr, &pictures, &pictures }, place (where), sideways (turns)
{
    setBounds (place->bounds());
    setMouseCursor (juce::MouseCursor::PointingHandCursor);
}

juce::Point<int> Selector::frameSize() const
{
    return halfSize (*positions.back());
}

void Selector::paint (juce::Graphics& g)
{
    const auto position = juce::jlimit (0, 2, juce::roundToInt (getValue()));
    const auto* image = positions[(size_t) position];

    if (place && image != nullptr)
        place->draw (g, *this, *image, position - 1);

    if (! place)
    {
        fromParent (g, *this);
        image->drawFrame (g, getBounds().toFloat());
    }
}

bool Selector::hitTest (int x, int y)
{
    return place || insideCircle (*this, x, y, 0.48f);
}

/** The lever goes where the mouse points: to the upper, middle or lower third of the switch, or a knob to the left, middle or right one. */
void Selector::mouseDown (const juce::MouseEvent& e)
{
    if (showMenuOf (*this, e))
        return;

    const auto at = sideways ? e.position.x / (float) getWidth() : e.position.y / (float) getHeight();
    // The lever of a pedal covers the middle half of its picture.
    const auto along = place ? at : (at - 0.25f) / 0.5f;
    const auto choice = juce::jlimit (0, 2, (int) std::floor (along * 3.0f));

    if (choice != juce::roundToInt (getValue()))
    {
        const ScopedDragNotification gesture (*this);
        setValue (choice, juce::sendNotificationSync);
    }
}

void Selector::mouseDrag (const juce::MouseEvent& e)
{
    if (! e.mods.isPopupMenu())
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
const Artwork& Fader::cap (const SharedArtwork& art, PedalLayout::FaderStyle style)
{
    switch (style)
    {
        case PedalLayout::FaderStyle::ivory:    return art.faderIvory;
        case PedalLayout::FaderStyle::block:    return art.faderBlock;
        case PedalLayout::FaderStyle::plain:    break;
    }

    return art.fader;
}

Fader::Fader (const SharedArtwork& art, PedalLayout::FaderStyle style, float way, bool sideways, float scale)
    : WithMenu (sideways ? juce::Slider::RotaryHorizontalDrag : juce::Slider::RotaryVerticalDrag, juce::Slider::NoTextBox),
      picture (cap (art, style)), travel (way), level (sideways)
{
    setMouseDragSensitivity (juce::roundToInt (travel * scale));    // the cap stays under the mouse
    setMouseCursor (level ? juce::MouseCursor::LeftRightResizeCursor : juce::MouseCursor::UpDownResizeCursor);
}

juce::Point<int> Fader::frameSize() const
{
    const auto size = halfSize (picture), way = juce::Point<int> (level, ! level) * juce::roundToInt (travel);
    return size + way;
}

juce::Rectangle<int> Fader::capBounds()
{
    const auto way = (float) std::abs (getHeight() - getWidth());

    if (level)
        return { juce::roundToInt (valueToProportionOfLength (getValue()) * way), 0, getHeight(), getHeight() };

    return { 0, juce::roundToInt ((1.0 - valueToProportionOfLength (getValue())) * way), getWidth(), getWidth() };
}

void Fader::paint (juce::Graphics& g)
{
    fromParent (g, *this);
    picture.drawFrame (g, (capBounds() + getPosition()).toFloat());
}

bool Fader::hitTest (int x, int y)
{
    const auto size = juce::jmin (getWidth(), getHeight()), across = level ? y : x, along = level ? x : y;
    return std::abs (across - size / 2) < size / 4 && along > size / 6 && along < juce::jmax (getWidth(), getHeight()) - size / 6;
}

//==============================================================================
Treadle::Treadle (int height) : WithMenu (juce::Slider::RotaryVerticalDrag, juce::Slider::NoTextBox)
{
    setMouseDragSensitivity (height / 2);
    setMouseCursor (juce::MouseCursor::UpDownResizeCursor);
}

ToeSwitch::ToeSwitch() : WithMenu (juce::String())
{
    setClickingTogglesState (true);
    setMouseCursor (juce::MouseCursor::PointingHandCursor);
}

TreadleArt::TreadleArt (const Artwork& pedalOnly, const PedalLayout::Treadle& t)
    : enclosure (pedalOnly), colours (t.colours), opacity (t.opacity), area ((t.area * 2.0f).toNearestInt()), count (opacity.getWidth() / area.getWidth())
{
    jassert (count * area.getWidth() == opacity.getWidth() && area.getHeight() == opacity.getHeight() && colours.getSets().size() == enclosure.getSets().size());
}

bool TreadleArt::setPosition (double position)
{
    const auto now = juce::roundToInt (juce::jlimit (0.0, 1.0, position) * (count - 1));
    return std::exchange (wanted, now) != now || shown < 0;
}

const juce::Image& TreadleArt::getPicture (size_t set)
{
    const auto place = Artwork::onGrid (area, enclosure.getSets()[set].factor);

    if (std::exchange (loaded, set) != set)
    {
        const auto& sheet = colours.load (set);
        const auto& mask = opacity.load (set);
        pedal = juce::SoftwareImageType().convert (enclosure.load (set).convertedToFormat (juce::Image::ARGB)).createCopy();
        positions = juce::Image (juce::Image::ARGB, sheet.getWidth(), sheet.getHeight(), false, juce::SoftwareImageType());
        shown = -1;
        jassert (sheet.getBounds() == mask.getBounds() && sheet.getWidth() == count * place.getWidth() && sheet.getHeight() == place.getHeight());

        // JUCE keeps colours multiplied by their opacity, which is what a picture on black is.
        const juce::Image::BitmapData from (sheet, juce::Image::BitmapData::readOnly), clear (mask, juce::Image::BitmapData::readOnly);
        juce::Image::BitmapData to (positions, juce::Image::BitmapData::writeOnly);

        for (int y = 0; y < to.height; ++y)
            for (int x = 0; x < to.width; ++x)
            {
                const auto colour = from.getPixelColour (x, y);
                const auto a = clear.getPixelColour (x, y).getRed();
                reinterpret_cast<juce::PixelARGB*> (to.getPixelPointer (x, y))->setARGB (a, juce::jmin (a, colour.getRed()), juce::jmin (a, colour.getGreen()), juce::jmin (a, colour.getBlue()));
            }
    }

    if (std::exchange (shown, wanted) != wanted)
    {
        const juce::Image::BitmapData from (positions, wanted * place.getWidth(), 0, place.getWidth(), place.getHeight());
        juce::Image::BitmapData to (pedal, place.getX(), place.getY(), place.getWidth(), place.getHeight(), juce::Image::BitmapData::writeOnly);

        for (int y = 0; y < place.getHeight(); ++y)
            std::copy_n (from.getLinePointer (y), (size_t) (place.getWidth() * from.pixelStride), to.getLinePointer (y));
    }

    return pedal;
}

//==============================================================================
Led::Led (const SharedArtwork& artwork) : off (&artwork.ledOff), on (artwork.ledOn)
{
    setInterceptsMouseClicks (false, false);
}

Led::Led (const Artwork& pictures, const PaintedPlace& where) : off (nullptr), on (pictures), place (where)
{
    setBounds (place->bounds());
    setInterceptsMouseClicks (false, false);
}

juce::Point<int> Led::frameSize() const
{
    return halfSize (on);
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
    if (place)
    {
        g.setOpacity (brightness);
        if (brightness > 0.0f)
            place->draw (g, *this, on);
        return;
    }

    fromParent (g, *this);
    off->drawFrame (g, getBounds().toFloat());

    if (brightness > 0.0f)
    {
        g.setOpacity (brightness);
        on.drawFrame (g, getBounds().toFloat());
    }
}

//==============================================================================
Needle::Needle (const PedalLayout::Needle& needle, float scale)
    : axis (needle.axis * scale), window (needle.window * scale), length (needle.length * scale), swing (needle.swing), thickness (1.5f * scale)
{
    setBounds (window.getSmallestIntegerContainer());
    setInterceptsMouseClicks (false, false);
}

void Needle::setPosition (float newPosition)
{
    if (std::abs (newPosition - position) > 0.001f)
    {
        position = newPosition;
        repaint();
    }
}

void Needle::paint (juce::Graphics& g)
{
    g.reduceClipRegion (inside (*this, window).toNearestInt());
    const auto from = axis - getPosition().toFloat();
    const auto draw = [&] (juce::Colour colour, float shift)
    {
        g.setColour (colour);
        g.drawLine ({ from + juce::Point<float> (shift, shift), from.getPointOnCircumference (length, swing * (2.0f * juce::jlimit (0.0f, 1.05f, position) - 1.0f)) + juce::Point<float> (shift, shift) }, thickness);
    };
    draw (juce::Colours::black.withAlpha (0.5f), 1.6f * thickness);
    draw (juce::Colour (0xfff2efe6), 0.0f);
}

//==============================================================================
Readout::Readout (const PedalLayout::Readout& readout, float scale) : window (readout.window * scale), digits (readout.digits), decimals (readout.decimals), colour (readout.colour)
{
    setBounds (window.getSmallestIntegerContainer());
    setInterceptsMouseClicks (false, false);
}

void Readout::show (std::optional<int> newNumber)
{
    if (std::exchange (number, newNumber) != newNumber)
        repaint();
}

void Readout::paint (juce::Graphics& g)
{
    // The segments from the top clockwise, the one in the middle last.
    constexpr std::array<int, 10> lit { 0b0111111, 0b0000110, 0b1011011, 0b1001111, 0b1100110, 0b1101101, 0b1111101, 0b0000111, 0b1111111, 0b1101111 };
    const auto area = inside (*this, window);
    const auto tall = 0.62f * area.getHeight(), wide = 0.50f * tall, thick = 0.135f * tall, pitch = area.getWidth() / ((float) digits + 0.35f);

    for (auto digit = 0, rest = number.value_or (0); digit < digits; ++digit, rest /= 10)
    {
        const juce::Point<float> middle (area.getRight() - pitch * ((float) digit + 0.675f), area.getCentreY());
        const auto shown = number ? lit[(size_t) (rest % 10)] : 0;

        for (int segment = 0; segment < 7; ++segment)
        {
            const auto upright = segment != 0 && segment != 3 && segment != 6;
            const auto length = upright ? 0.5f * tall : wide;
            const juce::Point<float> at (upright ? (segment < 3 ? 0.5f : -0.5f) * wide : 0.0f,
                                         upright ? (segment == 1 || segment == 5 ? -0.25f : 0.25f) * tall : segment == 0 ? -0.5f * tall : segment == 3 ? 0.5f * tall : 0.0f);
            const auto half = 0.5f * length - 0.035f * tall, tip = 0.5f * thick;

            juce::Path bar;
            bar.startNewSubPath (-half, 0.0f);
            for (const auto& [x, y] : { std::pair (tip - half, -tip), { half - tip, -tip }, { half, 0.0f }, { half - tip, tip }, { tip - half, tip } })
                bar.lineTo (x, y);
            bar.closeSubPath();
            bar.applyTransform (juce::AffineTransform::rotation (upright ? juce::MathConstants<float>::halfPi : 0.0f).translated (at).sheared (-0.13f, 0.0f).translated (middle));

            const auto on = ((shown >> segment) & 1) != 0;
            if (on)
            {
                g.setColour (colour.withAlpha (0.16f));
                g.strokePath (bar, juce::PathStrokeType (1.1f * thick, juce::PathStrokeType::curved));
            }
            g.setColour (on ? colour : colour.withAlpha (0.055f));
            g.fillPath (bar);
        }

        if (decimals > 0 && digit == decimals)
        {
            g.setColour (number ? colour : colour.withAlpha (0.055f));
            g.fillEllipse (juce::Rectangle<float> (1.25f * thick, 1.25f * thick).withCentre (middle + juce::Point<float> (0.5f * pitch - 0.35f * thick, 0.5f * tall)));
        }
    }
}
}
