// The window: everything in its place at every size, and the mouse does what it should.

#include "Testing.h"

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
    visitAll (c, [&found] (juce::Component& each) { if (auto* view = dynamic_cast<PedalView*> (&each)) found.push_back (view); });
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
        check (pedals.size() == 15, "every pedal is shown" + where);
        std::map<juce::String, int> controls;

        for (auto* pedal : pedals)
        {
            for (auto* child : pedal->getChildren())
            {
                ++controls[pedal->getPedalID()];
                check (child->getWidth() > 20 && PedalView::body().contains (child->getBounds().toFloat().getCentre()), "control is on the box" + where);
            }

            const auto box = editor.getLocalArea (pedal, PedalView::body());
            const auto onScreen = editor.board.getScreenBounds().toFloat().expanded (1.0f).contains (box + editor.getScreenPosition().toFloat());
            check (onScreen == (pedal == pedals[0] || pedal == pedals[1] || pedal == pedals[2]), "the first three pedals fit the board, " + pedal->getPedalID() + where);
        }

        check (controls["aperto"] == 10 && controls["hairy"] == 13 && controls["crista"] == 6 && controls["fado"] == 5 && controls["bruto"] == 9
                   && controls["turbina"] == 4 && controls["espiral"] == 7 && controls["ferrugem"] == 5 && controls["abismo"] == 5 && controls["deriva"] == 8 && controls["enxame"] == 12 && controls["eterno"] == 6
                   && controls["saudade"] == 6 && controls["neblina"] == 10 && controls["feitio"] == 16, "every control is there" + where);
    }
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

    check (knobs == 6 + 7 + 4 + 3 + 7 + 4 + 2 + 4 + 3 + 8 + 9 + 3 + 3 + 6 + 8 + 2, "every knob is connected, found " + juce::String (knobs));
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

    check (shown() == "aperto,abismo,crista,fado,ferrugem,bruto,hairy,enxame,turbina,espiral,deriva,eterno,saudade,neblina,feitio", "pedals are shown in order");
    plugin.setBoard ({ "aperto", "hairy" });
    check (shown() == "aperto,hairy", "taking pedals off leaves the others in order");

    // On the board: take Aperto by its edge and move it past Hairy.
    auto* aperto = pedalsOf (editor)[0];
    const auto grip = editor.board.getLocalPoint (aperto, PedalView::body().getTopLeft().translated (6.0f, 6.0f));
    drag (editor.board, *aperto, editor.board, grip, grip.translated (330.0f, 0.0f));
    check (order() == "hairy,aperto" && shown() == "hairy,aperto", "dragging a pedal changes the order: " + order());

    // In the chain bar, which has room for every pedal there is.
    const auto icon = [&] (int i) { return editor.chain.iconBounds (i).getCentre(); };
    drag (editor.chain, editor.chain, editor.chain, icon (0), icon (1));
    check (order() == "aperto,hairy" && shown() == "aperto,hairy", "dragging an icon changes the order: " + order());

    const auto click = [&] (juce::Point<float> p) { drag (editor.chain, editor.chain, editor.chain, p, p); };
    click (icon (0));
    check (*plugin.params.getRawParameterValue ("aperto_on") < 0.5f, "clicking an icon switches the pedal off");
    click (icon (0));
    check (*plugin.params.getRawParameterValue ("aperto_on") > 0.5f, "and on again");

    click (editor.chain.removeBounds (0).getCentre());
    check (order() == "hairy" && shown() == "hairy", "x removes a pedal");
    click (editor.chain.removeBounds (0).getCentre());
    check (order().isEmpty() && shown().isEmpty(), "the last one can be removed too");
    plugin.setBoard ({ "hairy", "aperto" });
    check (shown() == "hairy,aperto", "pedals added by a preset or project appear");
}

/** The chain bar has room for every pedal, beside the name on its left. */
void chainWithEveryPedal()
{
    barulheira::Plugin plugin (noPresets());
    Editor editor (plugin);
    const auto count = plugin.getBoard().getOrder().size();
    check (editor.chain.iconBounds (0).getX() > 160.0f + 60.0f, "the first icon and IN leave the name free");
    check (editor.chain.iconBounds (count).getRight() < (float) Editor::baseWidth - 60.0f, "the + button and OUT are inside the window");

    for (int i = 0; i < count; ++i)
        check (editor.chain.iconBounds (i + 1).getX() - editor.chain.iconBounds (i).getRight() > 18.0f, "names under the icons have room");
}

