#include "AmpRig.h"

#include "CircuitStage.h"

namespace barulheira
{
namespace
{
constexpr double fastestAmp = 192000.0;         // Hz, the highest wantedRate of all amps
constexpr double tailSeconds = CabFile::longestSeconds + 0.1;

/** What the amp feels. A file does not tell, and an amp without a load would be damaged, so then it is the usual one. */
const dsp::circuit::SpeakerLoad* loadOf (const AmpRig::Choice& choice)
{
    const auto* cab = findCabType (choice.cab);

    if (cab == nullptr)
        if (const auto* amp = findAmpType (choice.amp))
            cab = findCabType (amp->cab);

    return cab != nullptr ? &cab->load : nullptr;
}
}

juce::String AmpRig::slotID (int slot)      { return slot == left ? "left" : slot == centre ? "centre" : "right"; }
juce::String AmpRig::slotName (int slot)    { return slot == left ? "Left" : slot == centre ? "Centre" : "Right"; }

void AmpRig::addParameters (std::vector<ParameterList>& lists)
{
    for (int slot = 0; slot < slots; ++slot)
    {
        ParameterList common (slotID (slot), slotName (slot));
        common.onOff       ("on",       "On",       true);
        common.decibels    ("level",    "Level",    -24.0f, 12.0f, 0.0f);
        common.choice      ("mic",      "Mic",      { "Dynamic", "Ribbon", "Condenser" }, 0);
        common.percent     ("position", "Position", 40.0f);
        common.centimetres ("distance", "Distance", 1.0f, 30.0f, 2.5f);
        common.hertz       ("lowcut",   "Low Cut",  Cabinet::lowestCut, 500.0f, Cabinet::lowestCut);
        common.hertz       ("highcut",  "High Cut", 2000.0f, Cabinet::highestCut, Cabinet::highestCut);
        lists.push_back (std::move (common));

        for (const auto& type : ampTypes())
        {
            ParameterList list (slotID (slot) + "_" + type.id, slotName (slot) + " " + type.name);
            type.addParameters (list);
            lists.push_back (std::move (list));
        }
    }
}

AmpRig::Choices AmpRig::ofNewProject()
{
    Choices result;
    result[centre] = { ampTypes().front().id, ampTypes().front().cab, nullptr };
    return result;
}

//==============================================================================
AmpRig::SlotState::SlotState (ParameterState& p, const juce::String& slot)
    : on (*p.getRawParameterValue (slot + "_on")), level (*p.getRawParameterValue (slot + "_level")), cabinet (p, slot)
{
}

AmpRig::AmpRig (ParameterState& p) : params (p)
{
    for (int slot = 0; slot < slots; ++slot)
        states[(size_t) slot] = std::make_unique<SlotState> (params, slotID (slot));

    startTimerHz (30);
}

AmpRig::~AmpRig()
{
    stopTimer();
}

bool AmpRig::isEmpty() const
{
    return std::all_of (choices.begin(), choices.end(), [] (const Choice& c) { return c.amp.isEmpty(); });
}

std::unique_ptr<Amp> AmpRig::build (int slot, const Choice& choice) const
{
    const auto* type = findAmpType (choice.amp);

    if (type == nullptr)
        return nullptr;

    auto amp = type->create (params, slotID (slot) + "_" + type->id);

    if (const auto* load = loadOf (choice))
        amp->setSpeaker (*load);

    if (sampleRate > 0.0)
        amp->prepare (sampleRate, maximumBlock, channelsOf (slot));

    jassert (amp->getLatency() <= latency);
    return amp;
}

void AmpRig::set (const Choices& wanted)
{
    const juce::ScopedLock scope (building);

    for (int slot = 0; slot < slots; ++slot)
    {
        auto choice = wanted[(size_t) slot];
        auto& current = choices[(size_t) slot];
        auto& state = *states[(size_t) slot];

        if (findAmpType (choice.amp) == nullptr)
            choice = {};

        if (choice.cab != CabFile::cabID || choice.file == nullptr)
        {
            choice.file = nullptr;
            if (findCabType (choice.cab) == nullptr)
                choice.cab.clear();
        }

        if (choice.amp != current.amp)
        {
            auto amp = build (slot, choice);
            const juce::SpinLock::ScopedLockType lock (state.handOver);
            std::swap (state.incoming, amp);
            state.waiting = true;
        }
        else if (const auto* load = loadOf (choice); load != nullptr && load != loadOf (current))
        {
            const juce::SpinLock::ScopedLockType lock (state.handOver);
            if (auto* amp = state.waiting ? state.incoming.get() : state.amp.get())
                amp->setSpeaker (*load);
        }

        state.cabinet.set (choice.cab, choice.file);
        current = choice;
    }

    // Without audio nobody else would take the new amps.
    if (sampleRate <= 0.0)
        for (auto& state : states)
            if (state->waiting)
                take (*state);
}

void AmpRig::take (SlotState& state)
{
    std::swap (state.amp, state.incoming);
    state.waiting = false;
}

void AmpRig::refresh()
{
    const juce::ScopedLock scope (building);

    for (auto& state : states)
    {
        std::unique_ptr<Amp> old;

        if (! state->waiting)
        {
            const juce::SpinLock::ScopedLockType lock (state->handOver);
            if (! state->waiting)
                old = std::move (state->incoming);
        }

        state->cabinet.refresh();
    }
}

//==============================================================================
void AmpRig::prepare (double newSampleRate, int newMaximumBlock, int newChannels)
{
    const juce::ScopedLock scope (building);

    sampleRate = newSampleRate;
    maximumBlock = juce::jmax (1, newMaximumBlock);
    channels = juce::jmax (1, newChannels);
    latency = oversamplingLatency (sampleRate, fastestAmp);

    const juce::dsp::ProcessSpec spec { sampleRate, (juce::uint32) maximumBlock, (juce::uint32) channels };
    mix.setSize (channels, maximumBlock);
    passingDelay.prepare (spec);
    passingDelay.setDelay ((float) latency);

    for (int slot = 0; slot < slots; ++slot)
    {
        auto& state = *states[(size_t) slot];

        if (state.waiting)
            take (state);

        state.incoming.reset();

        if (state.amp != nullptr)
            state.amp->prepare (sampleRate, maximumBlock, channelsOf (slot));

        state.cabinet.prepare (sampleRate, maximumBlock, channelsOf (slot));
        state.audio.setSize (channelsOf (slot), maximumBlock);
        state.padding.prepare ({ sampleRate, (juce::uint32) maximumBlock, (juce::uint32) channelsOf (slot) });
        state.fade.reset (sampleRate, fadeSeconds);
        state.gain.reset (sampleRate, 0.030);
    }

    reset();
}

void AmpRig::reset()
{
    auto anyOn = false;

    for (auto& state : states)
    {
        if (state->amp != nullptr)
        {
            state->amp->reset();
            anyOn = anyOn || state->on > 0.5f;
        }

        state->cabinet.reset();
        state->padding.reset();
        state->fade.setCurrentAndTargetValue (1.0f);
        state->gain.setCurrentAndTargetValue (juce::Decibels::decibelsToGain (state->level.load()));
        state->idle = 0;
    }

    passing.prepare (sampleRate, ! anyOn);
    passingDelay.reset();
}

void AmpRig::process (int slot, const juce::AudioBuffer<float>& in, const Transport& transport)
{
    auto& state = *states[(size_t) slot];
    const auto length = in.getNumSamples(), used = juce::jmin (channelsOf (slot), in.getNumChannels());

    if (state.waiting)
    {
        // Fade out, swap in silence, fade in.
        state.fade.setTargetValue (0.0f);

        if (state.amp == nullptr || state.fade.getCurrentValue() <= 0.0f)
        {
            const juce::SpinLock::ScopedTryLockType lock (state.handOver);

            if (lock.isLocked())
            {
                take (state);
                state.fade.setCurrentAndTargetValue (0.0f);
                state.fade.setTargetValue (1.0f);
                state.padding.reset();
            }
        }
    }

    if (state.amp == nullptr)
        return;

    // The cabinet rings on for a moment after the amp is off. Then there is nothing left to calculate.
    state.idle = state.on > 0.5f ? 0 : state.idle + length;

    if (state.idle > (int) (tailSeconds * sampleRate))
    {
        state.idle -= length;
        state.gain.setCurrentAndTargetValue (juce::Decibels::decibelsToGain (state.level.load()));
        return;
    }

    juce::AudioBuffer<float> audio (state.audio.getArrayOfWritePointers(), used, length);

    for (int ch = 0; ch < used; ++ch)
        audio.copyFrom (ch, 0, in, slot == right ? in.getNumChannels() - 1 : ch, 0, length);

    state.amp->process (audio, transport);

    if (const auto missing = latency - state.amp->getLatency(); missing > 0)
    {
        state.padding.setDelay ((float) missing);

        for (int ch = 0; ch < used; ++ch)
        {
            auto* data = audio.getWritePointer (ch);
            for (int i = 0; i < length; ++i)
            {
                state.padding.pushSample (ch, data[i]);
                data[i] = state.padding.popSample (ch);
            }
        }
    }

    if (state.fade.isSmoothing())
        state.fade.applyGain (audio, length);
    else if (state.fade.getCurrentValue() <= 0.0f)
        audio.clear();

    state.cabinet.process (audio);
    state.gain.setTargetValue (juce::Decibels::decibelsToGain (state.level.load()));
    state.gain.applyGain (audio, length);

    if (slot == centre)
        for (int ch = 0; ch < used; ++ch)
            mix.addFrom (ch, 0, audio, ch, 0, length);
    else
        mix.addFrom (slot == left ? 0 : in.getNumChannels() - 1, 0, audio, 0, 0, length);
}

void AmpRig::process (juce::AudioBuffer<float>& block, const Transport& transport)
{
    const auto length = block.getNumSamples(), used = block.getNumChannels();
    jassert (length <= maximumBlock && used <= channels);

    auto anyOn = false;
    for (const auto& state : states)
        anyOn = anyOn || (state->amp != nullptr && state->on > 0.5f);

    mix.clear();
    for (int slot = 0; slot < slots; ++slot)
        process (slot, block, transport);

    passing.set (! anyOn);

    for (int ch = 0; ch < used; ++ch)
    {
        auto* data = block.getWritePointer (ch);
        for (int i = 0; i < length; ++i)
        {
            passingDelay.pushSample (ch, data[i]);
            data[i] = passingDelay.popSample (ch);
        }
    }

    for (int i = 0; i < length; ++i)
    {
        const auto share = passing.next();
        for (int ch = 0; ch < used; ++ch)
            block.setSample (ch, i, share * block.getSample (ch, i) + mix.getSample (ch, i));
    }
}
}
