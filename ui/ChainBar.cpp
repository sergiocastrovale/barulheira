#include "ChainBar.h"
#include "MidiView.h"
#include "Icons.h"
#include "Look.h"

namespace barulheira
{
namespace
{
constexpr float iconHeight = 54.0f;
constexpr float ampIconWidth = 50.0f, ampIconHeight = 42.0f;    // lower than a pedal, because the names of amps need two lines
constexpr float margin = 24.0f, labels = 38.0f;         // labels: IN and OUT
constexpr float firstCable = margin + labels;           // where it starts, and how far from the right side it ends
constexpr float buttonSize = 24.0f;                     // the power button and the x
constexpr float endSpace = 22.0f;                       // from the end of the cable to the first icon, at least
constexpr float normalGap = 16.0f, nameGap = 7.0f;      // between icons, and between their names
constexpr float smallestScale = 0.7f;
constexpr float cellPadding = 7.0f;                     // beside the name of an amp

juce::Font nameFont (float scale)                       { return Look::label (juce::jmax (12.0f, 14.0f * scale)); }

/** The name of an amp in two lines that are as short as possible. */
juce::StringArray linesOf (const juce::String& name, const juce::Font& font)
{
    const auto widthOf = [&font] (const juce::String& text) { return juce::GlyphArrangement::getStringWidth (font, text); };
    juce::StringArray best { name };
    auto width = widthOf (name);

    for (int i = name.indexOfChar (' '); i >= 0; i = name.indexOfChar (i + 1, ' '))
        if (const auto wide = juce::jmax (widthOf (name.substring (0, i)), widthOf (name.substring (i + 1))); wide < width)
        {
            best = { name.substring (0, i), name.substring (i + 1) };
            width = wide;
        }

    return best;
}

/** Which slot an ID stands for, or -1. */
int slotOf (const juce::String& id)
{
    for (int slot = 0; slot < AmpRig::slots; ++slot)
        if (id == AmpRig::slotID (slot))
            return slot;

    return -1;
}

/** Takes a pedal or an amp out. */
void remove (Plugin& plugin, const juce::String& id)
{
    if (const auto slot = slotOf (id); slot >= 0)
        return plugin.setAmp (slot, {});

    auto order = plugin.getBoard().getOrder();
    order.removeString (id);
    plugin.setBoard (order);
}
}

juce::PopupMenu createPedalMenu (Plugin& plugin, const juce::String& id, bool inTheRow)
{
    auto order = plugin.getBoard().getOrder();
    const auto at = order.indexOf (slotOf (id) >= 0 ? juce::String (AmpRig::id) : id);
    auto* power = plugin.params.getParameter (id + "_on");

    if (at < 0 || power == nullptr)
        return {};

    const auto move = [&plugin, order, at] (int direction)
    {
        auto changed = order;
        changed.move (at, at + direction);
        plugin.setBoard (changed);
    };

    juce::PopupMenu menu;
    menu.addItem (power->getValue() > 0.5f ? "Switch off" : "Switch on", [power]
    {
        turn (*power, power->getValue() > 0.5f ? 0.0f : 1.0f);
    });
    addMidiItems (menu, plugin, MidiControl::parameterTarget (id + "_on"));

    const auto addChoices = [&plugin, &menu] (const PedalLayout& layout, const juce::String& prefix)
    {
        for (const auto& choice : layout.choices)
        {
            auto& parameter = *dynamic_cast<juce::AudioParameterChoice*> (plugin.params.getParameter (prefix + "_" + choice.control));
            juce::PopupMenu names;

            for (int i = 0; i < parameter.choices.size(); ++i)
                names.addItem (parameter.choices[i], true, i == parameter.getIndex(), [&parameter, i] { turn (parameter, parameter.convertTo0to1 ((float) i)); });

            menu.addSubMenu (choice.title, names);
        }
    };

    if (auto* pedal = plugin.getBoard().find (id))
        addChoices (pedal->createLayout(), id);
    else if (const auto slot = slotOf (id); slot >= 0)
        if (const auto* amp = findAmpType (plugin.getAmps().get()[(size_t) slot].amp))
            addChoices (amp->createLayout(), id + "_" + amp->id);

    if (inTheRow)
    {
        menu.addItem ("Move left",  at > 0,                false, [move] { move (-1); });
        menu.addItem ("Move right", at < order.size() - 1, false, [move] { move (1); });
    }

    menu.addSeparator();
    menu.addItem (slotOf (id) >= 0 ? "Remove amp" : "Remove from board", [&plugin, id] { remove (plugin, id); });
    return menu;
}

void showPedalMenu (Plugin& plugin, const juce::String& id, juce::Component& target, bool inTheRow)
{
    auto menu = createPedalMenu (plugin, id, inTheRow);
    menu.setLookAndFeel (&target.getLookAndFeel());
    menu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (target).withMousePosition().withDeletionCheck (target));
}

