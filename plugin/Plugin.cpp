#include "Plugin.h"
#include "Editor.h"

#include <set>

namespace barulheira
{
namespace
{
namespace property
{
const juce::Identifier version { "version" }, board { "board" }, preset { "preset" }, windowSize { "windowSize" }, tunerReference { "tunerReference" }, live { "live" },
                       tempo { "tempo" }, beatsPerBar { "beatsPerBar" }, metronomeLevel { "metronomeLevel" }, studio { "studio" }, scenes { "scenes" }, echoes { "echoesRingOn" };
}

ParameterState::ParameterLayout allParameters()
{
    ParameterState::ParameterLayout layout;

    ParameterList main ({}, {});
    main.decibels     ("input",      "Input",       -24.0f, 24.0f, 0.0f);
    main.onOff        ("mono",       "Mono",        true);
    main.onOff        ("gate_on",    "Gate On",     false);
    main.decibels     ("gate",       "Gate",        -90.0f, -20.0f, -65.0f);
    main.onOff        ("doubler_on", "Doubler On",  false);
    main.milliseconds ("doubler",    "Doubler",     dsp::Doubler::shortestMs, dsp::Doubler::longestMs, 12.0f);
    main.decibels     ("output",     "Output",      -24.0f, 24.0f, 0.0f);
    main.onOff        ("limiter",    "Limiter (always on)", true);        // does nothing since version 1.3, but projects know it
    main.onOff        ("bypass",     "Bypass",      false);
    layout.add (main.take());

    for (const auto& type : pedalTypes())
    {
        ParameterList list (type.id, type.name);
        type.addParameters (list);
        layout.add (list.take());
    }

    std::vector<ParameterList> amps;
    AmpRig::addParameters (amps);

    for (auto& list : amps)
        layout.add (list.take());

    // Last, because some hosts count parameters instead of asking for their names.
    ParameterList more ({}, {});
    more.choice (Scenes::parameterID, "Scene", { "1", "2", "3", "4" }, 0);
    more.semitones ("transpose", "Transpose", -dsp::Transposer::furthest, dsp::Transposer::furthest, 0);
    layout.add (more.take());

    return layout;
}

/** The properties of a slot in a saved project. */
struct SlotProperties
{
    explicit SlotProperties (int slot)
        : amp (AmpRig::slotID (slot) + "_amp"), cab (AmpRig::slotID (slot) + "_cab"), path (AmpRig::slotID (slot) + "_file"), sound (AmpRig::slotID (slot) + "_sound") {}

    juce::Identifier amp, cab, path, sound;
};
}
//==============================================================================
void TunerFeed::push (const float* samples, int count)
{
    const auto scope = fifo.write (juce::jmin (count, fifo.getFreeSpace()));
    std::copy_n (samples, scope.blockSize1, buffer.begin() + scope.startIndex1);
    std::copy_n (samples + scope.blockSize1, scope.blockSize2, buffer.begin() + scope.startIndex2);
}

int TunerFeed::pull (float* destination, int maximum)
{
    const auto scope = fifo.read (juce::jmin (maximum, fifo.getNumReady()));
    std::copy_n (buffer.begin() + scope.startIndex1, scope.blockSize1, destination);
    std::copy_n (buffer.begin() + scope.startIndex2, scope.blockSize2, destination + scope.blockSize1);
    return scope.blockSize1 + scope.blockSize2;
}

//==============================================================================
Plugin::Plugin (juce::File presetFolder)
    : AudioProcessor (BusesProperties().withInput  ("Input",  juce::AudioChannelSet::stereo())
                                       .withOutput ("Output", juce::AudioChannelSet::stereo())),
      params (*this, nullptr, "Barulheira", allParameters()),
      presets (*this, std::move (presetFolder)),
      board (params)
{
    params.state.setProperty (property::version, 1, nullptr);
    setEchoesRingOn (true);
    setBoard ({ AmpRig::id }, AmpRig::ofNewProject());
    presets.setCurrentByPath (Presets::defaultName);
    params.addParameterListener ("transpose", this);
}

Plugin::~Plugin()
{
    params.removeParameterListener ("transpose", this);
    cancelPendingUpdate();
}

juce::AudioProcessorParameter* Plugin::getBypassParameter() const
{
    return params.getParameter ("bypass");
}

bool Plugin::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto in  = layouts.getMainInputChannelSet();
    const auto out = layouts.getMainOutputChannelSet();
    const auto one = juce::AudioChannelSet::mono(), two = juce::AudioChannelSet::stereo();

