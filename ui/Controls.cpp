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

/** The part of a component in which it draws something that lies here in its parent. */
juce::Rectangle<float> inside (const juce::Component& c, juce::Rectangle<float> placeInParent)
{
    return placeInParent - c.getPosition().toFloat();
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

size_t MipImage::levelFor (juce::Graphics& g, int sourceWidth, float width) const
{
    const auto physical = width * g.getInternalContext().getPhysicalPixelScaleFactor();
    size_t level = 0;

    while (level + 1 < levels.size() && (float) (sourceWidth >> (level + 1)) >= physical * 0.98f)
        ++level;

    return level;
}

void MipImage::draw (juce::Graphics& g, juce::Rectangle<int> source, juce::Rectangle<float> destination) const
{
    const auto level = levelFor (g, source.getWidth(), destination.getWidth());
    const auto shift = (int) level;
    g.setImageResamplingQuality (juce::Graphics::highResamplingQuality);
    g.drawImage (levels[level].getClippedImage ({ source.getX() >> shift, source.getY() >> shift, source.getWidth() >> shift, source.getHeight() >> shift }), destination);
}

void MipImage::draw (juce::Graphics& g, juce::Rectangle<int> source, juce::Rectangle<int> destination) const
{
    const auto level = levelFor (g, source.getWidth(), (float) destination.getWidth());
    const auto shift = (int) level;
    g.setImageResamplingQuality (juce::Graphics::highResamplingQuality);
    g.drawImage (levels[level],
                 destination.getX(), destination.getY(), destination.getWidth(), destination.getHeight(),
                 source.getX() >> shift, source.getY() >> shift, source.getWidth() >> shift, source.getHeight() >> shift);
}

SharedArtwork::SharedArtwork()
    : switchUp   (load (UiAssets::switch_up_png,   UiAssets::switch_up_pngSize)),
      switchDown (load (UiAssets::switch_down_png, UiAssets::switch_down_pngSize)),
      toggleUp   (load (UiAssets::toggle_up_png,   UiAssets::toggle_up_pngSize)),
      toggleMiddle (load (UiAssets::toggle_middle_png, UiAssets::toggle_middle_pngSize)),
      toggleDown (load (UiAssets::toggle_down_png, UiAssets::toggle_down_pngSize)),
      fader      (load (UiAssets::fader_png,       UiAssets::fader_pngSize)),
      faderDark  (load (UiAssets::fader_dark_png,  UiAssets::fader_dark_pngSize)),
      faderLit   (load (UiAssets::fader_lit_png,   UiAssets::fader_lit_pngSize)),
      faderIvory (load (UiAssets::fader_ivory_png, UiAssets::fader_ivory_pngSize)),
      faderBlock (load (UiAssets::fader_block_png, UiAssets::fader_block_pngSize)),
      ledOff     (load (UiAssets::led_off_png,     UiAssets::led_off_pngSize)),
      ledOn      (load (UiAssets::led_on_png,      UiAssets::led_on_pngSize))
{
}

const MipImage& SharedArtwork::knob (PedalLayout::KnobStyle style)
{
    const auto found = knobs.find (style);

    if (found != knobs.end())
        return found->second;

    const auto [data, size] = [style]() -> std::pair<const char*, int>
    {
        switch (style)
        {
            case PedalLayout::KnobStyle::gold:      return { UiAssets::knob_gold_png, UiAssets::knob_gold_pngSize };
            case PedalLayout::KnobStyle::silver:    return { UiAssets::knob_silver_png, UiAssets::knob_silver_pngSize };
            case PedalLayout::KnobStyle::skirt:     return { UiAssets::knob_skirt_png, UiAssets::knob_skirt_pngSize };
            case PedalLayout::KnobStyle::dial:      return { UiAssets::knob_dial_png, UiAssets::knob_dial_pngSize };
            case PedalLayout::KnobStyle::pointer:   return { UiAssets::knob_pointer_png, UiAssets::knob_pointer_pngSize };
            case PedalLayout::KnobStyle::chicken:   return { UiAssets::knob_chicken_png, UiAssets::knob_chicken_pngSize };
            case PedalLayout::KnobStyle::cream:     return { UiAssets::knob_cream_png, UiAssets::knob_cream_pngSize };
            case PedalLayout::KnobStyle::round:     return { UiAssets::knob_round_png, UiAssets::knob_round_pngSize };
            case PedalLayout::KnobStyle::metal:     return { UiAssets::knob_metal_png, UiAssets::knob_metal_pngSize };
            case PedalLayout::KnobStyle::midget:    return { UiAssets::knob_midget_png, UiAssets::knob_midget_pngSize };
            case PedalLayout::KnobStyle::knurled:   return { UiAssets::knob_knurled_png, UiAssets::knob_knurled_pngSize };
            case PedalLayout::KnobStyle::grip:      return { UiAssets::knob_grip_png, UiAssets::knob_grip_pngSize };
            case PedalLayout::KnobStyle::flange:    return { UiAssets::knob_flange_png, UiAssets::knob_flange_pngSize };
            case PedalLayout::KnobStyle::fluted:    return { UiAssets::knob_fluted_png, UiAssets::knob_fluted_pngSize };
            case PedalLayout::KnobStyle::ribbed:    return { UiAssets::knob_ribbed_png, UiAssets::knob_ribbed_pngSize };
            case PedalLayout::KnobStyle::peg:       return { UiAssets::knob_peg_png, UiAssets::knob_peg_pngSize };
            case PedalLayout::KnobStyle::hat:       return { UiAssets::knob_hat_png, UiAssets::knob_hat_pngSize };
            case PedalLayout::KnobStyle::beak:      return { UiAssets::knob_beak_png, UiAssets::knob_beak_pngSize };
            case PedalLayout::KnobStyle::tyre:      return { UiAssets::knob_tyre_png, UiAssets::knob_tyre_pngSize };
            case PedalLayout::KnobStyle::turned:    return { UiAssets::knob_turned_png, UiAssets::knob_turned_pngSize };
            case PedalLayout::KnobStyle::selector:  return { UiAssets::knob_selector_png, UiAssets::knob_selector_pngSize };
            case PedalLayout::KnobStyle::rimmed:    return { UiAssets::knob_rimmed_png, UiAssets::knob_rimmed_pngSize };
            case PedalLayout::KnobStyle::magenta:   return { UiAssets::knob_magenta_png, UiAssets::knob_magenta_pngSize };
            case PedalLayout::KnobStyle::teal:      return { UiAssets::knob_teal_png, UiAssets::knob_teal_pngSize };
            case PedalLayout::KnobStyle::pearl:     return { UiAssets::knob_pearl_png, UiAssets::knob_pearl_pngSize };
            case PedalLayout::KnobStyle::smallMagenta: return { UiAssets::knob_small_magenta_png, UiAssets::knob_small_magenta_pngSize };
            case PedalLayout::KnobStyle::smallTeal: return { UiAssets::knob_small_teal_png, UiAssets::knob_small_teal_pngSize };
            case PedalLayout::KnobStyle::smallPearl: return { UiAssets::knob_small_pearl_png, UiAssets::knob_small_pearl_pngSize };
            case PedalLayout::KnobStyle::saucer:    return { UiAssets::knob_saucer_png, UiAssets::knob_saucer_pngSize };
            case PedalLayout::KnobStyle::stud:      return { UiAssets::knob_stud_png, UiAssets::knob_stud_pngSize };
            case PedalLayout::KnobStyle::fin:       return { UiAssets::knob_fin_png, UiAssets::knob_fin_pngSize };
            case PedalLayout::KnobStyle::ridge:     return { UiAssets::knob_ridge_png, UiAssets::knob_ridge_pngSize };
            case PedalLayout::KnobStyle::brassFlange: return { UiAssets::knob_brass_flange_png, UiAssets::knob_brass_flange_pngSize };
            case PedalLayout::KnobStyle::brassRibbed: return { UiAssets::knob_brass_ribbed_png, UiAssets::knob_brass_ribbed_pngSize };
            case PedalLayout::KnobStyle::frost:      return { UiAssets::knob_frost_png, UiAssets::knob_frost_pngSize };
            case PedalLayout::KnobStyle::domed:      return { UiAssets::knob_domed_png, UiAssets::knob_domed_pngSize };
            case PedalLayout::KnobStyle::machined:   return { UiAssets::knob_machined_png, UiAssets::knob_machined_pngSize };
            case PedalLayout::KnobStyle::gilded:     return { UiAssets::knob_gilded_png, UiAssets::knob_gilded_pngSize };
            case PedalLayout::KnobStyle::lobed:      return { UiAssets::knob_lobed_png, UiAssets::knob_lobed_pngSize };
            case PedalLayout::KnobStyle::oxblood:    return { UiAssets::knob_oxblood_png, UiAssets::knob_oxblood_pngSize };
            case PedalLayout::KnobStyle::lilac:      return { UiAssets::knob_lilac_png, UiAssets::knob_lilac_pngSize };
            case PedalLayout::KnobStyle::snow:       return { UiAssets::knob_snow_png, UiAssets::knob_snow_pngSize };
            case PedalLayout::KnobStyle::smooth:     return { UiAssets::knob_smooth_png, UiAssets::knob_smooth_pngSize };
            case PedalLayout::KnobStyle::drum:       return { UiAssets::knob_drum_png, UiAssets::knob_drum_pngSize };
            case PedalLayout::KnobStyle::bar:        return { UiAssets::knob_bar_png, UiAssets::knob_bar_pngSize };
            case PedalLayout::KnobStyle::trimmer:    return { UiAssets::knob_trimmer_png, UiAssets::knob_trimmer_pngSize };
            case PedalLayout::KnobStyle::lemon:      return { UiAssets::knob_lemon_png, UiAssets::knob_lemon_pngSize };
            case PedalLayout::KnobStyle::chalk:      return { UiAssets::knob_chalk_png, UiAssets::knob_chalk_pngSize };
            case PedalLayout::KnobStyle::pebble:     return { UiAssets::knob_pebble_png, UiAssets::knob_pebble_pngSize };
            case PedalLayout::KnobStyle::canary:     return { UiAssets::knob_canary_png, UiAssets::knob_canary_pngSize };
            case PedalLayout::KnobStyle::onyx:       return { UiAssets::knob_onyx_png, UiAssets::knob_onyx_pngSize };
            case PedalLayout::KnobStyle::nib:        return { UiAssets::knob_nib_png, UiAssets::knob_nib_pngSize };
            case PedalLayout::KnobStyle::notched:    return { UiAssets::knob_notched_png, UiAssets::knob_notched_pngSize };
            case PedalLayout::KnobStyle::engraved:   return { UiAssets::knob_engraved_png, UiAssets::knob_engraved_pngSize };
            case PedalLayout::KnobStyle::cherry:     return { UiAssets::knob_cherry_png, UiAssets::knob_cherry_pngSize };
            case PedalLayout::KnobStyle::ivory:      return { UiAssets::knob_ivory_png, UiAssets::knob_ivory_pngSize };
            case PedalLayout::KnobStyle::wheel:      return { UiAssets::knob_wheel_png, UiAssets::knob_wheel_pngSize };
            case PedalLayout::KnobStyle::ferrule:    return { UiAssets::knob_ferrule_png, UiAssets::knob_ferrule_pngSize };
            case PedalLayout::KnobStyle::hoop:       return { UiAssets::knob_hoop_png, UiAssets::knob_hoop_pngSize };
            case PedalLayout::KnobStyle::pin:        return { UiAssets::knob_pin_png, UiAssets::knob_pin_pngSize };
            case PedalLayout::KnobStyle::pedal:     break;
        }

        return { UiAssets::knob_png, UiAssets::knob_pngSize };
    }();

    return knobs.emplace (style, load (data, size)).first->second;
}

//==============================================================================
Knob::Knob (const MipImage& artwork, std::pair<float, float> ends)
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
    const auto size  = frameSize() * 2;
    const auto along = (float) valueToProportionOfLength (getValue());
    const auto frame = juce::roundToInt (juce::jmap (along, turn.first, turn.second) * (float) (SharedArtwork::knobFrames - 1));

    art.draw (g, { (frame % SharedArtwork::knobColumns) * size.x, (frame / SharedArtwork::knobColumns) * size.y, size.x, size.y }, getLocalBounds());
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
    image.draw (g, { image.getWidth(), image.getHeight() }, getLocalBounds());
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
    image.draw (g, { image.getWidth(), image.getHeight() }, getLocalBounds());
}