//==============================================================================
ChainBar::ChainBar (Plugin& p) : plugin (p)
{
    setTitle ("Signal chain");
}

void ChainBar::update()
{
    icons.clear();
    hovered = pressed = {};
    moving.clear();

    const auto isOn = [this] (const juce::String& id) { return *plugin.params.getRawParameterValue (id + "_on") > 0.5f; };

    for (const auto& id : plugin.getBoard().getOrder())
    {
        for (const auto& type : pedalTypes())
            if (type.id == id)
                icons.push_back ({ id, type.name, id, type.colour, plugin.getBoard().find (id)->createLayout(), isOn (id) });

        if (id != AmpRig::id)
            continue;

        for (int slot = 0; slot < AmpRig::slots; ++slot)
        {
            if (const auto* type = findAmpType (plugin.getAmps().get()[(size_t) slot].amp))
            {
                PedalLayout shape;
                shape.box = { 0.0f, 0.0f, ampIconWidth, ampIconHeight };        // a head on its cabinet
                icons.push_back ({ AmpRig::slotID (slot), type->name, id, type->colour, shape, isOn (AmpRig::slotID (slot)) });
            }
        }
    }

    fit();

    for (size_t i = 0; i < icons.size(); ++i)
        if (icons[i].id == added)
            reveal ((int) i);

    added.clear();
    repaint();
}

void ChainBar::refresh()
{
    for (auto& icon : icons)
    {
        const auto on = *plugin.params.getRawParameterValue (icon.id + "_on") > 0.5f;

        if (std::exchange (icon.on, on) != on)
            repaint();
    }

    std::array<int, AmpRig::slots> pans;
    for (int slot = 0; slot < AmpRig::slots; ++slot)
        pans[(size_t) slot] = plugin.getAmps().getPan (slot);

    if (std::exchange (shownPans, pans) != pans)
        repaint();
}

//==============================================================================
float ChainBar::room() const
{
    return (float) getWidth() - 2.0f * (firstCable + endSpace);
}

float ChainBar::overflow() const
{
    return juce::jmax (0.0f, length() - room());
}

float ChainBar::origin() const
{
    return overflow() > 0.0f ? firstCable + endSpace - scroll : 0.5f * ((float) getWidth() - length());
}

void ChainBar::fit()
{
    for (scale = 1.0f;; scale = juce::jmax (smallestScale, scale - 0.05f))
    {
        const auto font = nameFont (scale);
        const auto widthOf = [&font] (const juce::String& text) { return juce::GlyphArrangement::getStringWidth (font, text); };
        for (auto& icon : icons)
        {
            if (icon.isAmp())
            {
                icon.nameWidth = 0.0f;
                for (const auto& line : linesOf (icon.name, font))
                    icon.nameWidth = juce::jmax (icon.nameWidth, widthOf (line));

                icon.width = juce::jmax (ampIconWidth * scale, icon.nameWidth) + 2.0f * cellPadding;
                continue;
            }

            const auto box = icon.layout.body();
            icon.nameWidth = widthOf (icon.name);
            icon.width = scale * iconHeight * box.getWidth() / box.getHeight();
        }

        gap = normalGap * scale;
        place();

        if (length() <= room() || scale <= smallestScale)
            break;
    }

    scrollTo (scroll);
}

float ChainBar::gapBetween (const Icon& a, const Icon& b) const
{
    if (a.place == b.place)
        return 0.0f;

    // How far a name reaches out on each side of its icon
    const auto beyond = [] (const Icon& icon) { return juce::jmax (0.0f, 0.5f * (icon.nameWidth - icon.width)); };
    return juce::jmax (gap, beyond (a) + beyond (b) + nameGap);
}