    return (in == one || in == two) && (out == in || (in == one && out == two));
}

//==============================================================================
void Plugin::setBoard (juce::StringArray ids, const AmpRig::Choices& choices)
{
    auto& amps = board.getAmps();
    amps.set (choices);

    if (amps.isEmpty())
        ids.removeString (AmpRig::id);
    else
        ids = Board::withAmps (ids);

    board.setOrder (ids);
    writeBoardToState();
    boardChanged();
}

void Plugin::setBoard (const juce::StringArray& ids)
{
    const auto before = board.getOrder();

    scenes.spread ([&before, &ids] (const juce::String& parameterID)
    {
        const auto pedal = parameterID.upToFirstOccurrenceOf ("_", false, false);
        return ids.contains (pedal) && ! before.contains (pedal);
    });

    setBoard (ids, ids.contains (AmpRig::id) ? getAmps().get() : AmpRig::Choices());
}

void Plugin::setAmps (const AmpRig::Choices& choices)       { setBoard (board.getOrder(), choices); }

void Plugin::setAmp (int slot, const juce::String& ampID)
{
    auto choices = getAmps().get();
    auto& choice = choices[(size_t) slot];
    const auto same = (int) std::distance (choices.begin(), std::find_if (choices.begin(), choices.end(), [&] (const auto& other) { return other.amp == ampID; }));
    const auto* type = findAmpType (ampID);

    if (type == nullptr)
    {
        choice = {};
    }
    else if (choice.amp != ampID && same < AmpRig::slots)
    {
        copySlot (same, slot);
        choice = choices[(size_t) same];
    }
    else if (choice.amp.isEmpty())
    {
        choice = { ampID, type->cab, nullptr };
    }
    else
    {
        choice.amp = ampID;
    }

    // All scenes get the new amp as it is in this one. Whether it is on, they already know if it takes the place of another.
    const auto prefix = AmpRig::slotID (slot) + "_";
    const auto wasEmpty = getAmps().get()[(size_t) slot].amp.isEmpty();
    const auto amps = AmpRig::count (choices), before = AmpRig::count (getAmps().get());

    if (amps != before)
    {
        const auto pan = [this] (int i, float to) { turn (*params.getParameter (AmpRig::slotID (i) + "_pan"), to); };

        // Two amps start in stereo, and the one that is left goes back to mono. A third one moves none of the others.
        if (juce::jmax (amps, before) == 2)
            turn (*params.getParameter ("mono"), amps == 2 ? 0.0f : 1.0f);

        if (amps == 2 && before < 2)
        {
            auto next = 0.0f;
            for (int i = 0; i < AmpRig::slots; ++i)
                pan (i, choices[(size_t) i].amp.isEmpty() ? 0.5f : std::exchange (next, 1.0f));
        }
        else if (amps < 2)
        {
            for (int i = 0; i < AmpRig::slots; ++i)
                pan (i, 0.5f);
        }
        else
        {
            pan (slot, 0.5f);
        }
    }

    if (type != nullptr && getAmps().get()[(size_t) slot].amp != ampID)
        scenes.spread ([&] (const juce::String& id) { return id.startsWith (wasEmpty ? prefix : prefix + ampID + "_"); });
    if (amps != before)
        scenes.spread ([] (const juce::String& id) { return id.startsWith ("amp") && id.endsWith ("_pan"); });

    setAmps (choices);
}

/** Everything but where it plays, and the knobs of amps that are not in the slot. */
void Plugin::copySlot (int from, int to)
{
    const auto source = AmpRig::slotID (from) + "_", target = AmpRig::slotID (to) + "_", amp = getAmps().get()[(size_t) from].amp;

    for (auto* p : getParameters())
    {
        const auto id = dynamic_cast<juce::RangedAudioParameter&> (*p).getParameterID();
        const auto control = id.fromFirstOccurrenceOf ("_", false, false);
        const auto isOfAnother = [&control, &amp] (const AmpType& type) { return type.id != amp && control.startsWith (type.id + "_"); };

        if (id.startsWith (source) && control != "pan" && std::none_of (ampTypes().begin(), ampTypes().end(), isOfAnother))
            turn (*params.getParameter (target + control), p->getValue());
    }
}

