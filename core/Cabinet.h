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
    enum class Picture { fourByTwelve, fourByTen, twoByTwelve, oneByTwelve, oneByFifteen, oneByTen };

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
    double gain = 1.0;                          // makes it as loud as the cabinets with a model

    juce::String getName() const                { return juce::File::createFileWithoutCheckingPath (path).getFileNameWithoutExtension(); }

    /** Reads WAV, AIFF and FLAC. Of several channels it takes the first. Null if that fails, and then why tells the reason. */
    static std::shared_ptr<const CabFile> read (const juce::File&, juce::String& why);

    /** For projects, which keep the sound itself. */
    juce::String toText() const;
    static std::shared_ptr<const CabFile> fromText (const juce::String& text, const juce::String& path);
};

/** The cabinet of one slot with its two microphones, as an impulse response, and two filters.

    Between the microphones there is no delay, as if somebody had moved their tracks until they fit. So a blend of both
    never sounds hollow.

    The impulse response is made on the message thread, or on the one that calculates when that is faster than real time.
    The audio thread fades over to it.
*/
class Cabinet
{
public:
    Cabinet (ParameterState&, const juce::String& slot);

    /** Any ID of a CabType, CabFile::cabID together with a file, or nothing for no cabinet. */
    void set (const juce::String& cabID, std::shared_ptr<const CabFile>);

    /** Allocates. Call while no audio is running. */
    void prepare (double sampleRate, int maximumBlock, int channels);

    /** Makes a new impulse response if the cabinet or a microphone has changed, and throws away what is no longer heard.
        Not for the audio thread. */
    void refresh();

    void process (juce::AudioBuffer<float>&);
    void reset();

private:
    struct Mic
    {
        float type = 0.0f, position = 0.0f, distance = 0.0f;

        bool operator== (const Mic&) const = default;
    };

    struct MicParameters
    {
        MicParameters (ParameterState&, const juce::String& slot, const juce::String& number);
        operator Mic() const                    { return { type, position, distance }; }

        const std::atomic<float> &type, &position, &distance;
    };

    struct Settings
    {
        juce::String cab;
        std::shared_ptr<const CabFile> file;
        std::array<Mic, 2> mics {};
        float blend = 0.0f;                     // percent of the second one

        bool operator== (const Settings&) const = default;
    };

    /** What one microphone picks up, kept because it takes a few milliseconds to calculate. */
    struct Take
    {
        juce::String cab;
        double rate = 0.0;
        Mic mic;
        std::vector<float> impulse;
    };

    Settings getSettings() const;
    juce::AudioBuffer<float> makeImpulse (const Settings&);
    std::unique_ptr<juce::dsp::Convolution> makeConvolution (const Settings&);
    void change();
    const std::vector<float>& listen (const CabType&, const Mic&, Take&) const;

    const std::array<MicParameters, 2> mics;
    const std::atomic<float> &blend, &lowCut, &highCut;
    std::array<Take, 2> takes;
    juce::String cab;
    std::shared_ptr<const CabFile> file;

    static constexpr double fadeSeconds = 0.050;

    juce::dsp::ProcessSpec spec {};
    Settings made;
    juce::SharedResourcePointer<juce::dsp::ConvolutionMessageQueue> queue;      // has a thread, and one is enough for all cabinets

    juce::SpinLock handOver;                    // the audio thread only ever tries it
    std::unique_ptr<juce::dsp::Convolution> next, finished;
    std::atomic<bool> waiting { false };

    // The audio thread's own
    std::unique_ptr<juce::dsp::Convolution> convolution, before;        // before: fades out
    juce::SmoothedValue<float> fade;
    juce::AudioBuffer<float> old;

    juce::dsp::StateVariableTPTFilter<float> low, high;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Multiplicative> lowHertz, highHertz;

public:
    static constexpr float lowestCut = 20.0f, highestCut = 20000.0f;    // here the filters are off
};
}