/** With more pedals than fit, the row moves one pedal at a time. */
void scrolling()
{
    barulheira::Plugin plugin (noPresets());
    plugin.setBoard ({ "aperto", "crista", "fado", "bruto", "hairy" });
    Editor editor (plugin);
    auto& board = editor.board;
    const auto leftEdge = [&] (int index) { board.finishMoving(); return board.getLocalArea (pedalsOf (editor)[(size_t) index], PedalView::body()).getX(); };
    const auto arrows = [&] { return std::pair { board.getArrow (-1).isVisible(), board.getArrow (1).isVisible() }; };
    const auto start = leftEdge (0);

    check (arrows() == std::pair { false, true }, "at the start there is only an arrow to the right");
    board.getArrow (1).onClick();
    checkNear (leftEdge (1), start, 1.0, "the right arrow brings the second pedal to the left side");
    check (arrows() == std::pair { true, true }, "in the middle there are two arrows");
    board.getArrow (1).onClick();
    checkNear (leftEdge (2), start, 1.0, "again, and the third pedal is there");
    check (arrows() == std::pair { true, false }, "at the end there is only an arrow to the left");
    board.getArrow (1).onClick();
    checkNear (leftEdge (2), start, 1.0, "the end is the end");
    checkNear (board.getWidth() - (leftEdge (4) + PedalView::body().getWidth()), start, 1.5, "the last pedal stands as far from the side as the first did");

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

    // A pedal held against the right side pulls the row along, until it is the last one.
    auto* aperto = pedalsOf (editor)[0];
    const auto grip = board.getLocalPoint (aperto, PedalView::body().getTopLeft().translated (6.0f, 6.0f));
    const juce::Point<float> edge ((float) board.getWidth() - 2.0f, grip.y);
    const auto event = [&] (juce::Point<float> p) { return mouse (*aperto, aperto->getLocalPoint (&board, p), aperto->getLocalPoint (&board, grip)); };
    board.mouseDown (event (grip));
    board.mouseDrag (event (edge));
    for (int i = 0; i < 120; ++i)
        board.moveOn();
    board.mouseUp (event (edge));
    check (plugin.getBoard().getOrder().joinIntoString (",") == "crista,fado,bruto,hairy,aperto", "dragging to the side reaches the far end: " + plugin.getBoard().getOrder().joinIntoString (","));

    // Pedals that appear come into view, and with three there is nothing to scroll.
    plugin.dispatchPendingMessages();
    plugin.setBoard ({ "crista", "fado", "bruto" });
    plugin.dispatchPendingMessages();
    checkNear (leftEdge (0), start, 1.0, "three pedals fill the board");
    check (arrows() == std::pair { false, false }, "three pedals need no arrows");
    plugin.setBoard ({ "crista", "fado", "bruto", "hairy" });
    plugin.dispatchPendingMessages();
    checkNear (board.getWidth() - (leftEdge (3) + PedalView::body().getWidth()), start, 1.5, "a pedal that was added is in view");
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

void editorChecks (double)
{
    layout();
    controlsMoveParameters();
    changingTheBoard();
    chainWithEveryPedal();
    scrolling();
    leverSwitch();
    tunerWindow();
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
    Rig rig ({}, 48000.0, 2, 512, { { "aperto_boost_on", 1.0f }, { "crista_on", 1.0f }, { "hairy_on", 1.0f }, { "turbina_on", 1.0f }, { "espiral_on", 1.0f }, { "abismo_on", 1.0f }, { "ferrugem_on", 1.0f }, { "enxame_on", 1.0f }, { "deriva_on", 1.0f }, { "eterno_on", 1.0f }, { "saudade_on", 1.0f }, { "neblina_on", 1.0f }, { "neblina_shimmer", 30.0f }, { "feitio_on", 1.0f }, { "gate_on", 1.0f }, { "doubler_on", 1.0f } });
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
        // All pedals, three at a time.
        Editor editor (plugin);
        for (int page = 1; page <= (int) (barulheira::pedalTypes().size() + 2) / 3; ++page)
        {
            ok = ok && savePng (editor, folder.getChildFile ("board_page_" + juce::String (page) + ".png"));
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

    for (const auto& board : { juce::StringArray(), juce::StringArray { "hairy" } })
    {
        plugin.setBoard (board);
        Editor editor (plugin);
        ok = ok && savePng (editor, folder.getChildFile ("board_with_" + juce::String (board.size()) + ".png"));
    }

    return ok ? 0 : 1;
}
