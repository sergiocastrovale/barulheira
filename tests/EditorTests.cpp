// The window: everything in its place at every size, and the mouse does what it should.

#include "Search.h"
#include "Look.h"
#include "NuvensLayout.h"
#include "AppTesting.h"

using barulheira::AmpRig;
using barulheira::DrumSong;
using barulheira::Editor;
using barulheira::Part;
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

/** Puts these pedals on the board and switches them on, and all others off. */
void setPedals (barulheira::Plugin& plugin, const juce::StringArray& ids)
{
    for (const auto& id : barulheira::Board::everyPedal())
        plugin.params.getParameter (id + "_on")->setValueNotifyingHost (ids.contains (id) ? 1.0f : 0.0f);

    plugin.setBoard (ids);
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

/** How many controls a pedal has, lights included. */
const std::map<juce::String, int> controlsOf { { "aperto", 16 }, { "abismo", 5 }, { "crista", 6 }, { "grito", 5 }, { "fagulha", 4 }, { "faisca", 5 }, { "rasga", 6 }, { "empurrao", 4 }, { "couteiro", 2 }, { "quimera", 5 }, { "fado", 5 }, { "demais", 3 }, { "dado", 4 }, { "triturador", 7 }, { "chefia", 7 }, { "quebra", 5 }, { "fabrica", 7 }, { "brasa", 5 }, { "ferrugem", 4 }, { "serra", 6 }, { "careta", 3 }, { "torto", 3 }, { "birra", 2 }, { "miau", 7 }, { "campainha", 5 }, { "pedrinha", 4 }, { "noventa", 2 }, { "remoinho", 6 }, { "coro", 4 }, { "mare", 7 }, { "alicerce", 9 }, { "bruto", 9 }, { "mofo", 4 }, { "pelo", 13 }, { "impulso", 4 }, { "labareda", 6 }, { "catavento", 7 }, { "conjunto", 10 }, { "joia", 2 }, { "gravidade", 8 }, { "lembra", 7 }, { "cola", 5 },
                                               { "dezena", 13 }, { "bisturi", 13 }, { "microbio", 12 }, { "enxame", 12 }, { "turbina", 4 }, { "ciclone", 5 }, { "amor", 5 }, { "dimensao", 7 }, { "espiral", 7 }, { "saudade", 7 }, { "orbita", 16 }, { "vaivem", 6 }, { "beira", 34 }, { "repete", 9 }, { "sosia", 45 }, { "nuvens", 19 }, { "neblina", 10 }, { "feitio", 17 } };

/** Choices that a pedal or an amp only has in its menu, because the real one has no control for them on its front. */
bool isInMenu (const barulheira::Plugin& plugin, const juce::String& parameter)
{
    for (const auto& type : barulheira::pedalTypes())
        for (const auto& choice : plugin.getBoard().find (type.id)->createLayout().choices)
            if (parameter == type.id + "_" + choice.control)
                return true;

    for (const auto& type : barulheira::ampTypes())
        for (const auto& choice : type.createLayout().choices)
            for (int slot = 0; slot < AmpRig::slots; ++slot)
                if (parameter == AmpRig::slotID (slot) + "_" + type.id + "_" + choice.control)
                    return true;

    return false;
}

/** Lets time pass for everything that moves. */
void runTimers (int milliseconds)
{
    for (const auto end = juce::Time::getMillisecondCounter() + (juce::uint32) milliseconds; juce::Time::getMillisecondCounter() < end; juce::Thread::sleep (5))
        juce::Timer::callPendingTimersSynchronously();
}

/** One of the window sizes. */
void setScale (barulheira::Plugin& plugin, float scale)
{
    const auto found = std::find (Editor::scales.begin(), Editor::scales.end(), scale);
    jassert (found != Editor::scales.end());
    plugin.setWindowSize ((barulheira::WindowSize) (found - Editor::scales.begin()));
}

/** A screen on which every size fits, whatever the computer of the test has. */
constexpr juce::Point<int> largeScreen { 3440, 1440 };

/** Where the mouse reaches a control, in its parent. Artwork can go further. */
juce::Rectangle<int> clickableOf (juce::Component& control)
{
    juce::Rectangle<int> all;

    for (auto y = 0; y < control.getHeight(); y += 2)
        for (auto x = 0; x < control.getWidth(); x += 2)
            if (control.hitTest (x, y))
                all = all.isEmpty() ? juce::Rectangle<int> (x, y, 2, 2) : all.getUnion ({ x, y, 2, 2 });

    return all + control.getPosition();
}

//==============================================================================
void layout()
{
    barulheira::Plugin plugin (noPresets());
    setPedals (plugin, barulheira::Board::everyPedal());

    for (const auto scale : Editor::scales)
    {
        setScale (plugin, scale);
        Editor editor (plugin);
        const auto where = " at " + juce::String (juce::roundToInt (scale * 100.0f)) + "%";
        checkNear (editor.getWidth(), Editor::baseWidth * scale, 1.0, "window width" + where);
        checkNear (editor.getHeight(), Editor::baseHeight * scale, 1.0, "window height" + where);
        checkNear (Editor::scaleOf (editor.getShownSize()), scale, 0.0, "with its pictures" + where);

        const auto pedals = pedalsOf (editor);
        check (pedals.size() == barulheira::pedalTypes().size(), "every pedal is shown" + where);
        std::map<juce::String, int> controls;
        auto shown = 0;

        for (auto* pedal : pedals)
        {
            for (auto* child : pedal->getChildren())
            {
                ++controls[pedal->getPedalID()];
                auto clicked = false, inside = false;
                child->getInterceptsMouseClicks (clicked, inside);
                // A plug beside the box can be clicked where its cable comes in.
                const auto place = dynamic_cast<barulheira::PaintedSwitch*> (child) != nullptr ? clickableOf (*child) : child->getBounds();
                // Nobody has to hit a lamp.
                check (place.getWidth() > (clicked ? 20 : 8) && pedal->body().contains (place.toFloat().getCentre()),
                       "control " + juce::String (pedal->getIndexOfChildComponent (child)) + " of " + pedal->getPedalID() + " is on the box" + where);
            }

            const auto box = editor.getLocalArea (pedal, pedal->body());
            const auto onScreen = editor.board.getScreenBounds().toFloat().expanded (1.0f).contains (box + editor.getScreenPosition().toFloat());
            check (! onScreen || pedals[(size_t) shown] == pedal, "the board starts with the first pedal and leaves none out, " + pedal->getPedalID() + where);
            shown += onScreen ? 1 : 0;
        }

        check (shown >= 2, "the first pedals fit the board" + where);

        for (const auto& [id, count] : controlsOf)
            check (controls[id] == count, "every control of " + id + " is there" + where + ", found " + juce::String (controls[id]));
    }

    // What only the menu of a pedal shows.
    for (const auto& type : barulheira::pedalTypes())
        for (const auto& choice : plugin.getBoard().find (type.id)->createLayout().choices)
            check (dynamic_cast<juce::AudioParameterChoice*> (plugin.params.getParameter (type.id + "_" + choice.control)) != nullptr, choice.title + " of " + type.name + " is a choice");
}

/** One height. Each pedal is as wide as the real one that it looks like, and may be lower. */
void sizes()
{
    barulheira::Plugin plugin (noPresets());
    setPedals (plugin, barulheira::Board::everyPedal());
    Editor editor (plugin);
    std::map<juce::String, juce::Rectangle<float>> boxes;
    for (auto* pedal : pedalsOf (editor))
    {
        const auto id = pedal->getPedalID();
        boxes[id] = pedal->body();
        const auto children = pedal->getChildren();
        check (std::any_of (children.begin(), children.end(), [] (auto* child) { return dynamic_cast<barulheira::PaintedSwitch*> (child) != nullptr || dynamic_cast<barulheira::Treadle*> (child) != nullptr; }),
               id + " has the switches of a real one");
    }

    const auto shape = [&boxes] (const juce::String& id) { return boxes[id].getWidth() / boxes[id].getHeight(); };
    check (shape ("bruto") < 0.6f && shape ("abismo") < 0.6f && shape ("quimera") > 1.2f && shape ("dezena") > 1.2f, "real pedals have their own shape");

    for (const auto& [id, box] : boxes)
    {
        const auto lower = boxes["abismo"].getHeight() - box.getHeight();
        check (lower > -0.01f && lower < 0.5f * box.getHeight(), id + " is as high as the others, or a little lower");
    }
}

/** Like visitAll(), also with the other jobs of the knob that has four. */
void forEveryJob (Editor& editor, const std::function<void (juce::Component&)>& visit)
{
    barulheira::PaintedSwitch* next = nullptr;
    visitAll (editor, [&next] (juce::Component& c)
    {
        if (auto* button = dynamic_cast<barulheira::PaintedSwitch*> (&c); button != nullptr && button->getTitle() == "Nuvens Blend Knob")
            next = button;
    });

    for (int job = 0; job < 4; ++job)
    {
        visitAll (editor, visit);
        if (next == nullptr)
            return;
        next->onClick();
    }
}

void controlsMoveParameters()
{
    barulheira::Plugin plugin (noPresets());
    setPedals (plugin, barulheira::Board::everyPedal());
    Editor editor (plugin);
    juce::StringArray titles;

    forEveryJob (editor, [&] (juce::Component& c)
    {
        // It goes through its choices with every push.
        if (auto* button = dynamic_cast<barulheira::PaintedSwitch*> (&c); button != nullptr && ! button->getClickingTogglesState())
            titles.add (button->getTitle());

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
            titles.add (title);
        }
    });

    // One of several buttons is named after the parameter and the choice it stands for.
    const auto hasButtons = [&titles] (const juce::String& name) { return std::any_of (titles.begin(), titles.end(), [start = name + " "] (const juce::String& title) { return title.startsWith (start); }); };

    // What is not a switch has a knob, a slider, a lever or buttons.
    for (const auto& type : barulheira::pedalTypes())
        for (auto* p : plugin.getParameters())
            if (auto* parameter = dynamic_cast<juce::RangedAudioParameter*> (p); parameter != nullptr && parameter->getParameterID().startsWith (type.id + "_") && dynamic_cast<juce::AudioParameterBool*> (p) == nullptr)
                check (titles.contains (parameter->getName (64)) || hasButtons (parameter->getName (64)) || isInMenu (plugin, parameter->getParameterID()), parameter->getName (64) + " has a control");
}

/** The treadle of a wah, and the switch under its toe. */
void treadles()
{
    barulheira::Plugin plugin (noPresets());
    setPedals (plugin, { "birra" });
    Editor editor (plugin);
    auto* pedal = pedalsOf (editor).front();
    auto* position = plugin.params.getParameter ("birra_pedal");
    const auto picture = [&] (float at)
    {
        position->setValueNotifyingHost (at);
        plugin.dispatchPendingMessages();
        return pedal->createComponentSnapshot (pedal->getLocalBounds(), true, 1.0f, juce::SoftwareImageType());
    };
    const auto change = [] (const juce::Image& a, const juce::Image& b)
    {
        int pixels = 0;
        for (int y = 0; y < a.getHeight(); ++y)
            for (int x = 0; x < a.getWidth(); ++x)
                pixels += std::abs (a.getPixelAt (x, y).getBrightness() - b.getPixelAt (x, y).getBrightness()) > 0.05f ? 1 : 0;
        return pixels;
    };
    const auto heel = picture (0.0f), toe = picture (1.0f);
    check (change (heel, toe) > 2000, "the treadle moves");
    check (change (heel, picture (0.0f)) == 0, "and comes back");

    for (auto* child : pedal->getChildren())
    {
        if (dynamic_cast<barulheira::Treadle*> (child) != nullptr)
            check (pedal->body().expanded (1.0f).contains (child->getBounds().toFloat()) && child->getHeight() > 300, "one can take it anywhere");
        else if (auto* button = dynamic_cast<barulheira::ToeSwitch*> (child))
        {
            check (pedal->getComponentAt (button->getBounds().getCentre()) == button, "the switch lies in front of it");
            button->setToggleState (false, juce::sendNotificationSync);
            break;
        }
    }

    plugin.dispatchPendingMessages();
    check (plugin.params.getRawParameterValue ("birra_on")->load() < 0.5f, "the toe switches it off");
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

    check (shown().isEmpty(), "a new project has no pedals");
    setPedals (plugin, barulheira::Board::everyPedal());
    check (shown() == barulheira::Board::everyPedal().joinIntoString (","), "pedals are shown in order");
    plugin.setBoard ({ "aperto", "pelo" });
    check (shown() == "aperto,pelo", "taking pedals off leaves the others in order");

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
    const auto power = [&]
    {
        editor.chain.mouseMove (mouse (editor.chain, icon (0), icon (0)));      // the buttons only come up under the mouse
        click (editor.chain.powerBounds (0).getCentre());
    };
    power();
    check (*plugin.params.getRawParameterValue ("aperto_on") < 0.5f, "its power button switches the pedal off");
    editor.refresh();
    check (order() == "aperto,pelo" && shown() == "aperto,pelo", "and it stays where it is: " + shown());
    click (icon (0));
    check (editor.chain.getTooltip().startsWith ("Click to show") && *plugin.params.getRawParameterValue ("aperto_on") < 0.5f, "clicking the icon goes to it without switching it on: " + editor.chain.getTooltip());
    power();
    check (*plugin.params.getRawParameterValue ("aperto_on") > 0.5f, "and on again");
    editor.refresh();
    check (shown() == "aperto,pelo", "in the same place");

    // The same from anywhere: a footswitch, a scene, the DAW.
    for (const auto* id : { "pelo_on", "aperto_on" })
        plugin.params.getParameter (id)->setValueNotifyingHost (0.0f);
    editor.refresh();
    check (order() == "aperto,pelo" && shown() == "aperto,pelo", "with all of them off they are still there");
    for (const auto* id : { "pelo_on", "aperto_on" })
        plugin.params.getParameter (id)->setValueNotifyingHost (1.0f);
    editor.refresh();
    check (shown() == "aperto,pelo", "and so they are when they are on again");

    click (editor.chain.removeBounds (0).getCentre());
    check (order() == "pelo" && shown() == "pelo", "x removes a pedal");
    click (editor.chain.removeBounds (0).getCentre());
    check (order().isEmpty() && shown().isEmpty(), "the last one can be removed too");
    plugin.setBoard ({ "pelo", "aperto" });
    check (shown() == "pelo,aperto", "pedals added by a preset or project appear");

    plugin.setAmp (0, "marechal_800_2203");
    setPedals (plugin, { "amps", "saudade" });
    editor.refresh();
    editor.chain.addPedal ("fado");
    check (order() == "fado,amps,saudade" && shown() == "fado,saudade", "a new pedal goes to its place, switched on: " + order());
    editor.refresh();
    plugin.history.undo();
    check (order() == "amps,saudade" && *plugin.params.getRawParameterValue ("fado_on") < 0.5f, "one undo takes it away again");
}

/** The chain bar has room for every pedal and all amps, over the full width. */
void chainWithEverything()
{
    barulheira::Plugin plugin (noPresets());
    for (int slot = 0; slot < AmpRig::slots; ++slot)
        plugin.setAmp (slot, "marechal_800_2203");
    plugin.setBoard (barulheira::Board::withAmps (barulheira::Board::everyPedal()));

    Editor editor (plugin);
    const auto count = plugin.getBoard().getOrder().size() + AmpRig::slots - 1, last = count - 1;
    const auto left = editor.chain.iconBounds (0).getX(), right = (float) Editor::baseWidth - editor.chain.iconBounds (last).getRight();
    check (left > 66.0f && left < 100.0f, "the row starts beside IN");
    check (editor.chain.overflow() > 0.0f || (right > 66.0f && right < 100.0f), "and ends beside OUT, if everything fits");

    // Every name has room of its own, below its icon.
    for (int i = 0; i + 1 < count; ++i)
        check (editor.chain.nameBounds (i).getRight() <= editor.chain.nameBounds (i + 1).getX() + 0.01f, "names do not touch, " + juce::String (i));

    check (editor.bottom.getY() == editor.chain.getBottom() && editor.name.getY() == editor.bottom.getBottom() && editor.name.getBottom() == Editor::baseHeight, "the bottom bar is below the row, and the name is last");

    // More than fits: the row scrolls, and what is out of sight cannot be hit.
    const auto width = (float) editor.chain.getWidth(), before = editor.chain.iconBounds (0).getX();
    check (editor.chain.overflow() > 0.0f && editor.chain.iconBounds (last).getX() > width - 66.0f, "the end of a long row is out of sight");
    juce::MouseWheelDetails wheel {};
    wheel.deltaY = -10.0f;
    editor.chain.mouseWheelMove (mouse (editor.chain, {}, {}), wheel);
    check (juce::approximatelyEqual (editor.chain.iconBounds (0).getX(), before - editor.chain.overflow()), "the wheel goes to the end of the row");
    check (editor.chain.iconBounds (last).getRight() < width - 62.0f, "where the last one can be seen");
    const juce::Point<float> arrow { 35.0f, editor.chain.iconBounds (0).getCentreY() };
    drag (editor.chain, editor.chain, editor.chain, arrow, arrow);
    const auto stepped = editor.chain.iconBounds (0).getX();
    check (stepped > before - editor.chain.overflow() && plugin.getBoard().getOrder().size() + AmpRig::slots - 1 == count, "the arrow goes back a little and switches nothing");
    editor.chain.reveal (0);
    check (juce::approximatelyEqual (editor.chain.iconBounds (0).getX(), before), "and back at the start");
}

/** Close together, however wide they are. The amps count as one, with their frame. */
void chainSpacing()
{
    barulheira::Plugin plugin (noPresets());
    std::map<juce::String, float> gapOf;

    for (const auto& [name, board] : { std::pair { "two slim ones", juce::StringArray { "turbina", "birra" } }, { "slim and wide", { "turbina", "pelo", "birra", "remoinho", "fado" } },
                                       { "with amps", { "aperto", "turbina", "amps", "neblina", "birra" } }, { "all", barulheira::Board::withAmps (barulheira::Board::everyPedal()) } })
    {
        plugin.setAmps ({});
        setPedals (plugin, board);
        if (board.contains ("amps"))
            for (int slot = 0; slot < AmpRig::slots; ++slot)
                plugin.setAmp (slot, slot == 0 ? "marechal_800_2203" : "voz_30");
        plugin.setBoard (board);
        plugin.dispatchPendingMessages();

        for (const auto width : { Editor::baseWidth, 2200, largeScreen.x })
        {
            Editor editor (plugin);
            editor.setSize (width, 900);
            const auto& chain = editor.chain;
            const auto where = " in a row with " + juce::String (name) + " at " + juce::String (width);
            const auto frame = chain.frameBounds();
            const auto count = plugin.getBoard().getOrder().size() + (frame.isEmpty() ? 0 : AmpRig::slots - 1);     // of icons
            std::vector<juce::Rectangle<float>> boxes;
            for (int i = 0; i < count; ++i)
            {
                const auto icon = chain.iconBounds (i);
                if (! frame.contains (icon.getCentre()))
                    boxes.push_back (icon);
                else if (boxes.empty() || boxes.back() != frame)
                    boxes.push_back (frame);
            }

            for (size_t i = 1; i < boxes.size(); ++i)
                check (boxes[i].getX() - boxes[i - 1].getRight() > chain.getGap() - 0.01f && boxes[i].getX() - boxes[i - 1].getRight() < 45.0f, "space " + juce::String ((int) i) + where);
            check (chain.getGap() > 8.0f && chain.getGap() < 19.0f, "which is small: " + juce::String (chain.getGap()) + where);
            if (width == largeScreen.x && juce::String (name) != "all")      // that many have to scroll
                check (chain.overflow() <= 0.0f, "a large window has room for them" + where);
        }
    }
}

/** With fewer icons nothing scrolls. */
void chainThatFits()
{
    barulheira::Plugin plugin (noPresets());
    setPedals (plugin, { "fado", "bruto", "amps", "neblina" });
    Editor editor (plugin);
    const auto before = editor.chain.iconBounds (0);
    juce::MouseWheelDetails wheel {};
    wheel.deltaY = -10.0f;
    editor.chain.mouseWheelMove (mouse (editor.chain, {}, {}), wheel);
    check (editor.chain.overflow() <= 0.0f && editor.chain.iconBounds (0) == before, "a row that fits stays where it is");
}

/** With more pedals than fit, the row moves one pedal at a time. */
void scrolling()
{
    barulheira::Plugin plugin (noPresets());
    setPedals (plugin, { "fado", "bruto", "neblina", "pelo", "feitio" });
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
                    check (! board.getArrow (direction).isVisible() || ! board.getArrow (direction).getBounds().intersects (area), "arrow beside " + control->getTitle());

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
    setPedals (plugin, { "bruto", "crista", "fado", "turbina" });
    plugin.dispatchPendingMessages();
    check (leftEdge (0) > start - 1.0f, "four pedals fit the board");
    check (arrows() == std::pair { false, false }, "four pedals need no arrows");
    setPedals (plugin, { "bruto", "crista", "fado", "turbina", "pelo" });
    plugin.dispatchPendingMessages();
    checkNear (rightGap (4), start, 1.5, "a pedal that was added is in view");
}

