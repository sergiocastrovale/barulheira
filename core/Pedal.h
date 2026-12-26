#pragma once

#include "Speed.h"
#include "Stage.h"

namespace barulheira
{
/** One effect on the board: its sound and its panel. While switched off it lets the signal through. */
class Pedal : public Stage
{
public:
    Pedal (ParameterState& state, const juce::String& pedalID) : Stage (state, pedalID, pedalID + "_on", WhenOff::pass), id (pedalID) {}

    virtual PedalLayout createLayout() = 0;

    const juce::String& getID() const                           { return id; }

private:
    const juce::String id;
};

/** What the board needs to know about a kind of pedal before one exists. */
struct PedalType
{
    juce::String id, name;                  // the id is part of every saved project
    juce::Colour colour;                    // of its icon
    bool on;                                // in a new project
    void (*addParameters) (ParameterList&);
    Maker<std::unique_ptr<Pedal> (*) (ParameterState&)> create;
    juce::String description {};            // a few words in capitals, those below the name on the pedal if it has any
};

/** Every kind of pedal there is, in the order of a new project. See PedalRegistry.cpp. */
const std::vector<PedalType>& pedalTypes();
}
