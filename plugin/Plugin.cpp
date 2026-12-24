#include "Plugin.h"
#include "Editor.h"

#include <set>

namespace barulheira
{
namespace
{
namespace property
{
const juce::Identifier version { "version" }, board { "board" }, preset { "preset" }, uiScale { "uiScale" }, tunerReference { "tunerReference" }, live { "live" },
                       tempo { "tempo" }, beatsPerBar { "beatsPerBar" }, metronomeLevel { "metronomeLevel" }, studio { "studio" };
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
    main.onOff        ("limiter",    "Limiter",     true);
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
    setBoard (Board::withAmps (Board::everyPedal()), AmpRig::ofNewProject());
    presets.setCurrentByPath (Presets::defaultName);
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

void Plugin::setBoard (const juce::StringArray& ids)        { setBoard (ids, ids.contains (AmpRig::id) ? getAmps().get() : AmpRig::Choices()); }
void Plugin::setAmps (const AmpRig::Choices& choices)       { setBoard (board.getOrder(), choices); }

void Plugin::setAmp (int slot, const juce::String& ampID)
{
    auto choices = getAmps().get();
    auto& choice = choices[(size_t) slot];
    const auto& other = choices[(size_t) (1 - slot)];
    const auto* type = findAmpType (ampID);

    if (type == nullptr)
    {
        choice = {};
    }
    else if (choice.amp != ampID && other.amp == ampID)
    {
        copySlot (1 - slot, slot);
        choice = other;
    }
    else if (choice.amp.isEmpty())
    {
        choice = { ampID, type->cab, nullptr };
    }
    else
    {
        choice.amp = ampID;
    }

    if (const auto amps = AmpRig::count (choices), before = AmpRig::count (getAmps().get()); amps != before)
    {
        const auto two = amps == AmpRig::slots;

        // Two amps start in stereo, and the one that is left goes back to mono.
        if (two || before == AmpRig::slots)
            turn (*params.getParameter ("mono"), two ? 0.0f : 1.0f);

        for (int i = 0; i < AmpRig::slots; ++i)
            turn (*params.getParameter (AmpRig::slotID (i) + "_pan"), ! two ? 0.5f : i == 0 ? 0.0f : 1.0f);
    }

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

void Plugin::boardChanged()
{
    setLatencySamples (board.getLatency());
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
    const auto saved = params.state.getPropertyPointer (property::board);
    auto ids = saved != nullptr ? juce::StringArray::fromTokens (saved->toString(), ",", {}) : Board::everyPedal();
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
    setLatencySamples (board.getLatency());

    dry.setSize (channels, block);
    dryDelay.setMaximumDelayInSamples (juce::jmax (1, board.getMaximumLatency()));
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
    doubler.reset (doublerOn > 0.5f, doublerMs);
    limiter.reset();
}

Transport Plugin::readTransport() const
{
    Transport transport;

    if (isApp())
        return { tempo.get(), metronome.getBeat(), tempo.metronome };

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

    auto transport = readTransport();
    tempo.played = transport.beatsPerMinute;

    if (! isApp() && std::floor (std::exchange (lastBeat, transport.beat)) < std::floor (transport.beat) && transport.playing)
        ++tempo.beats;

    // Hosts may send more samples than announced, so work in chunks that fit the prepared buffers.
    for (int start = 0; start < buffer.getNumSamples(); start += dry.getNumSamples())
    {
        juce::AudioBuffer<float> chunk (buffer.getArrayOfWritePointers(), channels, start,
                                        juce::jmin (dry.getNumSamples(), buffer.getNumSamples() - start));
        processChunk (chunk, transport);
        transport.beat = isApp() ? metronome.getBeat() : transport.beat + chunk.getNumSamples() / getSampleRate() * transport.beatsPerMinute / 60.0;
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

        // A recording starts with the first beat of a bar.
        if (studio.begin (chunk, clicks) || (clicks && ! clicked))
            metronome.restart();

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

    board.process (chunk, transport);

    if (channels > 1)
        doubler.process (data[1], length, doublerOn > 0.5f, doublerMs);

    outputGain.setTargetValue (juce::Decibels::decibelsToGain (output.load()));
    outputGain.applyGain (chunk, length);

    limiter.set (limiterOn > 0.5f);
    auto lowest = 1.0f;

    for (int i = 0; i < length; ++i)
    {
        auto peak = 0.0f;
        for (int ch = 0; ch < channels; ++ch)
            peak = juce::jmax (peak, std::abs (data[ch][i]));

        if (const auto gain = limiter.next (peak); gain < 1.0f)
        {
            lowest = juce::jmin (lowest, gain);
            for (int ch = 0; ch < channels; ++ch)
                data[ch][i] *= gain;
        }
    }

    limiterLight.add (lowest);

    // Host bypass: the untouched input, delayed like the board delays it.
    dryDelay.setDelay ((float) board.getSoundingLatency());

    for (int ch = 0; ch < channels; ++ch)
    {
        for (int i = 0; i < length; ++i)
        {
            dryDelay.pushSample (ch, dry.getSample (ch, i));
            dry.setSample (ch, i, dryDelay.popSample (ch));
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
        addTrackAndClicks (chunk, dry);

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
void Plugin::addTrackAndClicks (juce::AudioBuffer<float>& chunk, const juce::AudioBuffer<float>& delayedDry)
{
    const auto channels = chunk.getNumChannels(), length = chunk.getNumSamples();
    auto* const* data = chunk.getArrayOfWritePointers();

    const auto hasTrack = studio.end (chunk, delayedDry);
    const auto level = clicked ? juce::Decibels::decibelsToGain (tempo.levelDb.load(), Tempo::quietestDb) : 0.0f;

    if (metronome.process (data, channels, length, tempo.get(), tempo.beatsPerBar, level))
        ++tempo.beats;

    // Alone, the guitar has been through a limiter already.
    sumLimiter.set (limiterOn > 0.5f && (hasTrack || clicked));
    auto lowest = 1.0f;

    for (int i = 0; i < length; ++i)
    {
        auto peak = 0.0f;
        for (int ch = 0; ch < channels; ++ch)
            peak = juce::jmax (peak, std::abs (data[ch][i]));

        if (const auto gain = sumLimiter.next (peak); gain < 1.0f)
        {
            lowest = juce::jmin (lowest, gain);
            for (int ch = 0; ch < channels; ++ch)
                data[ch][i] *= gain;
        }
    }

    limiterLight.add (lowest);
}

//==============================================================================
juce::AudioProcessorEditor* Plugin::createEditor()
{
    return new Editor (*this);
}

float Plugin::getUiScale() const                    { return (float) params.state.getProperty (property::uiScale, 1.0f); }
void Plugin::setUiScale (float scale)               { params.state.setProperty (property::uiScale, scale, nullptr); }
bool Plugin::isLive() const                         { return params.state.getProperty (property::live, false); }
void Plugin::setLive (bool live)                    { params.state.setProperty (property::live, live, nullptr); }
double Plugin::getTunerReference() const            { return juce::jlimit (430.0, 450.0, (double) params.state.getProperty (property::tunerReference, 440.0)); }
void Plugin::setTunerReference (double hz)          { params.state.setProperty (property::tunerReference, juce::jlimit (430.0, 450.0, hz), nullptr); }

void Plugin::getStateInformation (juce::MemoryBlock& destination)
{
    auto state = params.copyState();
    state.setProperty (property::preset, presets.getCurrentPath(), nullptr);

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
    left there. Only the limiter stays off in a host, so a finished mix sounds as it did. */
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

        const auto isOld = parameter.paramID == "limiter" && wrapperType != wrapperType_Standalone;
        auto* child = state.createNewChildElement ("PARAM");
        child->setAttribute ("id", parameter.paramID);
        child->setAttribute ("value", isOld ? 0.0 : (double) parameter.convertFrom0to1 (parameter.getDefaultValue()));
    }
}

void Plugin::setStateInformation (const void* data, int size)
{
    const auto xml = getXmlFromBinary (data, size);

    if (xml == nullptr || ! xml->hasTagName (params.state.getType()))
        return;

    Presets::updateNames (*xml);
    addMissingParameters (*xml);
    params.replaceState (juce::ValueTree::fromXml (*xml));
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