void ChainBar::place()
{
    boxes.clear();
    auto x = 0.0f;

    for (size_t i = 0; i < icons.size(); ++i)
    {
        x += i > 0 ? gapBetween (icons[i - 1], icons[i]) : 0.0f;
        boxes.push_back ({ x, x + icons[i].width });
        x += icons[i].width;
    }

}

void ChainBar::resized()
{
    fit();
    repaint();
}

void ChainBar::scrollTo (float wanted)
{
    if (const auto now = juce::jlimit (0.0f, overflow(), wanted); ! juce::exactlyEqual (std::exchange (scroll, now), now))
        repaint();
}

void ChainBar::reveal (int index)
{
    const auto box = boxOf (index);
    const auto first = firstCable + endSpace, last = (float) getWidth() - first;
    scrollTo (box.getStart() < first ? scroll + box.getStart() - first : box.getEnd() > last ? scroll + box.getEnd() - last : scroll);
}

/** Over IN or OUT, which nobody needs while the row goes on there. */
juce::Rectangle<float> ChainBar::arrowBounds (int direction) const
{
    if (direction < 0 ? scroll < 1.0f : scroll > overflow() - 1.0f)
        return {};

    const auto x = 0.5f * firstCable + 4.0f;
    return juce::Rectangle<float> (28.0f, 40.0f).withCentre ({ direction < 0 ? x : (float) getWidth() - x, middle() });
}

juce::Rectangle<float> ChainBar::iconBounds (int index) const
{
    // As narrow or wide as the pedal.
    const auto& icon = icons[(size_t) index];
    const auto shape = icon.layout.body();
    const auto height = icon.isAmp() ? ampIconHeight : iconHeight;
    const auto size = juce::Rectangle<float> (height * shape.getWidth() / shape.getHeight(), height) * scale;
    const auto box = boxOf (index);
    return size.withCentre ({ 0.5f * (box.getStart() + box.getEnd()), middle() - 0.5f * (iconHeight - height) });
}

juce::Rectangle<float> ChainBar::nameBounds (int index) const
{
    const auto icon = iconBounds (index);
    return juce::Rectangle<float> (icons[(size_t) index].nameWidth + 4.0f, 0.0f).withCentre ({ icon.getCentreX(), 0.0f }).withTop (icon.getBottom() + 2.0f).withBottom ((float) getHeight() - 10.0f);
}

juce::Rectangle<float> ChainBar::removeBounds (int index) const
{
    // At the corner, but on a narrow icon far enough from the power button.
    const auto icon = iconBounds (index);
    return juce::Rectangle<float> (buttonSize, buttonSize)
               .withCentre ({ juce::jmax (icon.getRight() + 1.0f, icon.getCentreX() + 0.5f * buttonSize + 2.0f), icon.getY() + 1.0f });
}

juce::Rectangle<float> ChainBar::powerBounds (int index) const
{
    const auto icon = iconBounds (index), cross = removeBounds (index);
    return cross.withCentre ({ 2.0f * icon.getCentreX() - cross.getCentreX(), cross.getCentreY() });
}

juce::Rectangle<float> ChainBar::frameBounds() const
{
    juce::Range<float> all;
    auto top = 0.0f;

    for (int i = 0; i < (int) icons.size(); ++i)
    {
        if (! icons[(size_t) i].isAmp())
            continue;

        all = all.isEmpty() ? boxOf (i) : all.getUnionWith (boxOf (i));
        top = iconBounds (i).getY() - 6.0f;
    }

    // The names are inside.
    return all.isEmpty() ? juce::Rectangle<float>() : juce::Rectangle<float>::leftTopRightBottom (all.getStart(), top, all.getEnd(), (float) getHeight() - 8.0f);
}

ChainBar::Hit ChainBar::hitAt (juce::Point<float> position) const
{
    if (overflow() > 0.0f && (position.x < firstCable || position.x > (float) getWidth() - firstCable))
        return {};

    // The buttons of the icon under the mouse come first. They reach into the space of its neighbours.
    if (const auto count = (int) icons.size(); hovered.index >= 0 && hovered.index < count)
    {
        if (removeBounds (hovered.index).contains (position))
            return { hovered.index, Spot::remove };

        if (powerBounds (hovered.index).contains (position))
            return { hovered.index, Spot::power };
    }

    for (int i = 0; i < (int) icons.size(); ++i)
        if (iconBounds (i).expanded (6.0f).contains (position))
            return { i, Spot::icon };

    if (frameBounds().contains (position))
        for (size_t i = 0; i < icons.size(); ++i)
            if (icons[i].isAmp())
                return { (int) i, Spot::frame };

    return {};
}

