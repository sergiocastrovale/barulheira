#pragma once

#include "core/dsp/Glides.h"
#include "core/dsp/Section.h"

namespace barulheira::dsp
{
/** The inputs of an amp with two channels and two jacks for each, as Fender drew them and Marshall copied them.

    Every jack leads to the grid of its channel through a resistor. The first jack of a channel reaches it through both of
    them, side by side. The second one goes through its own, and the other then leads to ground, so it takes half. An empty
    channel is grounded by its jacks. A short cable from the second jack of channel 1 to the first of channel 2 plays both.

    Laney wired them in another way: both jacks are loud, and nothing but 1 MOhm holds an empty channel.
*/
class FourJacks
{
public:
    /** Where the guitar is. The last one also has that cable. */
    enum Input { high1, low1, high2, low2, both };

    /** Call while drawing the first section. resistor: one of the four. Hiwatt's jacks short the one that is not in use, so
        their first jack has a single resistor as well: loud. */
    void draw (circuit::Netlist& n, int in, int grid1, int grid2, double resistor)      { draw (n, in, grid1, grid2, resistor, 0.5 * resistor); }

    void draw (circuit::Netlist& n, int in, int grid1, int grid2, double resistor, double loud)
    {
        constexpr double open = 1.0e9, jackToGround = 1.0e6;
        const auto jack = n.node();
        contact = { n.resistor (in, grid1, loud),           n.resistor (grid1, n.ground, open),
                    n.resistor (in, grid2, open),           n.resistor (grid2, n.ground, loud),
                    n.resistor (grid1, jack, open),         n.resistor (jack, grid2, open) };
        n.resistor (jack, n.ground, jackToGround);

        const auto pair = loud, single = resistor;
        ohms = { { { pair, open, open, pair, open, open },
                   { single, single, open, pair, open, open },
                   { open, pair, pair, open, open, open },
                   { open, pair, single, single, open, open },
                   { single, open, open, open, single, pair } } };
    }

    /** As Laney did it. */
    void drawBothLoud (circuit::Netlist& n, int in, int grid1, int grid2, double resistor)
    {
        draw (n, in, grid1, grid2, resistor);
        constexpr double open = 1.0e9;
        const auto single = resistor, pair = 0.5 * resistor, held = resistor + 1.0e6, empty = pair + 1.0e6;
        ohms = { { { single, held, open, empty, open, open },
                   { pair, open, open, empty, open, open },
                   { open, empty, single, held, open, open },
                   { open, empty, pair, open, open, open },
                   { single, open, open, held, single, single } } };
    }

    void prepare (double rate)              { glides.prepare (rate); }

    void turn (int input)
    {
        std::array<double, contacts> conductances;
        for (size_t i = 0; i < contacts; ++i)
            conductances[i] = 1.0 / ohms[(size_t) input][i];
        glides.aim (conductances);
    }

    template <typename Section>
    void jump (Section& section)
    {
        glides.jump();
        set (section);
    }

    /** Call once per step. True when the section needs a refresh(). */
    template <typename Section>
    bool process (Section& section)
    {
        if (! glides.process())
            return false;

        set (section);
        return true;
    }

private:
    static constexpr size_t contacts = 6;           // from the guitar to grid 1, from there to ground, both again for grid 2, and both ends of the cable

    template <typename Section>
    void set (Section& section)
    {
        for (size_t i = 0; i < contacts; ++i)
            section.setOhms (contact[i], 1.0 / glides[i]);
    }

    std::array<int, contacts> contact {};
    std::array<std::array<double, contacts>, 5> ohms {};
    circuit::Glides<contacts, true> glides;         // conductances
};
}