/** The number on the digital delay is that of its knob, and there is none while it is off. */
void numberDisplay()
{
    barulheira::Plugin plugin (noPresets());
    setPedals (plugin, { "beira" });
    Editor editor (plugin);
    auto* pedal = pedalsOf (editor).front();
    const auto shown = [pedal]
    {
        pedal->refresh();
        for (auto* child : pedal->getChildren())
            if (auto* readout = dynamic_cast<barulheira::Readout*> (child))
                return readout->shown().value_or (-1);
        return -2;
    };

    auto &power = *plugin.params.getParameter ("beira_on"), &knob = *plugin.params.getParameter ("beira_delay");
    power.setValueNotifyingHost (1.0f);
    for (const auto text : { "341", "1", "1023" })
    {
        knob.setValueNotifyingHost (knob.getValueForText (text));
        check (juce::String (shown()) == text, "the delay shows " + juce::String (text) + ": " + juce::String (shown()));
    }

    power.setValueNotifyingHost (0.0f);
    check (shown() == -1, "the display is dark while the delay is off");
}

/** The three-way lever goes where it is clicked. This one lies on its side. */
void leverSwitch()
{
    barulheira::Plugin plugin (noPresets());
    setPedals (plugin, { "crista" });
    Editor editor (plugin);
    barulheira::Selector* lever = nullptr;
    visitAll (editor, [&lever] (juce::Component& c) { if (auto* found = dynamic_cast<barulheira::Selector*> (&c); found != nullptr && found->getTitle().startsWith ("Crista")) lever = found; });
    check (lever != nullptr, "Crista has a lever");

    for (const auto& [share, choice] : { std::pair { 0.8f, 2.0f }, std::pair { 0.5f, 1.0f }, std::pair { 0.2f, 0.0f } })
    {
        const juce::Point<float> p (share * (float) lever->getWidth(), 0.5f * (float) lever->getHeight());
        lever->mouseDown (mouse (*lever, p, p));
        checkNear (*plugin.params.getRawParameterValue ("crista_clipping"), choice, 0.0, "clicking the lever at " + juce::String (share) + " of its width");
    }

    check (lever->getTextFromValue (2.0).trim() == "Silicon", "the lever tells its position by name");
}

/** No text of a button is cut off, and none of those that stand free is much wider than its text. */
void textsFit (juce::Component& parent, const juce::String& where)
{
    for (auto* child : parent.getChildren())
    {
        if (! child->isVisible())
            continue;

        if (auto* button = dynamic_cast<juce::TextButton*> (child); button != nullptr && button->getButtonText().isNotEmpty())
        {
            const auto text = juce::GlyphArrangement::getStringWidth (barulheira::Look::buttonFont (button->getHeight()), button->getButtonText());
            check (text <= (float) button->getWidth() - 7.0f || button->getWidth() > 300 || button->getButtonText().contains (" preset"), button->getButtonText() + " fits into its button" + where);
        }

        textsFit (*child, where);
    }
}

/** Every shape of the window is filled, and nothing covers anything. */
void windowShapes()
{
    using barulheira::Section;
    AppRig rig ({}, 48000.0, 512, {});
    auto& plugin = rig.plugin;
    plugin.setBoard (barulheira::Board::withAmps (barulheira::Board::everyPedal()));
    plugin.setAmp (0, "voz_30");
    plugin.setAmp (1, "fenda_dupla");
    plugin.dispatchPendingMessages();
    Editor editor (plugin);
    editor.setVisible (true);           // or nothing is found at a place
    auto height = 0.0f;

    for (const auto& [w, h] : { std::pair { Editor::baseWidth, Editor::baseHeight }, { 1180, 1300 }, { 885, 654 }, { 1475, 1090 }, { 1770, 1308 }, { 1920, 1080 }, { 2560, 1440 }, { largeScreen.x, 1348 }, { largeScreen.x, 700 }, { 885, 1440 }, { 590, 420 } })
    {
        editor.setSize (w, h);
        const auto where = " at " + juce::String (w) + " x " + juce::String (h);
        const auto onScreen = [&editor] (juce::Component& c) { return editor.getLocalArea (&c, c.getLocalBounds()); };
        const auto reaches = [] (int a, int b) { return std::abs (a - b) <= 2; };

        for (auto* row : std::initializer_list<juce::Component*> { &editor.strip, &editor.sections, &editor.board, &editor.chain, &editor.bottom, &editor.name })
            check (reaches (onScreen (*row).getX(), 0) && reaches (onScreen (*row).getRight(), w), "a row has the whole width" + where);
        check (reaches (onScreen (editor.name).getBottom(), h) && reaches (onScreen (editor.board).getBottom(), onScreen (editor.chain).getY()), "and all together the whole height" + where);

        editor.setSection (Section::pedals);
        editor.board.finishMoving();
        const auto pedal = editor.getLocalArea (pedalsOf (editor).front(), pedalsOf (editor).front()->body()).getHeight();
        height = juce::jmax (height, pedal);
        check (pedal <= 1.51f * 28.0f / 36.0f * 534.0f, "pedals get no larger than one and a half times" + where);

        const auto apart = [&] (juce::Component& page, const juce::String& name)
        {
            for (auto* a : page.getChildren())
            {
                if (! a->isVisible() || a->getComponentID() == "stage")
                    continue;
                check (page.getLocalBounds().contains (a->getBounds()), a->getTitle() + a->getName() + " is on the page " + name + where);
                for (auto* b : page.getChildren())
                    check (a == b || ! b->isVisible() || b->getComponentID() == "stage" || ! a->getBounds().intersects (b->getBounds()), a->getTitle() + a->getName() + " and " + b->getTitle() + b->getName() + " are apart " + name + where);
            }
        };
        apart (editor.strip, "above");
        apart (editor.bottom, "below");
        textsFit (editor, where);
        editor.setSection (Section::amps);
        apart (editor.rig, "of the amps");
        // The button above the row stands half on the page and half on the row.
        const auto button = onScreen (editor.addButton);
        check (editor.addButton.isVisible() && reaches (button.getCentreX(), w / 2) && reaches (button.getCentreY(), onScreen (editor.chain).getY()), "the button is in the middle of the edge" + where);
        for (auto* part : editor.rig.getChildren())
            check (! part->isVisible() || part->getComponentID() == "stage" || ! onScreen (*part).intersects (button), "and covers nothing of the amps" + where);
        for (int i = 0; i < plugin.getBoard().getOrder().size() + 1; ++i)
            check (! editor.getLocalArea (&editor.chain, editor.chain.removeBounds (i)).intersects (button.toFloat()), "and nothing of the row, " + juce::String (i) + where);
        editor.setAddOpen (true);
        apart (editor.add, "to choose amps from");
        editor.setAddOpen (false);
        editor.setSection (Section::cabs);
        apart (editor.rig, "of the cabinets");
        textsFit (editor.rig, " beside the cabinets" + where);
        for (auto* part : editor.rig.getChildren())
            check (! part->isVisible() || ! onScreen (*part).intersects (button), "the button covers nothing of the cabinets" + where);
        editor.setSection (Section::pedals);
        editor.setAddOpen (true);
        apart (editor.add, "to choose pedals from");
        check (reaches (onScreen (editor.add).getX(), 0) && reaches (onScreen (editor.add).getRight(), w), "over the whole width" + where);
        for (int slot = -1; slot < AmpRig::slots; ++slot)
        {
            const auto& grid = slot < 0 ? editor.add.getPedals() : editor.add.getAmps (slot);
            for (size_t i = 1; i < grid.items.size(); ++i)
                check (! grid.items[i]->getBounds().intersects (grid.items[i - 1]->getBounds()) && grid.content.getLocalBounds().contains (grid.items[i]->getBounds()) && grid.content.getWidth() <= grid.viewport.getMaximumVisibleWidth(), "blocks have room" + where);
        }
        editor.setAddOpen (false);
        for (int slot = 0; slot < AmpRig::slots; ++slot)
            check (plugin.getAmps().get()[(size_t) slot].amp.isEmpty() || (editor.rig.getLocalBounds().toFloat().contains (editor.rig.pictureBounds (slot)) && editor.rig.pictureBounds (slot).getBottom() < (float) editor.rig.getList (slot).getY()), "the cabinet has room" + where);
        editor.setSection (Section::studio);
        editor.refresh();
        apart (*editor.studio, "of the Studio");
        textsFit (*editor.studio, " in the Studio" + where);
        const auto isInFront = [&editor] (juce::Component& c)
        {
            auto* hit = editor.getComponentAt (editor.getLocalPoint (&c, c.getLocalBounds().getCentre()));
            return hit == &c || c.isParentOf (hit);
        };
        editor.setBrowserOpen (true);
        check (isInFront (editor.browser), "the presets open in front of the Studio" + where);
        editor.setBrowserOpen (false);
        editor.setTunerOpen (true);
        check (isInFront (editor.tuner), "and so does the tuner" + where);
        editor.setTunerOpen (false);
        editor.setLive (true);
        apart (editor.live, "for the stage");
        editor.setLive (false);
        editor.setBrowserOpen (true);
        apart (editor.browser, "of the presets");
        editor.setBrowserOpen (false);
        editor.setSettingsOpen (true, barulheira::SettingsView::Tab::midi);
        apart (editor.settings, "for MIDI");
        apart (editor.settings.midi, "of the MIDI page");
        editor.setSettingsOpen (false);
    }

    checkNear (height, 1.5 * 28.0 / 36.0 * 534.0, 1.0, "in a large window they are that large");

    check (plugin.getWindowSize() == barulheira::WindowSize::medium, "a maximised window leaves the size of the project alone");
}

/** What is on the screen are the pictures that render/sizes.py made, pixel for pixel. */
void pictures()
{
    const auto snapshot = [] (juce::Component& c, juce::Rectangle<int> area, float scale) { return c.createComponentSnapshot (area, true, scale, juce::SoftwareImageType()).convertedToFormat (juce::Image::ARGB); };
    const auto gear = [] (const barulheira::PedalLayout& layout, const juce::String& name)
    {
        for (const auto* art : { &layout.enclosure, &layout.pictures })
        {
            if (! art->isValid())
                continue;
            const auto& sets = art->getSets();
            check (sets.size() == 5, name + " has a picture for each size");
            for (size_t i = 0; i + 1 < sets.size(); ++i)
                checkNear (sets[i].factor / sets[1].factor, Editor::scales[i], 1.0e-6, name + ", scale of picture " + juce::String ((int) i));
        }
    };

    barulheira::Plugin plugin (noPresets());
    const auto same = [&] (const barulheira::PedalLayout& layout, const juce::String& prefix, const juce::String& power, float scale, const juce::String& name)
    {
        gear (layout, name);
        checkNear (layout.enclosure.getSets()[1].factor, 0.5 * scale, 1.0e-6, name + " is made for the size it has");

        // Only the enclosure, without anything on it
        auto bare = layout;
        bare.knobs.clear(), bare.footswitches.clear(), bare.toggles.clear(), bare.lights.clear(), bare.faders.clear(), bare.painted.clear(), bare.needles.clear(), bare.readouts.clear(), bare.treadle.reset();
        PedalView view (plugin.params, prefix, bare, power, scale);

        for (size_t i = 0; i < Editor::scales.size(); ++i)
        {
            // A part whose size is a whole number of pixels at every size, or the snapshot itself is stretched
            const auto shot = snapshot (view, { view.getWidth() / 4 * 4, view.getHeight() / 4 * 4 }, Editor::scales[i]);
            const auto file = juce::SoftwareImageType().convert (bare.enclosure.load (i));
            const juce::Image::BitmapData a (shot, juce::Image::BitmapData::readOnly), b (file, juce::Image::BitmapData::readOnly);
            auto worst = 0;
            for (int y = 0; y < juce::jmin (a.height, b.height); ++y)
                for (int x = 0; x < juce::jmin (a.width, b.width); ++x)
                    for (int c = 0; c < 4; ++c)
                        worst = juce::jmax (worst, std::abs ((int) a.getPixelPointer (x, y)[c] - (int) b.getPixelPointer (x, y)[c]));
            check (worst <= 1 && std::abs (a.width - b.width) <= 6 && std::abs (a.height - b.height) <= 6, name + " is copied pixel for pixel at " + juce::String (Editor::scales[i]) + ": " + juce::String (worst));
        }
    };

    // Switching something on changes nothing beside it.
    {
        const auto layout = barulheira::findAmpType ("marechal_800_2203")->createLayout();
        const auto scale = juce::jmin (928.0f / layout.body().getWidth(), 320.0f / layout.body().getHeight());
        const auto power = AmpRig::slotID (0) + "_on";
        PedalView view (plugin.params, AmpRig::slotID (0) + "_marechal_800_2203", layout, power, scale);
        const auto found = std::find_if (layout.painted.begin(), layout.painted.end(), [] (const auto& p) { return p.control == barulheira::PedalLayout::powerControl; });
        check (found != layout.painted.end(), "it has a power switch");

        for (size_t i = 0; i < Editor::scales.size(); ++i)
        {
            const juce::Rectangle<int> area (view.getWidth() / 4 * 4, view.getHeight() / 4 * 4);
            std::array<juce::Image, 2> shots;
            for (const auto on : { 0, 1 })
            {
                barulheira::turn (*plugin.params.getParameter (power), (float) on);
                view.refresh();
                shots[(size_t) on] = snapshot (view, area, Editor::scales[i]);
            }
            const auto box = barulheira::Artwork::onGrid ((found->area * 2.0f).toNearestInt(), layout.enclosure.getSets()[i].factor);
            auto inside = 0, outside = 0;
            for (int y = 0; y < shots[0].getHeight(); ++y)
                for (int x = 0; x < shots[0].getWidth(); ++x)
                    if (shots[0].getPixelAt (x, y) != shots[1].getPixelAt (x, y))
                        ++(box.contains (x, y) ? inside : outside);
            check (inside > box.getWidth() * box.getHeight() / 8, "the switch changes at " + juce::String (Editor::scales[i]) + ": " + juce::String (inside));
            check (outside == 0, "and nothing around it at " + juce::String (Editor::scales[i]) + ": " + juce::String (outside));
        }
    }

    for (const auto& type : barulheira::pedalTypes())
        same (plugin.getBoard().find (type.id)->createLayout(), type.id, type.id + "_on", PedalView::pedalScale, type.id);

    for (const auto& type : barulheira::ampTypes())
    {
        const auto layout = type.createLayout();
        same (layout, AmpRig::slotID (0) + "_" + type.id, AmpRig::slotID (0) + "_on", juce::jmin (928.0f / layout.body().getWidth(), 320.0f / layout.body().getHeight()), type.id);
    }
}