//==============================================================================
void ChainBar::paintIcon (juce::Graphics& g, const Icon& icon, juce::Rectangle<float> area, bool isHovered) const
{
    const auto paintName = [&]
    {
        g.setColour (icon.on ? colour::text : colour::dim);
        const auto font = nameFont (scale);
        g.setFont (font);
        const auto lines = icon.isAmp() ? linesOf (icon.name, font) : juce::StringArray (icon.name);
        const auto below = juce::Rectangle<float> (icon.nameWidth + 4.0f, 0.0f).withCentre ({ area.getCentreX(), 0.0f }).withTop (area.getBottom() + 2.0f).withBottom ((float) getHeight() - 10.0f);
        auto text = below.withSizeKeepingCentre (below.getWidth(), 15.0f * (float) lines.size());
        for (const auto& line : lines)
            g.drawText (line, text.removeFromTop (15.0f), juce::Justification::centred, false);
    };

    const auto paintColour = icon.on ? icon.colour : icon.colour.withMultipliedSaturation (0.35f).darker (0.55f);

    if (icon.isAmp())
    {
        paintAmp (g, icon, area, isHovered ? colour::text : paintColour);
        return paintName();
    }

    g.setGradientFill ({ paintColour.brighter (0.25f), area.getX(), area.getY(), paintColour.darker (0.25f), area.getRight(), area.getBottom(), false });
    g.fillRoundedRectangle (area, 5.0f);
    g.setColour (isHovered ? colour::text : paintColour.brighter (0.7f).withAlpha (0.6f));
    g.drawRoundedRectangle (area.reduced (0.5f), 5.0f, isHovered ? 1.4f : 1.0f);

    // The pedal's own controls, reduced to dots.
    const auto at = [&area, box = icon.layout.body()] (juce::Point<float> p)
    {
        return juce::Point<float> (area.getX() + (p.x - box.getX()) / box.getWidth() * area.getWidth(),
                                   area.getY() + (p.y - box.getY()) / box.getHeight() * area.getHeight());
    };
    const auto dot = [&g] (juce::Point<float> centre, float size) { g.fillEllipse (juce::Rectangle<float> (size, size).withCentre (centre)); };

    g.setColour (juce::Colours::black.withAlpha (0.75f));
    for (const auto& knob : icon.layout.knobs)
        dot (at (knob.centre), 7.5f * scale);

    for (const auto& fader : icon.layout.faders)
    {
        const auto way = at (fader.centre.translated (0.0f, 0.5f * fader.travel)).y - at (fader.centre).y;
        g.fillRect (juce::Rectangle<float> (1.4f, 2.0f * way).withCentre (at (fader.centre)));
        g.fillRect (juce::Rectangle<float> (3.2f, 3.0f).withCentre (at (fader.centre)));
    }

    g.setColour (juce::Colours::lightgrey.withAlpha (icon.on ? 0.95f : 0.5f));
    for (const auto& footswitch : icon.layout.footswitches)
        dot (at (footswitch.centre), 7.0f * scale);

    paintName();

    const auto led = juce::Rectangle<float> (5.0f, 5.0f).withCentre ({ area.getCentreX(), area.getBottom() - 10.0f });
    g.setColour (icon.on ? colour::accent : juce::Colours::black.withAlpha (0.6f));
    g.fillEllipse (led);
}

