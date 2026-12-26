// Random hands on the controls of every pedal and amp while it plays.
#include "Testing.h"

namespace
{
/** Turns something every 20 ms on average, often to one of its ends. No circuit may lose its way. */
void randomHands (const juce::String& id, double rate, int block, double seconds, int seed)
{
    Rig rig (id, rate, 2, block, {});
    juce::Random random (seed);
    std::vector<juce::RangedAudioParameter*> controls;

    for (auto* p : rig.plugin.getParameters())
        if (auto* control = dynamic_cast<juce::RangedAudioParameter*> (p); control->getParameterID().startsWith (id + "_") && ! control->getParameterID().endsWith ("_on"))
            controls.push_back (control);

    auto audio = chords();
    auto loudest = 0.0f;
    juce::String last, culprit;

    for (int i = 0; i * block < seconds * rate; ++i)
    {
        if (random.nextFloat() < block / (0.02 * rate))
        {
            auto& control = *controls[(size_t) random.nextInt ((int) controls.size())];
            const auto places = control.getNumSteps() < 20 ? control.getNumSteps() : 2;
            control.setValueNotifyingHost (places > 2 || control.isDiscrete() || random.nextInt (3) > 0 ? (float) random.nextInt (places) / (float) juce::jmax (1, places - 1) : random.nextFloat());
            last = control.getParameterID() + " at " + control.getCurrentValueAsText();
        }

        const auto from = (i * block) % (audio.getNumSamples() - block);
        Buffer part;
        part.setSize (2, block);
        for (int ch = 0; ch < 2; ++ch)
            part.copyFrom (ch, 0, audio, ch, from, block);

        rig.run (part);
        if (const auto level = part.getMagnitude (0, block); ! (level <= loudest))
        {
            loudest = level;
            culprit = last;
        }
    }

    check (loudest < 100.0f, id + " stays sane in random hands: " + juce::String (toDb (loudest), 1) + " dB after " + culprit + ", " + juce::String (rate) + " Hz, blocks of " + juce::String (block));
}

template <typename Types>
void handsOnAll (const Types& types, const juce::String& prefix, double rate)
{
    for (const auto& type : types)
        for (const auto& [block, seed] : { std::pair (64, 11), { 128, 10 }, { 64, 21 } })
            randomHands (prefix + type.id, rate, block, 6.0, seed);
}
}

std::vector<TestGroup> handsTests()
{
    const std::vector<double> rates { 44100.0, 48000.0, 96000.0 };
    return { { "Hands on pedals", rates, [] (double rate) { handsOnAll (barulheira::pedalTypes(), {}, rate); } },
             { "Hands on amps", rates, [] (double rate) { handsOnAll (barulheira::ampTypes(), "amp1_", rate); } } };
}