/** All pedals and all amps to choose from. The panel stays open for more than one. */
void addPanel()
{
    using barulheira::Section;
    using Kind = barulheira::AddPanel::Kind;
    barulheira::Plugin plugin (noPresets());
    setPedals (plugin, { "aperto", "bruto", "pelo", "dezena", "feitio" });
    plugin.setAmps ({});
    Editor editor (plugin);
    editor.setVisible (true);           // or nothing is found at a place
    auto& panel = editor.add;
    auto& button = editor.addButton;
    const auto settle = [&] { runTimers (30); plugin.dispatchPendingMessages(); editor.refresh(); editor.board.finishMoving(); };
    const auto find = [] (barulheira::AddPanel::Grid& grid, const juce::String& id) -> barulheira::AddPanel::Item&
    {
        return **std::find_if (grid.items.begin(), grid.items.end(), [&id] (const auto& item) { return item->id == id; });
    };
    const auto pedal = [&] (const juce::String& id) -> barulheira::AddPanel::Item& { return find (panel.getPedals(), id); };
    const auto amp = [&] (int slot, const juce::String& id) -> barulheira::AddPanel::Item& { return find (panel.getAmps (slot), id); };
    const auto click = [&] (juce::Button& b) { b.onClick(); settle(); };
    const auto order = [&plugin] { return plugin.getBoard().getOrder(); };
    const auto loaded = [&plugin] (int slot) { return plugin.getAmps().get()[(size_t) slot].amp; };
    const auto value = [&plugin] (const juce::String& id) { return plugin.params.getRawParameterValue (id)->load(); };
    const auto set = [&plugin] (const juce::String& id, float v) { auto* p = plugin.params.getParameter (id); barulheira::turn (*p, p->convertTo0to1 (v)); };
    const auto columnsOf = [] (barulheira::AddPanel::Grid& grid)
    {
        return std::count_if (grid.items.begin(), grid.items.end(), [&grid] (const auto& item) { return item->getY() == grid.items.front()->getY(); });
    };

    // Opening and closing
    check (! panel.isVisible() && button.isVisible() && button.getButtonText() == "Add pedal", "closed at first");
    click (button);
    check (panel.isVisible() && ! button.isVisible() && panel.getKind() == Kind::pedals, "the button opens it, and is not needed while it is open");
    check (panel.getX() == 0 && panel.getRight() == editor.strip.getRight() && panel.getBottom() == editor.chain.getY() && panel.getY() == editor.sections.getBottom(), "it has the whole width");
    check (panel.getPedals().viewport.isVisible() && ! panel.getAmps (0).viewport.isVisible() && ! panel.getPan (0).isVisible(), "only pedals");
    check (panel.getPedals().items.size() == barulheira::pedalTypes().size() && columnsOf (panel.getPedals()) == 5, "all of them, five in a row");
    check (pedal ("aperto").isInUse() && ! pedal ("fado").isInUse() && pedal ("fado").description == "FET OVERDRIVE", "those on the board stand out");
    click (panel.getClose());
    check (! panel.isVisible() && button.isVisible(), "the x closes it");
    for (const auto section : { Section::pedals, Section::amps })
    {
        editor.setSection (Section::pedals);
        click (button);
        check (panel.getY() == editor.sections.getBottom() && editor.sections.isVisible(), "the icons of the pages stay free");
        editor.sections.getButton (section).onClick();
        check (! panel.isVisible() && editor.sections.getButton (section).getToggleState(), "and a click on one closes it");
    }
    editor.setSection (Section::pedals);
    click (button);
    check (editor.keyPressed (juce::KeyPress (juce::KeyPress::escapeKey)) && ! panel.isVisible() && button.isVisible(), "and so does Esc");
    editor.setTunerOpen (true);
    check (! button.isVisible(), "no button over the tuner");
    editor.setTunerOpen (false);
    for (const auto& [section, text] : { std::pair { Section::amps, "Add amp" }, { Section::cabs, "Add amp" }, { Section::studio, "" }, { Section::pedals, "Add pedal" } })
    {
        editor.setSection (section);
        check (button.isVisible() == (section != Section::studio) && (section == Section::studio || button.getButtonText() == text), "the button says what it adds: " + juce::String (text));
    }

    plugin.setAmp (0, "marechal_800_2203");
    plugin.dispatchPendingMessages();
    editor.setSection (Section::amps);
    check (button.getButtonText() == "Change amp", "or that it changes what is in the tab");
    plugin.setAmp (0, {});
    plugin.dispatchPendingMessages();
    editor.setSection (Section::pedals);

    // Pictures come when they can be seen, and the wheel goes further.
    click (button);
    while (panel.makePictures (3)) {}
    auto& view = panel.getPedals().viewport;
    const auto &first = *panel.getPedals().items.front(), &last = *panel.getPedals().items.back();
    check (first.picture.isValid() && ! last.picture.isValid(), "only what is in view gets a picture");
    juce::MouseWheelDetails wheel {};
    wheel.deltaY = -1.0f;
    view.mouseWheelMove (mouse (view, { 50.0f, 50.0f }, { 50.0f, 50.0f }), wheel);
    check (view.getViewPositionY() > 50, "the wheel scrolls");
    view.setViewPosition (0, 100000);
    while (panel.makePictures (3)) {}
    check (last.picture.isValid() && view.getViewArea().contains (last.getBounds()), "down to the last one");

    // Several pedals, one after the other
    const auto before = order();
    const auto scrolled = view.getViewPositionY();
    check (! panel.getReset().isEnabled(), "nothing to reset yet");
    set ("saudade_on", 0.0f);
    for (const auto* id : { "saudade", "birra", "fado" })
    {
        click (pedal (id));
        check (panel.isVisible() && editor.board.isVisible() && view.getViewPositionY() == scrolled && order().contains (id) && value (juce::String (id) + "_on") > 0.5f && pedal (id).isInUse(), "a click adds a pedal, switched on, and everything stays where it is: " + juce::String (id));
    }
    check (order().indexOf ("birra") < order().indexOf ("fado") && order().indexOf ("fado") < order().indexOf ("saudade"), "each in its usual place");
    set ("fado_gain", 81.0f);
    const auto gain = value ("fado_gain");
    set ("birra_on", 0.0f);
    settle();
    check (pedal ("birra").isInUse(), "one that is off stands out too");
    click (pedal ("birra"));
    click (pedal ("fado"));
    click (pedal ("bruto"));
    check (panel.isVisible() && ! order().contains ("birra") && ! order().contains ("fado") && ! order().contains ("bruto") && ! pedal ("fado").isInUse(), "a second click takes it away");
    check (panel.getReset().isEnabled(), "now there is something to reset");
    click (panel.getReset());
    check (panel.isVisible() && order() == before && pedal ("bruto").isInUse() && ! pedal ("saudade").isInUse() && ! panel.getReset().isEnabled(), "Reset goes back to what was there: " + order().joinIntoString (","));
    check (juce::approximatelyEqual (value ("fado_gain"), gain), "but leaves the knobs of pedals alone");
    plugin.history.undo();
    settle();
    check (order().contains ("saudade") && ! order().contains ("bruto"), "one undo brings all of it back");
    click (panel.getReset());
    check (order() == before, "and it can be reset again");

    // All pedals at once
    check (panel.getRemoveAll().getRight() <= panel.getReset().getX() && panel.getSort().getRight() <= panel.getRemoveAll().getX(), "Remove all has its place before Reset");
    click (panel.getRemoveAll());
    check (panel.isVisible() && order().isEmpty() && ! pedal ("bruto").isInUse() && ! panel.getRemoveAll().isEnabled(), "Remove all empties the board");
    plugin.history.undo();
    settle();
    check (order() == before && panel.getRemoveAll().isEnabled(), "one undo brings all pedals back");
    click (panel.getRemoveAll());
    click (panel.getReset());
    check (order() == before, "and so does Reset");
    plugin.setAmp (0, "voz_30");
    settle();
    click (panel.getRemoveAll());
    check (order() == juce::StringArray (AmpRig::id) && loaded (0) == "voz_30" && ! panel.getRemoveAll().isEnabled(), "the amp stays");
    click (panel.getReset());
    check (order() == before && plugin.getAmps().isEmpty(), "as before the amp");

    // Of a pedal that was off, and with other scenes
    editor.setAddOpen (false);
    plugin.scenes.go (1);
    set ("bruto_on", 0.0f);
    plugin.scenes.go (0);
    set ("pelo_on", 0.0f);
    settle();
    editor.setAddOpen (true);
    for (const auto* id : { "bruto", "bruto", "pelo", "pelo" })
        click (pedal (id));
    check (value ("pelo_on") > 0.5f, "a pedal that comes back is on");
    click (panel.getReset());
    check (value ("pelo_on") < 0.5f, "Reset switches off what was off");
    plugin.scenes.go (1);
    check (value ("bruto_on") < 0.5f, "also in the other scenes");
    plugin.scenes.go (0);
    settle();

    // Amps
    editor.setSection (Section::amps);
    check (! panel.isVisible(), "another page closes it");
    click (button);
    check (panel.getKind() == Kind::amps && ! panel.getPedals().viewport.isVisible() && panel.getAmps (0).viewport.isVisible() && panel.getAmps (1).viewport.isVisible() && panel.getAmps (2).viewport.isVisible(), "here it has the amps, once for each slot");
    check (panel.getAmps (0).viewport.getRight() <= panel.getAmps (1).viewport.getX() && panel.getAmps (1).viewport.getRight() <= panel.getAmps (2).viewport.getX() && columnsOf (panel.getAmps (0)) == 1 && columnsOf (panel.getAmps (2)) == 1, "side by side");
    const auto pans = [&panel] { return panel.getPan (0).isVisible() && panel.getPan (1).isVisible(); };
    click (amp (0, "voz_30"));
    check (panel.isVisible() && editor.rig.isVisible() && loaded (0) == "voz_30" && loaded (1).isEmpty() && amp (0, "voz_30").isInUse() && ! amp (1, "voz_30").isInUse(), "a click chooses the left one");
    check (! panel.getPan (0).isVisible() && ! panel.getPan (1).isVisible(), "one amp needs no Pan");
    click (amp (0, "fenda_dupla"));
    check (loaded (0) == "fenda_dupla" && ! amp (0, "voz_30").isInUse() && amp (0, "fenda_dupla").isInUse(), "another one takes its place");
    click (amp (1, "marechal_1959"));
    check (loaded (0) == "fenda_dupla" && loaded (1) == "marechal_1959" && pans() && panel.getPan (0).isEnabled(), "the right one leaves the left one alone, and now both have Pan");
    check (value ("amp1_pan") < -99.0f && value ("amp2_pan") > 99.0f && editor.rig.getShownSlot() == 1, "left and right");
    panel.getPan (0).setValue (-30.0, juce::sendNotificationSync);
    checkNear (value ("amp1_pan"), -30.0, 0.5, "the dial moves the amp");
    set ("mono", 1.0f);
    settle();
    check (pans() && ! panel.getPan (0).isEnabled(), "in mono Pan does nothing");
    set ("mono", 0.0f);
    settle();
    click (amp (1, "fenda_dupla"));
    check (loaded (0) == "fenda_dupla" && loaded (1) == "fenda_dupla" && amp (0, "fenda_dupla").isInUse() && amp (1, "fenda_dupla").isInUse(), "both sides can have the same");
    click (amp (0, "fenda_dupla"));
    check (panel.isVisible() && loaded (0).isEmpty() && loaded (1) == "fenda_dupla" && ! panel.getPan (1).isVisible() && editor.rig.getShownSlot() == 1, "a click on the chosen one empties its side");
    checkNear (value ("amp2_pan"), 0.0, 0.01, "and the other plays in the middle");
    click (amp (1, "fenda_dupla"));
    check (plugin.getAmps().isEmpty() && ! order().contains (AmpRig::id), "no amp at all is fine");
    click (panel.getReset());
    check (plugin.getAmps().isEmpty() && order() == before, "as it was when it opened");
    click (amp (2, "voz_30"));
    click (amp (1, "fenda_dupla"));
    check (! panel.getPan (0).isVisible() && panel.getPan (1).isVisible() && panel.getPan (2).isVisible(), "only slots with an amp have Pan");
    click (amp (0, "marechal_1959"));
    check (AmpRig::count (plugin.getAmps().get()) == 3 && panel.getPan (0).isVisible() && value ("amp2_pan") < -99.0f && value ("amp3_pan") > 99.0f && std::abs (value ("amp1_pan")) < 0.01f, "three amps, the last one in the middle");
    click (panel.getReset());

    // Everything that belongs to the amps comes back.
    click (amp (0, "voz_30"));
    click (amp (1, "marechal_1959"));
    set ("amp1_pan", -40.0f);
    set ("amp2_level", -6.0f);
    plugin.setCab (1, {});
    settle();
    editor.setAddOpen (false);
    editor.setAddOpen (true);
    const auto choices = plugin.getAmps().get();
    click (amp (1, "voz_30"));                  // a copy of the left one, with its level and cabinet
    click (amp (0, "voz_30"));
    click (panel.getReset());
    check (plugin.getAmps().get() == choices && pans() && value ("mono") < 0.5f, "Reset brings back both amps with their cabinets, in stereo");
    checkNear (value ("amp1_pan"), -40.0, 0.5, "their Pan");
    checkNear (value ("amp2_level"), -6.0, 0.05, "and their knobs");

    // All amps at once
    const auto withAmps = order();
    const auto isBack = [&] { return plugin.getAmps().get() == choices && order() == withAmps && std::abs (value ("amp1_pan") + 40.0f) < 0.5f && value ("mono") < 0.5f; };
    click (panel.getRemoveAll());
    check (panel.isVisible() && plugin.getAmps().isEmpty() && order() == before && ! panel.getRemoveAll().isEnabled(), "Remove all takes out all amps and leaves the pedals");
    plugin.history.undo();
    settle();
    check (isBack(), "one undo brings all amps back");
    click (panel.getRemoveAll());
    click (panel.getReset());
    check (isBack(), "and so does Reset");

    // Side B is another sound.
    click (amp (0, "fenda_dupla"));
    plugin.history.switchSide();
    settle();
    check (! panel.getReset().isEnabled(), "the other sound to compare starts anew");
    click (amp (0, "solnado_100"));
    click (panel.getReset());
    check (plugin.history.getSide() == 1 && loaded (0) == "fenda_dupla", "and Reset stays there");
}

/** What the list says is what the pedal says. */
void descriptions()
{
    for (const auto& type : barulheira::pedalTypes())
    {
        const auto panel = juce::JSON::parse (juce::File (TEST_FOLDER).getSiblingFile ("render").getChildFile ("pedals/" + type.id + ".json"));
        const auto printed = panel["subtitle"].toString();
        check (type.description.isNotEmpty(), type.id + " has a description");
        check (printed.isEmpty() || printed == type.description, type.id + " says the same in the list: " + type.description + ", " + printed);
    }

    for (const auto& type : barulheira::ampTypes())
        check (type.description.isNotEmpty(), type.id + " has a description");
}

/** Explanations have space around their text, and stay in the window. */
void tooltips()
{
    barulheira::Look look;
    const juce::Rectangle<int> window (0, 0, 1180, 798);
    const auto textWidth = juce::GlyphArrangement::getStringWidth (barulheira::Look::label (18.0f), "Tuner");
    const auto small = look.getTooltipBounds ("Tuner", { 300, 300 }, window);
    check ((float) small.getWidth() >= textWidth + 28.0f && small.getHeight() >= 36, "space on all sides: " + small.toString());
    const auto text = juce::String ("Tunes the guitar up or down by semitones, before the pedals. The tuner still hears your strings as they are. ") + "Adds a delay of about 5 to 25 ms, and none at 0.";

    for (const auto& at : { juce::Point<int> (0, 0), { 1179, 0 }, { 0, 797 }, { 1179, 797 }, { 590, 400 } })
    {
        const auto box = look.getTooltipBounds (text, at, window);
        check (window.contains (box) && ! box.contains (at) && box.getWidth() < 420 && box.getHeight() > 60, "a long one has several lines and does not lie below the mouse: " + box.toString());
    }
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
    setPedals (plugin, barulheira::Board::everyPedal());
    plugin.dispatchPendingMessages();
    const auto order = plugin.getBoard().getOrder();
    const auto count = pedalsOf (editor).size();
    editor.board.step (1);
    editor.board.finishMoving();
    const auto firstX = pedalsOf (editor).front()->getX();
    const auto row = [&editor] { return editor.chain.createComponentSnapshot (editor.chain.getLocalBounds()); };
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
        const auto last = order.size() - 1, goal = last - 5;
        editor.chain.reveal (last);
        drag (editor.chain, editor.chain, editor.chain, editor.chain.iconBounds (last).getCentre(), editor.chain.iconBounds (goal).getCentre());
        check (plugin.getBoard().getOrder()[goal] == order[last], "pedals can be moved from every page");
        plugin.setBoard (order);
        plugin.dispatchPendingMessages();
        editor.chain.reveal (0);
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

    // A click on an icon goes to the pedal, from any page.
    for (int i = 0; i < order.size(); ++i)
    {
        editor.setSection (i % 2 == 0 ? Section::amps : Section::pedals);
        editor.chain.reveal (i);
        const auto icon = editor.chain.iconBounds (i).getCentre();
        drag (editor.chain, editor.chain, editor.chain, icon, icon);
        editor.board.finishMoving();
        const auto shown = pedalsOf (editor);
        check (shown.size() == count && editor.sections.getButton (Section::pedals).getToggleState(), "the icon of " + order[i] + " opens the pedals page");

        if (shown.size() == count)
        {
            const auto box = editor.board.getLocalArea (shown[(size_t) i], shown[(size_t) i]->body());
            check (box.getX() >= 0.0f && box.getRight() <= (float) editor.board.getWidth(), "and brings " + order[i] + " into view");
        }

        check (*plugin.params.getRawParameterValue (order[i] + "_on") > 0.5f, "without switching it");
    }
}

/** The power button and the x are apart from each other and in reach of the mouse, also on the narrowest icon. */
void rowButtons()
{
    barulheira::Plugin plugin (noPresets());

    for (const auto& board : { barulheira::Board::everyPedal(), juce::StringArray { "turbina" }, juce::StringArray { "pelo", "turbina" } })
    {
        setPedals (plugin, board);
        Editor editor (plugin);
        auto& chain = editor.chain;

        for (int i = 0; i < board.size(); ++i)
        {
            chain.reveal (i);
            const auto cross = chain.removeBounds (i), power = chain.powerBounds (i), icon = chain.iconBounds (i);
            check (power.getRight() < cross.getX(), "the power button and the x of " + board[i] + " do not touch");
            check (cross.getY() >= 0.0f && icon.getX() - power.getX() < 24.0f && cross.getRight() - icon.getRight() < 24.0f, "both sit at the corners of " + board[i]);

            chain.mouseMove (mouse (chain, icon.getCentre(), icon.getCentre()));
            chain.mouseMove (mouse (chain, cross.getCentre(), cross.getCentre()));
            check (chain.getTooltip().startsWith ("Remove"), "x of " + board[i] + ": " + chain.getTooltip());
            chain.mouseMove (mouse (chain, power.getCentre(), power.getCentre()));
            check (chain.getTooltip().startsWith ("Switch"), "power button of " + board[i] + ": " + chain.getTooltip());
        }
    }
}

/** Amps stand together in a frame in the row and move as one. */
void ampsInTheRow()
{
    barulheira::Plugin plugin (noPresets());
    plugin.setBoard ({ "aperto", "amps", "neblina" });
    plugin.setAmp (1, "fenda_dupla");
    Editor editor (plugin);
    auto& chain = editor.chain;
    const auto order = [&] { plugin.dispatchPendingMessages(); return plugin.getBoard().getOrder().joinIntoString (","); };
    const auto icon = [&] (int i) { return chain.iconBounds (i).getCentre(); };
    const auto press = [&] (juce::Point<float> from, juce::Point<float> to) { drag (chain, chain, chain, from, to); };
    const auto isOn = [&] (const juce::String& id) { return *plugin.params.getRawParameterValue (id + "_on") > 0.5f; };

    // Icons now: Aperto, Marechal 800-2203, Fenda Dupla, Neblina.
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

    const auto button = [&] (juce::Rectangle<float> (barulheira::ChainBar::*bounds) (int) const, int index)
    {
        chain.mouseMove (mouse (chain, icon (index), icon (index)));
        const auto at = (chain.*bounds) (index).getCentre();
        press (at, at);
    };
    button (&barulheira::ChainBar::powerBounds, 1);
    check (! isOn ("amp1") && isOn ("amp2"), "a power button switches one amp");
    button (&barulheira::ChainBar::powerBounds, 1);
    check (isOn ("amp1"), "and on again");
    press (icon (1), icon (1));
    check (editor.rig.isVisible() && editor.sections.getButton (barulheira::Section::amps).getToggleState() && isOn ("amp1"), "a click goes to the amps");
    button (&barulheira::ChainBar::removeBounds, 1);
    check (order() == "aperto,amps,neblina" && plugin.getAmps().get()[0].amp.isEmpty() && plugin.getAmps().get()[1].amp == "fenda_dupla", "x takes one amp out");
    button (&barulheira::ChainBar::removeBounds, 1);
    check (order() == "aperto,neblina" && chain.frameBounds().isEmpty(), "with the last amp their place goes too: " + order());
}

/** A tab for each slot, and a column for each cabinet of a slot with an amp. */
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
            const auto wanted = section == Section::amps || AmpRig::count (amps) == 3 ? slot == rig.getShownSlot() : amps[(size_t) slot].amp.isNotEmpty();
            const auto picture = rig.pictureBounds (slot);
            const auto list = rig.getList (slot).getBounds().toFloat();
            check (rig.getList (slot).isVisible() == (wanted && section == Section::cabs) && picture.isEmpty() != wanted, "slot " + juce::String (slot) + (wanted ? " is shown" : " is not shown") + page);
            check (rig.getTab (slot).isVisible() == (section == Section::amps || AmpRig::count (amps) == 3) && rig.getTab (slot).getToggleState() == (slot == rig.getShownSlot()), "tab " + juce::String (slot) + page);

            if (! wanted)
                continue;

            check (rig.getLocalBounds().toFloat().contains (picture) && (section == Section::amps || rig.getLocalBounds().toFloat().contains (list)), "slot " + juce::String (slot) + " is on the page" + page);
            if (section == Section::cabs)
            {
                check (picture.getBottom() < list.getY(), "the list is below the picture" + page);
                continue;
            }

            check ((float) rig.getTab (slot).getBottom() < picture.getY(), "the amp is below the tabs" + page);

            juce::Rectangle<int> row;
            for (auto* child : rig.getChildren())
                if (child->isVisible() && dynamic_cast<barulheira::Dial*> (child) != nullptr)
                    row = row.getUnion (child->getBounds());
            if (rig.getAmp (slot) != nullptr)
            {
                check (rig.getDialsPanel().contains (row) && rig.getAboutPanel().getRight() < rig.getDialsPanel().getX(), "Level and Pan are in their panel, right of the words" + page);
                check ((float) rig.getAboutPanel().getY() > picture.getBottom() && rig.getHeight() - rig.getAboutPanel().getBottom() >= 24, "the panels are below the amp and away from the chain" + page);
            }
            check (std::abs (rig.getTab (0).getBounds().getUnion (rig.getTab (AmpRig::slots - 1).getBounds()).getCentreX() - rig.getWidth() / 2) < 2, "so are the tabs" + page);

            const auto before = rig.getArrow (-1).getBounds().toFloat(), after = rig.getArrow (1).getBounds().toFloat();
            check (std::abs (picture.getCentreX() - 0.5f * (float) rig.getWidth()) < 1.0f && before.getRight() < picture.getX() && picture.getRight() < after.getX(), "the amp is in the middle between the arrows" + page);
            check (std::abs (before.getCentreY() - picture.getCentreY()) < 1.0f && std::abs (after.getCentreY() - picture.getCentreY()) < 1.0f, "the arrows are at half the height of the amp" + page);
            if (auto* amp = rig.getAmp (slot))
                check (rig.getLocalArea (amp, amp->body()).getCentre().getDistanceFrom (picture.getCentre()) < 1.5f && std::abs (amp->body().getWidth() - picture.getWidth()) < 1.0f, "the amp is in its place" + page);
        }

        if (rig.getList (0).isVisible() && rig.getList (1).isVisible())
            check (rig.pictureBounds (0).getRight() < rig.pictureBounds (1).getX() && rig.getList (0).getRight() < rig.getList (1).getX(), "the first is left of the second" + page);

        // Nothing covers anything else.
        std::vector<juce::Component*> parts;
        for (auto* child : rig.getChildren())
            if (child->isVisible() && child->getComponentID() != "stage")
                parts.push_back (child);
        for (auto* a : parts)
        {
            check (rig.getLocalBounds().contains (a->getBounds()), "every control is on the page" + page);
            if (section == Section::amps)
                check (! a->getBounds().toFloat().intersects (rig.pictureBounds (rig.getShownSlot())), "nothing covers the amp" + page);
            for (auto* b : parts)
                check (a == b || ! a->getBounds().intersects (b->getBounds()), "controls do not overlap" + page);
        }
    };
    const auto checkPages = [&] (const juce::String& what) { checkPage (Section::cabs, what); for (const auto slot : { 2, 1, 0 }) { rig.showSlot (slot); checkPage (Section::amps, what); } };

    checkPages ("one amp");
    check (rig.getAmp (0) != nullptr && rig.getAmp (1) == nullptr, "a new project shows its amp");
    check (rig.getTab (0).getButtonText() == "Amp 1: Marechal 800-2203" && rig.getTab (1).getButtonText() == "Amp 2: (empty)", "the tabs tell what is loaded");

    plugin.setAmp (1, "marechal_800_2203");
    checkPages ("two amps");
    check (rig.getAmp (1) != nullptr, "an amp that was added appears");
    check (rig.getTab (1).getButtonText() == "Amp 2: Marechal 800-2203", "its tab has its name");

    // Both amps work.
    for (int slot = 0; slot < 2; ++slot)
    {
        rig.getTab (slot).onClick();
        check (rig.getAmp (slot)->isVisible() && ! rig.getAmp (1 - slot)->isVisible(), "a tab shows its own amp only");
        const auto own = AmpRig::slotID (slot), other = AmpRig::slotID (1 - slot);
        const auto value = [&plugin] (const juce::String& id) { return plugin.params.getRawParameterValue (id)->load(); };
        auto* amp = rig.getAmp (slot);
        auto knobs = 0, toggles = 0;

        for (auto* child : amp->getChildren())
        {
            check (amp->body().contains (child->getBounds().toFloat().getCentre()), "control is on the amp");
            knobs += dynamic_cast<barulheira::Knob*> (child) != nullptr;

            if (auto* toggle = dynamic_cast<barulheira::PaintedSwitch*> (child))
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
                const auto before = value (other + "_marechal_800_2203_presence");
                knob->setValue (81.0 + slot, juce::sendNotificationSync);
                checkNear (value (own + "_marechal_800_2203_presence"), 81.0 + slot, 0.5, "a knob of " + own);
                checkNear (value (other + "_marechal_800_2203_presence"), before, 0.01, "leaves the other amp alone");
            }
        }
        check (knobs == 6 && toggles == 2, "six knobs and two switches");
    }

    check (plugin.getAmps().getWiring() == AmpRig::Wiring::sides && editor.bottom.stereo.getToggleState(), "the second amp turned on stereo");
    editor.bottom.mono.onClick();
    check (plugin.getAmps().getWiring() == AmpRig::Wiring::series && ! plugin.getAmps().canPan(), "in mono two amps are in a row");
    editor.bottom.stereo.onClick();
    check (plugin.getAmps().getWiring() == AmpRig::Wiring::sides, "the stereo button puts them side by side");
    editor.bottom.mono.onClick();
    check (plugin.getAmps().getWiring() == AmpRig::Wiring::series, "and the mono button in a row again");

    plugin.setCab (1, {});
    checkPage (Section::cabs, "two amps");
    check (rig.getList (0).getButtonText() == "4x12 Vintage 30" && rig.getList (1).getButtonText() == "No cabinet", "the lists tell which cabinet is loaded");

    // Three cabinets have no room side by side.
    plugin.setAmp (2, "fenda_dupla");
    checkPages ("three amps");
    for (int slot = 0; slot < AmpRig::slots; ++slot)
    {
        rig.showSlot (slot);
        checkPage (Section::cabs, "three amps");
        check (rig.getList (slot).getButtonText() == (slot == 0 ? "4x12 Vintage 30" : slot == 1 ? "No cabinet" : "2x12 Open Oxford"), "each tab has its cabinet: " + rig.getList (slot).getButtonText());
    }
    plugin.setAmp (1, {});
    checkPages ("the first and the third amp");
    checkPage (Section::cabs, "the first and the third amp");
    check (rig.pictureBounds (0).getRight() < rig.pictureBounds (2).getX(), "two of them stand side by side in any two slots");
    plugin.setAmp (2, {});
    plugin.setAmp (1, "marechal_800_2203");
    plugin.setCab (1, {});

    // The second amp stays in its slot when the first goes.
    plugin.setAmp (0, {});
    checkPages ("only the second amp");
    check (rig.getAmp (0) == nullptr && rig.getAmp (1) != nullptr, "an amp that was removed is gone");
    plugin.setAmp (1, {});
    checkPages ("no amp");

    // A preset that has an amp in the second slot only.
    rig.showSlot (0);
    plugin.setAmp (1, "fenda_dupla");
    plugin.dispatchPendingMessages();
    check (rig.getShownSlot() == 1, "the only amp comes to the front");
    editor.setSection (Section::pedals);
    plugin.setAmp (0, "voz_30");
    plugin.dispatchPendingMessages();
    editor.show (AmpRig::slotID (0));
    check (rig.isVisible() && rig.getShownSlot() == 0, "its icon opens the tab of its amp");
}