void Plugin::setCab (int slot, const juce::String& cabID)
{
    auto choices = getAmps().get();
    choices[(size_t) slot].cab = cabID;
    choices[(size_t) slot].file = nullptr;
    setAmps (choices);
}

juce::Result Plugin::loadCabFile (int slot, const juce::File& file)
{
    juce::String why;
    auto choices = getAmps().get();
    choices[(size_t) slot].cab = CabFile::cabID;
    choices[(size_t) slot].file = CabFile::read (file, why);

    if (choices[(size_t) slot].file == nullptr)
        return juce::Result::fail (why);

    setAmps (choices);

    if (const auto folder = file.getParentDirectory(); folder != getCabFolder() && presets.getFolder().createDirectory())
        cabFolderNote().replaceWithText (folder.getFullPathName());

    return juce::Result::ok();
}

juce::File Plugin::getCabFolder() const
{
    const auto path = cabFolderNote().loadFileAsString().trim();
    return juce::File::isAbsolutePath (path) ? juce::File (path) : juce::File();
}

void Plugin::scenesChanged()
{
    updateHostDisplay (ChangeDetails().withNonParameterStateChanged (true));
    sendChangeMessage();
}

void Plugin::updateLatency()
{
    setLatencySamples (board.getLatency() + (juce::roundToInt (transpose.load()) != 0 ? transposer.getAverageLatency() : 0));
}

void Plugin::parameterChanged (const juce::String&, float)
{
    // Automation arrives on the audio thread, which may not wait for the DAW.
    if (juce::MessageManager::existsAndIsCurrentThread())
        updateLatency();
    else
        triggerAsyncUpdate();
}

void Plugin::boardChanged()
{
    updateLatency();
    updateHostDisplay (ChangeDetails().withNonParameterStateChanged (true));
    sendChangeMessage();
}

void Plugin::writeBoardToState()
{
    params.state.setProperty (property::board, board.getOrder().joinIntoString (","), nullptr);

    for (int slot = 0; slot < AmpRig::slots; ++slot)
    {
        const SlotProperties names (slot);
        const auto& choice = getAmps().get()[(size_t) slot];
        params.state.setProperty (names.amp, choice.amp, nullptr);
        params.state.setProperty (names.cab, choice.cab, nullptr);

        // The project keeps the sound of the file too, so it opens on a computer that does not have it.
        if (choice.file != nullptr)
        {
            if (params.state[names.path].toString() != choice.file->path || ! params.state.hasProperty (names.sound))
                params.state.setProperty (names.sound, choice.file->toText(), nullptr);

            params.state.setProperty (names.path, choice.file->path, nullptr);
        }
        else
        {
            params.state.removeProperty (names.path, nullptr);
            params.state.removeProperty (names.sound, nullptr);
        }
    }
}

void Plugin::readBoardFromState()
{
    const auto ids = juce::StringArray::fromTokens (params.state[property::board].toString(), ",", {});
    AmpRig::Choices choices;        // a project from before there were amps has none

    for (int slot = 0; slot < AmpRig::slots; ++slot)
    {
        const SlotProperties names (slot);
        auto& choice = choices[(size_t) slot];
        choice = { params.state[names.amp].toString(), params.state[names.cab].toString(), nullptr };

        if (params.state.hasProperty (names.sound))
            choice.file = CabFile::fromText (params.state[names.sound].toString(), params.state[names.path].toString());
    }

    setBoard (ids, choices);
}

