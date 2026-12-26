// What makes the circuits fast must not change their sound: the zeros that are left out, and the second version for newer processors.

#include "Testing.h"
#include "core/dsp/Pattern.h"

#include <map>

namespace
{
using namespace barulheira::dsp::circuit;

struct Order
{
    static auto numbers (Shape s)                               { return std::tuple (s.states, s.inputs, s.outputs, s.devices); }
    bool operator() (Shape a, Shape b) const                    { return numbers (a) < numbers (b); }
};

std::map<Shape, Pattern::Rows, Order> found;
std::vector<Shape> beyond;                                      // sections with something where the list says zero
juce::Random dice { 1 };

size_t rowsOf (const Netlist& n)                                { return n.numStates() + n.numPorts() + n.numOutputs(); }
size_t columnsOf (const Netlist& n)                             { return n.numStates() + n.numPorts() + n.numInputs() + 1; }

/** Whatever can be other than zero for some values of the parts, is so for random ones. */
void findPatternOf (Shape shape, const Netlist& original)
{
    auto net = original;
    auto& rows = found[shape];

    for (int round = 0; round < 3; ++round)
    {
        const auto random = [] (double low) { return low * std::pow (100.0, dice.nextDouble()); };

        for (size_t i = 0; i < net.numResistors(); ++i)     net.setOhms ((int) i, random (3.0e3));
        for (size_t i = 0; i < net.numCapacitors(); ++i)    net.farads ((int) i) = random (1.0e-10);
        for (size_t i = 0; i < net.numInductors(); ++i)     net.henries ((int) i) = random (0.01);

        Netlist::Table table;
        net.calculate (192000.0, Netlist::trapezoidal, table);

        for (size_t r = 0; r < rowsOf (net); ++r)
            for (size_t c = 0; c < columnsOf (net); ++c)
                if (! juce::exactlyEqual (table[r][c], 0.0))
                    rows[r] |= std::uint32_t (1) << c;
    }
}

/** The same with the real values: nothing may be left out that counts. */
void compareWithList (Shape shape, const Netlist& net)
{
    Netlist::Table table;
    net.calculate (192000.0, Netlist::trapezoidal, table);
    const auto rows = findPattern (shape);
    ++checks;

    for (size_t r = 0; r < rowsOf (net); ++r)
    {
        auto largest = 0.0;
        for (const auto entry : table[r])
            largest = juce::jmax (largest, std::abs (entry));

        // Some zeros are the difference of two equal numbers, which leaves rounding errors.
        for (size_t c = 0; c < columnsOf (net); ++c)
            if (((rows[r] >> c) & 1) == 0 && std::abs (table[r][c]) > 1.0e-14 * largest)
            {
                std::cout << "row " << r << " column " << c << ": " << table[r][c] / largest << " of the largest" << std::endl;
                return beyond.push_back (shape);
            }
    }
}

/** Plays a little on everything there is, with many settings. */
void turnEveryKnob (int rounds)
{
    juce::Random random { 2 };

    for (int round = 0; round < rounds; ++round)
    {
        const auto shake = [&] (Rig& rig)
        {
            for (auto* p : rig.plugin.getParameters())
                if (! dynamic_cast<const juce::AudioProcessorParameterWithID&> (*p).paramID.endsWith ("_on"))
                    p->setValueNotifyingHost (round == 0 ? p->getDefaultValue() : random.nextFloat());
        };

        for (size_t i = 0; i < barulheira::ampTypes().size(); i += 2)
        {
            Rig rig ({}, 48000.0, 2, 128, {});
            shake (rig);
            for (size_t slot = 0; slot < 2; ++slot)
                rig.plugin.setAmp ((int) slot, barulheira::ampTypes()[(i + slot) % barulheira::ampTypes().size()].id);
            rig.plugin.prepareToPlay (48000.0, 128);
            auto audio = noise (2, 2048, 0.1f);
            rig.run (audio);
        }

        Rig pedals ({}, 48000.0, 2, 128, {});
        shake (pedals);
        pedals.plugin.setBoard (barulheira::Board::everyPedal());
        pedals.plugin.prepareToPlay (48000.0, 128);
        auto audio = noise (2, 2048, 0.1f);
        pedals.run (audio);
    }
}

/** The list describes the circuits as they are. */
void patternChecks (double)
{
    const auto before = std::exchange (barulheira::useFastCircuits(), false);
    beyond.clear();
    watchNetlists = compareWithList;
    turnEveryKnob (3);
    found.clear();
    watchNetlists = findPatternOf;
    turnEveryKnob (1);
    watchNetlists = nullptr;
    barulheira::useFastCircuits() = before;

    for (const auto& s : beyond)
        std::cout << "beyond its pattern: " << s.states << " " << s.inputs << " " << s.outputs << " " << s.devices << std::endl;

    check (beyond.empty(), "every zero that is left out is one");
    check (found.size() > 50, "found the sections, " + juce::String (found.size()));

    auto same = found.size() == patterns.size();
    for (const auto& p : patterns)
        if (const auto it = found.find (p.shape); it == found.end() || it->second != p.rows)
            same = false;

    check (same, "core/dsp/Patterns.h is up to date. If not: BarulheiraTests --patterns > core/dsp/Patterns.h");
}

/** Both versions sound the same. */
void versionChecks (double)
{
    const auto before = barulheira::useFastCircuits();

    if (! before)
    {
        check (true, "this processor only has one version");
        return;
    }

    const auto compare = [] (const juce::String& name, auto&& makeRig)
    {
        std::array<Buffer, 2> audio { chords(), chords() };

        for (const auto fast : { false, true })
        {
            barulheira::useFastCircuits() = fast;
            const auto rig = makeRig();
            rig->run (audio[fast ? 1 : 0], 0, 2 * 48000);
        }

        const auto db = juce::Decibels::gainToDecibels (maxDifference (audio[0], audio[1]), -200.0);
        std::cout << "versions differ by " << juce::String (db, 1) << " dB: " << name << std::endl;
        check (db < -90.0, name + " sounds the same in both versions");
    };

    for (const auto& type : barulheira::ampTypes())
        compare (type.id, [&]
        {
            auto rig = std::make_unique<Rig> (juce::String(), 48000.0, 2, 512, Settings {});
            rig->plugin.setAmp (0, type.id);
            rig->plugin.prepareToPlay (48000.0, 512);
            return rig;
        });

    for (const auto& type : barulheira::pedalTypes())
        compare (type.id, [&] { return std::make_unique<Rig> (type.id, 48000.0, 2, 512, Settings {}); });

    barulheira::useFastCircuits() = before;
}
}

int printPatterns()
{
    barulheira::useFastCircuits() = false;
    watchNetlists = findPatternOf;
    turnEveryKnob (1);

    std::cout << "#pragma once\n\n// Written by \"BarulheiraTests --patterns\". Run it again after changing a circuit.\n"
                 "namespace barulheira::dsp::circuit\n{\ninline constexpr std::array<Pattern, " << found.size() << "> patterns\n{{\n";

    for (const auto& [shape, rows] : found)
    {
        std::cout << "    { { " << shape.states << ", " << shape.inputs << ", " << shape.outputs << ", " << shape.devices << " }, { ";
        const auto last = (size_t) std::distance (rows.begin(), std::find_if (rows.rbegin(), rows.rend(), [] (auto row) { return row != 0; }).base());
        for (size_t r = 0; r < last; ++r)
            std::cout << "0x" << juce::String::toHexString ((int) rows[r]) << (r + 1 < last ? ", " : " } },\n");
    }

    std::cout << "}};\n}" << std::endl;
    return found.empty() ? 1 : 0;
}

std::vector<TestGroup> patternTests()
{
    return { { "Patterns", {}, patternChecks }, { "Fast circuits", {}, versionChecks } };
}