/** Going through cabinets and through the files of a folder. */
void cabArrows()
{
    using barulheira::Section;
    const auto root = juce::File::createTempFile ("barulheira-irs"), folder = root.getChildFile ("Cabs"), inside = folder.getChildFile ("More");
    inside.createDirectory();
    const auto sound = juce::File (TEST_FOLDER).getChildFile ("spice/marechal_800_2203_clean.wav");
    for (const auto* name : { "Mix 10.wav", "Mix 2.wav", "Mix 1.WAV" })
        sound.copyFileTo (folder.getChildFile (name));
    sound.copyFileTo (inside.getChildFile ("Other.wav"));
    folder.getChildFile ("Read me.txt").replaceWithText ("not a sound");
    folder.getChildFile ("Mix 3.wav").replaceWithText ("not a sound either");

    {
        barulheira::Plugin plugin (root.getChildFile ("Presets"));
        Editor editor (plugin);
        auto& rig = editor.rig;
        editor.setSection (Section::cabs);
        const auto cabNow = [&plugin] { return plugin.getAmps().get()[0].cab; };
        const auto press = [&] (int direction) { rig.getCabArrow (0, direction).onClick(); plugin.dispatchPendingMessages(); return rig.getList (0).getButtonText(); };

        // Through the cabinets, round at both ends
        const auto start = cabNow();
        juce::StringArray visited;
        for (size_t i = 0; i < barulheira::cabTypes().size(); ++i)
            visited.addIfNotAlreadyThere (press (1));
        check (visited.size() == (int) barulheira::cabTypes().size() && cabNow() == start, "the arrow goes through all cabinets and comes back");
        press (-1);
        press (1);
        check (cabNow() == start, "and the other one goes the other way");
        plugin.setCab (0, {});
        press (1);
        check (cabNow() == barulheira::cabTypes().front().id, "the first cabinet comes after none");

        // Through files
        check (plugin.getCabFolder() == juce::File() && ! rig.getFolder (0).isVisible(), "no folder at first");
        check (plugin.loadCabFile (0, folder.getChildFile ("Mix 1.WAV")).wasOk(), "loads a file");
        plugin.dispatchPendingMessages();
        auto& files = rig.getFolder (0);
        check (files.isVisible() && files.getNames() == juce::StringArray { "Up to " + root.getFileName(), "More", "Mix 1", "Mix 2", "Mix 3", "Mix 10" }, "shows the folder of the file, sorted like a person would: " + files.getNames().joinIntoString (", "));
        check (files.getPlace() == "1 / 4" && plugin.getCabFolder() == folder, "tells which of them it is, and remembers the folder");
        check (rig.getLocalBounds().contains (files.getBounds()) && files.getBottom() < rig.getList (0).getY(), "the files are above the list");
        check (press (1) == "Mix 2" && files.getPlace() == "2 / 4", "the arrow loads the next file");
        check (press (1) == "Mix 2" && press (1) == "Mix 10", "a file that cannot be read does not stand in the way");
        check (press (1) == "Mix 1" && press (-1) == "Mix 10", "round at the ends");
        check (files.keyPressed (juce::KeyPress (juce::KeyPress::downKey)) && ! files.keyPressed (juce::KeyPress (juce::KeyPress::spaceKey)), "the keyboard does the same, and leaves other keys to the host");
        plugin.dispatchPendingMessages();
        check (rig.getList (0).getButtonText() == "Mix 1", "the down key loads the next file");

        // Another folder
        plugin.history.update();
        files.click (1);
        check (files.getNames().contains ("Other") && files.getPlace() == "1 file" && rig.getList (0).getButtonText() == "Mix 1", "opening a folder loads nothing");
        files.click (1);
        plugin.dispatchPendingMessages();
        check (rig.getList (0).getButtonText() == "Other" && files.getPlace() == "1 / 1", "a click on a file loads it");
        plugin.history.update();
        plugin.history.undo();
        plugin.dispatchPendingMessages();
        check (rig.getList (0).getButtonText() == "Mix 1" && files.getFolder() == folder && files.getPlace() == "1 / 4", "undo goes back to the folder before");

        // Other cabinets, and a folder that is gone
        plugin.setCab (0, start);
        plugin.dispatchPendingMessages();
        check (! files.isVisible(), "a cabinet hides the files");
        plugin.loadCabFile (0, inside.getChildFile ("Other.wav"));
        inside.deleteRecursively();
        editor.setSection (Section::cabs);
        editor.setSection (Section::amps);
        editor.setSection (Section::cabs);
        plugin.dispatchPendingMessages();
        check (! files.isVisible() && press (1) == "Other", "without its folder the sound stays");
    }

    root.deleteRecursively();
}

/** The controls of both microphones. */
void microphones()
{
    barulheira::Plugin plugin (noPresets());
    Editor editor (plugin);
    editor.setSection (barulheira::Section::cabs);
    const auto titles = [&editor]
    {
        juce::StringArray found;
        visitAll (editor.rig, [&found] (juce::Component& c) { if (dynamic_cast<juce::Slider*> (&c) != nullptr) found.add (c.getTitle()); });
        return found;
    };

    auto now = titles();
    check (now.contains ("Amp 1 Position") && now.contains ("Amp 1 Mic Blend") && ! now.contains ("Amp 1 Position 2"), "the first microphone is shown first: " + now.joinIntoString (", "));
    editor.rig.showMic (0, 1);
    now = titles();
    check (now.contains ("Amp 1 Position 2") && now.contains ("Amp 1 Distance 2") && ! now.contains ("Amp 1 Position"), "then the second: " + now.joinIntoString (", "));
}

/** The sliders stand close together: each must react to the mouse along its whole way. */
void equalizerSliders()
{
    barulheira::Plugin plugin (noPresets());
    setPedals (plugin, { "dezena" });
    Editor editor (plugin);
    auto* pedal = pedalsOf (editor).front();
    std::vector<barulheira::Fader*> faders;
    for (auto* child : pedal->getChildren())
        if (auto* fader = dynamic_cast<barulheira::Fader*> (child))
            faders.push_back (fader);

    check (faders.size() == 12, "twelve sliders");

    for (auto* fader : faders)
        for (const auto db : { -12.0, 0.0, 12.0 })
        {
            fader->setValue (db, juce::sendNotificationSync);
            const auto cap = fader->getPosition() + fader->capBounds().getCentre();
            for (const auto x : { -8, 0, 8 })
                check (pedal->getComponentAt (cap.translated (x, 0)) == fader, fader->getTitle() + " can be taken at " + juce::String (db) + " dB");
        }
}

/** The cap goes from left to right, and can be taken wherever it is. */
void sidewaysSliders()
{
    barulheira::Plugin plugin (noPresets());
    setPedals (plugin, { "vaivem" });
    Editor editor (plugin);
    auto* pedal = pedalsOf (editor).front();
    auto count = 0;

    for (auto* child : pedal->getChildren())
        if (auto* fader = dynamic_cast<barulheira::Fader*> (child))
        {
            ++count;
            std::vector<juce::Point<int>> caps;

            for (const auto value : { 0.0, 50.0, 100.0 })
            {
                fader->setValue (value, juce::sendNotificationSync);
                caps.push_back (fader->getPosition() + fader->capBounds().getCentre());
                check (pedal->getComponentAt (caps.back()) == fader, fader->getTitle() + " can be taken at " + juce::String (value) + " %");
            }

            check (caps[1].x > caps[0].x + 40 && caps[2].x > caps[1].x + 40 && caps[0].y == caps[2].y, fader->getTitle() + " goes from left to right");
        }

    check (count == 1, "one slider");
}

/** The last knob of Nuvens has four jobs, and the button beside the lamps chooses one. */
void knobWithJobs()
{
    barulheira::Plugin plugin (noPresets());
    setPedals (plugin, { "nuvens" });
    auto& power = *plugin.params.getParameter ("nuvens_on");
    power.setValueNotifyingHost (1.0f);
    Editor editor (plugin);
    auto* pedal = pedalsOf (editor).front();
    std::vector<barulheira::Knob*> knobs;
    barulheira::PaintedSwitch* next = nullptr;
    for (auto* child : pedal->getChildren())
    {
        if (auto* knob = dynamic_cast<barulheira::Knob*> (child); knob != nullptr && juce::StringArray { "Nuvens Dry/Wet", "Nuvens Stereo Spread", "Nuvens Feedback", "Nuvens Reverb" }.contains (knob->getTitle()))
            knobs.push_back (knob);
        if (child->getTitle() == "Nuvens Blend Knob")
            next = dynamic_cast<barulheira::PaintedSwitch*> (child);
    }

    if (knobs.size() != 4 || next == nullptr)
        return check (false, "the knob has four jobs and a button that chooses");

    auto& function = *plugin.params.getParameter ("nuvens_function");
    for (int job = 0; job < 5; ++job)
    {
        auto isAlone = true;
        for (int i = 0; i < 4; ++i)
            isAlone = isAlone && knobs[(size_t) i]->isVisible() == (i == job % 4) && knobs[(size_t) i]->getBounds() == knobs[0]->getBounds();
        const auto name = function.getCurrentValueAsText();
        check (isAlone && knobs[(size_t) (job % 4)]->getTitle() == "Nuvens " + name, "only the knob for " + name + " is there");
        check (knobs[(size_t) (job % 4)]->getTextFromValue (30.0).startsWith (name + ": 30"), "and says so: " + knobs[(size_t) (job % 4)]->getTextFromValue (30.0));
        next->onClick();
    }

    // Whatever else changes it.
    function.setValueNotifyingHost (function.convertTo0to1 (3.0f));
    pedal->refresh();
    check (knobs[3]->isVisible() && ! knobs[1]->isVisible(), "the knob follows the DAW");

    // One lamp of the four is on in silence: the one of the job.
    const auto greenest = [&]
    {
        const auto picture = pedal->createComponentSnapshot (pedal->getLocalBounds());
        namespace at = barulheira::nuvens_layout;
        auto best = 0, most = -255;
        for (const auto& [lamp, area] : { std::pair (0, at::lamp1Area), { 1, at::lamp2Area }, { 2, at::lamp3Area }, { 3, at::lamp4Area } })
        {
            const auto centre = (area.getCentre() * barulheira::PedalView::pedalScale).roundToInt();
            const auto colour = picture.getPixelAt (centre.x, centre.y);
            if (const auto green = colour.getGreen() - colour.getRed(); green > most)
                std::tie (best, most) = std::pair (lamp, green);
        }
        return most > 60 ? best : -1;
    };
    check (greenest() == 3, "the lamp of the reverb is on: " + juce::String (greenest()));
    function.setValueNotifyingHost (0.0f);
    pedal->refresh();
    check (greenest() == 0, "and now that of dry and wet: " + juce::String (greenest()));
    power.setValueNotifyingHost (0.0f);
    pedal->refresh();
    check (greenest() == -1, "all are dark when it is off");
}

/** Every amp has a control for each of its parameters, on its front, and none covers another. */
void ampFronts()
{
    barulheira::Plugin plugin (noPresets());
    Editor editor (plugin);
    editor.setSection (barulheira::Section::amps);
    const auto value = [&plugin] (const juce::String& id) { return plugin.params.getRawParameterValue (id)->load(); };

    for (const auto& type : barulheira::ampTypes())
    {
        plugin.setAmp (0, type.id);
        plugin.dispatchPendingMessages();
        auto* amp = editor.rig.getAmp (0);
        const auto body = amp->body().toNearestInt();
        const auto what = " of " + type.id;
        std::vector<juce::Component*> controls;
        std::vector<barulheira::PaintedSwitch*> choices;     // each stands for one of several values
        juce::StringArray titles;
        juce::String chosen;

        for (auto* child : amp->getChildren())
        {
            check (body.contains (child->getBounds().reduced (child->getWidth() / 5)), child->getTitle() + what + " is on its front");

            if (dynamic_cast<barulheira::Led*> (child) == nullptr)
            {
                if (child->isVisible())                         // else another control has the same place right now
                    controls.push_back (child);

                titles.add (child->getTitle());
            }

            check (dynamic_cast<barulheira::Toggle*> (child) == nullptr, "its switches look like the real ones" + what);

            if (auto* button = dynamic_cast<barulheira::PaintedSwitch*> (child); button != nullptr && ! button->getClickingTogglesState())
            {
                choices.push_back (button);
                chosen << button->getTitle() << ", ";
            }
        }

        check (titles.contains ("Amp 1 On"), "it can be switched on" + what);

        for (const auto* p : plugin.getParameters())
            if (const auto& id = dynamic_cast<const juce::AudioProcessorParameterWithID&> (*p).paramID; id.startsWith ("amp1_" + type.id + "_"))
                check (titles.contains (p->getName (64)) || chosen.contains (p->getName (64) + " ") || isInMenu (plugin, id), "there is a control for " + id);

        const auto isAt = [] (juce::Component* c, juce::Point<int> at) { return c->getBounds().contains (at) && c->hitTest (at.x - c->getX(), at.y - c->getY()); };
        // Two knobs on the same axis: the upper one leaves a ring of the lower one free, wide enough for the mouse.
        const auto onOneAxis = [] (juce::Component* lower, juce::Component* upper)
        {
            return dynamic_cast<barulheira::Knob*> (lower) != nullptr && dynamic_cast<barulheira::Knob*> (upper) != nullptr
                && lower->getBounds().getCentre().getDistanceFrom (upper->getBounds().getCentre()) <= 1 && lower->getWidth() >= upper->getWidth() + 16;
        };
        std::map<juce::Component*, juce::Rectangle<int>> reach;
        juce::StringArray shared;

        for (int y = body.getY(); y < body.getBottom(); y += 2)
        {
            for (int x = body.getX(); x < body.getRight(); x += 2)
            {
                juce::Component* first = nullptr;

                for (auto* c : controls)
                {
                    if (! isAt (c, { x, y }))
                        continue;

                    reach[c] = reach[c].isEmpty() ? juce::Rectangle<int> (x, y, 2, 2) : reach[c].getUnion ({ x, y, 2, 2 });

                    if (first != nullptr && ! onOneAxis (first, c))
                        shared.addIfNotAlreadyThere (first->getTitle() + " and " + c->getTitle());

                    first = c;
                }
            }
        }

        check (shared.isEmpty(), "no control covers another" + what + ": " + shared.joinIntoString (", "));

        // 18 knobs in a row, or five sliders in a small field, leave less room.
        const auto least = [] (auto* c) { return dynamic_cast<barulheira::Fader*> (c) != nullptr ? 22 : dynamic_cast<barulheira::Knob*> (c) != nullptr ? 26 : 28; };
        for (auto* c : controls)
            check (reach[c].getWidth() >= least (c) && reach[c].getHeight() >= least (c), c->getTitle() + what + " is easy to hit: " + reach[c].toString());

        for (auto* c : controls)
        {
            auto* button = dynamic_cast<barulheira::PaintedSwitch*> (c);

            if (button == nullptr || ! button->getClickingTogglesState())
                continue;

            juce::String id;
            for (const auto* p : plugin.getParameters())
                if (p->getName (64) == button->getTitle())
                    id = dynamic_cast<const juce::AudioProcessorParameterWithID&> (*p).paramID;

            const auto before = value (id);
            button->setToggleState (before < 0.5f, juce::sendNotificationSync);
            check (! juce::approximatelyEqual (value (id), before), "the picture of " + id + " switches it");
            button->setToggleState (before > 0.5f, juce::sendNotificationSync);
            check (juce::approximatelyEqual (value (id), before), "and back");

            if (button->getTitle().endsWith ("Low Input"))
            {
                const auto x = button->getWidth() / 2, upper = button->getHeight() / 4, lower = 3 * button->getHeight() / 4;
                check (before < 0.5f && ! button->hitTest (x, upper) && button->hitTest (x, lower), "the cable is in the upper jack, so the lower one can be clicked");
                button->setToggleState (true, juce::sendNotificationSync);
                check (button->hitTest (x, upper) && ! button->hitTest (x, lower), "and the other way round");
            }
        }

        // From the last to the first and back, so that every one is pressed while another one is on.
        const auto isOn = [] (const auto* button) { return button->getToggleState(); };
        check (choices.empty() || std::count_if (choices.begin(), choices.end(), isOn) == 1, "one of the choices is on" + what);
        for (size_t i = 0; i < 2 * choices.size(); ++i)
        {
            auto* button = choices[i < choices.size() ? choices.size() - 1 - i : i - choices.size()];
            button->onClick();
            check (button->getToggleState() && std::count_if (choices.begin(), choices.end(), isOn) == 1, "a click chooses " + button->getTitle());

            // Such a button chooses first, and goes on from the second click
            if (const auto name = button->getTitle().fromLastOccurrenceOf (", ", false, false); name.endsWith (" next"))
                for (const auto* p : plugin.getParameters())
                    if (p->getName (64) + " next" == name)
                    {
                        const auto before = p->getValue();
                        button->onClick();
                        check (! juce::approximatelyEqual (p->getValue(), before) && button->getToggleState(), "the next click goes on with " + name);
                    }
        }

        for (auto* c : controls)
        {
            auto* lever = dynamic_cast<barulheira::Selector*> (c);

            if (lever == nullptr)
                continue;

            const auto sideways = type.id == "orlando_jc_120";      // the only one that turns
            for (const auto& [share, choice] : { std::pair { 0.85f, 2.0 }, std::pair { 0.5f, 1.0 }, std::pair { 0.15f, 0.0 } })
            {
                const auto p = juce::Point<float> (sideways ? share : 0.5f, sideways ? 0.5f : share) * juce::Point<float> ((float) lever->getWidth(), (float) lever->getHeight());
                lever->mouseDown (mouse (*lever, p, p));
                checkNear (lever->getValue(), choice, 0.0, "a click at " + juce::String (share) + " of " + lever->getTitle() + what);
            }
        }
    }

    plugin.setAmp (0, "orlando_jc_120");
    plugin.dispatchPendingMessages();
    for (auto* child : editor.rig.getAmp (0)->getChildren())
        if (auto* button = dynamic_cast<barulheira::PaintedSwitch*> (child); button != nullptr && button->getTitle() == "Amp 1 Orlando JC-120 Effect Channel Off, Amp 1 Orlando JC-120 Low Input On")
            button->onClick();
    check (value ("amp1_orlando_jc_120_effect_channel") < 0.5f && value ("amp1_orlando_jc_120_low") > 0.5f, "a jack chooses channel and input in one click");
}