//==============================================================================
void Plugin::prepareToPlay (double sampleRate, int maximumBlockSize)
{
    const auto channels = juce::jmax (1, getTotalNumOutputChannels()), block = juce::jmax (1, maximumBlockSize);

    board.prepare (sampleRate, block, channels);
    transposer.prepare (sampleRate, channels, juce::roundToInt (transpose.load()));
    updateLatency();

    dry.setSize (channels, block);
    dryDelay.setMaximumDelayInSamples (juce::jmax (1, board.getMaximumLatency() + transposer.getAverageLatency()));
    dryDelay.prepare ({ sampleRate, (juce::uint32) block, (juce::uint32) channels });

    for (auto* gain : { &inputGain, &outputGain })
        gain->reset (sampleRate, 0.030);

    inputGain.setCurrentAndTargetValue (juce::Decibels::decibelsToGain (input.load()));
    outputGain.setCurrentAndTargetValue (juce::Decibels::decibelsToGain (output.load()));
    monoSwitch.prepare (sampleRate, mono > 0.5f);
    effectOn.prepare (sampleRate, bypass < 0.5f);
    audible.prepare (sampleRate, ! tuner.open);
    noiseGate.prepare (sampleRate);
    doubler.prepare (sampleRate, doublerOn > 0.5f, doublerMs);
    limiter.prepare (sampleRate);
    sumLimiter.prepare (sampleRate);
    metronome.prepare (sampleRate);

    if (isApp())
        studio.prepare (sampleRate, block, channels);
}

void Plugin::reset()
{
    board.reset();
    dryDelay.reset();
    noiseGate.reset();
    transposer.reset (juce::roundToInt (transpose.load()));
    doubler.reset (doublerOn > 0.5f, doublerMs);
    limiter.reset();
}

Transport Plugin::readTransport() const
{
    Transport transport;

    if (isApp())
        return { tempo.get(), metronome.getBeat(), tempo.metronome || (studio.usesDrums() && studio.isPlaying()) };

    if (auto* host = getPlayHead())
    {
        if (const auto position = host->getPosition())
        {
            transport.beatsPerMinute = position->getBpm().orFallback (0.0);
            transport.beat = position->getPpqPosition().orFallback (0.0);
            transport.playing = position->getIsPlaying() && position->getPpqPosition().hasValue();
        }
    }

    return transport;
}

void Plugin::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    const juce::ScopedNoDenormals noDenormals;
    const auto channels = getTotalNumOutputChannels();

    for (int ch = getTotalNumInputChannels(); ch < channels; ++ch)
        buffer.copyFrom (ch, 0, buffer, 0, 0, buffer.getNumSamples());

    // In the app there is one guitar, in the first input. The second one would leave the right side silent.
    if (isApp())
        for (int ch = 1; ch < channels; ++ch)
            buffer.copyFrom (ch, 0, buffer, 0, 0, buffer.getNumSamples());

    // A bounce is faster than the timer that does this otherwise, and automated microphones would come too late.
    if (isNonRealtime())
        board.getAmps().refresh();

    auto transport = readTransport();
    tempo.played = transport.beatsPerMinute;

    // Hosts may send more samples than announced, so work in chunks that fit the prepared buffers.
    for (int start = 0; start < buffer.getNumSamples(); start += dry.getNumSamples())
    {
        juce::AudioBuffer<float> chunk (buffer.getArrayOfWritePointers(), channels, start,
                                        juce::jmin (dry.getNumSamples(), buffer.getNumSamples() - start));
        processChunk (chunk, transport);

        if (isApp())
            transport = readTransport();        // the trainer can have changed the tempo
        else
            transport.beat += chunk.getNumSamples() / getSampleRate() * transport.beatsPerMinute / 60.0;
    }
}

