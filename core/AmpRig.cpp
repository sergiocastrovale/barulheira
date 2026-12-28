#include "AmpRig.h"

#include "CircuitStage.h"

namespace barulheira
{
namespace
{
constexpr double fastestAmp = 192000.0;         // Hz, the highest wantedRate of all amps

/** What the amp feels. A file does not tell, and an amp without a load would be damaged, so then it is the usual one. */
const dsp::circuit::SpeakerLoad* loadOf (const AmpRig::Choice& choice)
{
    const auto* cab = findCabType (choice.cab);

    if (cab == nullptr)
        if (const auto* amp = findAmpType (choice.amp))
            cab = findCabType (amp->cab);

    return cab != nullptr ? &cab->load : nullptr;
}

void delay (juce::AudioBuffer<float>& audio, juce::dsp::DelayLine<float, juce::dsp::DelayLineInterpolationTypes::None>& line)
{
    if (line.getDelay() <= 0.0f)
        return;

    for (int ch = 0; ch < audio.getNumChannels(); ++ch)
    {
        auto* data = audio.getWritePointer (ch);
        for (int i = 0; i < audio.getNumSamples(); ++i)
        {
            line.pushSample (ch, data[i]);
            data[i] = line.popSample (ch);
        }
    }
}
}

juce::String AmpRig::slotID (int slot)      { return "amp" + juce::String (slot + 1); }
juce::String AmpRig::slotName (int slot)    { return "Amp " + juce::String (slot + 1); }

void AmpRig::addParameters (std::vector<ParameterList>& lists)
{
    for (int slot = 0; slot < slots; ++slot)
    {
        ParameterList common (slotID (slot), slotName (slot));
        common.onOff       ("on",       "On",       true);
        common.decibels    ("level",    "Level",    -24.0f, 12.0f, 0.0f);
        common.pan         ("pan",      "Pan");
        common.choice      ("mic",      "Mic",      { "Dynamic", "Ribbon", "Condenser" }, 0);
        common.percent     ("position", "Position", 40.0f);
        common.centimetres ("distance", "Distance", 1.0f, 30.0f, 2.5f);
        common.choice      ("mic2",      "Mic 2",      { "Dynamic", "Ribbon", "Condenser" }, 1);
        common.percent     ("position2", "Position 2", 40.0f);
        common.centimetres ("distance2", "Distance 2", 1.0f, 30.0f, 5.0f);
        common.percent     ("blend",     "Mic Blend",  0.0f);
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
    result[0] = { ampTypes().front().id, ampTypes().front().cab, nullptr };
    return result;
}

//==============================================================================
AmpRig::SlotState::SlotState (ParameterState& p, const juce::String& slot)
    : on (*p.getRawParameterValue (slot + "_on")), level (*p.getRawParameterValue (slot + "_level")), pan (*p.getRawParameterValue (slot + "_pan")), cabinet (p, slot)
{
}

AmpRig::AmpRig (ParameterState& p) : params (p), mono (*p.getRawParameterValue ("mono"))
{
    for (int slot = 0; slot < slots; ++slot)
        states[(size_t) slot] = std::make_unique<SlotState> (params, slotID (slot));

    startTimerHz (30);
}

AmpRig::~AmpRig()
{
    stopTimer();
}

int AmpRig::count (const Choices& c)
{
    return (int) std::count_if (c.begin(), c.end(), [] (const Choice& choice) { return choice.amp.isNotEmpty(); });
}

AmpRig::Wiring AmpRig::wiringOf (const Playing& which) const
{
    const auto amps = std::count (which.begin(), which.end(), true);
    return amps == 0 ? Wiring::none : amps == 1 ? Wiring::one : channels == 1 || mono > 0.5f ? Wiring::series : Wiring::sides;
}

AmpRig::Wiring AmpRig::getWiring() const
{
    Playing which;
    for (size_t slot = 0; slot < slots; ++slot)
        which[slot] = choices[slot].amp.isNotEmpty() && states[slot]->on > 0.5f;
    return wiringOf (which);
}

AmpRig::Playing AmpRig::whoPlays() const
{
    Playing which;
    for (size_t slot = 0; slot < slots; ++slot)
        which[slot] = states[slot]->isPlaying();
    return which;
}

int AmpRig::countLoaded() const
{
    return (int) std::count_if (states.begin(), states.end(), [] (const auto& state) { return state->amp != nullptr; });
}

int AmpRig::getPan (int slot) const
{
    return canPan() ? juce::roundToInt (states[(size_t) slot]->pan.load()) : 0;
}

int AmpRig::getSide (int slot) const
{
    const auto pan = getPan (slot);
    return pan < 0 ? -1 : pan > 0 ? 1 : 0;
}

std::array<int, AmpRig::slots + 1> AmpRig::getPlaces() const
{
    std::array<int, slots + 1> places;
    for (int slot = 0; slot < slots; ++slot)
        places[(size_t) slot] = getSide (slot);
    places.back() = (int) getWiring();
    return places;
}

/** The same as canPan(), for what the audio thread plays right now. */
float AmpRig::placeOf (const SlotState& state) const
{
    const auto intoEachOther = mono > 0.5f && countLoaded() > 1;
    return channels == 1 || intoEachOther ? 0.0f : 0.01f * state.pan;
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
        amp->prepare (sampleRate, maximumBlock, channels);

    jassert (amp->getLatency() <= ampLatency);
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
            const juce::SpinLock::ScopedLockType lock (handOver);
            std::swap (state.incoming, amp);
            state.waiting = true;
        }
        else if (const auto* load = loadOf (choice); load != nullptr && load != loadOf (current))
        {
            const juce::SpinLock::ScopedLockType lock (handOver);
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
            const juce::SpinLock::ScopedLockType lock (handOver);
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
    ampLatency = oversamplingLatency (sampleRate, fastestAmp);

    const juce::dsp::ProcessSpec spec { sampleRate, (juce::uint32) maximumBlock, (juce::uint32) channels };
    way.setSize (channels, maximumBlock);
    sum.setSize (channels, maximumBlock);
    skipped.prepare (spec);
    fade.reset (sampleRate, fadeSeconds);

    for (auto& state : states)
    {
        if (state->waiting)
            take (*state);

        state->incoming.reset();

        if (state->amp != nullptr)
            state->amp->prepare (sampleRate, maximumBlock, channels);

        state->cabinet.prepare (sampleRate, maximumBlock, channels);
        state->padding.prepare (spec);
        state->gain.reset (sampleRate, 0.030);
        state->place.reset (sampleRate, 0.030);
    }

    reset();
}

void AmpRig::reset()
{
    playing = whoPlays();
    wiring = wiringOf (playing);

    for (auto& state : states)
    {
        if (state->isPlaying())
        {
            state->amp->setBothSides (wiring == Wiring::one);
            state->amp->reset();
            state->padding.setDelay ((float) (ampLatency - state->amp->getLatency()));
        }

        state->cabinet.reset();
        state->padding.reset();
        state->gain.setCurrentAndTargetValue (juce::Decibels::decibelsToGain (state->level.load()));
        state->place.setCurrentAndTargetValue (placeOf (*state));
    }

    const auto passed = wiring == Wiring::series ? (int) std::count (playing.begin(), playing.end(), true) : wiring == Wiring::none ? 0 : 1;
    skipped.setDelay ((float) (getSoundingLatency() - passed * ampLatency));
    skipped.reset();
    fade.setCurrentAndTargetValue (1.0f);
}

/** Fades out, changes amps and cables in silence, and fades in. */
void AmpRig::rewire()
{
    const auto isWaiting = [] (const auto& state) { return state->waiting.load(); };

    if (std::none_of (states.begin(), states.end(), isWaiting) && playing == whoPlays() && wiring == wiringOf (playing))
        return fade.setTargetValue (1.0f);

    if (fade.getCurrentValue() > 0.0f)
        return fade.setTargetValue (0.0f);

    {
        const juce::SpinLock::ScopedTryLockType lock (handOver);

        if (! lock.isLocked())
            return;                 // the next block tries again

        for (auto& state : states)
            if (state->waiting)
                take (*state);
    }

    reset();
    fade.setCurrentAndTargetValue (0.0f);
    fade.setTargetValue (1.0f);
}

void AmpRig::skip()
{
    fade.setCurrentAndTargetValue (0.0f);
    rewire();
}

/** Through an amp, its cabinet, its level and its pan. */
void AmpRig::play (SlotState& state, juce::AudioBuffer<float>& audio, const Transport& transport)
{
    state.amp->process (audio, transport);
    delay (audio, state.padding);
    state.cabinet.process (audio);
    state.gain.setTargetValue (juce::Decibels::decibelsToGain (state.level.load()));
    state.gain.applyGain (audio, audio.getNumSamples());

    // The side that it moves away from gets quieter. In the middle and at the ends nothing changes for the other one.
    state.place.setTargetValue (placeOf (state));

    if (audio.getNumChannels() < 2 || (! state.place.isSmoothing() && juce::exactlyEqual (state.place.getCurrentValue(), 0.0f)))
        return;

    for (int i = 0; i < audio.getNumSamples(); ++i)
    {
        const auto place = state.place.getNextValue();
        audio.getWritePointer (0)[i] *= juce::jmin (1.0f, 1.0f - place);
        audio.getWritePointer (1)[i] *= juce::jmin (1.0f, 1.0f + place);
    }
}

void AmpRig::process (juce::AudioBuffer<float>& block, const Transport& transport)
{
    const auto length = block.getNumSamples(), used = block.getNumChannels();
    jassert (length <= maximumBlock && used == channels);

    rewire();
    delay (block, skipped);

    if (wiring != Wiring::sides)
    {
        for (size_t slot = 0; slot < slots; ++slot)
            if (playing[slot])
                play (*states[slot], block, transport);
    }
    else
    {
        // Amps have two channels, so the first two get their side twice.
        juce::AudioBuffer<float> heard (way.getArrayOfWritePointers(), used, length), all (sum.getArrayOfWritePointers(), used, length);
        all.clear();
        auto loaded = 0;

        for (size_t slot = 0; slot < slots; ++slot)
        {
            const auto place = loaded;
            loaded += states[slot]->amp != nullptr ? 1 : 0;

            if (! playing[slot])
                continue;

            for (int ch = 0; ch < used; ++ch)
                heard.copyFrom (ch, 0, block, place < 2 ? place : ch, 0, length);

            play (*states[slot], heard, transport);

            for (int ch = 0; ch < used; ++ch)
                all.addFrom (ch, 0, heard, ch, 0, length);
        }

        for (int ch = 0; ch < used; ++ch)
            block.copyFrom (ch, 0, all, ch, 0, length);
    }

    if (fade.isSmoothing())
        fade.applyGain (block, length);
    else if (fade.getCurrentValue() <= 0.0f)
        block.clear();
}
}