/** The arrows go through all amps, and each one slides in from the side of the arrow. */
void ampArrows()
{
    barulheira::Plugin plugin (noPresets());
    Editor editor (plugin);
    auto& rig = editor.rig;
    editor.setSection (barulheira::Section::amps);
    const auto& types = barulheira::ampTypes();
    const auto count = (int) types.size();
    const auto loaded = [&plugin] (int slot) { return plugin.getAmps().get()[(size_t) slot].amp; };
    const auto left = [&rig] (int slot) { return rig.getLocalArea (rig.getAmp (slot), rig.getAmp (slot)->body()).getX(); };
    const auto place = [&rig] { return rig.pictureBounds (0).getX(); };

    for (const auto direction : { 1, -1 })
    {
        const auto start = loaded (0);
        juce::StringArray seen;

        for (int i = 0; i < count; ++i)
        {
            rig.getArrow (direction).onClick();
            plugin.dispatchPendingMessages();
            seen.addIfNotAlreadyThere (loaded (0));
            check ((float) direction * (left (0) - place()) > 700.0f, "the amp comes from the side of the arrow");
            rig.finishMoving();
            checkNear (left (0), place(), 1.0, "and ends in its place");
        }
        check (seen.size() == count && loaded (0) == start, "the arrows go through every amp and come back");
    }

    // By itself, and pressed again on the way.
    rig.getArrow (1).onClick();
    plugin.dispatchPendingMessages();
    // Until it has moved. A busy computer needs longer.
    for (int i = 0; i < 200 && left (0) >= place() + 900.0f; ++i)
        runTimers (10);
    const auto half = left (0);
    check (half > place() + 1.0f && half < place() + 900.0f, "it is on its way: " + juce::String (half));
    rig.getArrow (1).onClick();
    plugin.dispatchPendingMessages();
    check (left (0) > half, "the next one follows behind it");
    runTimers (600);
    checkNear (left (0), place(), 1.0, "it arrives by itself");

    // The amp of the other slot is left out, which would copy its cabinet and knobs.
    rig.getTab (1).onClick();
    rig.getArrow (1).onClick();
    plugin.dispatchPendingMessages();
    check (loaded (1) == types.front().id, "from an empty slot the first amp comes next");
    plugin.setCab (1, {});

    for (int i = 0; i < count; ++i)
    {
        rig.getArrow (1).onClick();
        plugin.dispatchPendingMessages();
        check (loaded (1) != loaded (0) && plugin.getAmps().get()[1].cab.isEmpty(), "the arrows keep the cabinet");
    }

    // Leaving in the middle of it
    rig.getArrow (1).onClick();
    plugin.dispatchPendingMessages();
    rig.getTab (0).onClick();
    checkNear (left (0), place(), 1.0, "changing the tab ends the movement");
    rig.getArrow (-1).onClick();
    plugin.dispatchPendingMessages();
    editor.setSection (barulheira::Section::cabs);
    editor.setSection (barulheira::Section::amps);
    checkNear (left (0), place(), 1.0, "and so does changing the page");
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
    check (bar.stereo.getRight() < Editor::baseWidth / 3, "these stand at the left");

    check (bar.sideA.getX() > bar.stereo.getRight() && bar.sideB.getX() == bar.sideA.getRight() && bar.sideA.getBounds().getHeight() == bar.mono.getHeight(), "A and B are beside mono and stereo");
    check (bar.redo.getX() == bar.undo.getRight() && bar.redo.getRight() < bar.tempo.getX() && bar.undo.getX() > Editor::baseWidth / 2 + 60, "undo and redo are left of the tempo");
}

/** All choices of a menu that can be clicked, as "Folder/Name". */
void collect (const juce::PopupMenu& menu, const juce::String& path, std::map<juce::String, juce::PopupMenu::Item>& found)
{
    for (juce::PopupMenu::MenuItemIterator i (menu); i.next();)
    {
        const auto& item = i.getItem();

        if (item.subMenu != nullptr)
            collect (*item.subMenu, path + item.text + "/", found);
        else if (item.action != nullptr)
            found[path + item.text] = item;
    }
}

const auto choicesOf = [] (const juce::PopupMenu& menu) { std::map<juce::String, juce::PopupMenu::Item> found; collect (menu, {}, found); return found; };

/** Small, medium, large and huge, and a list to choose from. */
void windowSizes()
{
    using barulheira::WindowSize;
    const auto is = [] (const juce::Component& c, int w, int h) { return c.getWidth() == w && c.getHeight() == h; };

    for (const auto isApp : { false, true })
    {
        const auto where = juce::String (isApp ? " in the app" : " in a DAW");
        if (isApp)
            juce::AudioProcessor::setTypeOfNextNewPlugin (juce::AudioProcessor::wrapperType_Standalone);
        const TemporaryFolder place;
        barulheira::Plugin plugin (place.folder);
        juce::AudioProcessor::setTypeOfNextNewPlugin (juce::AudioProcessor::wrapperType_Undefined);
        plugin.setBoard ({ "aperto", "grito" });
        plugin.dispatchPendingMessages();

        Editor editor (plugin, largeScreen);
        const auto& icon = editor.bottom.size;
        check (is (editor, 1180, 872) && ! editor.isResizable(), "a new project has the medium size, and no corner to drag" + where);
        check (icon.isVisible() && icon.onClick != nullptr && icon.getX() > editor.bottom.tempo.getRight() && (isApp ? icon.getRight() < editor.bottom.settings.getX() : icon.getRight() == editor.bottom.getWidth() - 20), "the icon is at the right" + where);

        auto calls = 0;
        editor.onWindowSize = [&calls] { ++calls; };
        const auto tickOf = [&editor]
        {
            juce::StringArray ticked;
            const auto menu = editor.createSizeMenu();
            for (juce::PopupMenu::MenuItemIterator i (menu); i.next();)
                if (i.getItem().isTicked)
                    ticked.add (i.getItem().text.upToFirstOccurrenceOf (" ", false, false));
            return ticked.joinIntoString (",");
        };
        check (tickOf() == "Medium", "it is marked: " + tickOf());

        for (const auto& [name, size, w, h] : { std::tuple { "Small", WindowSize::small, 885, 654 }, { "Medium", WindowSize::medium, 1180, 872 }, { "Large", WindowSize::large, 1475, 1090 }, { "Huge", WindowSize::huge, 1770, 1308 } })
        {
            auto menu = choicesOf (editor.createSizeMenu());
            check (menu.count (name) == 1 && menu[name].isEnabled, juce::String (name) + " is in the list" + where);
            menu[name].action();
            check (is (editor, w, h) && editor.getShownSize() == size && plugin.getWindowSize() == size, "and can be chosen: " + editor.getBounds().toString() + where);
            check (juce::String (name).startsWith (tickOf()) && tickOf().isNotEmpty(), "and is marked then: " + tickOf());

            // Each pedal starts at a whole pixel, or its picture gets soft.
            for (auto* pedal : pedalsOf (editor))
            {
                const auto corner = editor.getLocalPoint (pedal, juce::Point<float>());
                checkNear (corner.getDistanceFrom (corner.roundToInt().toFloat()), 0.0, 0.01, pedal->getPedalID() + " lies on whole pixels" + where + ", " + name);
            }
        }
        check (calls == 4, "the app hears about it before");

        // A maximised window
        editor.setSize (3440, 1360);
        check (editor.getShownSize() == WindowSize::huge && editor.board.getWidth() > 2000, "a maximised one has the largest that fits, and room for more pedals");
        editor.setSize (1920, 1017);
        check (editor.getShownSize() == WindowSize::medium && tickOf() == "Medium", "also on a smaller screen");
        check (plugin.getWindowSize() == WindowSize::huge, "the project keeps the chosen one");

        // The same project on a laptop
        Editor laptop (plugin, juce::Point<int> (1366, 700));
        check (is (laptop, 885, 654) && plugin.getWindowSize() == WindowSize::huge, "a small screen gets a smaller window, but the project stays as it is" + where);
        auto menu = choicesOf (laptop.createSizeMenu());
        check (menu["Small"].isEnabled && ! menu["Medium  (too large for this screen)"].isEnabled && menu.count ("Medium  (too large for this screen)") == 1, "what does not fit cannot be chosen" + where);
    }
}

/** Search, filter, sorting and the keys of the same panel. */
void addPanelSearch (double)
{
    using barulheira::Section;
    using Panel = barulheira::AddPanel;
    using Key = juce::KeyPress;
    barulheira::Plugin plugin (noPresets());
    setPedals (plugin, { "aperto" });
    plugin.setAmps ({});
    Editor editor (plugin);
    editor.setVisible (true);
    auto& panel = editor.add;
    const auto settle = [&] { runTimers (30); plugin.dispatchPendingMessages(); editor.refresh(); };
    const auto shown = [] (Panel::Grid& grid)
    {
        juce::StringArray ids;
        for (const auto& item : grid.items)
            if (item->isVisible())
                ids.add (item->id);
        return ids;
    };
    const auto pedals = [&] { return shown (panel.getPedals()); };
    const auto press = [&] (int code) { const auto used = panel.keyPressed (Key (code)); settle(); return used; };
    const auto choose = [] (barulheira::Dropdown& menu, const juce::String& text) { choicesOf (menu.createMenu())[text].action(); };
    const auto pointed = [&panel] { auto* item = panel.getPointedAt(); return item != nullptr ? item->id : juce::String(); };
    const auto isSorted = [] (Panel::Grid& grid, const auto& valueOf)
    {
        for (size_t i = 1; i < (size_t) grid.shown; ++i)
            if (valueOf (*grid.items[i]) < valueOf (*grid.items[i - 1]))
                return false;
        return true;
    };

    // Every one has its types and its load.
    const auto checkTypes = [] (const auto& all, const juce::StringArray& names)
    {
        juce::StringArray used;
        for (const auto& type : all)
        {
            const auto* found = barulheira::findGearType (type.id);
            check (found != nullptr && ! found->types.isEmpty() && found->load > 0.0f, type.id + " is in the table of ui/GearTypes.cpp");
            if (found != nullptr)
                for (const auto& name : found->types)
                    check (names.contains (name), type.id + " has a type that exists: " + name), used.addIfNotAlreadyThere (name);
        }
        check (used.size() == names.size(), "no type is empty");
    };
    checkTypes (barulheira::pedalTypes(), barulheira::pedalTypeNames());
    checkTypes (barulheira::ampTypes(), barulheira::ampTypeNames());

    // Pedals
    editor.setAddOpen (true);
    const auto count = (int) barulheira::pedalTypes().size();
    check (choicesOf (panel.getFilter().createMenu())["All pedals"].isTicked && choicesOf (panel.getSort().createMenu())["Alphabetical"].isTicked, "all of them, by name");
    check (pedals().size() == count && pointed() == pedals()[0] && isSorted (panel.getPedals(), [] (const auto& i) { return barulheira::plain (i.getName()); }), "from A to Z, with the first one marked: " + pedals().joinIntoString (",") + ", " + pointed());
    for (auto* tool : std::initializer_list<juce::Component*> { &panel.getSearch(), &panel.getFilter(), &panel.getSort() })
        check (tool->getRight() < panel.getWidth() / 2 && tool->getBottom() <= panel.getPedals().viewport.getY(), "the tools are at the top left");
    check (panel.getSearch().getRight() < panel.getFilter().getX() && panel.getFilter().getRight() < panel.getSort().getX() && panel.getSort().getRight() < panel.getReset().getX(), "side by side");

    choose (panel.getFilter(), "Fuzz");
    check (pedals().size() == 6 && pedals().contains ("fabrica") && pedals().contains ("careta") && pedals().contains ("pelo") && pedals().contains ("mofo") && pedals().contains ("torto") && pedals().contains ("catavento"), "only the fuzzes, also one that is a wah too: " + pedals().joinIntoString (","));
    panel.setSearch ("car");
    check (pedals() == juce::StringArray ("careta"), "search and filter together");
    choose (panel.getFilter(), "All pedals");
    panel.setSearch ("faisca");
    check (pedals() == juce::StringArray ("faisca"), "accents do not matter");
    panel.setSearch ("orbita");
    check (pedals() == juce::StringArray ("orbita"), "nor those of capitals");
    panel.setSearch ("phaser");
    check (pedals().contains ("noventa") && pedals().contains ("espiral") && ! pedals().contains ("fado"), "what a pedal does is found if no name fits");
    panel.setSearch ("xyz");
    check (pedals().isEmpty() && pointed().isEmpty() && press (Key::returnKey) && press (Key::downKey) && plugin.getBoard().getOrder().size() == 1, "nothing fits, and the keys do nothing");
    panel.setSearch ({});

    choose (panel.getSort(), "CPU load");
    check (pedals().size() == count && isSorted (panel.getPedals(), [] (const auto& i) { return i.type.load; }), "the leanest first");
    choose (panel.getSort(), "Type");
    check (isSorted (panel.getPedals(), [] (const auto& i) { return barulheira::pedalTypeNames().indexOf (i.type.types[0]); }), "by type");
    choose (panel.getSort(), "Alphabetical");

    // Keys
    const auto all = pedals();
    const auto columns = panel.getPedals().columns;
    check (press (Key::rightKey) && pointed() == all[1] && press (Key::downKey) && pointed() == all[1 + columns] && press (Key::leftKey) && pointed() == all[columns], "the arrows move");
    press (Key::leftKey);
    check (pointed() == all[columns - 1], "on to the row above");
    press (Key::upKey);
    check (pointed() == all[columns - 1], "and stop at the top");
    for (int i = 0; i < count; ++i)
        press (Key::downKey);
    check (panel.getPointedAt() != nullptr && panel.getPedals().viewport.getViewArea().contains (panel.getPointedAt()->getBounds()) && all.indexOf (pointed()) / columns == (count - 1) / columns, "down to the last row, which scrolls into view");

    for (const auto letter : juce::String ("fado"))
        check (editor.keyPressed (Key (letter, 0, letter)), "letters search at once");
    check (panel.getSearch().getText() == "fado" && pointed() == "fado", "and mark the first one found: " + pointed());
    press (Key::returnKey);
    check (plugin.getBoard().getOrder().contains ("fado") && panel.getPointedAt()->isInUse() && panel.isVisible(), "Enter adds it");
    press (Key::returnKey);
    check (! plugin.getBoard().getOrder().contains ("fado") && ! panel.getPointedAt()->isInUse(), "Enter again takes it away");
    editor.keyPressed (Key (Key::backspaceKey));
    check (panel.getSearch().getText() == "fad", "Backspace takes a letter away");
    editor.keyPressed (Key (Key::escapeKey));
    check (! panel.isVisible() && ! panel.keyPressed (Key (Key::returnKey)), "Esc closes it, and then it takes no keys");
    editor.setAddOpen (true);
    check (panel.getSearch().isEmpty() && pedals().size() == count, "it opens without a search");

    // Amps. The parameters of each are found by how their IDs start.
    for (const auto& a : barulheira::ampTypes())
        for (const auto& b : barulheira::ampTypes())
            check (! a.id.startsWith (b.id + "_"), a.id + " does not start like " + b.id);
    editor.setSection (Section::amps);
    editor.setAddOpen (true);
    check (choicesOf (panel.getFilter().createMenu())["All amps"].isTicked, "amps have types of their own");
    choose (panel.getFilter(), "Bass");
    check (shown (panel.getAmps (0)).size() > 2, "there are several for bass");
    panel.setSearch ("Amparo");
    for (const auto slot : { 0, 1, 2 })
        check (shown (panel.getAmps (slot)) == juce::StringArray ("amparo_b15", "amparo_svt"), "all slots show the same: " + shown (panel.getAmps (slot)).joinIntoString (","));
    check (panel.getPan (0).getY() >= panel.getSearch().getBottom(), "Amp 1 and Amp 2 are below the tools");
    press (Key::returnKey);
    check (plugin.getAmps().get()[0].amp == "amparo_b15", "Enter chooses the left one");
    press (Key::rightKey);
    check (panel.getPointedAt() == panel.getAmps (1).items[0].get(), "the arrows go over to the next amp");
    press (Key::downKey);
    press (Key::returnKey);
    check (plugin.getAmps().get()[0].amp == "amparo_b15" && plugin.getAmps().get()[1].amp == "amparo_svt", "and Enter chooses the one there");
    press (Key::rightKey);
    press (Key::rightKey);
    check (panel.getPointedAt() == panel.getAmps (2).items[1].get(), "they stop at the last one");
    press (Key::leftKey);
    press (Key::leftKey);
    press (Key::leftKey);
    check (panel.getPointedAt() == panel.getAmps (0).items[1].get(), "and back");

    // The rows above them
    check (panel.titleOf (0) == "Amp 1 (Amparo B-15)" && panel.titleOf (1) == "Amp 2 (Amparo SVT)", "each side says what it has: " + panel.titleOf (0) + ", " + panel.titleOf (1));
    for (const auto slot : { 0, 1 })
    {
        const auto last = panel.getLocalArea (&panel.getAmps (slot).content, panel.getAmps (slot).items[1]->getBounds());
        check (panel.getRemove (slot).isVisible() && panel.getRemove (slot).getRight() == last.getRight() && panel.getPan (slot).getRight() < panel.getRemove (slot).getX(), "Remove is at the right of the row, above the last block");
    }
    panel.getRemove (0).onClick();
    settle();
    check (plugin.getAmps().get()[0].amp.isEmpty() && plugin.getAmps().get()[1].amp == "amparo_svt" && panel.titleOf (0) == "Amp 1" && ! panel.getRemove (0).isEnabled() && panel.getRemove (1).isEnabled() && panel.isVisible(), "Remove takes out only its own amp");
    editor.setSection (Section::pedals);
    editor.setAddOpen (true);
    check (! panel.getRemove (0).isVisible() && ! panel.getRemove (1).isVisible(), "pedals have none");
}

/** What the real one has on its back is in the menu of a right-click. */
void menusOfAmps()
{
    barulheira::Plugin plugin (noPresets());

    for (const auto& type : barulheira::ampTypes())
        for (int slot = 0; slot < AmpRig::slots; ++slot)
        {
            plugin.setAmp (slot, type.id);
            const auto id = AmpRig::slotID (slot);
            auto menu = choicesOf (barulheira::createPedalMenu (plugin, id, false));
            check (menu.contains ("Remove amp") && menu.contains ("Switch off"), "the menu of " + type.id);

            for (const auto& choice : type.createLayout().choices)
            {
                auto& parameter = *dynamic_cast<juce::AudioParameterChoice*> (plugin.params.getParameter (id + "_" + type.id + "_" + choice.control));

                for (int i = parameter.choices.size(); --i >= 0;)
                {
                    menu[choice.title + "/" + parameter.choices[i]].action();
                    check (parameter.getIndex() == i, choice.title + " of " + type.id + " can be set to " + parameter.choices[i]);
                }
            }
        }
}

/** The meters in the dials, the page keys, the row with the name, and the settings of the app. */
void windowParts()
{
    using barulheira::SettingsView;
    using Key = juce::KeyPress;
    const Key pageDown (Key::pageDownKey), pageUp (Key::pageUpKey), escape (Key::escapeKey);

    for (const auto isApp : { false, true })
    {
        const auto where = juce::String (isApp ? " in the app" : " in a DAW");
        if (isApp)
            juce::AudioProcessor::setTypeOfNextNewPlugin (juce::AudioProcessor::wrapperType_Standalone);
        const TemporaryFolder place;
        barulheira::Plugin plugin (place.folder);
        juce::AudioProcessor::setTypeOfNextNewPlugin (juce::AudioProcessor::wrapperType_Undefined);
        Editor editor (plugin, largeScreen);
        auto& cog = editor.bottom.settings;

        check (cog.isVisible() == isApp, "the cog is only in the app" + where);
        check (editor.name.github.getRight() == editor.getWidth() - 20 && editor.name.github.getX() > Editor::baseWidth / 2, "GitHub is at the right" + where);

        // Presets
        const auto first = plugin.presets.getCurrentPath();
        check (editor.keyPressed (pageDown), "Page Down is taken" + where);
        const auto second = plugin.presets.getCurrentPath();
        check (second != first && editor.keyPressed (pageUp) && plugin.presets.getCurrentPath() == first, "Page Down goes to the next preset and Page Up back" + where);
        check (! editor.keyPressed (Key (Key::spaceKey)), "space is for others" + where);
        editor.setLive (true);
        editor.keyPressed (pageDown);
        check (plugin.presets.getCurrentPath() == second, "also in the live view" + where);
        editor.setLive (false);
        editor.setBrowserOpen (true);
        check (! editor.keyPressed (pageDown) && plugin.presets.getCurrentPath() == second, "but not behind an open list" + where);
        editor.setBrowserOpen (false);

        // Levels in the dials
        auto& input = editor.strip.getInput();
        const auto shown = [&input] (const char* what) { return input.getSlider().getProperties()[what]; };
        input.setLevel (0.1f);
        checkNear ((double) shown ("level"), 2.0 / 3.0, 0.001, "-20 dB fills two thirds" + where);
        check (! (bool) shown ("clipped"), "without clipping" + where);
        input.setLevel (1.2f);
        input.setLevel (0.0f);
        check ((bool) shown ("clipped") && (double) shown ("level") > 0.9, "clipping stays, and the level falls slowly" + where);
        input.mouseDown (mouse (input.getSlider(), {}, {}));
        check (! (bool) shown ("clipped"), "until it is clicked" + where);

        if (! isApp)
            continue;

        // Settings
        auto& settings = editor.settings;
        cog.onClick();
        check (settings.isVisible() && settings.getTab() == SettingsView::Tab::midi && ! settings.getButton (SettingsView::Tab::audio).isVisible(), "without a sound card there is only MIDI");
        cog.onClick();
        check (! settings.isVisible(), "a second click closes them");
        settings.createAudioPage = [] { return std::make_unique<juce::Component>(); };
        cog.onClick();
        check (settings.getTab() == SettingsView::Tab::audio && settings.getAudioPage() != nullptr && settings.getAudioPage()->isVisible() && ! settings.midi.isVisible(), "they open with the sound card");
        settings.getButton (SettingsView::Tab::midi).onClick();
        check (settings.isVisible() && settings.midi.isVisible() && settings.getAudioPage() == nullptr, "MIDI is on the second page");
        check (editor.keyPressed (escape) && ! settings.isVisible(), "Esc closes them");
        cog.onClick();
        check (settings.getTab() == SettingsView::Tab::audio, "and they start with the first page again");
        editor.setBrowserOpen (true);
        check (! settings.isVisible(), "the list of presets takes their place");
        editor.setBrowserOpen (false);
        editor.bottom.setProblem ("No sound card is open.");
        check (cog.getTooltip().startsWith ("No sound card is open."), "the cog tells what is wrong");
    }
}

