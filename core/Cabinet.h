#pragma once

#include "Parameters.h"
#include "dsp/CabinetModel.h"
#include "dsp/SpeakerLoad.h"

#include <juce_dsp/juce_dsp.h>

namespace barulheira
{
/** A kind of cabinet. Without a model it is a wire: for people with their own cabinet plugin, or their own file. */
struct CabType
{
    enum class Picture { fourByTwelve, twoByTwelve, oneByTwelve, oneByFifteen, oneByTen };

    juce::String id, name;                  // the id is part of every saved project
    juce::Colour colour;
    Picture picture;
    dsp::circuit::SpeakerLoad load;         // what the amp feels
    std::shared_ptr<const dsp::CabinetModel> model;
};

/** Every kind of cabinet there is. Defined in CabRegistry.cpp. */
const std::vector<CabType>& cabTypes();
const CabType* findCabType (const juce::String& id);

/** An impulse response from a file of the user. */
struct CabFile
{
    static constexpr double longestSeconds = 0.5;
    static constexpr auto cabID = "file";       // instead of the ID of a CabType

    juce::String path;                          // where it came from
    double sampleRate = 48000.0;
    std::vector<float> samples;

    juce::String getName() const                { return juce::File::createFileWithoutCheckingPath (path).getFileNameWithoutExtension(); }

    /** Reads WAV, AIFF and FLAC. Of several channels it takes the first. Null if that fails, and then why tells the reason. */
    static std::shared_ptr<const CabFile> read (const juce::File&, juce::String& why);

    /** For projects, which keep the sound itself. */
    juce::String toText() const;
    static std::shared_ptr<const CabFile> fromText (const juce::String& text, const juce::String& path);
};

/** The cabinet of one slot with its microphone, as an impulse response, and two filters.

    The impulse response is made on the message thread, and the audio thread fades over to it.
*/
class Cabinet
{
public:
    Cabinet (ParameterState&, const juce::String& slot);

    /** Any ID of a CabType, CabFile::cabID together with a file, or nothing for no cabinet. */
    void set (const juce::String& cabID, std::shared_ptr<const CabFile>);

    /** Allocates. Call while no audio is running. */
    void prepare (double sampleRate, int maximumBlock, int channels);

    /** Makes a new impulse response if the cabinet or the microphone has changed. For the message thread. */
    void refresh();

    void process (juce::AudioBuffer<float>&);
    void reset();

private:
    struct Settings
    {
        juce::String cab;
        std::shared_ptr<const CabFile> file;
        float mic = 0.0f, position = 0.0f, distance = 0.0f;

        bool operator== (const Settings&) const = default;
    };

    Settings getSettings() const;
    juce::AudioBuffer<float> makeImpulse (const Settings&, double& impulseRate) const;

    const std::atomic<float> &mic, &position, &distance, &lowCut, &highCut;
    juce::String cab;
    std::shared_ptr<const CabFile> file;

    double sampleRate = 0.0;
    juce::dsp::Convolution convolution;
    Settings made;

    juce::SpinLock handOver;                    // the audio thread only ever tries it
    juce::AudioBuffer<float> next;
    double nextRate = 0.0;
    std::atomic<bool> waiting { false };

    juce::dsp::StateVariableTPTFilter<float> low, high;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Multiplicative> lowHertz, highHertz;

public:
    static constexpr float lowestCut = 20.0f, highestCut = 20000.0f;    // here the filters are off
};
}
