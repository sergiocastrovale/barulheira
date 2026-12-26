#include "Sosia.h"
#include "SosiaAssets.h"
#include "SosiaLayout.h"

namespace barulheira
{
namespace
{
constexpr std::array<const char*, 6> steps { "6", "12", "25", "50", "100", "200" };
}

Sosia::Sosia (ParameterState& state) : Pedal (state, "sosia")
{
    for (size_t i = 0; i < steps.size(); ++i)
    {
        mainSteps[i] = &raw ((juce::String ("main_") + steps[i]).toRawUTF8());
        delaySteps[i] = &raw ((juce::String ("only_") + steps[i]).toRawUTF8());
    }
}

PedalType Sosia::type()
{
    return { "sosia", juce::String::fromUTF8 ("Sósia"), juce::Colour (0xffa8322a), false,
             [] (ParameterList& p)
             {
                 p.onOff   ("on",             "On",                  false);
                 p.percent ("input",          "Input Level",         50.0f);
                 p.percent ("main_feedback",  "Main Feedback",       0.0f);
                 p.percent ("delay_feedback", "Delay Only Feedback", 0.0f);
                 p.percent ("low",            "Feedback Low",        50.0f);
                 p.percent ("high",           "Feedback High",       50.0f);
                 p.percent ("manual",         "Manual",              40.0f);
                 p.percent ("mix",            "Mix",                 50.0f);
                 p.onOff   ("stereo",         "Stereo",              false);
                 p.onOff   ("pitch",          "Pitch Functions",     true);
                 p.choice  ("function",       "Function",            { "Delay / Normal", "Random / Extend", "Flange / Sharp", "Reverse / Flat" }, 3);
                 p.onOff   ("soft",           "Algorithm 1",         false);
                 p.onOff   ("repeat",         "Repeat",              false);
                 p.choice  ("deglitch",       "De-Glitch Board",     { "Not fitted", "Fitted" }, 1);
                 for (const auto* step : steps)
                     p.onOff (juce::String ("main_") + step, juce::String ("Main Delay ") + step + " ms", false);
                 for (const auto* step : steps)
                     p.onOff (juce::String ("only_") + step, juce::String ("Delay Only ") + step + " ms", false);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Sosia> (state); },
             "PITCH + DELAY + REVERSE" };
}

PitchChanger::Settings Sosia::settings() const
{
    const auto sum = [] (const auto& buttons)
    {
        auto total = 0;
        for (size_t i = 0; i < buttons.size(); ++i)
            total += isOn (*buttons[i]) ? 1 << i : 0;
        return total;
    };
    return { .input = 0.01 * input, .mainFeedback = 0.01 * mainFeedback, .delayFeedback = 0.01 * delayFeedback, .low = 0.01 * low, .high = 0.01 * high, .manual = 0.01 * manual,
             .function = chosenFunction(), .mainSteps = sum (mainSteps), .delaySteps = sum (delaySteps), .soft = isOn (soft), .deglitch = isOn (deglitch), .repeat = isOn (repeat) };
}

/** Near full feedback the sound goes round for ever, and so does what the memory repeats. LOW and HIGH can add to it. */
double Sosia::secondsOfEchoes() const
{
    const auto up = [] (float knob) { return juce::jmax (0.0f, 0.02f * knob - 1.0f); };
    const auto round = 0.01f * (mainFeedback + delayFeedback) * juce::jmax (1.0f + 7.5f * up (low), 1.0f + 0.6f * up (high));
    return isOn (repeat) || round > 0.8f ? 0.0 : 15.0;
}

/** RANDOM and FLANGE go to and fro, which one can watch. */
int Sosia::shownRatio() const
{
    const auto chosen = chosenFunction();
    return chosen == PitchChanger::random || chosen == PitchChanger::flange ? swing.load() : juce::roundToInt (1000.0 * PitchChanger::ratioOf (chosen, 0.01 * manual));
}

void Sosia::setMix (bool atOnce)
{
    const auto turn = 0.01f * mix * juce::MathConstants<float>::halfPi;

    for (auto [value, wanted] : { std::pair (&dryGain, std::cos (turn)), std::pair (&wetGain, std::sin (turn)), std::pair (&apart, isOn (stereo) ? 1.0f : 0.0f) })
        if (atOnce)
            value->setCurrentAndTargetValue (wanted);
        else
            value->setTargetValue (wanted);
}

void Sosia::prepareEffect()
{
    changer.prepare (sampleRate);
    for (auto* buffer : { &in, &main, &delayed })
        buffer->setSize (2, maximumBlock);
    for (auto* value : { &dryGain, &wetGain, &apart })
        value->reset (sampleRate, 0.030);
}

void Sosia::resetEffect()
{
    changer.reset (settings());
    setMix (true);
}

void Sosia::processEffect (juce::AudioBuffer<float>& buffer)
{
    const auto used = buffer.getNumChannels(), samples = buffer.getNumSamples();
    setMix (false);

    for (int side = 0; side < 2; ++side)
        in.copyFrom (side, 0, buffer, juce::jmin (side, used - 1), 0, samples);

    changer.process (in.getArrayOfReadPointers(), main.getArrayOfWritePointers(), delayed.getArrayOfWritePointers(), samples, settings());

    for (int i = 0; i < samples; ++i)
    {
        const auto clean = dryGain.getNextValue(), wet = wetGain.getNextValue(), split = used > 1 ? apart.getNextValue() : 0.0f;
        std::array<float, 2> heard { main.getSample (0, i), main.getSample (1, i) };

        // The real one is mono. With both outputs in use, each of them has the sum of both sides.
        if (split > 0.0f)
        {
            heard[0] += split * 0.5f * (main.getSample (1, i) - main.getSample (0, i));
            heard[1] += split * (0.5f * (delayed.getSample (0, i) + delayed.getSample (1, i)) - heard[1]);
        }

        for (int ch = 0; ch < used; ++ch)
            buffer.setSample (ch, i, clean * buffer.getSample (ch, i) + wet * heard[(size_t) ch]);
    }

    peak = juce::jmax ((float) changer.takeLevel(), peak.load() * std::exp (-(float) samples / (0.12f * (float) sampleRate)));
    swing = juce::roundToInt (1000.0 * changer.getRatio());
}

PedalLayout Sosia::createLayout()
{
    namespace at = sosia_layout;
    using Kind = PedalLayout::Painted::Kind;

    PedalLayout layout { .enclosure = juce::ImageCache::getFromMemory (SosiaAssets::enclosure_png, SosiaAssets::enclosure_pngSize),
                         .knobs = { { .control = "input", .centre = at::input, .size = at::inputSize }, { .control = "main_feedback", .centre = at::main_feedback, .size = at::main_feedbackSize },
                                    { .control = "delay_feedback", .centre = at::delay_feedback, .size = at::delay_feedbackSize }, { .control = "low", .centre = at::low, .size = at::lowSize },
                                    { .control = "high", .centre = at::high, .size = at::highSize }, { .control = "manual", .centre = at::manual, .size = at::manualSize },
                                    { .control = "mix", .centre = at::mix, .size = at::mixSize } },
                         .knobStyle = PedalLayout::KnobStyle::onyx,
                         .pictures = juce::ImageCache::getFromMemory (SosiaAssets::switches_png, SosiaAssets::switches_pngSize),
                         .painted = { { "pitch",  at::bankArea,      at::bankPicture },
                                      { "soft",   at::algorithmArea, at::algorithmPicture },
                                      { "stereo", at::stereoArea,    at::stereoPicture },
                                      { "repeat", at::repeatArea,    at::repeatPicture, Kind::foot },
                                      { "on",     at::onArea,        at::onPicture,     Kind::foot },
                                      { "stereo", at::stereoLightArea, at::stereoLightPicture, Kind::light },
                                      { "repeat", at::repeatLightArea, at::repeatLightPicture, Kind::light },
                                      { "on",     at::lightArea,       at::lightPicture,       Kind::light } },
                         .choices = { { "deglitch", "De-glitch board" } },
                         .readouts = { { at::display, 4, juce::Colour (0xffff3a24), [this] { return shownRatio(); }, 3 } } };

    // Four buttons, of which one is in. Its lamp is red for the red names and green for the green ones.
    const std::array buttons { std::pair (at::function0Area, at::function0Picture), std::pair (at::function1Area, at::function1Picture), std::pair (at::function2Area, at::function2Picture), std::pair (at::function3Area, at::function3Picture) };
    const std::array greens { std::pair (at::green0Area, at::green0Picture), std::pair (at::green1Area, at::green1Picture), std::pair (at::green2Area, at::green2Picture), std::pair (at::green3Area, at::green3Picture) };
    const std::array reds { std::pair (at::red0Area, at::red0Picture), std::pair (at::red1Area, at::red1Picture), std::pair (at::red2Area, at::red2Picture), std::pair (at::red3Area, at::red3Picture) };

    for (int i = 0; i < 4; ++i)
    {
        const auto n = (size_t) i;
        layout.painted.push_back ({ .control = "function", .area = buttons[n].first, .picture = buttons[n].second, .values = { { "function", i } } });
        layout.painted.push_back ({ .control = "function", .area = greens[n].first, .picture = greens[n].second, .kind = Kind::light, .values = { { "function", i }, { "pitch", 0 } } });
        layout.painted.push_back ({ .control = "function", .area = reds[n].first, .picture = reds[n].second, .kind = Kind::light, .values = { { "function", i }, { "pitch", 1 } } });
    }

    const std::array mains { std::pair (at::main_6Area, at::main_6Picture), std::pair (at::main_12Area, at::main_12Picture), std::pair (at::main_25Area, at::main_25Picture),
                             std::pair (at::main_50Area, at::main_50Picture), std::pair (at::main_100Area, at::main_100Picture), std::pair (at::main_200Area, at::main_200Picture) };
    const std::array onlys { std::pair (at::only_6Area, at::only_6Picture), std::pair (at::only_12Area, at::only_12Picture), std::pair (at::only_25Area, at::only_25Picture),
                             std::pair (at::only_50Area, at::only_50Picture), std::pair (at::only_100Area, at::only_100Picture), std::pair (at::only_200Area, at::only_200Picture) };

    for (size_t i = 0; i < steps.size(); ++i)
    {
        layout.painted.push_back ({ juce::String ("main_") + steps[i], mains[i].first, mains[i].second });
        layout.painted.push_back ({ juce::String ("only_") + steps[i], onlys[i].first, onlys[i].second });
    }

    // While the memory repeats, nothing goes in, and the lamps are the other way round.
    const auto meter = [this, &layout] (float decibels, juce::Rectangle<float> area, int picture)
    {
        layout.painted.push_back ({ .control = "input", .area = area, .picture = picture, .kind = Kind::light,
                                    .brightness = [this, from = juce::Decibels::decibelsToGain (decibels)] { return (peak >= from) != isOn (repeat) ? 1.0f : 0.0f; } });
    };
    meter (-1.0f,  at::level0Area, at::level0Picture);
    meter (-8.0f,  at::level1Area, at::level1Picture);
    meter (-18.0f, at::level2Area, at::level2Picture);
    meter (-28.0f, at::level3Area, at::level3Picture);
    meter (-40.0f, at::level4Area, at::level4Picture);
    return layout;
}
}