void Plugin::processChunk (juce::AudioBuffer<float>& chunk, const Transport& transport)
{
    const auto channels = chunk.getNumChannels(), length = chunk.getNumSamples();
    auto* const* data = chunk.getArrayOfWritePointers();

    // A host can feed us infinity or "not a number". Nothing after this line has to expect that.
    if (! isFinite (chunk))
        chunk.clear();

    if (isApp())
    {
        const auto clicks = tempo.metronome.load();

        // A recording starts with the first beat of a bar. Drums and a count-in have their own bars already.
        const auto isFree = ! studio.isCounting() && ! (studio.usesDrums() && studio.isPlaying());
        const auto orders = studio.begin (chunk, { transport.beat, transport.beatsPerMinute, tempo.beatsPerBar, clicks });

        if (orders.restarts || (clicks && ! clicked && isFree))
            metronome.restart();

        counted = orders.counted;
        clicked = clicks;
    }

    for (int ch = 0; ch < channels; ++ch)
        dry.copyFrom (ch, 0, chunk, ch, 0, length);

    // Input: level, then mono if wanted.
    inputGain.setTargetValue (juce::Decibels::decibelsToGain (input.load()));
    inputGain.applyGain (chunk, length);

    if (channels > 1)
    {
        monoSwitch.set (mono > 0.5f);

        if (monoSwitch.isFading())
        {
            for (int i = 0; i < length; ++i)
                data[1][i] += monoSwitch.next() * (data[0][i] - data[1][i]);
        }
        else if (monoSwitch.current() > 0.5f)
        {
            juce::FloatVectorOperations::copy (data[1], data[0], length);     // exact, so pedals can work on one channel
        }
    }

    inputMeter.add (chunk);

    if (tuner.open || tuner.listening)
        tuner.push (data[0], length);

    noiseGate.set (gateOn > 0.5f, gate);

    for (int i = 0; i < length; ++i)
    {
        auto peak = 0.0f;
        for (int ch = 0; ch < channels; ++ch)
            peak = juce::jmax (peak, std::abs (data[ch][i]));

        const auto gain = noiseGate.next (peak);
        for (int ch = 0; ch < channels; ++ch)
            data[ch][i] *= gain;
    }

    const auto transposedBefore = transposer.getMix();
    transposer.process (data, channels, length, juce::roundToInt (transpose.load()));
    const auto transposedAfter = transposer.getMix();

    // Nobody hears the board while the DAW bypasses it or while the tuner is open. The app may be recording it meanwhile.
    const auto isBypassed = bypass >= 0.5f && ! effectOn.isFading() && effectOn.current() <= 0.0f;
    const auto isMuted = tuner.open && ! isApp() && ! audible.isFading() && audible.current() <= 0.0f;

    if (isBypassed || isMuted)
        board.skip();
    else
        board.process (chunk, transport);

    if (channels > 1)
        doubler.process (data[1], length, doublerOn > 0.5f, doublerMs);

    outputGain.setTargetValue (juce::Decibels::decibelsToGain (output.load()));
    outputGain.applyGain (chunk, length);

    limiter.set (limits);

    for (int i = 0; i < length; ++i)
    {
        auto peak = 0.0f;
        for (int ch = 0; ch < channels; ++ch)
            peak = juce::jmax (peak, std::abs (data[ch][i]));

        if (const auto gain = limiter.next (peak); gain < 1.0f)
            for (int ch = 0; ch < channels; ++ch)
                data[ch][i] *= gain;
    }

    // Host bypass: the untouched input, delayed like the board and the transposer delay it.
    const auto early = (float) board.getSoundingLatency(), late = early + (float) transposer.getAverageLatency();

    for (int ch = 0; ch < channels; ++ch)
    {
        for (int i = 0; i < length; ++i)
        {
            dryDelay.pushSample (ch, dry.getSample (ch, i));
            const auto transposed = transposedBefore + (transposedAfter - transposedBefore) * (float) (i + 1) / (float) length;
            const auto first = dryDelay.popSample (ch, early, false), second = dryDelay.popSample (ch, late, true);
            dry.setSample (ch, i, transposed <= 0.0f ? first : transposed >= 1.0f ? second : first + transposed * (second - first));
        }
    }

    effectOn.set (bypass < 0.5f);
    audible.set (! tuner.open);

    if (effectOn.isFading() || effectOn.current() < 1.0f)
    {
        for (int i = 0; i < length; ++i)
        {
            const auto wet = effectOn.next();
            for (int ch = 0; ch < channels; ++ch)
                data[ch][i] = dry.getSample (ch, i) + wet * (data[ch][i] - dry.getSample (ch, i));
        }
    }

    if (isApp())
        addTrackAndClicks (chunk, dry, transport.beatsPerMinute);

    if (audible.isFading() || audible.current() < 1.0f)
    {
        for (int i = 0; i < length; ++i)
        {
            const auto gain = audible.next();
            for (int ch = 0; ch < channels; ++ch)
                data[ch][i] *= gain;
        }
    }

    outputMeter.add (chunk);
}

