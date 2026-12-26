#include "LiveView.h"

#include "TunerView.h"

namespace barulheira
{
namespace
{
constexpr double inTuneCents = 2.0;

constexpr int meterWidth = 26, meterTop = 108, sideMargin = 28, sides = 84;
constexpr float gap = 12.0f;

float widthOf (const juce::Font& font, const juce::String& text)    { return juce::GlyphArrangement::getStringWidth (font, text); }

/** As large as fits. */
juce::Font fitted (const juce::String& text, float width, float largest, float smallest = 13.0f)
{
    const auto wide = widthOf (Look::label (largest), text);
    return Look::label (juce::jlimit (smallest, largest, wide > width ? largest * width / wide : largest));
}
}

//==============================================================================
ViewSwitch::ViewSwitch()
{
    live.setTitle ("Live view");
    live.setTooltip ("A view for playing, with everything large");
    studio.setTitle ("Studio view");
    studio.setTooltip ("The view with all controls");

    for (auto* button : { &live, &studio })
    {
        setTarget (*button, "live");
        button->setMouseCursor (juce::MouseCursor::PointingHandCursor);
        button->onClick = [this, button] { if (onChange) onChange (button == &live); };
        addAndMakeVisible (button);
    }

    setLive (false);
}

void ViewSwitch::setLive (bool isLive)
{
    live.setToggleState (isLive, juce::dontSendNotification);
    studio.setToggleState (! isLive, juce::dontSendNotification);
}

void ViewSwitch::resized()
{
    auto area = getLocalBounds();
    live.setBounds (area.removeFromTop (getHeight() / 2));
    studio.setBounds (area);
}

/** One frame around both, as in the last row of the window. */
void ViewSwitch::paint (juce::Graphics& g)
{
    const auto area = getLocalBounds().toFloat();
    g.setColour (colour::floor);
    g.fillRoundedRectangle (area, 6.0f);
    g.setColour (colour::line);
    g.drawRoundedRectangle (area.reduced (0.5f), 6.0f, 1.0f);
}

void ViewSwitch::Choice::paintButton (juce::Graphics& g, bool highlighted, bool down)
{
    if (getToggleState() || highlighted || down)
    {
        g.setColour (colour::raised.brighter (down ? 0.15f : 0.0f));
        g.fillRoundedRectangle (getLocalBounds().toFloat().reduced (2.0f), 5.0f);
    }

    g.setColour (getToggleState() ? colour::accent : highlighted ? colour::text : colour::dim);
    g.setFont (Look::label (17.0f));
    g.drawText (getName(), getLocalBounds(), juce::Justification::centred, false);
}

//==============================================================================
LiveView::Tile::Tile (Plugin& plugin, const juce::String& i, const juce::String& name, const juce::String& cabName, juce::Colour c)
    : WithMenu (name), id (i), cab (cabName), colour (c), attachment (plugin.params, i + "_on", *this)
{
    setTarget (*this, "parameter:" + id + "_on");
    setClickingTogglesState (true);
    setMouseCursor (juce::MouseCursor::PointingHandCursor);
}

void LiveView::Tile::paintButton (juce::Graphics& g, bool highlighted, bool down)
{
    const auto area = getLocalBounds().toFloat().reduced (1.5f);
    const auto on = getToggleState();

    // Some boxes are nearly black, which would look like off.
    const auto lively = colour.withBrightness (juce::jmax (0.55f, colour.getBrightness()));
    const auto ink = ! on ? colour::dim : lively.getPerceivedBrightness() > 0.55f ? colour::floor : juce::Colours::white;

    g.setColour ((on ? lively : colour::strip).brighter (down ? 0.2f : 0.0f));
    g.fillRoundedRectangle (area, 10.0f);
    g.setColour (highlighted ? colour::text : on ? lively.brighter (0.5f) : colour::line);
    g.drawRoundedRectangle (area, 10.0f, on || highlighted ? 2.5f : 1.5f);

    auto inside = area.reduced (10.0f, 6.0f);
    const auto size = juce::jmin (62.0f, 0.42f * area.getHeight());
    const auto cabSize = cab.isEmpty() ? 0.0f : juce::jmax (15.0f, 0.5f * size);
    inside = inside.withSizeKeepingCentre (inside.getWidth(), size + cabSize);

    g.setColour (ink);
    g.setFont (fitted (getName(), inside.getWidth(), size));
    g.drawText (getName(), inside.removeFromTop (size), juce::Justification::centred, true);

    if (cab.isNotEmpty())
    {
        g.setColour (ink.withMultipliedAlpha (0.8f));
        g.setFont (fitted (cab, inside.getWidth(), cabSize));
        g.drawText (cab, inside, juce::Justification::centred, true);
    }
}

//==============================================================================
LiveView::LiveView (Plugin& p)
    : tempo (p), scenes (p), plugin (p), pitch (p), inputMeter ("Input level"), outputMeter ("Output level")
{
    setTitle ("Live view");

    for (auto* button : { &previous, &next })
    {
        button->setMouseCursor (juce::MouseCursor::PointingHandCursor);
        button->setLookAndFeel (&arrows);
        button->setTooltip (button->getButtonText());
        addAndMakeVisible (button);
    }

    setTarget (previous, "previous_preset");
    setTarget (next, "next_preset");
    previous.onClick = [this] { plugin.presets.step (-1); };
    next.onClick = [this] { plugin.presets.step (1); };

    for (auto* part : std::initializer_list<juce::Component*> { &inputMeter, &outputMeter, &tempo, &scenes })
        addAndMakeVisible (part);
}

LiveView::~LiveView()
{
    plugin.tuner.listening = false;
    for (auto* button : { &previous, &next })
        button->setLookAndFeel (nullptr);
}

void LiveView::Arrows::drawButtonText (juce::Graphics& g, juce::TextButton& button, bool highlighted, bool)
{
    const auto direction = button.getButtonText().startsWith ("Next") ? 1.0f : -1.0f;
    const auto centre = button.getLocalBounds().toFloat().getCentre();
    juce::Path triangle;
    triangle.addTriangle (centre.translated (-12.0f * direction, -22.0f), centre.translated (-12.0f * direction, 22.0f), centre.translated (18.0f * direction, 0.0f));
    g.setColour (highlighted ? colour::accent : colour::text);
    g.fillPath (triangle);
}

void LiveView::setOpen (bool open)
{
    if (open && ! plugin.tuner.listening)
        pitch.start();

    plugin.tuner.listening = open;
    setVisible (open);

    if (open)
        update();
}

LiveView::Name LiveView::nameNow() const
{
    return { plugin.presets.getCurrentFolder(), plugin.presets.getCurrentName() + (plugin.presets.isModified() ? " *" : "") };
}

void LiveView::update()
{
    tiles.clear();
    const auto add = [this] (const juce::String& id, const juce::String& name, const juce::String& cab, juce::Colour c)
    {
        tiles.push_back (std::make_unique<Tile> (plugin, id, name, cab, c));
        addAndMakeVisible (*tiles.back());
    };

    for (const auto& id : plugin.getBoard().getOrder())
    {
        for (const auto& type : pedalTypes())
            if (type.id == id)
                add (id, type.name, {}, type.colour);

        if (id != AmpRig::id)
            continue;

        for (int slot = 0; slot < AmpRig::slots; ++slot)
        {
            const auto& choice = plugin.getAmps().get()[(size_t) slot];
            const auto* cab = findCabType (choice.cab);

            if (const auto* type = findAmpType (choice.amp))
                add (AmpRig::slotID (slot), type->name, cab != nullptr ? cab->name : choice.file != nullptr ? choice.file->getName() : juce::String ("No cabinet"), type->colour);
        }
    }

    placeTiles();
    repaint();
}

/** In rows, as many as make the tiles largest. */
void LiveView::placeTiles()
{
    const auto count = (int) tiles.size();
    const auto area = tileArea.toFloat();
    auto best = juce::Point<float>();
    auto columns = 1;

    for (int rows = 1; rows <= juce::jmin (4, count); ++rows)
    {
        const auto across = (count + rows - 1) / rows;
        const juce::Point<float> size { juce::jmin (560.0f, (area.getWidth() - gap * (float) (across - 1)) / (float) across),
                                        juce::jmin (200.0f, (area.getHeight() - gap * (float) (rows - 1)) / (float) rows) };

        // A name needs more width than height.
        if (juce::jmin (size.x, 2.0f * size.y) > juce::jmin (best.x, 2.0f * best.y) + 0.5f)
        {
            best = size;
            columns = across;
        }
    }

    const auto rows = (count + columns - 1) / columns;
    const auto top = area.getCentreY() - 0.5f * ((float) rows * (best.y + gap) - gap);

    for (int i = 0; i < count; ++i)
    {
        const auto row = i / columns, inRow = juce::jmin (columns, count - row * columns);
        const auto left = area.getCentreX() - 0.5f * ((float) inRow * (best.x + gap) - gap);
        tiles[(size_t) i]->setBounds (juce::Rectangle<float> (left + (float) (i % columns) * (best.x + gap), top + (float) row * (best.y + gap), best.x, best.y).toNearestInt());
    }
}

void LiveView::refresh()
{
    inputMeter.update (plugin.inputMeter.take());
    outputMeter.update (plugin.outputMeter.take());
    tempo.refresh();
    scenes.refresh();

    if (pitch.refresh() || std::exchange (silent, plugin.tuner.open.load()) != plugin.tuner.open)
        repaint (tunerArea);

    if (auto now = nameNow(); ! (now == shown))
    {
        shown = std::move (now);
        repaint (folderArea.getUnion (nameArea));
    }

    const auto seconds = (int) plugin.studio.getRecordedSeconds();
    if (const auto now = plugin.studio.isRecording() ? "REC " + juce::String (seconds / 60) + ":" + juce::String (seconds % 60).paddedLeft ('0', 2) : juce::String(); now != recorded)
    {
        recorded = now;
        repaint (bottomArea);
    }

    const auto& studio = plugin.studio;
    const auto& song = studio.getSettings().drums;
    auto now = juce::String();

    if (studio.usesDrums() && studio.isPlaying() && song.usesParts)
        if (const auto index = plugin.studio.getDrums().getPart(); juce::isPositiveAndBelow (index, song.parts.size()))
            now = song.parts[(size_t) index].name + "  " + juce::String (plugin.studio.getDrums().getBar() + 1) + "/" + juce::String (song.parts[(size_t) index].bars);

    if (std::exchange (drumPart, now) != now)
        repaint (bottomArea);

    if (std::exchange (beatsLeft, studio.getCount()) != studio.getCount())
        repaint (nameArea);
}

void LiveView::resized()
{
    // From top to bottom. What the height leaves makes the name and the tiles larger.
    const auto spare = juce::jmax (0, getHeight() - 798), forName = juce::jmin (60, spare / 4);
    const auto all = getLocalBounds();
    const auto row = [&all] (int top, int height, int width) { return all.withSizeKeepingCentre (width, height).withY (top); };
    folderArea = row (36, 40, getWidth() - 600);
    nameArea = row (92, 140 + forName, getWidth() - 380);
    tunerArea = row (nameArea.getBottom() + 8, 110, juce::jmin (1200, getWidth() - 380));
    sceneArea = row (tunerArea.getBottom() + 16, 64, getWidth() - 2 * sides);
    bottomArea = row (getHeight() - 88, 68, getWidth() - 2 * sides);
    tileArea = sceneArea.withTop (sceneArea.getBottom() + 16).withBottom (bottomArea.getY() - 18);

    previous.setBounds (juce::Rectangle<int> (90, 132).withCentre ({ sides + 45, nameArea.getCentreY() }));
    next.setBounds (previous.getBounds().withX (getWidth() - sides - 90));
    const auto meterHeight = getHeight() - 110 - meterTop;
    inputMeter.setBounds (sideMargin, meterTop, meterWidth, meterHeight);
    outputMeter.setBounds (getWidth() - sideMargin - meterWidth, meterTop, meterWidth, meterHeight);

    const auto height = 56, width = TempoBar::widthFor (height, plugin.isApp());
    tempo.setBounds (bottomArea.withSizeKeepingCentre (width, height));
    scenes.setBounds (sceneArea);
    placeTiles();
}

void LiveView::paint (juce::Graphics& g)
{
    g.fillAll (colour::floor);

    g.setColour (colour::dim);
    g.setFont (Look::label (30.0f));
    g.drawText (shown.folder, folderArea, juce::Justification::centred, true);

    // While it counts, nothing is more important.
    const auto large = beatsLeft > 0 ? juce::String (beatsLeft) : shown.preset;
    g.setColour (beatsLeft > 0 ? colour::accent : colour::text);
    g.setFont (fitted (large, (float) nameArea.getWidth(), (float) nameArea.getHeight() - 2.0f, 40.0f));
    g.drawText (large, nameArea, juce::Justification::centred, true);

    paintTuner (g, tunerArea.toFloat());

    g.setColour (colour::dim);
    g.setFont (Look::label (20.0f));
    for (const auto& [meter, name] : { std::pair (&inputMeter, "IN"), { &outputMeter, "OUT" } })
        g.drawText (name, meter->getBounds().withSizeKeepingCentre (60, 24).withY (meterTop - 30), juce::Justification::centred, false);

    if (tiles.empty())
    {
        g.setFont (Look::label (26.0f));
        g.drawText ("No pedals and no amps", tileArea, juce::Justification::centred, false);
    }

    g.setColour (colour::bad);
    g.setFont (Look::label (38.0f));
    g.drawText (recorded, bottomArea, juce::Justification::centredLeft, false);

    g.setColour (colour::text);
    g.setFont (Look::label (30.0f));
    g.drawText (drumPart, bottomArea.withLeft (bottomArea.getRight() - 260), juce::Justification::centredRight, true);
}

void LiveView::paintTuner (juce::Graphics& g, juce::Rectangle<float> area) const
{
    g.setColour (colour::strip);
    g.fillRoundedRectangle (area, 12.0f);

    if (plugin.tuner.open)
    {
        g.setColour (colour::accent);
        g.drawRoundedRectangle (area.reduced (1.0f), 12.0f, 2.0f);
        g.setFont (Look::label (18.0f));
        g.drawText ("NO SOUND WHILE TUNING", area.reduced (14.0f, 5.0f), juce::Justification::topRight, false);
    }

    const auto hz = pitch.getHz();
    const auto active = hz > 0.0;
    const auto note = active ? TunerView::noteFor (hz, plugin.getTunerReference()) : TunerView::Note { "-", 0, 0.0 };
    const auto inTune = active && std::abs (note.cents) <= inTuneCents;
    const auto state = ! active ? colour::dim : inTune ? colour::good : colour::text;

    auto left = area.removeFromLeft (190.0f);
    g.setColour (state);
    g.setFont (Look::label (98.0f));
    g.drawText (note.name, left, juce::Justification::centred, false);

    // From 50 cents flat to 50 cents sharp
    area.removeFromRight (50.0f);
    const auto at = [&area] (double cents) { return area.getCentreX() + area.getWidth() * (float) cents / 100.0f; };
    const auto middle = area.getCentreY();

    for (int cents = -50; cents <= 50; cents += 10)
    {
        g.setColour (cents == 0 ? state : colour::dim.withAlpha (0.5f));
        g.fillRoundedRectangle (juce::Rectangle<float> (cents == 0 ? 5.0f : 2.5f, cents == 0 ? 70.0f : 32.0f).withCentre ({ at (cents), middle }), 1.2f);
    }

    if (active)
    {
        g.setColour (inTune ? colour::good : colour::accent);
        g.fillRoundedRectangle (juce::Rectangle<float> (13.0f, 88.0f).withCentre ({ at (note.cents), middle }), 6.0f);
    }
}
}
