#include "Scenes.h"
#include "Plugin.h"

namespace barulheira
{
namespace
{
constexpr int longestName = 24;

const juce::RangedAudioParameter& parameterAt (const Plugin& plugin, int index)
{
    return dynamic_cast<const juce::RangedAudioParameter&> (*plugin.getParameters()[index]);
}

/** Whether two sounds are the same as far as it matters to scenes. */
bool areEqual (const Scenes& scenes, const std::vector<float>& a, const std::vector<float>& b)
{
    for (int i = 0; i < (int) a.size(); ++i)
        if (scenes.belongs (i) && ! juce::exactlyEqual (a[(size_t) i], b[(size_t) i]))
            return false;

    return true;
}
}

Scenes::Scenes (Plugin& p) : plugin (p), parameter (*p.params.getParameter (parameterID))
{
    const juce::StringArray shared { "input", "limiter", "bypass", "mono", parameterID };

    for (int i = 0; i < plugin.getParameters().size(); ++i)
        belonging.push_back (! shared.contains (parameterAt (plugin, i).getParameterID()));

    plugin.params.addParameterListener (parameterID, this);
}

Scenes::~Scenes()
{
    plugin.params.removeParameterListener (parameterID, this);
    cancelPendingUpdate();
}

int Scenes::wanted() const
{
    return juce::jlimit (0, count - 1, juce::roundToInt (parameter.convertFrom0to1 (parameter.getValue())));
}

std::vector<float> Scenes::look() const
{
    std::vector<float> values;
    values.reserve ((size_t) plugin.getParameters().size());

    for (const auto* p : plugin.getParameters())
        values.push_back (p->getValue());

    return values;
}

void Scenes::apply (const std::vector<float>& values)
{
    for (int i = 0; i < (int) values.size(); ++i)
        if (auto* p = plugin.getParameters()[i]; belongs (i) && ! juce::exactlyEqual (p->getValue(), values[(size_t) i]))
            turn (dynamic_cast<juce::RangedAudioParameter&> (*p), values[(size_t) i]);
}

//==============================================================================
int Scenes::getCurrent() const
{
    const juce::ScopedLock sl (lock);
    return state.current;
}

juce::String Scenes::getName (int scene) const
{
    const juce::ScopedLock sl (lock);
    return state.names[(size_t) scene];
}

Scenes::State Scenes::getState() const
{
    const juce::ScopedLock sl (lock);
    return state;
}

bool Scenes::isUsed (const State& s, int scene) const
{
    if (scene == 0 || s.names[(size_t) scene].isNotEmpty())
        return true;

    return scene != s.current ? s.others[(size_t) scene] != nullptr : s.origin == nullptr || ! areEqual (*this, *s.origin, look());
}

bool Scenes::isUsed (int scene) const
{
    return isUsed (getState(), scene);
}

bool Scenes::areUsed() const
{
    const auto now = getState();

    for (int scene = 1; scene < count; ++scene)
        if (isUsed (now, scene))
            return true;

    return false;
}

Scenes::Values Scenes::get (int scene) const
{
    const auto now = getState();

    if (! isUsed (now, scene))
        return {};

    // One that only has a name still sounds like the current one.
    if (scene == now.current || now.others[(size_t) scene] == nullptr)
        return std::make_shared<const std::vector<float>> (look());

    return now.others[(size_t) scene];
}

//==============================================================================
void Scenes::go (State& s, std::vector<float>& playing, int scene) const
{
    if (scene == s.current)
        return;

    const auto isChanged = s.current == 0 || s.names[(size_t) s.current].isNotEmpty() || s.origin == nullptr || ! areEqual (*this, *s.origin, playing);
    s.others[(size_t) s.current] = isChanged ? std::make_shared<const std::vector<float>> (playing) : nullptr;

    if (const auto goal = std::exchange (s.others[(size_t) scene], nullptr))
    {
        for (int i = 0; i < (int) playing.size(); ++i)
            if (belongs (i))
                playing[(size_t) i] = (*goal)[(size_t) i];

        s.origin = nullptr;
    }
    else
    {
        s.origin = std::make_shared<const std::vector<float>> (playing);
    }

    s.current = scene;
}

void Scenes::go (int scene)
{
    scene = juce::jlimit (0, count - 1, scene);

    if (scene == getCurrent())
        return;

    plugin.history.update();        // what was done until now belongs to the old scene
    auto playing = look();

    {
        const juce::ScopedLock sl (lock);
        go (state, playing, scene);
    }

    if (scene != wanted())
        turn (parameter, parameter.convertTo0to1 ((float) scene));

    apply (playing);
    plugin.history.follow();
}

void Scenes::setName (int scene, const juce::String& name)
{
    {
        const juce::ScopedLock sl (lock);
        state.names[(size_t) scene] = name.trim().substring (0, longestName);
    }

    plugin.scenesChanged();
}

void Scenes::set (int scene, const Values& values)
{
    if (scene == getCurrent())
    {
        if (values != nullptr)
            apply (*values);

        const auto playing = look();
        const juce::ScopedLock sl (lock);
        state.origin = values != nullptr ? nullptr : std::make_shared<const std::vector<float>> (playing);
    }
    else
    {
        const juce::ScopedLock sl (lock);
        state.others[(size_t) scene] = values;
    }

    plugin.scenesChanged();
}

void Scenes::copy (int from, int to)
{
    // One that is not used sounds like the current one.
    if (const auto values = get (from); from != to)
        set (to, values != nullptr ? values : std::make_shared<const std::vector<float>> (look()));
}

void Scenes::spread (const std::function<bool (const juce::String&)>& isWanted)
{
    const auto playing = look();
    const juce::ScopedLock sl (lock);

    for (auto& values : state.others)
    {
        if (values == nullptr)
            continue;

        auto changed = *values;

        for (int i = 0; i < (int) changed.size(); ++i)
            if (belongs (i) && isWanted (parameterAt (plugin, i).getParameterID()))
                changed[(size_t) i] = playing[(size_t) i];

        if (changed != *values)
            values = std::make_shared<const std::vector<float>> (std::move (changed));
    }
}

void Scenes::setState (const State& s)
{
    {
        const juce::ScopedLock sl (lock);
        state = s;
    }

    if (s.current != wanted())
        turn (parameter, parameter.convertTo0to1 ((float) s.current));
}

void Scenes::change (const State& from, const State& to)
{
    auto next = getState();

    for (size_t i = 0; i < count; ++i)
    {
        if (from.names[i] != to.names[i])
            next.names[i] = to.names[i];

        if (from.others[i] != to.others[i])
            next.others[i] = to.others[i];
    }

    if (from.current != to.current)
        next.current = to.current;

    if (from.origin != to.origin)
        next.origin = to.origin;

    if (! (next == getState()))
        setState (next);
}

//==============================================================================
juce::var Scenes::toVar() const
{
    const auto now = getState();
    const auto playing = look();
    juce::Array<juce::var> list;

    for (int scene = 0; scene < count; ++scene)
    {
        auto* entry = new juce::DynamicObject();
        entry->setProperty ("name", now.names[(size_t) scene]);

        if (const auto& values = now.others[(size_t) scene]; values != nullptr)
        {
            auto* different = new juce::DynamicObject();

            for (int i = 0; i < (int) values->size(); ++i)
                if (const auto value = (*values)[(size_t) i]; belongs (i) && ! juce::exactlyEqual (value, playing[(size_t) i]))
                    different->setProperty (parameterAt (plugin, i).getParameterID(), parameterAt (plugin, i).convertFrom0to1 (value));

            entry->setProperty ("values", different);
        }

        list.add (entry);
    }

    auto* object = new juce::DynamicObject();
    object->setProperty ("isCopy", now.origin != nullptr && areEqual (*this, *now.origin, playing));
    object->setProperty ("scenes", list);
    return object;
}

void Scenes::fromVar (const juce::var& saved)
{
    State next;
    next.current = wanted();
    const auto playing = look();
    const auto* list = saved["scenes"].getArray();

    for (int scene = 0; scene < count; ++scene)
    {
        const auto entry = list != nullptr && scene < list->size() ? list->getReference (scene) : juce::var();
        next.names[(size_t) scene] = entry["name"].toString().substring (0, longestName);

        if (scene == next.current || (scene > 0 && ! entry["values"].isObject()))
            continue;

        auto values = playing;

        for (int i = 0; i < (int) values.size(); ++i)
        {
            const auto& p = parameterAt (plugin, i);
            const auto value = entry["values"].getProperty (p.getParameterID(), {});

            if (belongs (i) && ! value.isVoid() && std::isfinite ((double) value))
                values[(size_t) i] = p.convertTo0to1 ((float) (double) value);
        }

        next.others[(size_t) scene] = std::make_shared<const std::vector<float>> (std::move (values));
    }

    if (next.current > 0 && saved["isCopy"])
        next.origin = std::make_shared<const std::vector<float>> (playing);

    const juce::ScopedLock sl (lock);
    state = std::move (next);
}
}
