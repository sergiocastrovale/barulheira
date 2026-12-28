// Two instances play on audio threads of their own, while the message thread does everything that a user can. That finds
// crashes, and with the thread sanitizer also what almost never goes wrong. See .github/workflows/sanitizers.yml.

#include "AppTesting.h"

#include <thread>

namespace
{
using barulheira::AmpRig;
using barulheira::Plugin;

/** Plays without a pause, until it is told to stop. */
struct Player
{
    explicit Player (Plugin& p) : plugin (p), thread ([this] { run(); }) {}
    ~Player()                   { stop(); }

    void stop()
    {
        wantsStop = true;
        if (thread.joinable())
            thread.join();
    }

    void run()
    {
        Buffer block (2, 128);
        juce::MidiBuffer midi;
        juce::Random random (1);

        while (! wantsStop)
        {
            for (int ch = 0; ch < 2; ++ch)
                for (int i = 0; i < block.getNumSamples(); ++i)
                    block.setSample (ch, i, 0.2f * random.nextFloat() - 0.1f);

            plugin.processBlock (block, midi);
            ++blocks;

            for (int ch = 0; ch < 2; ++ch)
                for (int i = 0; i < block.getNumSamples(); ++i)
                    isFinite = isFinite && std::isfinite (block.getSample (ch, i));

            std::this_thread::sleep_for (std::chrono::microseconds (300));
        }
    }

    Plugin& plugin;
    std::atomic<bool> wantsStop { false };
    int blocks = 0;
    bool isFinite = true;
    std::thread thread;         // the last one, because it uses the others
};

void changeSomething (Plugin& plugin, juce::Random& dice)
{
    const auto& presets = plugin.presets.getEntries();
    const auto& pedals = barulheira::pedalTypes();
    const auto& amps = barulheira::ampTypes();
    const auto& cabs = barulheira::cabTypes();
    const auto any = [&dice] (const auto& list) -> const auto& { return list[(size_t) dice.nextInt ((int) list.size())]; };

    switch (dice.nextInt (11))
    {
        case 0:     plugin.presets.load (any (presets)); break;
        case 1:     plugin.history.undo(); break;
        case 2:     plugin.history.redo(); break;
        case 3:     plugin.history.switchSide(); break;
        case 4:     plugin.scenes.go (dice.nextInt (4)); break;
        case 5:     plugin.scenes.copy (dice.nextInt (4), dice.nextInt (4)); break;
        case 6:     plugin.setAmp (dice.nextInt (2), any (amps).id); break;
        case 7:     plugin.setAmp (1, {}); break;
        case 8:     plugin.setCab (0, any (cabs).id); break;

        case 9:
        {
            juce::StringArray board { AmpRig::id };
            for (int i = dice.nextInt (6); --i >= 0;)
                board.addIfNotAlreadyThere (any (pedals).id);
            plugin.setBoard (board);
            break;
        }

        case 10:
            for (int i = 0; i < 20; ++i)
                plugin.getParameters()[dice.nextInt (plugin.getParameters().size())]->setValueNotifyingHost (dice.nextFloat());
            break;
    }
}

/** Quick things, so they come often: a new impulse response, and starting over. */
void turnSomething (Plugin& plugin, juce::Random& dice)
{
    const auto set = [&plugin] (const juce::String& id, float value) { plugin.params.getParameter (id)->setValueNotifyingHost (value); };
    set (barulheira::AmpRig::slotID (dice.nextInt (barulheira::AmpRig::slots)) + "_position", dice.nextFloat());
    set ("bypass", dice.nextBool() ? 1.0f : 0.0f);
    plugin.tuner.open = dice.nextInt (4) == 0;
}

void useStudio (barulheira::Studio& studio, juce::Random& dice)
{
    switch (dice.nextInt (6))
    {
        case 0:     studio.play (dice.nextBool()); break;
        case 1:     studio.stop(); break;
        case 2:     studio.seek (dice.nextDouble() * 2.0); break;
        case 3:     studio.setSpeed (0.5 + 0.1 * dice.nextInt (6)); break;
        case 4:     studio.setLoop (dice.nextBool() ? juce::Range<double>() : juce::Range<double> (0.5, 1.5)); break;
        case 5:     studio.record ("x", 0); break;
    }
}

/** One cabinet starts over all the time, while its microphone moves. */
void cabinet()
{
    Rig rig ({}, 48000.0, 2, 128, {});
    barulheira::Cabinet cabinet (rig.plugin.params, "amp1");
    cabinet.set (barulheira::cabTypes().back().id, nullptr);
    cabinet.prepare (48000.0, 32, 2);
    std::atomic<bool> wantsStop { false };
    auto isFinite = true;

    std::thread audio ([&]
    {
        while (! wantsStop)
        {
            auto block = noise (2, 32, 0.1f);
            cabinet.process (block);
            cabinet.reset();
            isFinite = isFinite && std::isfinite (block.getMagnitude (0, 32));
        }
    });

    for (int i = 0; i < 1000; ++i)
    {
        rig.apply ({ { "amp1_position", (float) (i % 100) } });
        cabinet.refresh();
    }

    wantsStop = true;
    audio.join();
    check (isFinite, "a cabinet starts over while its microphone moves");
}

void threads (double)
{
    cabinet();

    AppRig app ({}, 48000.0, 128, {});
    Rig other ({}, 48000.0, 2, 128, {});
    app.loadTrack (noise (2, 96000, 0.1f), 48000.0);
    Player first (app.plugin), second (other.plugin);
    juce::Random dice (7);

    for (const auto start = juce::Time::getMillisecondCounter(); juce::Time::getMillisecondCounter() - start < 10000;)
    {
        if (dice.nextInt (20) == 0)
        {
            changeSomething (app.plugin, dice);
            changeSomething (other.plugin, dice);
            useStudio (app.studio(), dice);
        }

        turnSomething (app.plugin, dice);
        turnSomething (other.plugin, dice);
        juce::Timer::callPendingTimersSynchronously();
        juce::Thread::sleep (dice.nextInt (3));
    }

    first.stop();
    second.stop();
    app.studio().stop();
    app.studio().wait();
    check (first.blocks > 100 && second.blocks > 100, "two instances play while everything changes");
    check (first.isFinite && second.isFinite, "and never give a number that is none");
}
}

std::vector<TestGroup> threadTests()
{
    return { { "Threads", {}, threads } };
}