/** The tempo at the right end of the bottom row. */
void tempoRow()
{
    {
        // A DAW has its own.
        barulheira::Plugin plugin (noPresets());
        Editor editor (plugin);
        check (editor.studio == nullptr && ! editor.sections.hasStudio(), "no Studio in a DAW");
        check (editor.bottom.tempo.isVisible() && ! editor.bottom.tempo.tap.isVisible() && ! editor.bottom.tempo.metronome.isVisible() && ! editor.bottom.tempo.number.isEditable(), "in a DAW the tempo is only shown");
    }

    AppRig rig ({}, 48000.0, 512, {});
    auto& tempo = rig.plugin.tempo;
    Editor editor (rig.plugin);
    auto& bar = editor.bottom.tempo;
    const auto& cog = editor.bottom.settings;
    check (bar.getX() > Editor::baseWidth / 2 && bar.getRight() < cog.getX() && editor.bottom.getWidth() - cog.getRight() == 20, "tempo, TAP and metronome are at the right, before the cog");
    check (bar.metronome.getRight() == bar.number.getX() && bar.number.getRight() < bar.tap.getX() && bar.tap.getRight() <= bar.getWidth(), "metronome and tempo together, then TAP");
    check (bar.number.getText() == "120.0 BPM", "shows the tempo: " + bar.number.getText());

    const auto type = [&bar] (const juce::String& text)
    {
        bar.number.showEditor();
        bar.number.getCurrentTextEditor()->setText (text, false);
        bar.number.hideEditor (false);
        return bar.number.getText();
    };
    check (type ("93,5") == "93.5 BPM" && juce::exactlyEqual (tempo.get(), 93.5), "typing sets it, also with a comma");
    check (type ("") == "93.5 BPM" && type ("0") == "93.5 BPM", "nothing changes nothing");
    check (type ("999") == "300.0 BPM" && type ("5") == "30.0 BPM", "within its limits");

    type ("100");
    drag (static_cast<juce::Component&> (bar.number), bar.number, bar.number, { 20.0f, 20.0f }, { 20.0f, -40.0f });
    checkNear (tempo.get(), 120.0, 0.01, "dragging up makes it faster");
    bar.tap.onClick();
    check (juce::exactlyEqual (tempo.get(), 120.0), "one tap does nothing yet");

    bar.metronome.onClick();
    check (tempo.metronome && bar.metronome.getToggleState(), "the metronome goes on");
    bar.metronome.onClick();
    check (! tempo.metronome && ! bar.metronome.getToggleState(), "and off");

    auto choices = choicesOf (bar.createMenu());
    choices["Beats in a bar/7"].action();
    choices["Level/-24 dB"].action();
    choices = choicesOf (bar.createMenu());
    check (tempo.beatsPerBar == 7 && tempo.levelDb <= -24.0f && choices["Beats in a bar/7"].isTicked && choices["Level/-24 dB"].isTicked && ! choices["Level/-12 dB"].isTicked, "its menu has beats and level");
}

void liveView()
{
    const auto test = [] (barulheira::Plugin& plugin, const juce::String& where)
    {
        Editor editor (plugin, largeScreen);
        auto& live = editor.live;
        auto& views = editor.viewSwitch;
        const auto place = views.getBounds();
        juce::Component* doubler = nullptr;
        visitAll (editor.strip, [&doubler] (juce::Component& c) { if (c.getTitle() == "Doubler") doubler = &c; });
        const auto gap = doubler != nullptr ? editor.getLocalArea (doubler, doubler->getLocalBounds()).getX() - place.getRight() : -1;
        check (gap >= 0 && gap < 20, "the two views are right before the doubler" + where);
        check (views.live.getBottom() == views.studio.getY() && views.live.getX() == views.studio.getX(), "one above the other" + where);
        check (views.studio.getToggleState() && ! views.live.getToggleState(), "Studio is lit at first" + where);
        visitAll (editor.strip, [&] (juce::Component& c) { if (c.getNumChildComponents() == 0 && &c != &editor.strip) check (! editor.getLocalArea (&c, c.getLocalBounds()).intersects (place), "and covers nothing" + where); });

        editor.setSection (barulheira::Section::amps);
        editor.setTunerOpen (true);
        views.live.onClick();
        views.live.onClick();            // a second click changes nothing
        check (live.isVisible() && live.getBounds() == juce::Rectangle<int> (Editor::baseWidth, Editor::baseHeight) && plugin.isLive(), "it opens the live view" + where);
        check (! editor.strip.isVisible() && ! editor.rig.isVisible() && ! editor.chain.isVisible() && ! editor.bottom.isVisible() && ! editor.tuner.isVisible(), "and nothing else is there" + where);
        check (views.isVisible() && views.getBounds() == place && views.live.getToggleState() && ! views.studio.getToggleState(), "but the two buttons are in the same place, with Live lit" + where);
        check (plugin.tuner.listening && ! plugin.tuner.open, "the tuner works without silence" + where);
        check (live.tempo.tap.isVisible() == plugin.isApp() && live.tempo.metronome.isVisible() == plugin.isApp(), "TAP and metronome are for the app" + where);

        // Any number of tiles
        for (int count = 0; count <= 17; ++count)
        {
            auto board = barulheira::Board::everyPedal();
            board.removeString (AmpRig::id);
            board.removeRange (juce::jmin (15, count), board.size());
            plugin.setAmps ({});
            plugin.setBoard (board);
            for (int slot = 0; slot < count - 15; ++slot)
                plugin.setAmp (slot, "fenda_dupla");
            plugin.dispatchPendingMessages();

            const auto& tiles = live.getTiles();
            check ((int) tiles.size() == count, juce::String (count) + " tiles" + where);

            for (size_t i = 0; i < tiles.size(); ++i)
            {
                check (live.getLocalBounds().contains (tiles[i]->getBounds()) && tiles[i]->getWidth() > 110 && tiles[i]->getHeight() > 60, "a tile is easy to hit, " + juce::String (count) + where);
                for (auto* other : live.getChildren())
                    check (other == tiles[i].get() || ! other->getBounds().intersects (tiles[i]->getBounds()), "and covers nothing, " + juce::String (count) + where);
                if (i > 0)
                    check (tiles[i]->getY() > tiles[i - 1]->getY() || tiles[i]->getX() > tiles[i - 1]->getX(), "in the order of the signal" + where);
            }
        }

        const auto& tile = *live.getTiles().front();
        const auto isOn = [&] { return *plugin.params.getRawParameterValue (tile.id + "_on") > 0.5f; };
        const auto before = isOn();
        live.getTiles().front()->setToggleState (! before, juce::sendNotificationSync);
        check (isOn() != before, "a tile switches its pedal" + where);
        live.getTiles().front()->setToggleState (before, juce::sendNotificationSync);
        check (isOn() == before, "and back" + where);

        const auto preset = plugin.presets.getCurrentPath();
        live.next.onClick();
        check (plugin.presets.getCurrentPath() != preset, "the arrows change the preset" + where);
        plugin.dispatchPendingMessages();
        check (live.isVisible(), "and the view stays" + where);

        views.studio.onClick();
        check (! live.isVisible() && editor.strip.isVisible() && editor.rig.isVisible() && editor.chain.isVisible() && ! plugin.isLive() && ! plugin.tuner.listening, "back to the page from before" + where);

        // Projects know it.
        plugin.setLive (true);
        juce::MemoryBlock state;
        plugin.getStateInformation (state);
        plugin.setLive (false);
        plugin.setStateInformation (state.getData(), (int) state.getSize());
        plugin.dispatchPendingMessages();
        check (live.isVisible() && Editor (plugin).live.isVisible(), "a project opens with its view" + where);
    };

    {
        barulheira::Plugin plugin (noPresets());
        test (plugin, " in a DAW");
        check (! plugin.tuner.listening, "closing the window ends listening");
    }

    AppRig rig ({}, 48000.0, 512, {});
    test (rig.plugin, " in the app");
}

void studioPage()
{
    AppRig rig ({}, 48000.0, 512, {});
    auto& plugin = rig.plugin;
    auto& studio = rig.studio();
    Editor editor (plugin);
    check (editor.sections.hasStudio() && editor.studio != nullptr, "the app has a Studio");
    check (editor.sections.getButton (barulheira::Section::studio).getX() > editor.sections.getButton (barulheira::Section::cabs).getX(), "beside the cabinets");
    editor.sections.getButton (barulheira::Section::studio).onClick();
    auto& page = *editor.studio;
    check (page.isVisible() && ! editor.board.isVisible() && ! editor.rig.isVisible() && editor.chain.isVisible() && page.getBounds() == editor.board.getBounds(), "its button opens the page");

    const auto places = [&page] (const juce::String& when)
    {
        for (auto* a : page.getChildren())
            for (auto* b : page.getChildren())
                if (a->isVisible() && b->isVisible())
                    check (page.getLocalBounds().contains (a->getBounds()) && (a == b || ! a->getBounds().intersects (b->getBounds())), "everything has its place on the page " + when + ": " + a->getTitle() + a->getName() + ", " + b->getTitle() + b->getName());
    };
    const auto play = [&rig] (int blocks) { auto audio = noise (2, 512 * blocks, 0.2f); rig.run (audio); };
    const auto settle = [&] { studio.wait(); editor.refresh(); };

    editor.refresh();
    places ("at first");
    check (page.getTakes().empty() && ! page.playButton.isEnabled() && ! page.mix.isEnabled() && page.record.isEnabled(), "without a track there is nothing to play or to mix");

    page.record.onClick();
    play (20);
    editor.refresh();
    check (studio.isRecording() && page.record.getToggleState() && page.getTakes().empty(), "the red button records");
    editor.setSection (barulheira::Section::pedals);
    play (20);
    editor.refresh();
    check (studio.isRecording(), "also while another page is open");
    editor.setSection (barulheira::Section::studio);
    editor.refresh();
    check (! page.guitar.getButton (0).isEnabled() && ! page.format.getButton (0).isEnabled(), "what is recorded cannot change now");
    page.record.onClick();
    settle();
    check (! studio.isRecording() && page.getTakes().size() == 1 && page.getStatus() == "Saved", "and stops: " + page.getStatus());

    // Playing it from the list
    const auto width = 272;
    const auto centre = [&] (int row, Part part) { return barulheira::StudioView::partBounds (page.getTakes()[(size_t) row], part, width).getCentre(); };
    check (! barulheira::StudioView::partBounds (page.getTakes()[0], Part::dry, width).intersects (barulheira::StudioView::partBounds (page.getTakes()[0], Part::chain, width)), "a button for each file");
    page.clickTake (0, { 40, 10 });
    settle();
    check (studio.getTrack() != nullptr && studio.getTrack()->file == page.getTakes()[0].file (Part::chain) && studio.isPlaying() && ! page.amps.isVisible(), "a click on the name plays the sound");
    page.clickTake (0, centre (0, Part::dry));
    settle();
    check (studio.getTrack()->file == page.getTakes()[0].file (Part::dry) && page.amps.isVisible() && page.amps.getToggleState() && ! page.mix.isEnabled(), "the other button plays the dry guitar, through the amps");
    places ("with a dry track");
    page.amps.onClick();
    check (! studio.isThroughAmps() && page.mix.isEnabled(), "or not through them");
    page.togglePlay();
    check (! studio.isPlaying(), "stops");
    page.togglePlay();
    check (studio.isPlaying(), "and goes on");
    page.togglePlay();

    // On the track
    auto& wave = page.trackWave;
    const auto seconds = studio.getTrack()->seconds;
    const auto at = [&wave, seconds] (double share) { return juce::Point<float> (wave.xOf (share * seconds), 40.0f); };
    drag (wave, wave, wave, at (0.7), at (0.3));
    checkNear (studio.getLoop().getStart(), 0.3 * seconds, 0.01, "dragging chooses a part, from here");
    checkNear (studio.getLoop().getEnd(), 0.7 * seconds, 0.01, "to there");
    drag (wave, wave, wave, at (0.5), at (0.5));
    play (1);
    check (! studio.getLoop().isEmpty() && std::abs (studio.getPosition() - 0.5 * seconds) < 0.02, "a click in it goes there");
    drag (wave, wave, wave, at (0.9), at (0.9));
    check (studio.getLoop().isEmpty(), "a click outside ends it");
    page.level.setValue (-9.0, juce::sendNotificationSync);
    page.speed.setValue (75.0, juce::sendNotificationSync);
    settle();
    check (studio.getSettings().trackDb <= -9.0f && juce::exactlyEqual (studio.getSpeed(), 0.75) && ! studio.isLoading(), "level and speed");

    // What to record
    page.guitar.getButton (1).onClick();
    page.format.getButton (1).onClick();
    page.record.onClick();
    play (30);
    page.record.onClick();
    settle();
    const auto takes = page.getTakes();
    check (takes.size() == 2 && ! takes[0].has (Part::dry) && takes[0].file (Part::chain).hasFileExtension ("flac") && takes[0].file (Part::mix).hasFileExtension ("flac"), "chain and mix as FLAC");

    // The menu of a recording
    auto choices = choicesOf (page.createTakeMenu (1));
    check (choices.count ("Rename") == 1 && choices.count ("Show in folder") == 1 && choices.count ("Delete/Yes, move all 2 files to the recycle bin") == 1, "rename, show, delete");
    choices["Rename"].action();
    check (page.getField().isVisible() && page.getStatus().startsWith ("New name"), "asks for the name");
    page.getField().setText ("Solo", false);
    page.finishAsking (true);
    settle();
    check (! page.getField().isVisible() && page.getTakes()[1].name == "Solo", "and changes it");
    choices = choicesOf (page.createTakeMenu (1));
    choices["Rename"].action();
    page.getField().setText ("Other", false);
    page.finishAsking (false);
    check (page.getTakes()[1].name == "Solo", "Esc keeps the old one");
    choices["Convert and replace the WAV/MP3 320"].action();
    settle();
    check (page.getTakes()[1].name == "Solo" && page.getTakes()[1].file (Part::dry).hasFileExtension ("mp3") && page.getTakes()[1].file (Part::chain).hasFileExtension ("mp3"), "converts all its files, and it keeps its place");

    choices = choicesOf (page.createMenu());
    for (auto& [text, item] : choices)
        if (text.startsWith ("Timing"))
            item.action();
    page.getField().setText ("-3,5", false);
    page.finishAsking (true);
    check (juce::exactlyEqual (studio.getSettings().timingMs, -3.5), "timing in milliseconds");

    // Files from outside
    check (page.isInterestedInFileDrag ({ "/a/Song.MP3" }) && page.isInterestedInFileDrag ({ "/a/b.opus" }) && ! page.isInterestedInFileDrag ({ "/a/b.txt" }) && ! page.isInterestedInFileDrag ({ "/a.wav", "/b.wav" }), "takes one sound file");
    page.filesDropped ({ takes[0].file (Part::mix).getFullPathName() }, 0, 0);
    settle();
    check (studio.getTrack()->file == takes[0].file (Part::mix) && ! studio.isPlaying(), "a dropped file becomes the track");
    page.unloadButton.onClick();
    settle();
    check (studio.getTrack() == nullptr && ! page.playButton.isEnabled(), "and goes again");
    studio.inputIsOff = true;
    check (page.getStatus().startsWith ("The input is off"), "tells why there is nothing to hear");
    studio.inputIsOff = false;

    // Count-in
    page.countIn.getButton (2).onClick();
    page.record.onClick();
    play (1);
    editor.refresh();
    check (studio.getSettings().countIn == 2 && page.count.isVisible() && studio.isCounting(), "counts in large numbers");
    page.record.onClick();
    settle();
    check (! page.count.isVisible() && ! studio.isRecording(), "or not");
    page.countIn.getButton (0).onClick();

    // Trainer
    page.trainer.onClick();
    check (studio.getSettings().trainer.on && page.trainer.getToggleState() && page.trainerText.getButtonText() == "80 to 120 BPM, +5 every 4 bars", "the trainer without a song: " + page.trainerText.getButtonText());
    choices = choicesOf (page.createTrainerMenu());
    choices["From 80 BPM..."].action();
    page.getField().setText ("300", false);
    page.finishAsking (true);
    check (juce::exactlyEqual (studio.getSettings().trainer.fromTempo, 300.0) && juce::exactlyEqual (studio.getSettings().trainer.toTempo, 300.0), "from is never above to");
    page.filesDropped ({ takes[0].file (Part::mix).getFullPathName() }, 0, 0);
    settle();
    check (juce::exactlyEqual (studio.getSpeed(), 0.7) && page.trainerText.getButtonText() == "70 to 100 %, +5 % every 2 rounds", "and with one: " + page.trainerText.getButtonText());
    choices = choicesOf (page.createTrainerMenu());
    choices["From/50 %"].action();
    choices["Every/1 round"].action();
    settle();
    check (juce::exactlyEqual (studio.getSpeed(), 0.5) && studio.getSettings().trainer.rounds == 1, "its settings");
    page.trainer.onClick();
    page.unloadButton.onClick();
    settle();
}

void drumPage()
{
    AppRig rig ({}, 48000.0, 512, {});
    auto& studio = rig.studio();
    Editor editor (rig.plugin);
    editor.setSection (barulheira::Section::studio);
    auto& page = *editor.studio;
    auto& lane = page.drumLane;
    const auto play = [&rig] (int blocks) { Buffer audio (2, 512 * blocks); audio.clear(); rig.run (audio); };
    const auto places = [&page] (const juce::String& when)
    {
        for (auto* a : page.getChildren())
            for (auto* b : page.getChildren())
                if (a->isVisible() && b->isVisible())
                    check (page.getLocalBounds().contains (a->getBounds()) && (a == b || ! a->getBounds().intersects (b->getBounds())), "everything has its place " + when + ": " + a->getTitle() + a->getName() + ", " + b->getTitle() + b->getName());
    };

    page.backing.getButton (1).onClick();
    studio.wait();
    editor.refresh();
    places ("with drums");
    check (studio.usesDrums() && lane.isVisible() && ! page.trackWave.isVisible() && ! page.speed.isVisible() && page.playButton.isEnabled(), "the drummer sits down");

    auto choices = choicesOf (page.drumControls.createGrooveMenu());
    check (choices.size() == 36, "36 grooves: " + juce::String (choices.size()));
    choices["Reggae/One drop   65-90 BPM"].action();
    page.drumControls.way.getButton (1).onClick();
    check (studio.getSettings().drums.groove == "Reggae/One drop" && studio.getSettings().drums.way == 1 && page.drumControls.groove.getButtonText() == "Reggae: One drop", "chooses a groove");
    page.level.setValue (-12.0, juce::sendNotificationSync);
    check (studio.getSettings().drumsDb <= -12.0f && studio.getSettings().trackDb >= 0.0f, "drums have their own level");
    page.togglePlay();
    play (4);
    page.drumControls.fill.onClick();
    check (studio.isPlaying() && studio.getDrums().isFillComing(), "plays, with a fill on demand");
    page.togglePlay();
    play (4);
    check (! studio.isPlaying(), "and stops");

    // A song
    page.drumMode.getButton (1).onClick();
    editor.refresh();
    places ("with a song");
    const auto parts = [&studio] { return studio.getSettings().drums.parts; };
    check (parts().size() == 3 && parts()[0].name == "Intro" && parts()[0].groove == "Reggae/One drop" && parts()[2].way == 1, "starts with three parts");
    const auto centre = [&lane] (int part) { return lane.boundsOf (part).getCentre().toFloat(); };
    const auto click = [&] (int part) { drag (lane, lane, lane, centre (part), centre (part)); };
    click (3);
    check (parts().size() == 4 && lane.getSelected() == 3, "the plus sign adds one");
    click (1);
    check (lane.getSelected() == 1 && studio.getDrums().getWantedPart() == 1, "a click chooses where to start");
    choicesOf (page.drumControls.createGrooveMenu())["Punk/Fast   150-220 BPM"].action();
    check (parts()[1].groove == "Punk/Fast" && parts()[0].groove == "Reggae/One drop", "each part has its own groove");
    drag (lane, lane, lane, centre (1), centre (3));
    check (parts()[3].groove == "Punk/Fast" && lane.getSelected() == 3, "and can be dragged to another place");

    choices = choicesOf (lane.createMenu (3));
    choices["Bars/16"].action();
    choices["Fill at the end"].action();
    choices["Repeat this part"].action();
    check (parts()[3].bars == 16 && ! parts()[3].fill && studio.getDrums().getRepeated() == 3, "bars, fill and repeat");
    choices["Rename"].action();
    page.getField().setText ("Solo", false);
    page.finishAsking (true);
    check (parts()[3].name == "Solo", "a name of its own");
    choicesOf (lane.createMenu (3))["Copy"].action();
    check (parts().size() == 5 && parts()[4] == parts()[3], "a copy");
    choicesOf (lane.createMenu (0))["Remove"].action();
    check (parts().size() == 4 && parts()[0].name != "Intro", "and out again");

    // To the disk and back
    choicesOf (page.drumControls.createSongMenu())["Save as..."].action();
    page.getField().setText ("My song", false);
    page.finishAsking (true);
    const auto saved = studio.getSettings().drums;
    check (rig.folder.getChildFile ("Drum songs/My song.drums").existsAsFile(), "saves a song: " + page.getStatus());
    choicesOf (page.drumControls.createSongMenu())["New"].action();
    check (parts().size() == 3, "a new one");
    choices = choicesOf (page.drumControls.createSongMenu());
    choices["Open/My song"].action();
    check (studio.getSettings().drums == saved, "opens it again");
    choicesOf (page.drumControls.createSongMenu())["Save as..."].action();
    page.getField().setText ("My song", false);
    page.finishAsking (true);
    check (studio.getMessage().isError, "never saves over another one by accident");
    choicesOf (page.drumControls.createSongMenu())["Write as WAV into the recordings"].action();
    studio.wait();
    editor.refresh();
    check (page.getTakes().size() == 1 && page.getTakes()[0].name.startsWith ("Drums song"), "writes a WAV");

    // Many parts have room.
    for (int i = 0; i < 40; ++i)
        lane.addPart();
    check (parts().size() == (size_t) DrumSong::mostParts, "not more than 32");
    for (int a = 0; a < (int) parts().size(); ++a)
    {
        check (lane.getLocalBounds().contains (lane.boundsOf (a)) && lane.boundsOf (a).getWidth() > 55 && lane.partAt (lane.boundsOf (a).getCentre()) == a, "part " + juce::String (a) + " can be reached");
        for (int b = a + 1; b < (int) parts().size(); ++b)
            check (! lane.boundsOf (a).intersects (lane.boundsOf (b)), "parts do not cover each other");
    }

    // A recording from the list
    page.clickTake (0, { 40, 10 });
    studio.wait();
    editor.refresh();
    check (! studio.usesDrums() && studio.isPlaying() && page.trackWave.isVisible(), "a click on a recording leaves the drums");
}

