#pragma once

#include "Netlist.h"

namespace barulheira::dsp::circuit
{
/** What is plugged into a pedal that loads the guitar.

    A recorded guitar already sounds like its pickup with cable and pots, but without load. So the recording is taken as the
    voltage of the guitar, and what it goes through here is the impedance of the guitar: that is exact, not a guess.
    Pickup: Fender's data for the Stratocaster of 1969. Cable: 3 m.
*/
class GuitarSource
{
public:
    enum Kind { guitar, volume8, volume6, pedal };
    static juce::StringArray getNames()                 { return { "Guitar", "Guitar, volume at 8", "Guitar, volume at 6", "Another pedal" }; }

    /** Returns the node that the pedal is plugged into. */
    int add (Netlist& n, int in)
    {
        const auto inside = n.node(), hot = n.node(), plug = n.node();
        ohms = n.resistor (in, inside, pickupOhms);
        coil = n.inductor (inside, hot, pickupHenries);
        n.capacitor (in, hot, 470.0e-12);
        n.resistor (in, hot, 0.5 * potOhms);            // volume and tone pot
        top = n.resistor (hot, plug, 1.0);
        bottom = n.resistor (plug, Netlist::ground, 1.0e7);
        return plug;
    }

    template <typename Section>
    void set (Section& section, Kind kind) const
    {
        const auto share = kind == volume8 ? audioTaper (0.8) : kind == volume6 ? audioTaper (0.6) : 1.0;
        section.setOhms (ohms, kind == pedal ? 1.0e3 : pickupOhms);
        section.setHenries (coil, kind == pedal ? 1.0e-6 : pickupHenries);
        section.setOhms (top, potOhms * (1.0 - share));
        section.setOhms (bottom, share < 1.0 ? potOhms * share : 1.0e7);
    }

private:
    static constexpr double pickupOhms = 5.8e3, pickupHenries = 2.2, potOhms = 250.0e3;

    int ohms = 0, coil = 0, top = 0, bottom = 0;
};
}