bool Toggle::hitTest (int x, int y)
{
    return insideCircle (*this, x, y, 0.42f);
}

//==============================================================================
PaintedSwitch::PaintedSwitch (const MipImage& artwork, juce::Rectangle<int> from, juce::Rectangle<float> to, juce::Rectangle<float> clickable, PedalLayout::Painted::Kind what)
    : WithMenu (juce::String()), pictures (artwork), source (from), place (to), reach (clickable), kind (what)
{
    setBounds (place.getSmallestIntegerContainer());
    setClickingTogglesState (true);
    setTriggeredOnMouseDown (true);
    setMouseCursor (juce::MouseCursor::PointingHandCursor);
}

void PaintedSwitch::paintButton (juce::Graphics& g, bool, bool down)
{
    if (kind == PedalLayout::Painted::Kind::foot || kind == PedalLayout::Painted::Kind::next ? down : getToggleState())
        pictures.draw (g, source, inside (*this, place));
}

bool PaintedSwitch::hitTest (int x, int y)
{
    if (! reach.contains (juce::Point<int> (x, y).toFloat() + getPosition().toFloat()))
        return false;

    return kind != PedalLayout::Painted::Kind::jacks || (y < getHeight() / 2) == getToggleState();
}

//==============================================================================
Selector::Selector (const SharedArtwork& art)
    : juce::Slider (juce::Slider::LinearVertical, juce::Slider::NoTextBox), positions { &art.toggleUp, &art.toggleMiddle, &art.toggleDown },
      source (art.toggleUp.getWidth(), art.toggleUp.getHeight()), sideways (false)
{
    setMouseCursor (juce::MouseCursor::PointingHandCursor);
}