/** Records what the player hears, and only then adds what is not part of it. */
void Plugin::addTrackAndClicks (juce::AudioBuffer<float>& chunk, const juce::AudioBuffer<float>& delayedDry, double beatsPerMinute)
{
    const auto channels = chunk.getNumChannels(), length = chunk.getNumSamples();
    auto* const* data = chunk.getArrayOfWritePointers();

    const auto hasTrack = studio.end (chunk, delayedDry);
    const auto level = juce::Decibels::decibelsToGain (tempo.levelDb.load(), Tempo::quietestDb);
    const auto beatsPerBar = studio.getBeatsPerBar (tempo.beatsPerBar);

    // A count-in clicks in any case.
    for (const auto& [from, to, gain] : { std::tuple (0, counted, level), { counted, length, clicked ? level : 0.0f } })
    {
        juce::AudioBuffer<float> part (data, channels, from, to - from);
        metronome.process (part.getArrayOfWritePointers(), channels, to - from, beatsPerMinute, beatsPerBar, gain);
    }

    if (clicked || (studio.usesDrums() && studio.isPlaying()))
        if (const auto next = studio.train (metronome.getBeat(), beatsPerMinute, beatsPerBar); next > beatsPerMinute)
            tempo.set (next);

    // Alone, the guitar has been through a limiter already.
    sumLimiter.set (limits && (hasTrack || clicked || counted > 0));

    for (int i = 0; i < length; ++i)
    {
        auto peak = 0.0f;
        for (int ch = 0; ch < channels; ++ch)
            peak = juce::jmax (peak, std::abs (data[ch][i]));

        if (const auto gain = sumLimiter.next (peak); gain < 1.0f)
            for (int ch = 0; ch < channels; ++ch)
                data[ch][i] *= gain;
    }
}

//==============================================================================
void Plugin::setMetronome (bool on)
{
    if (on && ! tempo.metronome && studio.trainsTempo() && ! studio.isPlaying())
        tempo.set (studio.getSettings().trainer.fromTempo);

    tempo.metronome = on;
}

void Plugin::togglePlay()
{
    if (studio.isRecording() || studio.isPlaying() || studio.isCounting())
        return studio.stop();

    if (studio.usesDrums() && studio.trainsTempo())
        tempo.set (studio.getSettings().trainer.fromTempo);

    studio.play();
}

void Plugin::toggleRecord()
{
    if (studio.isRecording())
        studio.stop();
    else
        record();
}

//==============================================================================
juce::AudioProcessorEditor* Plugin::createEditor()
{
    return new Editor (*this);
}

WindowSize Plugin::getWindowSize() const
{
    const auto name = params.state.getProperty (property::windowSize).toString();

    for (size_t i = 0; i < windowSizeNames.size(); ++i)
        if (name == windowSizeNames[i])
            return (WindowSize) i;

    return WindowSize::medium;
}

void Plugin::setWindowSize (WindowSize size)
{
    params.state.setProperty (property::windowSize, windowSizeNames[(size_t) size], nullptr);
}

bool Plugin::isLive() const                         { return params.state.getProperty (property::live, false); }
void Plugin::setLive (bool live)                    { params.state.setProperty (property::live, live, nullptr); }
double Plugin::getTunerReference() const            { return juce::jlimit (430.0, 450.0, (double) params.state.getProperty (property::tunerReference, 440.0)); }
void Plugin::setTunerReference (double hz)          { params.state.setProperty (property::tunerReference, juce::jlimit (430.0, 450.0, hz), nullptr); }

bool Plugin::doEchoesRingOn() const                 { return params.state.getProperty (property::echoes, false); }

void Plugin::setEchoesRingOn (bool wanted)
{
    params.state.setProperty (property::echoes, wanted, nullptr);
    board.setEchoesRingOn (wanted);
}

/** Some hosts save and load projects on a thread of their own, while the window shows and changes the same things. So
    this runs action on the message thread and waits for it. If the host keeps that thread waiting until we are done, nobody
    comes, but then it cannot disturb us either, and action runs here. */
