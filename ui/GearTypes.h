#pragma once

#include <juce_core/juce_core.h>

namespace barulheira
{
/** What the list of gear can be filtered and sorted by. */
struct GearType
{
    juce::StringArray types;    // the first one is where it is sorted
    float load;                 // percent of a processor core, stereo at 48 kHz
};

/** Every type in the order of the menu: that of the signal for pedals, from clean to loud for amps. */
const juce::StringArray& pedalTypeNames();
const juce::StringArray& ampTypeNames();

/** Of a pedal or an amp. Null for one that is not in the table, which the tests do not allow. */
const GearType* findGearType (const juce::String& id);
}
