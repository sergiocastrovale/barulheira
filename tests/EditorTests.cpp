// The window: everything in its place at every size, and the mouse does what it should.

#include "Look.h"
#include "Testing.h"

using barulheira::AmpRig;
using barulheira::Editor;
using barulheira::PedalView;

namespace
{
/** Calls visit for a component and everything inside it that is visible. */
void visitAll (juce::Component& c, const std::function<void (juce::Component&)>& visit)
{
    visit (c);

    for (auto* child : c.getChildren())
        if (child->isVisible())
            visitAll (*child, visit);
}

std::vector<PedalView*> pedalsOf (juce::Component& c)
{
    std::vector<PedalView*> found;
    visitAll (c, [&found] (juce::Component& each)
    {
        // The pictures of amps are of the same kind.
        if (auto* view = dynamic_cast<PedalView*> (&each); view != nullptr && ! view->getPedalID().contains ("_"))
            found.push_back (view);
    });
    std::sort (found.begin(), found.end(), [] (auto* a, auto* b) { return a->getX() < b->getX(); });
    return found;
}

juce::MouseEvent mouse (juce::Component& c, juce::Point<float> position, juce::Point<float> start, juce::ModifierKeys buttons = juce::ModifierKeys::leftButtonModifier)
{
    const auto now = juce::Time::getCurrentTime();
    return { juce::Desktop::getInstance().getMainMouseSource(), position, buttons, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, &c, &c, now, start, now, 1, position != start };
}

/** Presses, moves in steps and lets go. Positions are in "space"; the event goes to a part of the target or to itself. */
template <typename Target>
void drag (Target& target, juce::Component& part, juce::Component& space, juce::Point<float> from, juce::Point<float> to)
{
    // The part may move along with the mouse, so ask for its place each time.
    const auto event = [&] (juce::Point<float> p) { return mouse (part, part.getLocalPoint (&space, p), part.getLocalPoint (&space, from)); };

    target.mouseDown (event (from));
    for (const auto share : { 0.25f, 0.5f, 0.75f, 1.0f })
        target.mouseDrag (event (from + (to - from) * share));
    target.mouseUp (event (to));
}

//==============================================================================
void layout()
{
    barulheira::Plugin plugin (noPresets());

    for (const auto scale : { 0.5f, 0.75f, 1.0f, 1.5f })
    {
        plugin.setUiScale (scale);
        Editor editor (plugin);
        const auto where = " at " + juce::String (juce::roundToInt (scale * 100.0f)) + "%";
        checkNear (editor.getWidth(), Editor::baseWidth * scale, 1.0, "window width" + where);
        checkNear (editor.getHeight(), Editor::baseHeight * scale, 1.0, "window height" + where);
        checkNear (plugin.getUiScale(), scale, 0.01, "opening the window keeps its size" + where);

        const auto pedals = pedalsOf (editor);
        check (pedals.size() == 14, "every pedal is shown" + where);
        std::map<juce::String, int> controls;

        for (auto* pedal : pedals)
        {
            for (auto* child : pedal->getChildren())
            {
                ++controls[pedal->getPedalID()];
                check (child->getWidth() > 20 && pedal->body().contains (child->getBounds().toFloat().getCentre()), "control is on the box" + where);
            }

            const auto box = editor.getLocalArea (pedal, pedal->body());
            const auto onScreen = editor.board.getScreenBounds().toFloat().expanded (1.0f).contains (box + editor.getScreenPosition().toFloat());
            check (onScreen == (std::find (pedals.begin(), pedals.begin() + 3, pedal) != pedals.begin() + 3), "the first three pedals fit the board, " + pedal->getPedalID() + where);
        }

        check (controls["aperto"] == 16 && controls["pelo"] == 13 && controls["crista"] == 6 && controls["fado"] == 5 && controls["bruto"] == 9
                   && controls["turbina"] == 4 && controls["espiral"] == 7 && controls["ferrugem"] == 5 && controls["quimera"] == 5 && controls["abismo"] == 5 && controls["enxame"] == 12
                   && controls["saudade"] == 6 && controls["neblina"] == 10 && controls["feitio"] == 16, "every control is there" + where);
    }
}

/** Four widths, one height. The widest takes the place of a wide and a slim pedal. */
void sizes()
{
    barulheira::Plugin plugin (noPresets());
    Editor editor (plugin);
    std::map<juce::String, juce::Rectangle<float>> boxes;
    for (auto* pedal : pedalsOf (editor))
        boxes[pedal->getPedalID()] = pedal->body();

    const auto slim = boxes["turbina"].getWidth(), normal = boxes["quimera"].getWidth(), wide = boxes["bruto"].getWidth(), widest = boxes["pelo"].getWidth();
    check (slim < 0.75f * normal && normal < 0.75f * wide && wide < 0.75f * widest, "four sizes");
    checkNear (widest, wide + slim, 1.0, "the widest is as wide as a wide and a slim one");

    for (const auto& [id, box] : boxes)
    {
        checkNear (box.getHeight(), boxes["aperto"].getHeight(), 0.01, id + " is as high as the others");
        const auto isOneOf = [w = box.getWidth()] (std::initializer_list<float> all) { return std::any_of (all.begin(), all.end(), [w] (float x) { return std::abs (w - x) < 0.01f; }); };
        check (isOneOf ({ slim, normal, wide, widest }), id + " has one of the four sizes");
    }

    // Knobs share their rows with knobs, switches with switches.
    for (auto* pedal : pedalsOf (editor))
        for (auto* knob : pedal->getChildren())
            if (dynamic_cast<barulheira::Knob*> (knob) != nullptr)
                for (auto* other : pedal->getChildren())
                    if (dynamic_cast<barulheira::Knob*> (other) == nullptr)
                        check (std::abs (knob->getBounds().getCentreY() - other->getBounds().getCentreY()) > 35, knob->getTitle() + " is not in a row with a switch");
}

void controlsMoveParameters()
{
    barulheira::Plugin plugin (noPresets());
    Editor editor (plugin);
    auto knobs = 0;

    visitAll (editor, [&] (juce::Component& c)
    {
        if (auto* slider = dynamic_cast<juce::Slider*> (&c))
        {
            const auto title = slider->getTitle();
            const juce::AudioProcessorParameter* parameter = nullptr;

            for (const auto* p : plugin.getParameters())
                if (p->getName (64) == title)
                    parameter = p;

            check (parameter != nullptr, "knob \"" + title + "\" is named after a parameter");
            slider->setValue (slider->getMinimum() + 0.7 * (slider->getMaximum() - slider->getMinimum()), juce::sendNotificationSync);
            const auto expected = (float) slider->valueToProportionOfLength (slider->getValue());
            check (parameter != nullptr && std::abs (parameter->getValue() - expected) < 0.01f, "knob \"" + title + "\" moves its parameter");
            ++knobs;
        }
    });

    check (knobs == 10 + 7 + 4 + 3 + 7 + 4 + 2 + 4 + 3 + 8 + 9 + 3 + 3 + 8 + 3, "every knob is connected, found " + juce::String (knobs));
}

void changingTheBoard()
{
    barulheira::Plugin plugin (noPresets());
    Editor editor (plugin);
    const auto order = [&] { return plugin.getBoard().getOrder().joinIntoString (","); };
    const auto shown = [&]
    {
        plugin.dispatchPendingMessages();
        editor.board.finishMoving();
        juce::StringArray ids;
        for (auto* pedal : pedalsOf (editor))
            ids.add (pedal->getPedalID());
        return ids.joinIntoString (",");
    };

    check (shown() == "aperto,abismo,crista,quimera,fado,ferrugem,bruto,pelo,enxame,turbina,espiral,saudade,neblina,feitio", "pedals are shown in order");
    plugin.setBoard ({ "aperto", "pelo" });
    check (shown() == "aperto,pelo", "taking pedals off leaves the others in order");

    plugin.setBoard ({ "aperto", "pelo" });

    // On the board nothing happens to the order, whatever is dragged where.
    auto* aperto = pedalsOf (editor)[0];
    const auto grip = editor.board.getLocalPoint (aperto, aperto->body().getTopLeft().translated (6.0f, 6.0f));
    drag (editor.board, *aperto, editor.board, grip, grip.translated (420.0f, 0.0f));
    check (order() == "aperto,pelo" && shown() == "aperto,pelo", "dragging a pedal leaves the order alone: " + order());

    // In the chain bar, which has room for every pedal there is.
    const auto icon = [&] (int i) { return editor.chain.iconBounds (i).getCentre(); };
    drag (editor.chain, editor.chain, editor.chain, icon (0), icon (1));
    check (order() == "pelo,aperto" && shown() == "pelo,aperto", "dragging an icon changes the order: " + order());
    drag (editor.chain, editor.chain, editor.chain, icon (1), icon (0).translated (-300.0f, 0.0f));
    check (order() == "aperto,pelo" && shown() == "aperto,pelo", "also when it is let go beyond the end: " + order());

    const auto click = [&] (juce::Point<float> p) { drag (editor.chain, editor.chain, editor.chain, p, p); };
    click (icon (0));
    check (*plugin.params.getRawParameterValue ("aperto_on") < 0.5f, "clicking an icon switches the pedal off");
    click (icon (0));
    check (*plugin.params.getRawParameterValue ("aperto_on") > 0.5f, "and on again");

    click (editor.chain.removeBounds (0).getCentre());
    check (order() == "pelo" && shown() == "pelo", "x removes a pedal");
    click (editor.chain.removeBounds (0).getCentre());
    check (order().isEmpty() && shown().isEmpty(), "the last one can be removed too");
    plugin.setBoard ({ "pelo", "aperto" });
    check (shown() == "pelo,aperto", "pedals added by a preset or project appear");
}

/** The chain bar has room for every pedal and two amps, over the full width. */
void chainWithEverything()
{
    barulheira::Plugin plugin (noPresets());
    for (int slot = 0; slot < AmpRig::slots; ++slot)
        plugin.setAmp (slot, "trovoada");

    Editor editor (plugin);
    const auto count = plugin.getBoard().getOrder().size() + 1;
    const auto left = editor.chain.iconBounds (0).getX(), right = (float) Editor::baseWidth - editor.chain.iconBounds (count).getRight();
    check (left > 66.0f && right > 66.0f, "IN and OUT have room");
    check (left < 100.0f && right < 100.0f, "the row spans the window");

    for (int i = 0; i < count; ++i)
        check (editor.chain.iconBounds (i + 1).getX() - editor.chain.iconBounds (i).getRight() > 9.0f, "icons have room");

    juce::StringArray names;
    for (const auto& type : barulheira::pedalTypes())
        names.add (type.name);
    for (const auto& type : barulheira::ampTypes())
        names.add (type.name);
    for (const auto& name : names)
        check (juce::GlyphArrangement::getStringWidth (barulheira::Look::label (12.0f), name) < editor.chain.pitch() - 3.0f, "the name " + name + " fits under its icon");

    check (editor.bottom.getY() == editor.chain.getBottom() && editor.bottom.getBottom() == Editor::baseHeight, "the bottom bar is below the row");
}

/** With more pedals than fit, the row moves one pedal at a time. */
void scrolling()
{
    barulheira::Plugin plugin (noPresets());
    plugin.setBoard ({ "fado", "bruto", "neblina", "pelo", "feitio" });
    Editor editor (plugin);
    auto& board = editor.board;
    const auto leftEdge = [&] (int index) { board.finishMoving(); auto* pedal = pedalsOf (editor)[(size_t) index]; return board.getLocalArea (pedal, pedal->body()).getX(); };
    const auto rightGap = [&] (int index) { return (float) board.getWidth() - leftEdge (index) - pedalsOf (editor)[(size_t) index]->body().getWidth(); };
    const auto arrows = [&] { return std::pair { board.getArrow (-1).isVisible(), board.getArrow (1).isVisible() }; };
    const auto start = leftEdge (0);

    check (arrows() == std::pair { false, true }, "at the start there is only an arrow to the right");
    board.getArrow (1).onClick();
    checkNear (leftEdge (1), start, 1.0, "the right arrow brings the second pedal to the left side");
    check (arrows() == std::pair { true, true }, "in the middle there are two arrows");
    board.getArrow (1).onClick();
    checkNear (leftEdge (2), start, 1.0, "again, and the third pedal is there");
    board.getArrow (1).onClick();
    check (arrows() == std::pair { true, false }, "at the end there is only an arrow to the left");
    checkNear (rightGap (4), start, 1.5, "the last pedal stands as far from the side as the first did");
    board.getArrow (1).onClick();
    checkNear (rightGap (4), start, 1.5, "the end is the end");
    board.getArrow (-1).onClick();
    checkNear (leftEdge (2), start, 1.0, "back to the third, which was cut off");

    // Standing between two pedals, an arrow goes to the next whole one.
    juce::MouseWheelDetails wheel {};
    wheel.deltaY = 0.2f;
    board.mouseWheelMove (mouse (board, {}, {}), wheel);
    check (leftEdge (2) > start + 20.0f && arrows() == std::pair { true, true }, "the mouse wheel moves the row");
    board.getArrow (-1).onClick();
    checkNear (leftEdge (1), start, 1.0, "the left arrow finds the pedal that was cut off");
    board.getArrow (-1).onClick();
    checkNear (leftEdge (0), start, 1.0, "and the first one");

    // Arrows never cover a control.
    for (auto* pedal : pedalsOf (editor))
        for (auto* control : pedal->getChildren())
            for (const auto direction : { -1, 1 })
                if (const auto area = board.getLocalArea (pedal, control->getBounds()); board.getLocalBounds().contains (area))
                    check (! board.getArrow (direction).getBounds().intersects (area), "arrow beside " + control->getTitle());

    // Dragging takes the row along, from a pedal and from the space around it, and stops at the ends.
    auto* first = pedalsOf (editor)[0];
    const auto grip = board.getLocalPoint (first, first->body().getTopLeft().translated (6.0f, 6.0f));
    drag (board, *first, board, grip, grip.translated (-150.0f, 30.0f));
    checkNear (leftEdge (0), start - 150.0f, 1.0, "dragging a pedal scrolls");
    drag (board, board, board, { 600.0f, 5.0f }, { 650.0f, 5.0f });
    checkNear (leftEdge (0), start - 100.0f, 1.0, "dragging the background too");
    drag (board, board, board, { 1100.0f, 5.0f }, { -9000.0f, 5.0f });
    checkNear (rightGap (4), start, 1.5, "not beyond the end");
    drag (board, board, board, { 100.0f, 5.0f }, { 9000.0f, 5.0f });
    checkNear (leftEdge (0), start, 1.0, "nor beyond the start");
    check (plugin.getBoard().getOrder().joinIntoString (",") == "fado,bruto,neblina,pelo,feitio", "and the order stays");

    // Pedals that appear come into view, and with four there is nothing to scroll.
    plugin.dispatchPendingMessages();
    plugin.setBoard ({ "bruto", "crista", "fado", "quimera" });
    plugin.dispatchPendingMessages();
    checkNear (leftEdge (0), start, 1.0, "four pedals fill the board");
    check (arrows() == std::pair { false, false }, "four pedals need no arrows");
    plugin.setBoard ({ "bruto", "crista", "fado", "quimera", "pelo" });
    plugin.dispatchPendingMessages();
    checkNear (rightGap (4), start, 1.5, "a pedal that was added is in view");
}

/** The three-way lever goes where it is clicked. */
void leverSwitch()
{
    barulheira::Plugin plugin (noPresets());
    Editor editor (plugin);
    barulheira::Selector* lever = nullptr;
    visitAll (editor, [&lever] (juce::Component& c) { if (auto* found = dynamic_cast<barulheira::Selector*> (&c); found != nullptr && found->getTitle().startsWith ("Crista")) lever = found; });
    check (lever != nullptr, "Crista has a lever");

    for (const auto& [share, choice] : { std::pair { 0.75f, 2.0f }, std::pair { 0.5f, 1.0f }, std::pair { 0.25f, 0.0f } })
    {
        const juce::Point<float> p (0.5f * (float) lever->getWidth(), share * (float) lever->getHeight());
        lever->mouseDown (mouse (*lever, p, p));
        checkNear (*plugin.params.getRawParameterValue ("crista_clipping"), choice, 0.0, "clicking the lever at " + juce::String (share) + " of its height");
    }

    check (lever->getTextFromValue (2.0).trim() == "Silicon", "the lever tells its position by name");
}

void tunerWindow()
{
    barulheira::Plugin plugin (noPresets());
    {
        Editor editor (plugin);
        check (! editor.tuner.isVisible() && ! plugin.tuner.open, "the tuner starts closed");
        editor.setTunerOpen (true);
        check (editor.tuner.isVisible() && plugin.tuner.open, "the tuner opens");
        editor.setTunerOpen (false);
        check (! editor.tuner.isVisible() && ! plugin.tuner.open, "the tuner closes");
        editor.setTunerOpen (true);
    }
    check (! plugin.tuner.open, "closing the window ends tuning, so the sound comes back");
}

/** The board changes with the page. The row below shows the whole chain on every page. */
void sections()
{
    using barulheira::Section;
    barulheira::Plugin plugin (noPresets());
    Editor editor (plugin);
    plugin.setBoard (barulheira::Board::everyPedal());
    plugin.dispatchPendingMessages();
    const auto order = plugin.getBoard().getOrder();
    const auto count = pedalsOf (editor).size();
    editor.board.step (1);
    editor.board.finishMoving();
    const auto firstX = pedalsOf (editor).front()->getX();
    const auto row = [&editor] { return editor.createComponentSnapshot (editor.getLocalArea (&editor.chain, editor.chain.getLocalBounds())); };
    const auto before = row();
    const auto same = [] (const juce::Image& a, const juce::Image& b)
    {
        for (int y = 0; y < a.getHeight(); ++y)
            for (int x = 0; x < a.getWidth(); ++x)
                if (a.getPixelAt (x, y) != b.getPixelAt (x, y))
                    return false;
        return a.getBounds() == b.getBounds();
    };

    for (const auto section : { Section::amps, Section::cabs })
    {
        editor.setTunerOpen (true);
        editor.sections.getButton (section).onClick();
        check (editor.sections.getButton (section).getToggleState() && ! editor.sections.getButton (Section::pedals).getToggleState(), "the chosen icon is lit");
        check (! editor.tuner.isVisible(), "choosing a section closes the tuner");
        check (pedalsOf (editor).empty() && ! editor.board.isVisible() && editor.rig.isVisible(), "no pedals on this page");
        check (same (before, row()), "the row below is the same on every page");

        // It works there too.
        const auto last = editor.chain.iconBounds (order.size() - 1).getCentre();
        drag (editor.chain, editor.chain, editor.chain, last, editor.chain.iconBounds (0).getCentre());
        check (plugin.getBoard().getOrder()[0] == order[order.size() - 1], "pedals can be moved from every page");
        plugin.setBoard (order);
        plugin.dispatchPendingMessages();
        check (pedalsOf (editor).empty(), "a preset does not bring the pedals into view");
    }

    editor.sections.getButton (Section::pedals).onClick();
    check (pedalsOf (editor).size() == count, "the pedals are back");

    editor.board.step (-1);
    editor.board.step (1);
    editor.board.finishMoving();
    editor.setSection (Section::amps);
    editor.setSection (Section::pedals);
    check (pedalsOf (editor).front()->getX() == firstX, "where they were");

    // The eye goes to the pedal, from any page.
    for (int i = 0; i < order.size(); ++i)
    {
        editor.setSection (i % 2 == 0 ? Section::amps : Section::pedals);
        const auto eye = editor.chain.showBounds (i).getCentre();
        drag (editor.chain, editor.chain, editor.chain, eye, eye);
        editor.board.finishMoving();
        const auto shown = pedalsOf (editor);
        check (shown.size() == count && editor.sections.getButton (Section::pedals).getToggleState(), "the eye opens the pedals page");

        if (shown.size() == count)
        {
            const auto box = editor.board.getLocalArea (shown[(size_t) i], shown[(size_t) i]->body());
            check (box.getX() >= 0.0f && box.getRight() <= (float) editor.board.getWidth(), "and brings " + order[i] + " into view");
        }

        check ((*plugin.params.getRawParameterValue (order[i] + "_on") > 0.5f) == (order[i] == "aperto"), "without switching it");
    }
}

/** The eye and the x are apart from each other and in reach of the mouse, also on the narrowest icon. */
void rowButtons()
{
    barulheira::Plugin plugin (noPresets());

    for (const auto& board : { barulheira::Board::everyPedal(), juce::StringArray { "turbina" }, juce::StringArray { "pelo", "turbina" } })
    {
        plugin.setBoard (board);
        Editor editor (plugin);
        auto& chain = editor.chain;

        for (int i = 0; i < board.size(); ++i)
        {
            const auto cross = chain.removeBounds (i), eye = chain.showBounds (i), icon = chain.iconBounds (i);
            check (eye.getRight() < cross.getX(), "the eye and the x of " + board[i] + " do not touch");
            check (cross.getY() >= 0.0f && icon.getX() - eye.getX() < 20.0f && cross.getRight() - icon.getRight() < 20.0f, "both sit at the corners of " + board[i]);

            chain.mouseMove (mouse (chain, icon.getCentre(), icon.getCentre()));
            chain.mouseMove (mouse (chain, cross.getCentre(), cross.getCentre()));
            check (chain.getTooltip().startsWith ("Remove"), "x of " + board[i] + ": " + chain.getTooltip());
            chain.mouseMove (mouse (chain, eye.getCentre(), eye.getCentre()));
            check (chain.getTooltip().startsWith ("Show"), "eye of " + board[i] + ": " + chain.getTooltip());
        }
    }
}

/** Amps stand together in a frame in the row and move as one. */
void ampsInTheRow()
{
    barulheira::Plugin plugin (noPresets());
    plugin.setBoard ({ "aperto", "amps", "neblina" });
    plugin.setAmp (1, "vidro");
    Editor editor (plugin);
    auto& chain = editor.chain;
    const auto order = [&] { plugin.dispatchPendingMessages(); return plugin.getBoard().getOrder().joinIntoString (","); };
    const auto icon = [&] (int i) { return chain.iconBounds (i).getCentre(); };
    const auto press = [&] (juce::Point<float> from, juce::Point<float> to) { drag (chain, chain, chain, from, to); };
    const auto isOn = [&] (const juce::String& id) { return *plugin.params.getRawParameterValue (id + "_on") > 0.5f; };

    // Icons now: Aperto, Trovoada, Vidro, Neblina.
    const auto frame = chain.frameBounds();
    check (frame.contains (chain.iconBounds (1)) && frame.contains (chain.iconBounds (2)), "the frame holds both amps");
    check (! frame.intersects (chain.iconBounds (0)) && ! frame.intersects (chain.iconBounds (3)), "and no pedal");

    press (icon (1), icon (0).translated (-60.0f, 0.0f));
    check (order() == "amps,aperto,neblina", "dragging one amp moves them all: " + order());
    const auto edge = chain.frameBounds().getTopLeft().translated (3.0f, chain.frameBounds().getHeight() - 4.0f);
    press (edge, icon (3).translated (200.0f, 0.0f));
    check (order() == "aperto,neblina,amps", "so does dragging the frame: " + order());
    press (icon (0), icon (2));
    check (order() == "neblina,aperto,amps" || order() == "neblina,amps,aperto", "a pedal never ends up between two amps: " + order());
    plugin.setBoard ({ "aperto", "amps", "neblina" });
    order();

    press (icon (1), icon (1));
    check (! isOn ("amp1") && isOn ("amp2"), "a click switches one amp");
    press (icon (1), icon (1));
    check (isOn ("amp1"), "and on again");

    const auto button = [&] (juce::Rectangle<float> (barulheira::ChainBar::*bounds) (int) const, int index)
    {
        chain.mouseMove (mouse (chain, icon (index), icon (index)));
        const auto at = (chain.*bounds) (index).getCentre();
        press (at, at);
    };
    button (&barulheira::ChainBar::showBounds, 1);
    check (editor.rig.isVisible() && editor.sections.getButton (barulheira::Section::amps).getToggleState(), "the eye goes to the amps");
    button (&barulheira::ChainBar::removeBounds, 1);
    check (order() == "aperto,amps,neblina" && plugin.getAmps().get()[0].amp.isEmpty() && plugin.getAmps().get()[1].amp == "vidro", "x takes one amp out");
    button (&barulheira::ChainBar::removeBounds, 1);
    check (order() == "aperto,neblina" && chain.frameBounds().isEmpty(), "with the last amp their place goes too: " + order());
}

/** A column for each slot. On the page of the cabinets only for slots with an amp. */
void ampPages()
{
    using barulheira::Section;
    barulheira::Plugin plugin (noPresets());
    Editor editor (plugin);
    auto& rig = editor.rig;

    const auto checkPage = [&] (Section section, const juce::String& what)
    {
        plugin.dispatchPendingMessages();
        editor.setSection (section);
        const auto page = " of the " + juce::String (section == Section::amps ? "amps, " : "cabinets, ") + what;
        const auto& amps = plugin.getAmps().get();

        for (int slot = 0; slot < AmpRig::slots; ++slot)
        {
            const auto wanted = section == Section::amps || amps[(size_t) slot].amp.isNotEmpty();
            const auto picture = rig.pictureBounds (slot);
            const auto list = rig.getList (slot).getBounds().toFloat();
            check (rig.getList (slot).isVisible() == wanted && picture.isEmpty() != wanted, "slot " + juce::String (slot) + (wanted ? " has a column" : " has no column") + page);

            if (! wanted)
                continue;

            check (rig.getLocalBounds().toFloat().contains (picture) && rig.getLocalBounds().toFloat().contains (list), "slot " + juce::String (slot) + " is on the page" + page);
            check (picture.getBottom() < list.getY(), "the list is below the picture" + page);
        }

        if (rig.getList (0).isVisible() && rig.getList (1).isVisible())
            check (rig.pictureBounds (0).getRight() < rig.pictureBounds (1).getX() && rig.getList (0).getRight() < rig.getList (1).getX(), "the first is left of the second" + page);

        // Nothing covers anything else.
        std::vector<juce::Component*> parts;
        for (auto* child : rig.getChildren())
            if (child->isVisible() && dynamic_cast<PedalView*> (child) == nullptr)
                parts.push_back (child);
        for (auto* a : parts)
        {
            check (rig.getLocalBounds().contains (a->getBounds()), "every control is on the page" + page);
            for (auto* b : parts)
                check (a == b || ! a->getBounds().intersects (b->getBounds()), "controls do not overlap" + page);
        }
    };
    const auto checkPages = [&] (const juce::String& what) { checkPage (Section::cabs, what); checkPage (Section::amps, what); };

    checkPages ("one amp");
    check (rig.getAmp (0) != nullptr && rig.getAmp (1) == nullptr, "a new project shows its amp");
    check (rig.getList (0).getButtonText() == "Trovoada" && rig.getList (1).getButtonText() == "Empty", "the lists tell what is loaded");
    check (rig.pictureBounds (1).getWidth() < 0.5f * rig.pictureBounds (0).getWidth(), "the empty slot is small");

    plugin.setAmp (1, "trovoada");
    checkPages ("two amps");
    check (rig.getAmp (1) != nullptr, "an amp that was added appears");
    check (juce::approximatelyEqual (rig.pictureBounds (0).getWidth(), rig.pictureBounds (1).getWidth()), "two amps are equally large");

    // Both amps work.
    for (int slot = 0; slot < AmpRig::slots; ++slot)
    {
        const auto own = AmpRig::slotID (slot), other = AmpRig::slotID (1 - slot);
        const auto value = [&plugin] (const juce::String& id) { return plugin.params.getRawParameterValue (id)->load(); };
        auto* amp = rig.getAmp (slot);
        auto knobs = 0, toggles = 0;

        for (auto* child : amp->getChildren())
        {
            check (amp->body().contains (child->getBounds().toFloat().getCentre()), "control is on the amp");
            knobs += dynamic_cast<barulheira::Knob*> (child) != nullptr;

            if (auto* toggle = dynamic_cast<barulheira::Toggle*> (child))
            {
                ++toggles;
                if (toggle->getTitle() == AmpRig::slotName (slot) + " On")
                {
                    toggle->setToggleState (false, juce::sendNotificationSync);
                    check (value (own + "_on") < 0.5f && value (other + "_on") > 0.5f, "Power switches the slot");
                    toggle->setToggleState (true, juce::sendNotificationSync);
                }
            }
            if (auto* knob = dynamic_cast<barulheira::Knob*> (child); knob != nullptr && knob->getTitle().endsWith ("Presence"))
            {
                const auto before = value (other + "_trovoada_presence");
                knob->setValue (81.0 + slot, juce::sendNotificationSync);
                checkNear (value (own + "_trovoada_presence"), 81.0 + slot, 0.5, "a knob of " + own);
                checkNear (value (other + "_trovoada_presence"), before, 0.01, "leaves the other amp alone");
            }
        }
        check (knobs == 6 && toggles == 2, "six knobs and two switches");
    }

    check (rig.getList (0).isVisible() && plugin.getAmps().getWiring() == AmpRig::Wiring::series, "in mono two amps are in a row");
    editor.bottom.stereo.onClick();
    check (plugin.getAmps().getWiring() == AmpRig::Wiring::sides, "the stereo button puts them side by side");
    editor.bottom.mono.onClick();
    check (plugin.getAmps().getWiring() == AmpRig::Wiring::series, "and the mono button in a row again");

    plugin.setCab (1, {});
    checkPage (Section::cabs, "two amps");
    check (rig.getList (0).getButtonText() == "4x12 Vintage 30" && rig.getList (1).getButtonText() == "No cabinet", "the lists tell which cabinet is loaded");

    // The second amp stays in its slot when the first goes.
    plugin.setAmp (0, {});
    checkPages ("only the second amp");
    check (rig.getAmp (0) == nullptr && rig.getAmp (1) != nullptr, "an amp that was removed is gone");
    plugin.setAmp (1, {});
    checkPages ("no amp");
}

void bottomBar()
{
    barulheira::Plugin plugin (noPresets());
    Editor editor (plugin);
    auto& bar = editor.bottom;
    const auto isMono = [&plugin] { return *plugin.params.getRawParameterValue ("mono") > 0.5f; };

    check (isMono() && bar.mono.getToggleState() && ! bar.stereo.getToggleState(), "starts in mono");
    bar.mono.onClick();
    check (isMono(), "clicking mono again changes nothing");
    bar.stereo.onClick();
    check (! isMono() && ! bar.mono.getToggleState() && bar.stereo.getToggleState(), "stereo");
    bar.mono.onClick();
    check (isMono() && bar.mono.getToggleState(), "and back");

    bar.tuner.onClick();
    check (editor.tuner.isVisible() && bar.tuner.getToggleState(), "the fork opens the tuner");
    bar.tuner.onClick();
    check (! editor.tuner.isVisible() && ! bar.tuner.getToggleState(), "and closes it");
    check (bar.stereo.getRight() < Editor::baseWidth / 3, "everything stands at the left");
}

void editorChecks (double)
{
    layout();
    sizes();
    controlsMoveParameters();
    changingTheBoard();
    chainWithEverything();
    ampsInTheRow();
    ampPages();
    scrolling();
    leverSwitch();
    tunerWindow();
    sections();
    rowButtons();
    bottomBar();
}

bool savePng (juce::Component& c, const juce::File& file)
{
    const auto image = c.createComponentSnapshot (c.getLocalBounds());
    file.deleteFile();
    juce::FileOutputStream stream (file);
    std::cout << file.getFullPathName() << " " << image.getWidth() << "x" << image.getHeight() << std::endl;
    return juce::PNGImageFormat().writeImageToStream (image, stream);
}
}

