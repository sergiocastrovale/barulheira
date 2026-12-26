#pragma once

#include "Speed.h"
#include "Stage.h"
#include "dsp/SpeakerLoad.h"

namespace barulheira
{
/** One amplifier in one of the two slots. While switched off it is silent.

    Every slot has its own knobs for every kind of amp, so a prefix like "amp1_marechal_800_2203" names both.
*/
class Amp : public Stage
{
public:
    Amp (ParameterState& state, const juce::String& slotAndID)
        : Stage (state, slotAndID, slotAndID.upToFirstOccurrenceOf ("_", false, false) + "_on", WhenOff::mute) {}

    /** Connects another cabinet. Safe while audio is running. */
    void setSpeaker (const dsp::circuit::SpeakerLoad& s)
    {
        speaker = &s;
        ++speakerChanges;
    }

    /** False while two amps share the two sides, or one drives the other. Then an amp with two speakers mixes them.
        For the audio thread, before reset(). */
    void setBothSides (bool both)                               { bothSides = both; }

protected:
    bool playsBothSides() const                                 { return bothSides; }

    /** Null until the first call of setSpeaker(). */
    const dsp::circuit::SpeakerLoad* getSpeaker() const         { return speaker; }

    /** Goes up when another cabinet is connected. */
    int getSpeakerChanges() const                               { return speakerChanges; }

private:
    std::atomic<const dsp::circuit::SpeakerLoad*> speaker { nullptr };
    std::atomic<int> speakerChanges { 0 };
    bool bothSides = true;
};

/** What the rig and the user interface need to know about a kind of amp before one exists. */
struct AmpType
{
    juce::String id, name;                  // the id is part of every saved project
    juce::Colour colour;                    // of its icon
    juce::String cab;                       // the cabinet that goes with it
    void (*addParameters) (ParameterList&);
    PedalLayout (*createLayout)();
    Maker<std::unique_ptr<Amp> (*) (ParameterState&, const juce::String& slotAndID)> create;
    juce::String description {};            // a few words in capitals
};

/** Every kind of amp there is. See AmpRegistry.cpp. */
const std::vector<AmpType>& ampTypes();
const AmpType* findAmpType (const juce::String& id);
}