void Plugin::onMessageThread (std::function<void()> action)
{
    struct Job
    {
        std::function<void()> action;
        std::atomic<bool> taken { false };
        juce::WaitableEvent done;
    };

    // A window that opens can keep the message thread busy for a while. But when it waits for us, it does so for a whole
    // project with many instances. Any sign of life makes us patient again.
    static constexpr int patient = 2000, impatient = 5;         // ms
    static std::atomic<int> patience { patient };

    if (juce::MessageManager::getInstanceWithoutCreating() == nullptr || juce::MessageManager::existsAndIsCurrentThread())
        return action();

    const auto job = std::make_shared<Job>();
    job->action = std::move (action);
    const auto posted = juce::MessageManager::callAsync ([job]
    {
        patience = patient;

        if (! job->taken.exchange (true))
        {
            job->action();
            job->done.signal();
        }
    });

    if (posted && job->done.wait (patience))
        return;

    if (! job->taken.exchange (true))
    {
        patience = impatient;
        job->action();
    }
    else
    {
        job->done.wait();
    }
}

void Plugin::getStateInformation (juce::MemoryBlock& destination)
{
    onMessageThread ([&] { saveState (destination); });
}

void Plugin::setStateInformation (const void* data, int size)
{
    onMessageThread ([&] { loadState (data, size); });
}

void Plugin::saveState (juce::MemoryBlock& destination)
{
    auto state = params.copyState();
    state.setProperty (property::preset, presets.getCurrentPath(), nullptr);
    state.setProperty (property::scenes, juce::JSON::toString (scenes.toVar(), true), nullptr);

    if (isApp())
    {
        state.setProperty (property::tempo, tempo.get(), nullptr);
        state.setProperty (property::beatsPerBar, tempo.beatsPerBar.load(), nullptr);
        state.setProperty (property::metronomeLevel, tempo.levelDb.load(), nullptr);
        state.setProperty (property::studio, studio.getSettings().toText(), nullptr);
    }

    if (const auto xml = state.createXml())
        copyXmlToBinary (*xml, destination);
}

/** A project from an older version does not know every parameter. Those get their default, instead of what the last project
    left there. */
void Plugin::addMissingParameters (juce::XmlElement& state) const
{
    std::set<juce::String> known;
    for (const auto* child : state.getChildIterator())
        known.insert (child->getStringAttribute ("id"));

    for (auto* p : getParameters())
    {
        const auto& parameter = dynamic_cast<const juce::RangedAudioParameter&> (*p);

        if (known.count (parameter.paramID) > 0)
            continue;

        auto* child = state.createNewChildElement ("PARAM");
        child->setAttribute ("id", parameter.paramID);
        child->setAttribute ("value", (double) parameter.convertFrom0to1 (parameter.getDefaultValue()));
    }
}

void Plugin::loadState (const void* data, int size)
{
    const auto xml = getXmlFromBinary (data, size);

    if (xml == nullptr || ! xml->hasTagName (params.state.getType()))
        return;

    Presets::updateNames (*xml);
    addMissingParameters (*xml);
    scenes.setLoading (true);
    params.replaceState (juce::ValueTree::fromXml (*xml));
    scenes.fromVar (juce::JSON::parse (params.state.getProperty (property::scenes).toString()));
    scenes.setLoading (false);
    // Echoes always stopped before version 1.3, and a finished song shall stay as it is.
    setEchoesRingOn (params.state.getProperty (property::echoes, isApp()));
    readBoardFromState();
    presets.setCurrentByPath (params.state.getProperty (property::preset, Presets::defaultName).toString());
    history.clear();

    if (isApp())
    {
        const auto& state = params.state;
        tempo.set (state.getProperty (property::tempo, Tempo::initial));
        tempo.beatsPerBar = juce::jlimit (Tempo::fewestBeats, Tempo::mostBeats, (int) state.getProperty (property::beatsPerBar, Tempo::initialBeats));
        tempo.levelDb = juce::jlimit (Tempo::quietestDb, Tempo::loudestDb, (float) state.getProperty (property::metronomeLevel, Tempo::initialDb));
        studio.setSettings (Studio::Settings::fromText (state.getProperty (property::studio).toString()));
    }
}
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new barulheira::Plugin();
}