void presetMenus()
{
    const juce::TemporaryFile place;
    const auto folder = place.getFile().getSiblingFile (place.getFile().getFileNameWithoutExtension() + "-presets");

    {
        barulheira::Plugin plugin (folder);
        Editor editor (plugin);
        auto& bar = editor.strip.presetBar;
        auto& presets = plugin.presets;
        juce::TextEditor* field = nullptr;
        for (auto* child : bar.getChildren())
            if (auto* text = dynamic_cast<juce::TextEditor*> (child))
                field = text;

        const auto choices = [] (const juce::PopupMenu& menu) { std::map<juce::String, juce::PopupMenu::Item> found; collect (menu, {}, found); return found; };
        const auto type = [&bar, field] (const juce::String& text) { field->setText (text, false); bar.finishNaming (true); };

        presets.load (*presets.find ("Heavy/Djent Machine"));
        choices (bar.createMore())["New folder..."].action();
        check (field->isVisible(), "a new folder asks for a name");
        type ("  ");
        check (field->isVisible() && presets.getFolders().isEmpty(), "keeps asking without one");
        type ("Live");
        check (! field->isVisible() && presets.getFolders() == juce::StringArray { "Live" }, "makes the folder");

        // "Save as", into the folder and into one that is made on the way
        auto chosen = juce::String ("-");
        choices (bar.createFolderList ([&chosen] (const juce::String& name) { chosen = name; }, {}))["Live"].action();
        check (chosen == "Live", "the list of folders passes on what was chosen");
        bar.startNaming ("Live");
        check (field->getText() == "My Djent Machine", "suggests a name");
        type ("Set opener");
        check (presets.getCurrentPath() == "Live/Set opener" && ! field->isVisible(), "saves into the folder");
        bar.startNaming ("Live");
        type ("Set opener");
        check (field->isVisible(), "asks before it replaces");
        type ("Set opener");
        check (! field->isVisible(), "a second Enter replaces");
        bar.startNaming ({});
        bar.finishNaming (false);
        check (! field->isVisible() && presets.getCurrentPath() == "Live/Set opener", "Esc leaves everything as it was");
        choices (bar.createFolderList ([&bar] (const juce::String& name) { bar.startNaming (name); }, {}))["New folder..."].action();
        type ("Studio");
        check (field->isVisible() && presets.getFolders().contains ("Studio"), "a new folder on the way to a preset asks for the preset next");
        type ("Take one");
        check (presets.getCurrentPath() == "Studio/Take one", "and saves it there");

        // The other menu
        auto more = choices (bar.createMore());
        check (more.contains ("Move \"Take one\" to/Live") && more.contains ("Delete \"Take one\"/Yes, delete it") && more.contains ("Delete a folder/Live/Yes, delete it with 1 preset"), "moves and deletes");
        more["Move \"Take one\" to/Live"].action();
        check (presets.getCurrentPath() == "Live/Take one", "moves the preset");
        more = choices (bar.createMore());
        check (more.contains ("Delete a folder/Live/Yes, delete it with 2 presets") && more.contains ("Delete a folder/Studio/Yes, delete it"), "tells how much is in a folder");
        more["Delete a folder/Studio/Yes, delete it"].action();
        check (presets.getFolders() == juce::StringArray { "Live" }, "deletes the folder");
        presets.load (*presets.find ("Default"));
        check (! choices (bar.createMore()).contains ("Delete \"Default\"/Yes, delete it"), "a factory preset cannot be deleted");
    }

    folder.deleteRecursively();
}

void presetBrowser()
{
    using Kind = barulheira::PresetBrowser::Group::Kind;
    const juce::TemporaryFile place;
    const auto folder = place.getFile().getSiblingFile (place.getFile().getFileNameWithoutExtension() + "-presets");

    {
        barulheira::Plugin plugin (folder);
        Editor editor (plugin);
        auto& presets = plugin.presets;
        auto& browser = editor.browser;
        const auto shown = [&browser] { juce::StringArray names; for (const auto& entry : browser.getShown()) names.add (entry.path()); return names; };
        const auto press = [&browser] (int key) { return browser.keyPressed (juce::KeyPress (key)); };
        const auto settle = [&plugin] { plugin.dispatchPendingMessages(); };

        check (! browser.isVisible(), "the browser is closed at first");
        editor.strip.presetBar.onBrowse();
        check (browser.isVisible() && shown().size() == (int) plugin.presets.getEntries().size(), "a click on the name opens it, with all presets: " + juce::String (shown().size()));
        check (browser.getBounds().getY() == Editor::stripHeight && browser.getBottom() == Editor::baseHeight, "it leaves the strip free");

        // Folders
        browser.setGroup ({ Kind::factory, "Heavy" });
        check (shown().contains ("Heavy/Djent Machine") && shown().size() == (int) std::count_if (browser.getShown().begin(), browser.getShown().end(), [] (const auto& e) { return e.folder == "Heavy"; }), "shows one folder");
        const auto heavy = shown();
        browser.setGroup ({ Kind::title, "Factory" });
        check (shown() == heavy, "a title is no folder");
        browser.click (heavy.indexOf ("Heavy/Djent Machine"), false);
        settle();
        check (presets.getCurrentPath() == "Heavy/Djent Machine" && browser.isVisible() && shown() == heavy, "a click loads the preset and leaves the browser open");

        // Keys
        const auto at = heavy.indexOf ("Heavy/Djent Machine");
        press (juce::KeyPress::downKey);
        check (presets.getCurrentPath() == heavy[at + 1], "down loads the next one");
        press (juce::KeyPress::upKey);
        check (presets.getCurrentPath() == heavy[at], "up the one before");
        for (int i = 0; i < heavy.size() + 3; ++i)
            press (juce::KeyPress::downKey);
        check (presets.getCurrentPath() == heavy[heavy.size() - 1], "stops at the end");

        // Search
        browser.setSearch ("djent mach");
        check (shown() == juce::StringArray { "Heavy/Djent Machine" }, "finds a preset by parts of its name: " + shown().joinIntoString (", "));
        browser.setSearch ("  HEAVY  machine ");
        check (shown().contains ("Heavy/Djent Machine"), "with the folder, in capitals, with spaces");
        browser.setSearch ("principe");
        check (! shown().isEmpty() && std::all_of (browser.getShown().begin(), browser.getShown().end(), [] (const auto& e) { return e.amps.contains (juce::String::fromUTF8 ("Príncipe")) || e.name.containsIgnoreCase ("principe"); }), "by its amp, without the accent");
        browser.setSearch ("xyzzy");
        check (shown().isEmpty() && press (juce::KeyPress::returnKey) && ! browser.isVisible(), "finds nothing, and Enter does no harm");
        editor.setBrowserOpen (true);
        browser.setSearch ("glass clean");
        press (juce::KeyPress::returnKey);
        check (presets.getCurrentPath() == "Clean/Glass Clean" && ! browser.isVisible(), "Enter takes the first and closes");
        editor.setBrowserOpen (true);
        check (shown().contains ("Clean/Glass Clean") && ! shown().contains ("Heavy/Djent Machine"), "opens at the folder of the preset, without the old search");
        browser.setSearch ("fuzz");
        press (juce::KeyPress::escapeKey);
        check (browser.isVisible() && shown().contains ("Clean/Glass Clean"), "Esc empties the search");
        press (juce::KeyPress::escapeKey);
        check (! browser.isVisible(), "and closes the browser");

        // Favourites
        editor.setBrowserOpen (true);
        browser.setGroup ({ Kind::favourites, {} });
        check (shown().isEmpty(), "no favourites at first");
        browser.setGroup ({ Kind::factory, "Heavy" });
        const auto current = presets.getCurrentPath();
        browser.click (at, true);
        settle();
        check (browser.getShown()[(size_t) at].isFavourite && presets.getCurrentPath() == current, "a click on the star makes a favourite and loads nothing");
        browser.setGroup ({ Kind::favourites, {} });
        check (shown() == juce::StringArray { "Heavy/Djent Machine" }, "it is among the favourites");
        barulheira::IconButton* star = nullptr;
        for (auto* child : editor.strip.presetBar.getChildren())
            if (auto* icon = dynamic_cast<barulheira::IconButton*> (child); icon != nullptr && icon->getName() == "Favourite")
                star = icon;
        check (! star->getToggleState(), "the star above is for the current preset");
        star->onClick();
        settle();
        check (star->getToggleState() && shown().size() == 2, "and makes it a favourite too");
        browser.click (0, true);
        settle();
        check (shown().size() == 1, "a star can be taken back");
        editor.setBrowserOpen (false);
        editor.setBrowserOpen (true);
        check (shown().size() == 1, "opens at the favourites again");

        // Own folders come and go while it is open.
        presets.createFolder ("Live");
        presets.save ("Opener", false, "Live");
        settle();
        const auto hasGroup = [&browser] (Kind kind, const juce::String& name) { const auto& all = browser.getGroups(); return std::find (all.begin(), all.end(), barulheira::PresetBrowser::Group { kind, name }) != all.end(); };
        check (hasGroup (Kind::yours, "Live") && ! hasGroup (Kind::yours, {}), "shows folders of the user");
        browser.setGroup ({ Kind::yours, "Live" });
        check (shown() == juce::StringArray { "Live/Opener" }, "with their presets");
        presets.removeFolder ("Live");
        settle();
        check (! hasGroup (Kind::yours, "Live") && shown().size() == (int) plugin.presets.getEntries().size(), "shows all when the folder is gone");

        browser.mouseDown (mouse (browser, { 300.0f, 200.0f }, { 300.0f, 200.0f }));
        check (browser.isVisible(), "a click inside leaves it open");
        browser.mouseDown (mouse (browser, { 20.0f, 300.0f }, { 20.0f, 300.0f }));
        check (! browser.isVisible(), "a click beside it closes it");
    }

    folder.deleteRecursively();
}

void undoAndCompare()
{
    barulheira::Plugin plugin (noPresets());
    setPedals (plugin, { "aperto", "amps" });
    Editor editor (plugin);
    auto& bar = editor.strip.presetBar;
    std::vector<juce::Component*> parts;

    for (auto* child : bar.getChildren())
        if (child->isVisible())
            parts.push_back (child);

    for (size_t i = 0; i < parts.size(); ++i)
    {
        check (bar.getLocalBounds().contains (parts[i]->getBounds()) && parts[i]->getWidth() >= 16, "part of the preset bar is inside it");
        for (size_t k = i + 1; k < parts.size(); ++k)
            check (! parts[i]->getBounds().intersects (parts[k]->getBounds()), "parts of the preset bar do not overlap: " + parts[i]->getName() + ", " + parts[k]->getName());
    }

    auto *undo = &editor.bottom.undo, *redo = &editor.bottom.redo, *a = &editor.bottom.sideA, *b = &editor.bottom.sideB;
    check (! undo->isEnabled() && ! redo->isEnabled(), "nothing to undo in a new window");

    // Turned like a hand does it
    juce::Slider* knob = nullptr;
    visitAll (editor.board, [&knob] (juce::Component& c) { if (knob == nullptr) knob = dynamic_cast<juce::Slider*> (&c); });
    const auto before = knob->getValue();
    const auto centre = knob->getLocalBounds().toFloat().getCentre();
    drag (*knob, *knob, *knob, centre, centre.translated (0.0f, before > 0.5 * (knob->getMinimum() + knob->getMaximum()) ? 60.0f : -60.0f));
    const auto after = knob->getValue();
    editor.refresh();
    check (std::abs (after - before) > 1.0 && undo->isEnabled() && undo->getTooltip().startsWith ("Undo: "), "turning a knob can be undone: " + undo->getTooltip());
    undo->onClick();
    checkNear (knob->getValue(), before, 0.01, "the knob goes back");
    check (! undo->isEnabled() && redo->isEnabled(), "and could be turned again");
    redo->onClick();
    checkNear (knob->getValue(), after, 0.01, "which it does");

    a->onClick();
    check (plugin.history.getSide() == 0 && a->getToggleState() && ! b->getToggleState(), "a click on A stays there");
    b->onClick();
    check (plugin.history.getSide() == 1 && b->getToggleState() && ! a->getToggleState() && b->getTooltip().contains ("You hear B"), "goes to B");
    plugin.setAmp (0, "voz_30");
    editor.refresh();
    a->onClick();
    check (plugin.history.getSide() == 0 && plugin.getAmps().get()[0].amp == AmpRig::ofNewProject()[0].amp, "and back to A");
    std::map<juce::String, juce::PopupMenu::Item> more;
    collect (bar.createMore(), {}, more);
    more["Copy A to B"].action();
    b->onClick();
    check (plugin.getAmps().get()[0].amp == AmpRig::ofNewProject()[0].amp, "A can be copied to B");
    check (! editor.keyPressed (juce::KeyPress ('z', juce::ModifierKeys::commandModifier, 0)), "the keys belong to the DAW");
    check (! editor.keyPressed (juce::KeyPress ('2', {}, '2')) && plugin.scenes.getCurrent() == 0, "also those of the scenes");
}

void midiMenus()
{
    const TemporaryFolder place;
    juce::AudioProcessor::setTypeOfNextNewPlugin (juce::AudioProcessor::wrapperType_Standalone);
    barulheira::Plugin plugin (place.folder);
    juce::AudioProcessor::setTypeOfNextNewPlugin (juce::AudioProcessor::wrapperType_Undefined);
    auto& midi = plugin.midi;
    setPedals (plugin, barulheira::Board::everyPedal());
    plugin.setAmp (0, "marechal_800_2203");
    Editor editor (plugin);
    const auto send = [&] (int number, int value) { midi.receive (juce::MidiMessage::controllerEvent (1, number, value)); midi.refresh(); editor.refresh(); };

    // What a right-click finds
    juce::StringArray targets;
    for (const auto section : { barulheira::Section::pedals, barulheira::Section::amps, barulheira::Section::cabs, barulheira::Section::studio })
    {
        editor.setSection (section);
        forEveryJob (editor, [&targets] (juce::Component& c) { if (const auto target = barulheira::getTarget (c); target.isNotEmpty()) targets.addIfNotAlreadyThere (target); });
    }
    for (const auto& target : targets)
        check (midi.nameOf (target) != target, target + " has a name");
    auto missing = 0;
    for (auto* p : plugin.getParameters())
    {
        const auto id = dynamic_cast<juce::RangedAudioParameter*> (p)->getParameterID();
        const auto isShown = ! id.startsWith ("amp") || id.startsWith ("amp1_marechal_800_2203_");
        const auto isExcepted = id == "bypass" || id == "limiter" || id == "scene" || id.contains ("_mic") || id == "aperto_on" || id == "feitio_on" || isInMenu (plugin, id);
        if (isShown && ! isExcepted && ! targets.contains ("parameter:" + id))
        {
            ++missing;
            check (false, "a right-click works on " + id);
        }
    }
    check (missing == 0, "every knob and switch can be assigned");

    // A right-click asks for a menu, and does not turn or switch anything.
    struct Menus final : public juce::Component, public barulheira::ControlMenus
    {
        bool showControlMenu (juce::Component&, const juce::String& target) override    { asked.add (target); return true; }
        juce::StringArray asked;
    } menus;
    barulheira::WithMenu<juce::TextButton> button ("x");
    auto clicks = 0;
    button.onClick = [&clicks] { ++clicks; };
    button.setTriggeredOnMouseDown (true);
    barulheira::setTarget (button, "tap");
    menus.addAndMakeVisible (button);
    const auto rightClick = [&button] (juce::ModifierKeys mods)
    {
        const juce::MouseEvent e (juce::Desktop::getInstance().getMainMouseSource(), {}, mods, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, &button, &button, juce::Time::getCurrentTime(), {}, juce::Time::getCurrentTime(), 1, false);
        button.mouseDown (e);
        button.mouseUp (e);
    };
    rightClick (juce::ModifierKeys::rightButtonModifier);
    check (menus.asked.size() == 1 && clicks == 0, "a right-click opens a menu and nothing else");
    rightClick (juce::ModifierKeys::leftButtonModifier);
    check (menus.asked.size() == 1 && clicks == 1, "a click is a click");

    // Assign a knob
    check (! editor.prompt.isVisible(), "nobody asks for anything");
    juce::PopupMenu menu;
    barulheira::addMidiItems (menu, plugin, "parameter:pelo_tone");
    choicesOf (menu)["Assign MIDI"].action();
    editor.refresh();
    check (editor.prompt.isVisible() && editor.prompt.getText() == "Move the pedal for \"Pelo Tone\"", "asks for the pedal: " + editor.prompt.getText());
    send (11, 0);
    check (editor.prompt.isVisible() && editor.prompt.getText() == "Pelo Tone: CC 11, channel 1" && ! editor.prompt.cancel.isVisible(), "and says which one it is: " + editor.prompt.getText());
    auto choices = choicesOf (barulheira::createMidiMenu (plugin, "parameter:pelo_tone"));
    check (choices.count ("Pedal up: 0 %/30 %") == 1, "shows the range like the knob does");
    choices["Pedal up: 0 %/30 %"].action();
    choices["Reverse"].action();
    check (editor.settings.midi.describe (*midi.find ("parameter:pelo_tone")) == "100 % to 30 %", "from " + editor.settings.midi.describe (*midi.find ("parameter:pelo_tone")));

    // From the list
    editor.setSettingsOpen (true, barulheira::SettingsView::Tab::midi);
    check (editor.settings.midi.isVisible() && editor.settings.midi.getStatus() == "No MIDI device is connected", "tells what is connected");
    midi.setDevices ({ "Foot" }, { "Busy" });
    editor.refresh();
    check (editor.settings.midi.again.isVisible() && editor.settings.midi.getStatus().contains ("Cannot open Busy"), "and what is not");
    choices = choicesOf (editor.settings.midi.createActionMenu());
    choices["Tuner"].action();
    editor.refresh();
    check (editor.prompt.getText().contains ("Press the foot switch for \"Tuner\""), "asks for the switch");
    send (80, 127);
    send (80, 0);
    send (80, 127);
    check (editor.tuner.isVisible() && plugin.tuner.open, "a foot opens the tuner");
    send (80, 0);
    choicesOf (editor.settings.midi.createActionMenu())["Live view"].action();
    send (81, 127);
    send (81, 0);
    send (81, 127);
    check (editor.live.isVisible() && plugin.isLive() && ! plugin.tuner.open, "and the live view");
    send (80, 127);
    check (plugin.tuner.open && editor.live.isVisible(), "where it tunes in silence too");
    send (80, 0);
    send (80, 127);
    check (! plugin.tuner.open, "and back");

    choicesOf (editor.settings.midi.createActionMenu())["Scene 2"].action();
    editor.refresh();
    editor.prompt.cancel.onClick();
    check (! editor.prompt.isVisible() && midi.getLearning().isEmpty(), "can be cancelled");
    for (int i = (int) midi.get().size(); --i >= 0;)
        choicesOf (barulheira::createMidiMenu (plugin, midi.get()[(size_t) i].target))["Remove"].action();
    check (midi.get().empty(), "removes them");

    // Not in a DAW
    barulheira::Plugin inDaw (noPresets());
    juce::PopupMenu none;
    barulheira::addMidiItems (none, inDaw, "parameter:pelo_tone");
    check (none.getNumItems() == 0, "a DAW has its own");
}