/** A head on its cabinet. One of several tells where it plays, such as "30L", "C" or "100R". */
void ChainBar::paintAmp (juce::Graphics& g, const Icon& icon, juce::Rectangle<float> area, juce::Colour edge) const
{
    const auto head = area.removeFromTop (0.36f * area.getHeight()), panel = head.withTrimmedTop (0.55f * head.getHeight()).reduced (2.0f, 2.0f);
    const auto cab = area.withTrimmedTop (2.0f);

    g.setColour (colour::floor.brighter (0.06f));
    g.fillRoundedRectangle (head, 3.0f);
    g.fillRoundedRectangle (cab, 3.0f);
    g.setColour (icon.on ? icon.colour : icon.colour.withMultipliedSaturation (0.35f).darker (0.55f));
    g.fillRect (panel);
    g.setColour (edge.withAlpha (0.8f));
    g.drawRoundedRectangle (head.reduced (0.5f), 3.0f, 1.0f);
    g.drawRoundedRectangle (cab.reduced (0.5f), 3.0f, 1.0f);

    g.setColour (icon.on ? colour::accent : colour::line);
    g.fillEllipse (juce::Rectangle<float> (4.0f, 4.0f).withCentre ({ head.getCentreX(), head.getY() + 0.3f * head.getHeight() }));

    if (AmpRig::count (plugin.getAmps().get()) < 2)
        return;

    g.setColour (icon.on ? colour::text : colour::dim);
    g.setFont (Look::label (16.0f * scale));
    const auto pan = plugin.getAmps().getPan (slotOf (icon.id));
    g.drawText (pan == 0 ? juce::String ("C") : juce::String (std::abs (pan)) + (pan < 0 ? "L" : "R"), cab, juce::Justification::centred);
}

