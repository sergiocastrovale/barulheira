#include "Board.h"

namespace barulheira
{
juce::StringArray Board::everyPedal()
{
    juce::StringArray ids;

    for (const auto& type : pedalTypes())
        ids.add (type.id);

    return ids;
}

juce::StringArray Board::withAmps (juce::StringArray order)
{
    if (! order.contains (AmpRig::id))
    {
        // Modulation, echo and reverb sound better behind a distorted amp than in front of it.
        const juce::StringArray behind { "coro", "conjunto", "mare", "turbina", "ciclone", "espiral", "saudade", "orbita", "vaivem", "beira", "lembranca", "sosia", "neblina", "feitio" };
        auto place = 0;

        while (place < order.size() && ! behind.contains (order[place]))
            ++place;

        order.insert (place, AmpRig::id);
    }

    return order;
}

juce::StringArray Board::withPedal (juce::StringArray order, const juce::String& id)
{
    if (order.contains (id))
        return order;

    const auto usual = withAmps (everyPedal());
    auto place = order.size();

    while (place > 0 && usual.indexOf (order[place - 1]) > usual.indexOf (id))
        --place;

    order.insert (place, id);
    return order;
}

Board::Board (ParameterState& params) : amps (params)
{
    jassert (pedalTypes().size() < maximumPedals);

    for (const auto& type : pedalTypes())
        pedals.push_back (type.create (params));
}

Pedal* Board::find (const juce::String& id) const
{
    for (const auto& pedal : pedals)
        if (pedal->getID() == id)
            return pedal.get();

    return nullptr;
}

void Board::setOrder (const juce::StringArray& ids)
{
    Order order;

    for (const auto& id : ids)
        for (size_t i = 0; i <= pedals.size(); ++i)
            if ((i < pedals.size() ? pedals[i]->getID() : juce::String (AmpRig::id)) == id && ! order.contains (i))
                order.pedal[order.count++] = (juce::uint8) i;

    const juce::SpinLock::ScopedLockType lock (wantedLock);
    wanted = order;
    changed = true;
}

Board::Order Board::getWanted() const
{
    const juce::SpinLock::ScopedLockType lock (wantedLock);
    return wanted;
}

juce::StringArray Board::getOrder() const
{
    const auto order = getWanted();
    juce::StringArray ids;

    for (size_t i = 0; i < order.count; ++i)
        ids.add (order.pedal[i] < pedals.size() ? pedals[order.pedal[i]]->getID() : juce::String (AmpRig::id));

    return ids;
}

int Board::latencyOf (const Order& order, int latencyOfAmps) const
{
    auto total = 0;

    for (size_t i = 0; i < order.count; ++i)
        total += order.pedal[i] < pedals.size() ? pedals[order.pedal[i]]->getLatency() : latencyOfAmps;

    return total;
}

int Board::getLatency() const
{
    return latencyOf (getWanted(), amps.getLatency());
}

int Board::getMaximumLatency() const
{
    auto total = amps.getMaximumLatency();

    for (const auto& pedal : pedals)
        total += pedal->getLatency();

    return total;
}

double Board::getTailSeconds() const
{
    static constexpr double springs = 5.0, echoes = 20.0;
    const auto order = getWanted();
    return std::any_of (order.pedal.begin(), order.pedal.begin() + order.count, [this] (size_t i) { return i < pedals.size() && pedals[i]->hasEchoes(); }) ? echoes : springs;
}

void Board::prepare (double sampleRate, int maximumBlock, int channels)
{
    for (auto& pedal : pedals)
        pedal->prepare (sampleRate, maximumBlock, channels);

    amps.prepare (sampleRate, maximumBlock, channels);

    const juce::SpinLock::ScopedLockType lock (wantedLock);
    sounding = wanted;
    changed = false;
    fade.reset (sampleRate, fadeSeconds);
    fade.setCurrentAndTargetValue (1.0f);
}

void Board::reset()
{
    for (auto& pedal : pedals)
        pedal->reset();

    amps.reset();
}

void Board::setEchoesRingOn (bool ringOn)
{
    for (auto& pedal : pedals)
        pedal->setRingsOn (ringOn);
}

/** Fades out, changes to the wanted board in silence, and fades in. */
void Board::change()
{
    if (changed)
    {
        const juce::SpinLock::ScopedTryLockType lock (wantedLock);

        if (lock.isLocked())
        {
            if (wanted == sounding)
            {
                changed = false;
                fade.setTargetValue (1.0f);
            }
            else if (fade.getCurrentValue() <= 0.0f)
            {
                // Silent now, so swap. A pedal that was off the board must not remember old sound.
                for (size_t i = 0; i < wanted.count; ++i)
                    if (! sounding.contains (wanted.pedal[i]))
                        with (wanted.pedal[i], [] (auto& part) { part.reset(); });

                sounding = wanted;
                changed = false;
                fade.setTargetValue (1.0f);
            }
            else
            {
                fade.setTargetValue (0.0f);
            }
        }
    }
}

void Board::skip()
{
    fade.setCurrentAndTargetValue (0.0f);           // it is silent already
    change();
    skipped = true;

    if (sounding.contains (pedals.size()))
        amps.skip();
}

void Board::process (juce::AudioBuffer<float>& block, const Transport& transport)
{
    if (std::exchange (skipped, false))
    {
        for (size_t i = 0; i < sounding.count; ++i)
            with (sounding.pedal[i], [] (auto& part) { part.reset(); });

        fade.setCurrentAndTargetValue (1.0f);
    }

    change();

    for (size_t i = 0; i < sounding.count; ++i)
        with (sounding.pedal[i], [&] (auto& part) { part.process (block, transport); });

    if (fade.isSmoothing())
        fade.applyGain (block, block.getNumSamples());
    else if (fade.getCurrentValue() <= 0.0f)
        block.clear();
}
}