std::vector<TestGroup> editorTests()
{
    return { { "Editor", {}, editorChecks } };
}

int saveScreenshots (const juce::File& folder)
{
    folder.createDirectory();
    auto ok = true;

    // Something to see on the meters.
    Rig rig ({}, 48000.0, 2, 512, { { "aperto_boost_on", 1.0f }, { "crista_on", 1.0f }, { "pelo_on", 1.0f }, { "turbina_on", 1.0f }, { "espiral_on", 1.0f }, { "abismo_on", 1.0f }, { "quimera_on", 1.0f }, { "ferrugem_on", 1.0f }, { "enxame_on", 1.0f }, { "saudade_on", 1.0f }, { "neblina_on", 1.0f }, { "neblina_shimmer", 30.0f }, { "feitio_on", 1.0f }, { "gate_on", 1.0f }, { "doubler_on", 1.0f }, { "output", -14.0f } });
    auto& plugin = rig.plugin;
    const auto play = [&rig] { auto audio = sine (48000.0, 2, 0.4, 110.4, -14.0); rig.run (audio); };

    for (const auto scale : { 0.5f, 1.0f, 1.5f })
    {
        plugin.setUiScale (scale);
        play();
        Editor editor (plugin);
        ok = ok && savePng (editor, folder.getChildFile ("board_" + juce::String (juce::roundToInt (scale * 100.0f)) + ".png"));
    }

    plugin.setUiScale (1.0f);
    {
        // All pedals, a part at a time.
        Editor editor (plugin);
        for (int page = 1; page <= 8; ++page)
        {
            ok = ok && savePng (editor, folder.getChildFile ("board_page_" + juce::String (page) + ".png"));
            if (! editor.board.getArrow (1).isVisible())
                break;
            for (int i = 0; i < 3; ++i)
                editor.board.step (1), editor.board.finishMoving();
        }
    }
    {
        Editor editor (plugin);
        editor.setTunerOpen (true);
        play();
        editor.refresh();
        editor.refresh();
        ok = ok && savePng (editor, folder.getChildFile ("tuner.png"));
    }

    {
        Editor editor (plugin);
        const auto spot = editor.chain.iconBounds (9).getCentre();
        editor.chain.mouseMove (mouse (editor.chain, spot, spot));
        ok = ok && savePng (editor, folder.getChildFile ("row.png"));
    }

    {
        // Every amp with its cabinet, alone and with the one that follows it in the list.
        const auto& types = barulheira::ampTypes();

        for (size_t i = 0; i < types.size(); ++i)
        {
            for (const auto* kind : { "", "_pair" })
            {
                plugin.setAmps ({});
                plugin.setAmp (0, types[i].id);
                if (kind[0] != 0)
                    plugin.setAmp (1, types[(i + 1) % types.size()].id);
                plugin.dispatchPendingMessages();
                Editor editor (plugin);
                editor.setSection (barulheira::Section::amps);
                ok = ok && savePng (editor, folder.getChildFile ("amp_" + types[i].id + kind + ".png"));
                editor.setSection (barulheira::Section::cabs);
                ok = ok && savePng (editor, folder.getChildFile ("cab_" + types[i].id + kind + ".png"));
            }
        }

        plugin.setAmps (AmpRig::ofNewProject());
        plugin.dispatchPendingMessages();
    }

    for (const auto scale : { 0.5f, 1.0f, 1.5f })
    {
        const auto name = [scale] (const char* page) { return juce::String (page) + "_" + juce::String (juce::roundToInt (scale * 100.0f)) + ".png"; };
        plugin.setUiScale (scale);
        Editor editor (plugin);
        editor.setSection (barulheira::Section::amps);
        ok = ok && savePng (editor, folder.getChildFile (name ("amps")));
        editor.setSection (barulheira::Section::cabs);
        ok = ok && savePng (editor, folder.getChildFile (name ("cabs")));
        plugin.setAmp (1, "vidro");
        plugin.setCab (1, {});
        plugin.params.getParameter ("mono")->setValueNotifyingHost (0.0f);
        plugin.dispatchPendingMessages();
        ok = ok && savePng (editor, folder.getChildFile (name ("cabs_stereo")));
        editor.setSection (barulheira::Section::amps);
        ok = ok && savePng (editor, folder.getChildFile (name ("amps_stereo")));
        plugin.params.getParameter ("mono")->setValueNotifyingHost (1.0f);
        plugin.setAmp (1, {});
    }
    plugin.setUiScale (1.0f);

    for (const auto& board : { juce::StringArray(), juce::StringArray { "pelo" } })
    {
        plugin.setBoard (board);
        Editor editor (plugin);
        ok = ok && savePng (editor, folder.getChildFile ("board_with_" + juce::String (board.size()) + ".png"));
    }

    return ok ? 0 : 1;
}