void ChainBar::paint (juce::Graphics& g)
{
    g.fillAll (colour::strip);
    g.setColour (colour::line);
    g.fillRect (0, 0, getWidth(), 1);

    const auto count = (int) icons.size();
    const auto y = middle();

    const auto start = firstCable, end = (float) getWidth() - firstCable;
    g.setColour (colour::dim.darker (0.45f));        // of the arrows
    g.setFont (Look::label (15.0f));

    for (const auto direction : { -1, 1 })
    {
        const auto arrow = arrowBounds (direction).withSizeKeepingCentre (9.0f, 16.0f);

        if (arrowBounds (direction).isEmpty())
        {
            const auto label = juce::Rectangle<float> (40.0f, 20.0f).withCentre ({ direction < 0 ? start - 28.0f : end + 28.0f, y });
            const juce::Graphics::ScopedSaveState state (g);
            g.setColour (colour::dim.darker (1.1f));
            g.drawText (direction < 0 ? "IN" : "OUT", label, direction < 0 ? juce::Justification::centredRight : juce::Justification::centredLeft);
            continue;
        }

        juce::Path tip;
        tip.startNewSubPath (direction < 0 ? arrow.getTopRight() : arrow.getTopLeft());
        tip.lineTo (direction < 0 ? arrow.getX() : arrow.getRight(), arrow.getCentreY());
        tip.lineTo (direction < 0 ? arrow.getBottomRight() : arrow.getBottomLeft());
        g.strokePath (tip, juce::PathStrokeType (2.4f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    }

    if (overflow() > 0.0f)
        g.reduceClipRegion (juce::Rectangle<float> (start, 0.0f, end - start, (float) getHeight()).toNearestInt());

    paintCables (g);

    // What is held is painted last, above the others.
    const auto paintFrame = [&] (bool held)
    {
        const auto frame = frameBounds().translated (held ? shift : 0.0f, 0.0f);

        if (frame.isEmpty() || held != (moving == AmpRig::id))
            return;

        g.setColour (colour::floor);
        g.fillRoundedRectangle (frame, 7.0f);
        g.setColour (held || hovered.spot == Spot::frame ? colour::accent : colour::line.brighter (0.2f));
        g.drawRoundedRectangle (frame.reduced (0.5f), 7.0f, 1.2f);
    };

    for (const auto held : { false, true })
    {
        paintFrame (held);

        for (int i = 0; i < count; ++i)
            if (const auto& icon = icons[(size_t) i]; held == (moving.isNotEmpty() && icon.place == moving))
                paintIcon (g, icon, iconBounds (i).translated (held ? shift : 0.0f, 0.0f), held || (i == hovered.index && hovered.spot != Spot::frame));
    }

    if (moving.isEmpty() && hovered.index >= 0 && hovered.index < count && hovered.spot != Spot::frame)
        paintButtons (g, hovered.index);
}

void ChainBar::paintCables (juce::Graphics& g) const
{
    // The amps are one. What is held takes its cables along.
    std::vector<juce::Range<float>> blocks;
    for (int i = 0; i < (int) icons.size(); ++i)
    {
        const auto& icon = icons[(size_t) i];
        const auto box = boxOf (i) + (moving.isNotEmpty() && icon.place == moving ? shift : 0.0f);
        if (i > 0 && icon.place == icons[(size_t) i - 1].place)
            blocks.back() = blocks.back().getUnionWith (box);
        else
            blocks.push_back (box);
    }

    const auto y = middle(), start = firstCable, end = (float) getWidth() - firstCable;
    const auto line = [&g, y] (float from, float to) { g.fillRect (from, y - 1.0f, juce::jmax (0.0f, to - from), 2.0f); };
    g.setColour (colour::line.withMultipliedAlpha (0.55f));
    if (blocks.empty())
        return line (start, end);

    line (start, blocks.front().getStart());
    line (blocks.back().getEnd(), end);

    for (size_t i = 1; i < blocks.size(); ++i)
    {
        const auto from = blocks[i - 1].getEnd(), to = blocks[i].getStart();
        constexpr auto plug = 4.0f;
        if (to - from < 2.0f * plug)            // one is held over the other
            continue;

        // It hangs down a little.
        juce::Path cable;
        cable.startNewSubPath (from + plug, y);
        const auto depth = juce::jmin (16.0f, 0.6f * (to - from));
        cable.cubicTo (from + plug + 3.0f, y + depth, to - plug - 3.0f, y + depth, to - plug, y);
        const auto stroke = [&] (juce::Colour paint, float thickness)
        {
            g.setColour (paint);
            g.strokePath (cable, juce::PathStrokeType (thickness, juce::PathStrokeType::curved, juce::PathStrokeType::butt));
        };
        stroke (juce::Colours::black.withAlpha (0.7f), 5.0f);
        stroke (juce::Colour (0xff5b5e66), 3.0f);
        stroke (juce::Colour (0xff868992), 0.9f);

        g.setColour (juce::Colour (0xffa9acb3));
        for (const auto x : { from, to - plug })
            g.fillRoundedRectangle (x, y - 3.0f, plug, 6.0f, 1.0f);
    }
}

void ChainBar::paintButtons (juce::Graphics& g, int index) const
{
    const auto disc = [&g] (juce::Rectangle<float> area, juce::Colour fill)
    {
        g.setColour (fill);
        g.fillEllipse (area);
        g.setColour (colour::strip);
        g.drawEllipse (area, 1.0f);
        g.setColour (colour::text);
    };

    const auto cross = removeBounds (index), power = powerBounds (index);
    disc (cross, hovered.spot == Spot::remove ? colour::bad : colour::raised.brighter (0.2f));
    const auto arm = cross.reduced (7.3f);
    g.drawLine ({ arm.getTopLeft(), arm.getBottomRight() }, 2.0f);
    g.drawLine ({ arm.getTopRight(), arm.getBottomLeft() }, 2.0f);

    disc (power, hovered.spot == Spot::power ? colour::line.brighter (0.5f) : colour::raised.brighter (0.2f));
    g.setColour (icons[(size_t) index].on ? colour::accent : colour::dim);
    drawIcon (g, barulheira::Icon::power, power.reduced (5.0f));
}

//==============================================================================
void ChainBar::mouseMove (const juce::MouseEvent& e)
{
    const auto now = hitAt (e.position);

    if (now == hovered)
        return;

    hovered = now;
    setMouseCursor (now.index >= 0 ? juce::MouseCursor::PointingHandCursor : juce::MouseCursor::NormalCursor);
    repaint();

    if (now.index < 0)
        return setTooltip ({});

    const auto& icon = icons[(size_t) now.index];

    if (now.spot == Spot::frame)
        return setTooltip ("Drag to move the amps");

    setTooltip (now.spot == Spot::remove ? "Remove " + icon.name
                : now.spot == Spot::power ? "Switch " + icon.name + " on or off"
                                          : "Click to show " + icon.name + ", drag to move it");
}

void ChainBar::mouseExit (const juce::MouseEvent&)
{
    if (moving.isEmpty() && std::exchange (hovered, {}).index >= 0)
        repaint();
}

void ChainBar::mouseWheelMove (const juce::MouseEvent& e, const juce::MouseWheelDetails& wheel)
{
    if (overflow() <= 0.0f)
        return juce::Component::mouseWheelMove (e, wheel);

    scrollTo (scroll - 400.0f * (std::abs (wheel.deltaX) > std::abs (wheel.deltaY) ? wheel.deltaX : wheel.deltaY));
    mouseMove (e);
}

void ChainBar::mouseDown (const juce::MouseEvent& e)
{
    for (const auto direction : { -1, 1 })
        if (arrowBounds (direction).contains (e.position))
            scrollTo (scroll + (float) direction * 0.4f * room());

    mouseMove (e);
    pressed = hitAt (e.position);
    moving.clear();

    if (e.mods.isPopupMenu())
    {
        if (pressed.index >= 0 && pressed.spot != Spot::frame)
            showPedalMenu (plugin, icons[(size_t) pressed.index].id, *this, true);

        pressed = {};
    }
}

void ChainBar::mouseDrag (const juce::MouseEvent& e)
{
    if (moving.isEmpty())
    {
        if ((pressed.spot != Spot::icon && pressed.spot != Spot::frame) || std::abs (e.getDistanceFromDragStartX()) < 6)
            return;

        moving = icons[(size_t) pressed.index].place;
        juce::Range<float> held;
        for (int i = 0; i < (int) icons.size(); ++i)
            if (icons[(size_t) i].place == moving)
                held = held.isEmpty() ? boxOf (i) : held.getUnionWith (boxOf (i));
        grip = 0.5f * (held.getStart() + held.getEnd()) - (float) e.getMouseDownX();
    }

    // At an edge the row moves on, for as long as the mouse stays there.
    if (overflow() > 0.0f)
    {
        const auto beyond = e.position.x - juce::jlimit (firstCable + 20.0f, (float) getWidth() - firstCable - 20.0f, e.position.x);
        scrollTo (scroll + juce::jlimit (-10.0f, 10.0f, 0.3f * beyond));
        beginDragAutoRepeat (20);
    }

    moveTo (e.position.x + grip);
}

/** Holds what is being dragged with its middle here, and lets the others make room. */
void ChainBar::moveTo (float centre)
{
    std::vector<Icon> held, others;
    for (auto& icon : icons)
        (icon.place == moving ? held : others).push_back (std::move (icon));

    auto width = 0.0f;
    for (const auto& icon : held)
        width += icon.width;

    size_t best = 0;
    auto closest = std::numeric_limits<float>::max();
    auto start = origin();                              // where the next of the others would stand

    // Every gap that does not split a group.
    for (size_t i = 0; i <= others.size(); ++i)
    {
        const auto splits = i > 0 && i < others.size() && others[i].place == others[i - 1].place;

        if (const auto distance = centre - (start + 0.5f * width); ! splits && std::abs (distance) < closest)
        {
            closest = std::abs (distance);
            shift = distance;
            best = i;
        }

        if (i < others.size())
            start += others[i].width + (i + 1 < others.size() ? gapBetween (others[i], others[i + 1]) : gap);
    }

    others.insert (others.begin() + (std::ptrdiff_t) best, std::make_move_iterator (held.begin()), std::make_move_iterator (held.end()));
    icons = std::move (others);
    place();
    repaint();
}

void ChainBar::setOrder()
{
    juce::StringArray order;
    for (const auto& icon : icons)
        order.addIfNotAlreadyThere (icon.place);

    plugin.setBoard (order);
}

void ChainBar::mouseUp (const juce::MouseEvent& e)
{
    const auto was = std::exchange (pressed, {});

    if (moving.isNotEmpty())
    {
        moving.clear();
        hovered = {};
        repaint();
        return setOrder();
    }

    if (was.index < 0 || was.spot == Spot::frame || was != hitAt (e.position))
        return;

    const auto id = icons[(size_t) was.index].id;

    if (was.spot == Spot::remove)
        return remove (plugin, id);

    if (was.spot == Spot::power)
    {
        auto* power = plugin.params.getParameter (id + "_on");
        return turn (*power, power->getValue() > 0.5f ? 0.0f : 1.0f);
    }

    if (onShow)
        onShow (id);
}

void ChainBar::addPedal (const juce::String& id)
{
    turn (*plugin.params.getParameter (id + "_on"), 1.0f);

    for (size_t i = 0; i < icons.size(); ++i)
        if (icons[i].id == id)
            return reveal ((int) i);

    added = id;
    plugin.setBoard (Board::withPedal (plugin.getBoard().getOrder(), id));
}

void ChainBar::removePedal (const juce::String& id)         { remove (plugin, id); }
}