Selector::Selector (const MipImage& pictures, juce::Rectangle<int> from, juce::Rectangle<float> to, bool turns)
    : juce::Slider (juce::Slider::LinearVertical, juce::Slider::NoTextBox), positions { nullptr, &pictures, &pictures }, source (from), place (to), sideways (turns)
{
    setBounds (place.getSmallestIntegerContainer());
    setMouseCursor (juce::MouseCursor::PointingHandCursor);
}

juce::Point<int> Selector::frameSize() const
{
    return { source.getWidth() / 2, source.getHeight() / 2 };
}

void Selector::paint (juce::Graphics& g)
{
    const auto position = juce::jlimit (0, 2, juce::roundToInt (getValue()));
    const auto* image = positions[(size_t) position];

    if (place.isEmpty())
        image->draw (g, source, getLocalBounds());
    else if (image != nullptr)
        image->draw (g, source.translated ((position - 1) * (source.getWidth() + 8), 0), inside (*this, place));
}

bool Selector::hitTest (int x, int y)
{
    return ! place.isEmpty() || insideCircle (*this, x, y, 0.48f);
}

/** The lever goes where the mouse points: to the upper, middle or lower third of the switch, or a knob to the left, middle or right one. */
void Selector::mouseDown (const juce::MouseEvent& e)
{
    if (showMenuOf (*this, e))
        return;

    const auto at = sideways ? e.position.x / (float) getWidth() : e.position.y / (float) getHeight();
    // The lever of a pedal covers the middle half of its picture.
    const auto along = place.isEmpty() ? (at - 0.25f) / 0.5f : at;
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
const MipImage& Fader::cap (const SharedArtwork& art, PedalLayout::FaderStyle style, bool lit)
{
    switch (style)
    {
        case PedalLayout::FaderStyle::lit:      return lit ? art.faderLit : art.faderDark;
        case PedalLayout::FaderStyle::ivory:    return art.faderIvory;
        case PedalLayout::FaderStyle::block:    return art.faderBlock;
        case PedalLayout::FaderStyle::plain:    break;
    }

    return art.fader;
}

Fader::Fader (const SharedArtwork& art, PedalLayout::FaderStyle style, float way, bool sideways, float scale)
    : WithMenu (sideways ? juce::Slider::RotaryHorizontalDrag : juce::Slider::RotaryVerticalDrag, juce::Slider::NoTextBox),
      dark (cap (art, style, false)), light (cap (art, style, true)), travel (way), level (sideways)
{
    setMouseDragSensitivity (juce::roundToInt (travel * scale));    // the cap stays under the mouse
    setMouseCursor (level ? juce::MouseCursor::LeftRightResizeCursor : juce::MouseCursor::UpDownResizeCursor);
}

juce::Point<int> Fader::frameSize() const
{
    const auto size = halfSize (dark), way = juce::Point<int> (level, ! level) * juce::roundToInt (travel);
    return size + way;
}

juce::Rectangle<int> Fader::capBounds()
{
    const auto way = (float) std::abs (getHeight() - getWidth());

    if (level)
        return { juce::roundToInt (valueToProportionOfLength (getValue()) * way), 0, getHeight(), getHeight() };

    return { 0, juce::roundToInt ((1.0 - valueToProportionOfLength (getValue())) * way), getWidth(), getWidth() };
}

void Fader::setLit (bool wanted)
{
    if (std::exchange (lit, wanted) != wanted)
        repaint();
}

void Fader::paint (juce::Graphics& g)
{
    (lit ? light : dark).draw (g, { dark.getWidth(), dark.getHeight() }, capBounds());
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

TreadleArt::TreadleArt (const juce::Image& enclosure, const PedalLayout::Treadle& t)
    : pedal (juce::SoftwareImageType().convert (enclosure.convertedToFormat (juce::Image::ARGB)).createCopy()),
      positions (juce::Image::ARGB, t.colours.getWidth(), t.colours.getHeight(), false, juce::SoftwareImageType()),
      area ((t.area * 2.0f).toNearestInt()), count (t.colours.getWidth() / area.getWidth())
{
    jassert (count * area.getWidth() == t.colours.getWidth() && area.getHeight() == t.colours.getHeight() && t.opacity.getBounds() == t.colours.getBounds());

    // JUCE keeps colours multiplied by their opacity, which is what a picture on black is.
    const juce::Image::BitmapData colours (t.colours, juce::Image::BitmapData::readOnly), opacity (t.opacity, juce::Image::BitmapData::readOnly);
    juce::Image::BitmapData to (positions, juce::Image::BitmapData::writeOnly);

    for (int y = 0; y < to.height; ++y)
        for (int x = 0; x < to.width; ++x)
        {
            const auto colour = colours.getPixelColour (x, y);
            const auto a = opacity.getPixelColour (x, y).getRed();
            reinterpret_cast<juce::PixelARGB*> (to.getPixelPointer (x, y))->setARGB (a, juce::jmin (a, colour.getRed()), juce::jmin (a, colour.getGreen()), juce::jmin (a, colour.getBlue()));
        }
}

std::optional<MipImage> TreadleArt::at (double position)
{
    const auto wanted = juce::roundToInt (juce::jlimit (0.0, 1.0, position) * (count - 1));

    if (std::exchange (shown, wanted) == wanted)
        return {};

    {
        const juce::Image::BitmapData from (positions, wanted * area.getWidth(), 0, area.getWidth(), area.getHeight());
        juce::Image::BitmapData to (pedal, area.getX(), area.getY(), area.getWidth(), area.getHeight(), juce::Image::BitmapData::writeOnly);

        for (int y = 0; y < area.getHeight(); ++y)
            std::copy_n (from.getLinePointer (y), (size_t) (area.getWidth() * from.pixelStride), to.getLinePointer (y));
    }

    return MipImage (pedal);
}

//==============================================================================
Led::Led (const SharedArtwork& artwork) : off (&artwork.ledOff), on (artwork.ledOn), source (artwork.ledOff.getWidth(), artwork.ledOff.getHeight())
{
    setInterceptsMouseClicks (false, false);
}

Led::Led (const MipImage& pictures, juce::Rectangle<int> from, juce::Rectangle<float> to) : off (nullptr), on (pictures), source (from), place (to)
{
    setBounds (place.getSmallestIntegerContainer());
    setInterceptsMouseClicks (false, false);
}

juce::Point<int> Led::frameSize() const
{
    return { source.getWidth() / 2, source.getHeight() / 2 };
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
    const auto area = place.isEmpty() ? getLocalBounds().toFloat() : inside (*this, place);

    if (off != nullptr)
        off->draw (g, source, area);

    if (brightness > 0.0f)
    {
        g.setOpacity (brightness);
        on.draw (g, source, area);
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
