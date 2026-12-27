#include "History.h"
#include "Plugin.h"

namespace barulheira
{
namespace
{
/** A mouse wheel makes one gesture per notch. Those of the same control that follow each other so quickly are one step. */
constexpr juce::uint32 sameTurnMs = 700;
}

History::History (Plugin& p) : plugin (p)
{
    plugin.addListener (this);
}

History::~History()
{
    plugin.removeListener (this);
}

juce::RangedAudioParameter& History::parameter (int index) const
{
    return dynamic_cast<juce::RangedAudioParameter&> (*plugin.getParameters()[index]);
}

History::Sound History::look() const
{
    Sound sound { {}, { plugin.getBoard().getOrder(), plugin.getAmps().get(), plugin.presets.getCurrentPath(), plugin.scenes.getState(), side } };
    sound.values.reserve ((size_t) plugin.getParameters().size());

    for (const auto* p : plugin.getParameters())
        sound.values.push_back (p->getValue());

    return sound;
}

void History::update()
{
    if (forget.exchange (false))
    {
        steps.clear();
        position = 0;
        side = 0;
        other.reset();
        held.clear();
        touched.clear();
        known = look();
        if (marked)
            marked = known;
        return;
    }

    if (! held.empty())
        return;

    auto now = look();
    Step step { {}, known.setup, now.setup, {} };

    for (const auto index : touched)
        if (parameter (index).getParameterID() == Scenes::parameterID)
            continue;
        else if (const auto before = known.values[(size_t) index], after = now.values[(size_t) index]; ! juce::exactlyEqual (before, after))
            step.moves.push_back ({ index, before, after });

    if (! step.moves.empty() || ! step.before.isLike (step.after))
        add (std::move (step));

    touched.clear();
    known = std::move (now);

    if (marked && (marked->setup.preset != known.setup.preset || marked->setup.side != known.setup.side))
        marked = known;
}

void History::follow()
{
    touched = held;
    known = look();
    lastTurn = 0;
}

void History::add (Step step)
{
    const auto now = juce::jmax (1u, juce::Time::getMillisecondCounter());
    const auto isTurn = step.moves.size() == 1 && step.before.isLike (step.after) && step.before.preset == step.after.preset;
    const auto goesOn = isTurn && lastTurn != 0 && now - lastTurn < sameTurnMs && canUndo() && ! canRedo() && steps.back().moves.front().parameter == step.moves.front().parameter;

    lastTurn = isTurn ? now : 0;

    if (goesOn)
    {
        auto& move = steps.back().moves.front();
        move.after = step.moves.front().after;

        if (juce::exactlyEqual (move.before, move.after))       // back where it was
        {
            steps.pop_back();
            position = steps.size();
            lastTurn = 0;
        }

        return;
    }

    step.what = describe (step);
    steps.resize (position);
    steps.push_back (std::move (step));

    if (steps.size() > (size_t) maximumSteps)
        steps.erase (steps.begin());

    position = steps.size();
}

juce::String History::describe (const Step& step) const
{
    if (step.before.side != step.after.side)
        return "switch to " + sideName (step.after.side);

    if (step.before.preset != step.after.preset)
        return "load \"" + step.after.preset.fromLastOccurrenceOf ("/", false, false) + "\"";

    if (step.before.amps != step.after.amps)
        return "change of amp or cabinet";

    if (step.before.board != step.after.board)
        return "change of pedals";

    if (! (step.before.scenes == step.after.scenes))
        return "change of a scene";

    const auto what = step.moves.size() == 1 ? parameter (step.moves.front().parameter).getName (64) : juce::String ("several controls");
    return plugin.scenes.areUsed() ? what + " in scene " + juce::String (step.after.scenes.current + 1) : what;
}

/** Board, amps, name of the preset, scenes and side. The parameters come first, as when a preset is loaded. */
void History::enter (const Setup& from, const Setup& to)
{
    if (! from.hasSameParts (to))
        plugin.setBoard (to.board, to.amps);

    if (! (from.scenes == to.scenes))
        plugin.scenes.change (from.scenes, to.scenes);

    if (from.preset != to.preset)
        plugin.presets.setCurrentByPath (to.preset);

    side = to.side;
}

void History::apply (const Step& step, bool forwards)
{
    const auto &from = forwards ? step.before : step.after, &to = forwards ? step.after : step.before;

    plugin.scenes.go (from.scenes.current);

    if (from.side != to.side)
        other = look();

    for (const auto& move : step.moves)
        turn (parameter (move.parameter), forwards ? move.after : move.before);

    enter (from, to);
    touched.clear();
    lastTurn = 0;
    known = look();
    plugin.sendChangeMessage();
}

void History::undo()
{
    update();

    if (held.empty() && canUndo())
        apply (steps[--position], false);
}

void History::redo()
{
    update();

    if (held.empty() && canRedo())
        apply (steps[position++], true);
}

void History::switchSide()
{
    update();

    if (! held.empty())
        return;

    auto now = look();
    auto goal = other.value_or (now);
    plugin.scenes.go (goal.setup.scenes, goal.values, now.setup.scenes.current);
    const auto two = AmpRig::count (now.setup.amps) == AmpRig::slots || AmpRig::count (goal.setup.amps) == AmpRig::slots;

    for (int i = 0; i < (int) goal.values.size(); ++i)
    {
        const auto id = parameter (i).getParameterID();
        const auto value = goal.values[(size_t) i];

        if (id != Scenes::parameterID && id != "input" && id != "limiter" && id != "bypass" && (id != "mono" || two) && ! juce::exactlyEqual (value, now.values[(size_t) i]))
            turn (parameter (i), value);
    }

    auto to = goal.setup;
    to.side = 1 - side;
    enter (now.setup, to);
    other = std::move (now);
    update();
    plugin.sendChangeMessage();
}

void History::copyToOtherSide()
{
    other = look();
}

//==============================================================================
void History::mark()
{
    update();
    marked = look();
}

bool History::isMarked (int index) const
{
    const auto id = parameter (index).getParameterID();

    for (int slot = 0; slot < AmpRig::slots; ++slot)
        if (id.startsWith (AmpRig::slotID (slot) + "_"))
            return true;

    return id == "mono" || (id.endsWith ("_on") && plugin.getBoard().find (id.dropLastCharacters (3)) != nullptr);
}

bool History::hasChangedSinceMark() const
{
    if (! marked)
        return false;

    const auto now = look();

    if (! now.setup.hasSameParts (marked->setup) || ! (now.setup.scenes == marked->setup.scenes))
        return true;

    for (int i = 0; i < (int) now.values.size(); ++i)
        if (! juce::exactlyEqual (now.values[(size_t) i], marked->values[(size_t) i]) && isMarked (i))
            return true;

    return false;
}

void History::backToMark()
{
    update();

    if (! held.empty() || ! marked)
        return;

    const auto goal = *marked;
    plugin.scenes.go (goal.setup.scenes.current);
    const auto now = look();

    for (int i = 0; i < (int) goal.values.size(); ++i)
        if (const auto value = goal.values[(size_t) i]; ! juce::exactlyEqual (value, now.values[(size_t) i]) && isMarked (i))
            turn (parameter (i), value);

    enter (now.setup, goal.setup);
    update();
    plugin.sendChangeMessage();
}
}