void sceneButtons()
{
    barulheira::Plugin plugin (noPresets());
    Editor editor (plugin);
    auto& bar = editor.live.scenes;
    visitAll (editor.sections, [] (juce::Component& c) { check (dynamic_cast<barulheira::SceneBar*> (&c) == nullptr, "scenes are only in the live view"); });
    editor.setLive (true);
    const auto tone = [&plugin] { return plugin.params.getRawParameterValue ("pelo_tone")->load(); };
    const auto isLit = [&bar] (int scene) { for (int i = 0; i < barulheira::Scenes::count; ++i) if (bar.getButton (i).getToggleState() != (i == scene)) return false; return true; };

    check (isLit (0) && bar.getButton (1).getTooltip().contains ("not used yet"), "starts with the first scene");
    for (int i = 0; i < 4; ++i)
        check (bar.getLocalBounds().contains (bar.getButton (i).getBounds()), "four in a row");

    bar.getButton (1).onClick();
    barulheira::turn (*plugin.params.getParameter ("pelo_tone"), 0.9f);
    editor.refresh();
    check (isLit (1) && ! bar.getButton (1).getTooltip().contains ("not used yet"), "a click goes to a scene");
    bar.getButton (0).onClick();
    checkNear (tone(), 50.0, 0.5, "and back");

    choicesOf (bar.createMenu (1))["Rename"].action();
    check (bar.getField().isVisible() && bar.getField().getBounds() == bar.getButton (1).getBounds(), "asks for a name in its place");
    bar.getField().setText ("Lead", false);
    bar.finishNaming (true);
    check (! bar.getField().isVisible() && plugin.scenes.getName (1) == "Lead" && bar.getButton (1).getTitle() == "Scene 2, Lead", "has a name");
    choicesOf (bar.createMenu (1))["Rename"].action();
    bar.getField().setText ("Nothing", false);
    bar.finishNaming (false);
    check (plugin.scenes.getName (1) == "Lead", "Esc keeps the old one");

    auto menu = choicesOf (bar.createMenu (1));
    check (menu.count ("Copy to/Scene 1") == 1 && menu.count ("Copy to/Scene 2, Lead") == 0, "copies to the others only");
    menu["Copy to/Scene 4"].action();
    bar.getButton (3).onClick();
    editor.refresh();
    check (isLit (3) && tone() > 85.0f, "the copy sounds the same");
    editor.setLive (false);
    check (plugin.scenes.getCurrent() == 3, "its knobs can be turned in the normal view");
    editor.setLive (true);
    choicesOf (bar.createMenu (3))["Reset to the saved preset"].action();
    check (tone() < 60.0f && ! plugin.scenes.isUsed (3), "as the preset has it");

    for (const auto scale : { 0.75f, 1.5f })
        editor.setSize (juce::roundToInt (Editor::baseWidth * scale), juce::roundToInt (Editor::baseHeight * scale));

    editor.setLive (true);
    for (const auto& tile : editor.live.getTiles())
        check (! tile->getBounds().intersects (editor.live.scenes.getBounds()), "tiles are below the scenes");
}

void editorChecks (double)
{
    layout();
    sizes();
    windowSizes();
    pictures();
    controlsMoveParameters();
    treadles();
    changingTheBoard();
    chainWithEverything();
    chainThatFits();
    chainSpacing();
    windowShapes();
    addPanel();
    descriptions();
    tooltips();
    ampsInTheRow();
    ampPages();
    ampFronts();
    ampArrows();
    cabArrows();
    microphones();
    equalizerSliders();
    menusOfAmps();
    sidewaysSliders();
    knobWithJobs();
    scrolling();
    numberDisplay();
    leverSwitch();
    tunerWindow();
    sections();
    rowButtons();
    bottomBar();
    windowParts();
    tempoRow();
    liveView();
    studioPage();
    drumPage();
    sceneButtons();
    midiMenus();
    presetMenus();
    presetBrowser();
    undoAndCompare();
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
    return { { "Editor", {}, editorChecks }, { "Gear list", {}, addPanelSearch } };
}

/** The pages that only the app has, and the live view. */
static bool saveAppScreenshots (const juce::File& folder)
{
    auto ok = true;
    const auto name = [] (const char* page, float scale) { return juce::String (page) + "_" + juce::String (juce::roundToInt (scale * 100.0f)) + ".png"; };

    AppRig rig ({}, 48000.0, 512, { { "output", -8.0f }, { "gate_on", 1.0f } });
    auto& plugin = rig.plugin;
    auto& studio = rig.studio();
    plugin.presets.load (*plugin.presets.find ("Heavy/Djent Machine"));
    plugin.prepareToPlay (48000.0, 512);
    const auto song = chords();
    const auto play = [&] (double seconds)
    {
        auto audio = song;
        audio.applyGain (0.8f);
        rig.run (audio, 0, (int) (seconds * 48000.0));
    };

    {
        Editor editor (plugin);
        ok = savePng (editor, folder.getChildFile ("app_board.png")) && ok;
        editor.setSection (barulheira::Section::studio);
        editor.refresh();
        ok = savePng (editor, folder.getChildFile ("studio_empty.png")) && ok;
    }

    for (const auto format : { barulheira::sound_files::Format::wav, barulheira::sound_files::Format::flac, barulheira::sound_files::Format::mp3 })
    {
        rig.set ([format] (auto& s) { s.format = format; s.guitar = format == barulheira::sound_files::Format::mp3 ? barulheira::Studio::Guitar::chain : barulheira::Studio::Guitar::both; });
        plugin.record();
        play (2.0);
        studio.stop();
        studio.wait();
        rig.loadTrack (song, 48000.0, "Backing track in E minor.wav");
    }

    rig.set ([] (auto& s) { s = {}; s.trackDb = -3.0f; });
    studio.setLoop ({ 1.2, 2.6 });
    studio.play();

    {
        // Foot switches
        const TemporaryFolder place;
        juce::AudioProcessor::setTypeOfNextNewPlugin (juce::AudioProcessor::wrapperType_Standalone);
        barulheira::Plugin feet (place.folder);
        juce::AudioProcessor::setTypeOfNextNewPlugin (juce::AudioProcessor::wrapperType_Undefined);
        Editor editor (feet);
        editor.settings.createAudioPage = [] { return std::make_unique<juce::Component>(); };       // the app has one
        feet.midi.setDevices ({ "Foot board" }, {});
        editor.setSettingsOpen (true, barulheira::SettingsView::Tab::midi);
        ok = savePng (editor, folder.getChildFile ("midi_empty.png")) && ok;
        auto number = 80;

        for (const auto* target : { "scene1", "scene2", "scene3", "parameter:pelo_on", "parameter:amp1_marechal_800_2203_gain", "preset:Heavy/Djent Machine", "tap", "drum_fill" })
        {
            const auto isKnob = feet.midi.isKnob (target);
            feet.midi.learn (target);
            for (const auto value : { 127, 0 })
                feet.midi.receive (juce::MidiMessage::controllerEvent (1, isKnob ? 11 : number, value));
            feet.midi.refresh();
            number += isKnob ? 0 : 1;
        }

        feet.midi.change ("parameter:amp1_marechal_800_2203_gain", [] (auto& a) { a.lowest = 0.2f; a.highest = 0.8f; });
        editor.refresh();
        editor.prompt.setVisible (false);
        ok = savePng (editor, folder.getChildFile ("midi_list.png")) && ok;
        editor.setSettingsOpen (false);
        feet.midi.setDevices ({}, {});
        feet.midi.learn ("parameter:crista_on");
        editor.refresh();
        ok = savePng (editor, folder.getChildFile ("midi_prompt.png")) && ok;
    }

    for (const auto scale : Editor::scales)
    {
        setScale (plugin, scale);
        Editor editor (plugin, largeScreen);
        editor.setSection (barulheira::Section::studio);
        play (3.0);
        plugin.record();
        play (2.5);
        editor.refresh();
        ok = savePng (editor, folder.getChildFile (name ("studio", scale))) && ok;
        studio.stop();
        studio.wait();
        studio.play();
        plugin.tempo.metronome = true;

        for (const auto& [page, preset] : { std::pair ("live_few", "Heavy/Djent Machine"), { "live_many", "" } })
        {
            if (preset[0] != 0)
            {
                plugin.presets.load (*plugin.presets.find (preset));
            }
            else
            {
                plugin.setBoard (barulheira::Board::withAmps (barulheira::Board::everyPedal()));
                plugin.setAmp (1, "fenda_dupla");
                for (const auto* id : { "aperto", "pelo", "saudade", "neblina", "dezena", "turbina" })
                    plugin.params.getParameter (juce::String (id) + "_on")->setValueNotifyingHost (1.0f);
            }

            plugin.dispatchPendingMessages();
            if (preset[0] == 0)
            {
                for (const auto& [scene, title] : { std::pair (2, "Solo"), { 1, "Crunch and echo" }, { 0, "Clean" } })
                {
                    plugin.scenes.go (scene);
                    plugin.scenes.setName (scene, title);
                }

            }
            editor.setLive (true);
            auto note = sine (48000.0, 2, 1.0, 110.4, -14.0);
            rig.run (note);
            for (int i = 0; i < 4; ++i)
                editor.refresh();
            ok = savePng (editor, folder.getChildFile (name (page, scale))) && ok;
            editor.setLive (false);
        }

        plugin.presets.load (*plugin.presets.find ("Heavy/Djent Machine"));
        plugin.dispatchPendingMessages();
        plugin.tempo.metronome = false;

        // The drummer: a groove, parts, many parts, and while it counts
        studio.stop();
        studio.wait();
        const auto before = studio.getSettings();
        editor.setSection (barulheira::Section::studio);
        rig.set ([] (auto& s) { s.backing = barulheira::Studio::Backing::drums; s.drums.groove = "Funk/Pocket"; s.trainer.on = true; });
        play (0.1);
        studio.wait();
        studio.play();
        play (1.0);
        editor.refresh();
        ok = savePng (editor, folder.getChildFile (name ("studio_drums", scale))) && ok;
        editor.studio->drumLane.startSong();
        editor.studio->drumLane.select (1);
        play (3.0);
        play (3.0);
        editor.refresh();
        ok = savePng (editor, folder.getChildFile (name ("studio_parts", scale))) && ok;
        for (int i = 0; i < 20; ++i)
            editor.studio->drumLane.addPart();
        editor.refresh();
        ok = savePng (editor, folder.getChildFile (name ("studio_many_parts", scale))) && ok;
        studio.stop();
        play (0.5);
        rig.set ([] (auto& s) { s.countIn = 1; });
        studio.play();
        play (0.6);
        editor.refresh();
        ok = savePng (editor, folder.getChildFile (name ("studio_count", scale))) && ok;
        editor.setLive (true);
        editor.refresh();
        ok = savePng (editor, folder.getChildFile (name ("live_count", scale))) && ok;
        play (3.0);
        editor.refresh();
        ok = savePng (editor, folder.getChildFile (name ("live_drums", scale))) && ok;
        editor.setLive (false);
        studio.stop();
        play (0.5);
        studio.setSettings (before);
        studio.play();
    }

    return ok;
}

int saveBoard (const juce::File& file, const juce::StringArray& pedals)
{
    barulheira::Plugin plugin (noPresets());
    setScale (plugin, 1.0f);
    setPedals (plugin, pedals);
    Editor editor (plugin, largeScreen);
    editor.refresh();
    return savePng (editor, file) ? 0 : 1;
}

int savePictures (const juce::File& docs)
{
    barulheira::Plugin plugin (noPresets());
    setScale (plugin, 1.0f);
    auto ok = true;
    const auto save = [&ok] (juce::Component& c, const juce::File& file, float scale)
    {
        file.getParentDirectory().createDirectory();
        file.deleteFile();
        juce::FileOutputStream stream (file);
        ok = stream.openedOk() && juce::PNGImageFormat().writeImageToStream (c.createComponentSnapshot (c.getLocalBounds(), true, scale), stream) && ok;
    };
    const auto saveBoth = [&] (PedalView& view, const juce::String& kind, const juce::String& id)
    {
        save (view, docs.getChildFile (kind + "/images/" + id + ".png"), 1.5f);
        save (view, docs.getChildFile ("img/" + kind + "/" + id + ".png"), view.artworkScale());
    };

    setPedals (plugin, barulheira::Board::everyPedal());
    Editor editor (plugin, largeScreen);
    editor.refresh();
    for (auto* pedal : pedalsOf (editor))
        saveBoth (*pedal, "pedals", pedal->getPedalID());

    for (const auto& type : barulheira::ampTypes())
    {
        plugin.setAmp (0, type.id);
        Editor other (plugin);
        other.refresh();
        auto* amp = other.rig.getAmp (0);
        ok = ok && amp != nullptr;
        if (amp != nullptr)
            saveBoth (*amp, "amps", type.id);
    }

    return ok ? 0 : 1;
}

int saveScreenshots (const juce::File& folder, bool onlyApp)
{
    folder.createDirectory();
    auto ok = saveAppScreenshots (folder);

    if (onlyApp)
        return ok ? 0 : 1;

    // Something to see on the meters.
    AppRig rig ({}, 48000.0, 512, { { "aperto_boost_on", 1.0f }, { "crista_on", 1.0f }, { "pelo_on", 1.0f }, { "turbina_on", 1.0f }, { "espiral_on", 1.0f }, { "abismo_on", 1.0f }, { "quimera_on", 1.0f }, { "ferrugem_on", 1.0f }, { "enxame_on", 1.0f }, { "saudade_on", 1.0f }, { "neblina_on", 1.0f }, { "neblina_shimmer", 30.0f }, { "feitio_on", 1.0f }, { "gate_on", 1.0f }, { "doubler_on", 1.0f }, { "output", -14.0f }, { "limiter", 1.0f } });
    auto& plugin = rig.plugin;
    plugin.setAmps (AmpRig::ofNewProject());
    plugin.setBoard (barulheira::Board::withAmps (barulheira::Board::everyPedal()));
    plugin.prepareToPlay (48000.0, 512);
    const auto play = [&rig] { auto audio = sine (48000.0, 2, 0.4, 110.4, -14.0); rig.run (audio); };

    for (const auto scale : Editor::scales)
    {
        setScale (plugin, scale);
        play();
        Editor editor (plugin, largeScreen);
        ok = ok && savePng (editor, folder.getChildFile ("board_" + juce::String (juce::roundToInt (scale * 100.0f)) + ".png"));
    }

    setScale (plugin, 1.0f);
    {
        // All pedals, a part at a time.
        barulheira::Plugin every (noPresets());
        setPedals (every, barulheira::Board::everyPedal());
        Editor editor (every);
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
        Editor editor (plugin, largeScreen);
        editor.setTunerOpen (true);
        play();
        editor.refresh();
        editor.refresh();
        ok = ok && savePng (editor, folder.getChildFile ("tuner.png"));
    }

    {
        // The browser: a folder, and a search
        plugin.presets.load (*plugin.presets.find ("Heavy/Djent Machine"));
        Editor editor (plugin, largeScreen);
        editor.setBrowserOpen (true);
        ok = ok && savePng (editor, folder.getChildFile ("presets.png"));
        editor.browser.setSearch ("fenda");
        ok = ok && savePng (editor, folder.getChildFile ("presets_search.png"));
        plugin.presets.load (*plugin.presets.find (barulheira::Presets::defaultName));
    }

    {
        Editor editor (plugin, largeScreen);
        const auto spot = editor.chain.iconBounds (0).getCentre();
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
                Editor editor (plugin, largeScreen);
                editor.setSection (barulheira::Section::amps);
                if (kind[0] == 0)
                    ok = ok && savePng (editor, folder.getChildFile ("amp_" + types[i].id + ".png"));
                editor.setSection (barulheira::Section::cabs);
                ok = ok && savePng (editor, folder.getChildFile ("cab_" + types[i].id + kind + ".png"));
            }
        }

        plugin.setAmps (AmpRig::ofNewProject());
        plugin.dispatchPendingMessages();
    }

    for (const auto scale : Editor::scales)
    {
        const auto name = [scale] (const char* page) { return juce::String (page) + "_" + juce::String (juce::roundToInt (scale * 100.0f)) + ".png"; };
        setScale (plugin, scale);
        Editor editor (plugin, largeScreen);
        editor.setSection (barulheira::Section::amps);
        ok = ok && savePng (editor, folder.getChildFile (name ("amps")));
        editor.setSection (barulheira::Section::cabs);
        ok = ok && savePng (editor, folder.getChildFile (name ("cabs")));
        plugin.setAmp (1, "fenda_dupla");
        plugin.setCab (1, {});
        plugin.params.getParameter ("mono")->setValueNotifyingHost (0.0f);
        plugin.dispatchPendingMessages();
        ok = ok && savePng (editor, folder.getChildFile (name ("cabs_stereo")));
        editor.setSection (barulheira::Section::amps);
        ok = ok && savePng (editor, folder.getChildFile (name ("amps_stereo")));
        editor.rig.getArrow (1).onClick();
        plugin.dispatchPendingMessages();
        runTimers (100);
        ok = ok && savePng (editor, folder.getChildFile (name ("amps_sliding")));
        for (int slot = 0; slot < 2; ++slot)
        {
            plugin.setCab (slot, plugin.getAmps().get()[0].cab);
            for (const auto& [id, v] : Settings { { "_blend", 40.0f }, { "_position", 25.0f }, { "_position2", 70.0f } })
                plugin.params.getParameter (AmpRig::slotID (slot) + id)->setValueNotifyingHost (0.01f * v);
        }
        editor.setSection (barulheira::Section::cabs);
        editor.rig.showMic (1, 1);
        plugin.dispatchPendingMessages();
        ok = ok && savePng (editor, folder.getChildFile (name ("cabs_mics")));
        ok = ok && plugin.loadCabFile (0, juce::File (TEST_FOLDER).getChildFile ("spice/marechal_800_2203_clean.wav")).wasOk();
        plugin.dispatchPendingMessages();
        ok = ok && savePng (editor, folder.getChildFile (name ("cabs_files")));
        plugin.setAmp (2, "voz_30");
        plugin.dispatchPendingMessages();
        editor.rig.showSlot (2);
        ok = ok && savePng (editor, folder.getChildFile (name ("cabs_three")));
        editor.setSection (barulheira::Section::amps);
        ok = ok && savePng (editor, folder.getChildFile (name ("amps_three")));
        for (const auto* id : { "_blend", "_position", "_position2" })
            for (int slot = 0; slot < 2; ++slot)
            {
                auto& p = *plugin.params.getParameter (AmpRig::slotID (slot) + id);
                p.setValueNotifyingHost (p.getDefaultValue());
            }
        plugin.setAmps (AmpRig::ofNewProject());
        plugin.dispatchPendingMessages();
        editor.rig.showSlot (1);
        ok = ok && savePng (editor, folder.getChildFile (name ("amps_empty")));
        plugin.params.getParameter ("mono")->setValueNotifyingHost (1.0f);
        plugin.setAmp (1, {});
    }
    setScale (plugin, 1.0f);

    // Large windows
    for (const auto& [name, size] : { std::pair { "wide", juce::Point<int> (largeScreen.x, 1348) }, { "tall", { 1180, 1300 } }, { "base", { Editor::baseWidth, Editor::baseHeight } }, { "hd", { 1920, 1040 } } })
    {
        plugin.setBoard (barulheira::Board::withAmps (barulheira::Board::everyPedal()));
        plugin.setAmp (1, "fenda_dupla");
        plugin.dispatchPendingMessages();
        Editor editor (plugin, largeScreen);
        editor.setSize (size.x, size.y);
        const auto save = [&] (const char* page) { ok = savePng (editor, folder.getChildFile (juce::String (name) + "_" + page + ".png")) && ok; };
        save ("board");
        auto fewer = plugin.getBoard().getOrder();
        for (const auto* id : { "crista", "turbina", "birra", "careta", "coro", "saudade" })
            fewer.removeString (id);
        const auto all = plugin.getBoard().getOrder();
        plugin.setBoard (fewer);
        plugin.dispatchPendingMessages();
        editor.setAddOpen (true);
        while (editor.add.makePictures (5)) {}
        save ("add");
        choicesOf (editor.add.getSort().createMenu())["CPU load"].action();
        choicesOf (editor.add.getFilter().createMenu())["Delay"].action();
        while (editor.add.makePictures (5)) {}
        save ("add_filtered");
        editor.setSection (barulheira::Section::amps);
        editor.setAddOpen (true);
        while (editor.add.makePictures (5)) {}
        save ("add_amps");
        plugin.setBoard (all);
        plugin.dispatchPendingMessages();
        editor.setSection (barulheira::Section::amps);
        save ("amps");
        editor.setSection (barulheira::Section::cabs);
        save ("cabs");
        plugin.setAmp (1, {});
        plugin.dispatchPendingMessages();
        save ("cab");
        editor.setSection (barulheira::Section::studio);
        editor.refresh();
        save ("studio");
        editor.setTunerOpen (true);
        save ("tuner");
        editor.setTunerOpen (false);
        editor.setBrowserOpen (true);
        save ("presets");
        editor.setBrowserOpen (false);
        editor.setSettingsOpen (true, barulheira::SettingsView::Tab::midi);
        save ("midi");
        editor.setSettingsOpen (false);
        editor.setLive (true);
        save ("live");
        editor.setLive (false);
    }
    setScale (plugin, 1.0f);

    // No pedals, one, and one that is off.
    for (const auto& [name, board, on] : { std::tuple ("board_with_0", juce::StringArray(), true), { "board_with_1", juce::StringArray { "pelo" }, true }, { "board_off", juce::StringArray { "pelo" }, false } })
    {
        setPedals (plugin, board);
        if (! on)
            plugin.params.getParameter ("pelo_on")->setValueNotifyingHost (0.0f);
        Editor editor (plugin, largeScreen);
        ok = ok && savePng (editor, folder.getChildFile (juce::String (name) + ".png"));
    }

    return ok ? 0 : 1;
}
