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
        check (pedals.size() == 2, "both pedals are shown" + where);
        std::map<juce::String, int> controls;

        for (auto* pedal : pedals)
        {
            for (auto* child : pedal->getChildren())
            {
                ++controls[pedal->getPedalID()];
                check (child->getWidth() > 20 && PedalView::body().contains (child->getBounds().toFloat().getCentre()), "control is on the box" + where);
            }

            const auto box = editor.getLocalArea (pedal, PedalView::body());
            check (editor.board.getScreenBounds().toFloat().expanded (1.0f).contains (box + editor.getScreenPosition().toFloat()), pedal->getPedalID() + " fits the board" + where);
        }

        check (controls["aperto"] == 10 && controls["hairy"] == 13, "every control is there" + where);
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

    check (knobs == 6 + 7 + 4, "every knob is connected, found " + juce::String (knobs));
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

    check (shown() == "aperto,hairy", "pedals are shown in order");

    // On the board: take Aperto by its edge and move it past Hairy.
    auto* aperto = pedalsOf (editor)[0];
    const auto grip = editor.board.getLocalPoint (aperto, PedalView::body().getTopLeft().translated (6.0f, 6.0f));
    drag (editor.board, *aperto, editor.board, grip, grip.translated (330.0f, 0.0f));
    check (order() == "hairy,aperto" && shown() == "hairy,aperto", "dragging a pedal changes the order: " + order());

    // In the chain bar.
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
    Rig rig ({}, 48000.0, 2, 512, { { "aperto_boost_on", 1.0f }, { "hairy_on", 1.0f }, { "gate_on", 1.0f }, { "doubler_on", 1.0f } });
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
