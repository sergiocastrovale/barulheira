#include "Drums.h"

namespace barulheira
{
namespace
{
constexpr double tiny = 1.0e-9;                 // beats
constexpr float hatClosesMs = 30.0f;

std::optional<Drum> drumOf (const juce::String& row)
{
    const auto name = row == "crash" ? juce::String ("crash1") : row;
    for (int d = 0; d < drumCount; ++d)
        if (Kit::nameOf ((Drum) d) == name)
            return (Drum) d;

    return {};
}

float strengthOf (juce::juce_wchar step)
{
    return step == 'X' ? 1.0f : step == 'x' ? 0.78f : step == 'o' ? 0.5f : 0.22f;
}

/** A number that looks like chance, but is always the same for the same place in a song. */
juce::uint32 mixed (juce::uint32 a, juce::uint32 b)
{
    auto x = a * 0x9e3779b9u ^ (b + 0x7f4a7c15u) * 0x85ebca6bu;
    x = (x ^ (x >> 15)) * 0xd168aaadu;
    x = (x ^ (x >> 15)) * 0xaf723597u;
    return x ^ (x >> 15);
}

bool isCymbal (Drum drum)                       { return drum == Drum::hat || drum >= Drum::crash1 || drum == Drum::open; }
double fraction (juce::uint32 number)           { return (number & 0xffff) / 65535.0; }
}

//==============================================================================
std::vector<Groove> Groove::parse (const juce::String& text, juce::String& problem)
{
    struct Fills { juce::String style; int beats; std::vector<Bar> bars; };
    std::vector<Groove> grooves;
    std::vector<Fills> fills;
    auto steps = 0, beats = 0, number = 0;
    std::vector<Bar>* bars = nullptr;
    problem.clear();

    for (const auto& raw : juce::StringArray::fromLines (text))
    {
        ++number;
        const auto line = raw.upToFirstOccurrenceOf ("#", false, false).trim();
        const auto wrong = [&] (const juce::String& why) { if (problem.isEmpty()) problem = "line " + juce::String (number) + ": " + why; };

        if (line.isEmpty())
            continue;

        if (line.startsWith ("=="))
        {
            auto words = juce::StringArray::fromTokens (line.substring (2), "|", {});
            words.trim();
            beats = words[2].getIntValue();
            steps = words[3].getIntValue();
            bars = nullptr;

            if (words.size() != 5 || beats < 1 || beats > 12 || steps < 1 || steps > 12)
            {
                wrong ("style | name | beats | steps | tempo");
                beats = 0;
                continue;
            }

            if (words[1] == "Fills")
            {
                fills.push_back ({ words[0], beats, {} });
            }
            else
            {
                Groove groove;
                groove.style = words[0];
                groove.name = words[1];
                groove.beats = beats;
                groove.slowest = words[4].upToFirstOccurrenceOf ("-", false, false).getIntValue();
                groove.fastest = words[4].fromFirstOccurrenceOf ("-", false, false).getIntValue();
                grooves.push_back (std::move (groove));
            }

            steps = beats > 0 ? steps : 0;
            continue;
        }

        const auto isFills = ! fills.empty() && (grooves.empty() || raw.startsWithChar ('1') || raw.startsWithChar ('2'));

        if (line.length() == 1 && beats > 0)
        {
            if (isFills)
            {
                fills.back().bars.emplace_back();
                bars = &fills.back().bars;
            }
            else if (! grooves.empty() && (line == "A" || line == "B"))
            {
                bars = &grooves.back().ways[line == "A" ? 0 : 1];
                bars->clear();
            }
            else
            {
                wrong ("A, B, 1 or 2");
            }
            continue;
        }

        const auto name = line.upToFirstOccurrenceOf (" ", false, false);
        const auto drum = drumOf (name);

        if (! drum.has_value() || bars == nullptr)
        {
            wrong ("there is no drum \"" + name + "\"");
            continue;
        }

        // In a groove every part between two bars is one more bar. A fill has only one, and its list goes on with the next fill.
        const auto isFill = ! fills.empty() && bars == &fills.back().bars;
        const auto parts = juce::StringArray::fromTokens (line.substring (name.length()).removeCharacters (" "), "|", {});

        for (int b = 0; b < parts.size(); ++b)
        {
            if (parts[b].length() != beats * steps || ! parts[b].containsOnly ("Xxo-.") || (isFill && b > 0))
            {
                wrong (juce::String (beats * steps) + " steps of X x o - . are needed");
                break;
            }

            if (! isFill && (int) bars->size() <= b)
                bars->resize ((size_t) b + 1);

            auto& bar = isFill ? bars->back() : (*bars)[(size_t) b];
            for (int i = 0; i < parts[b].length(); ++i)
                if (parts[b][i] != '.')
                    bar.push_back ({ (double) i / steps, *drum, strengthOf (parts[b][i]) });
        }
    }

    const auto sort = [] (std::vector<Bar>& all)
    {
        for (auto& bar : all)
            std::stable_sort (bar.begin(), bar.end(), [] (const Hit& a, const Hit& b) { return a.beat < b.beat; });
    };

    for (auto& groove : grooves)
    {
        for (const auto& of : fills)
            if (of.style == groove.style && of.beats == groove.beats)
                groove.fills = of.bars;

        for (auto& way : groove.ways)
            sort (way);
        sort (groove.fills);

        if ((groove.ways[0].empty() || groove.ways[1].empty() || groove.fills.size() != 2) && problem.isEmpty())
            problem = groove.path() + " needs A, B and two fills";
    }

    return grooves;
}

const std::vector<Groove>& Groove::all()
{
    static const auto grooves = []
    {
        juce::String problem;
        auto result = parse (Kit::readText ("grooves_txt"), problem);
        jassert (problem.isEmpty());
        return result;
    }();

    return grooves;
}

const Groove& Groove::find (const juce::String& path)
{
    static const Groove none;
    const auto found = std::find_if (all().begin(), all().end(), [&path] (const Groove& g) { return g.path() == path; });
    return found != all().end() ? *found : all().empty() ? none : all().front();
}

//==============================================================================
int DrumSong::getBars() const
{
    auto sum = 0;
    for (const auto& part : parts)
        sum += part.bars;
    return sum;
}

juce::var DrumSong::toVar() const
{
    auto* object = new juce::DynamicObject();
    const juce::var all (object);
    object->setProperty ("groove", groove);
    object->setProperty ("way", way);
    object->setProperty ("fillEvery", fillEvery);
    object->setProperty ("usesParts", usesParts);
    juce::Array<juce::var> list;

    for (const auto& part : parts)
    {
        auto* p = new juce::DynamicObject();
        list.add (juce::var (p));
        p->setProperty ("name", part.name);
        p->setProperty ("groove", part.groove);
        p->setProperty ("way", part.way);
        p->setProperty ("bars", part.bars);
        p->setProperty ("fill", part.fill);
    }

    object->setProperty ("parts", list);
    return all;
}

DrumSong DrumSong::fromVar (const juce::var& all)
{
    DrumSong s;

    if (! all.isObject())
        return s;

    s.groove = all.getProperty ("groove", s.groove).toString();
    s.way = juce::jlimit (0, 1, (int) all.getProperty ("way", s.way));
    s.fillEvery = juce::jlimit (0, mostBars, (int) all.getProperty ("fillEvery", s.fillEvery));
    s.usesParts = all.getProperty ("usesParts", s.usesParts);

    if (const auto* list = all.getProperty ("parts", {}).getArray())
    {
        for (const auto& p : *list)
        {
            if (! p.isObject() || (int) s.parts.size() == mostParts)
                continue;

            Part part;
            part.name = p.getProperty ("name", {}).toString().substring (0, 40);
            part.groove = p.getProperty ("groove", s.groove).toString();
            part.way = juce::jlimit (0, 1, (int) p.getProperty ("way", 0));
            part.bars = juce::jlimit (1, mostBars, (int) p.getProperty ("bars", part.bars));
            part.fill = p.getProperty ("fill", part.fill);
            s.parts.push_back (std::move (part));
        }
    }

    return s;
}

//==============================================================================
Drums::Drums()
{
    set ({});
}

std::shared_ptr<const Drums::Score> Drums::makeScore (const DrumSong& song)
{
    auto score = std::make_shared<Score>();
    score->way = song.way;
    score->fillEvery = song.fillEvery;

    if (! song.usesParts || song.parts.empty())
    {
        score->grooves.push_back (&Groove::find (song.groove));
        return score;
    }

    for (int p = 0; p < (int) song.parts.size(); ++p)
    {
        const auto& part = song.parts[(size_t) p];
        score->grooves.push_back (&Groove::find (part.groove));
        const auto bars = juce::jmax (1, (int) score->grooves.back()->ways[(size_t) part.way].size());

        for (int b = 0; b < part.bars; ++b)
            if (! score->grooves.back()->ways[(size_t) part.way].empty())
                score->places.push_back ({ p, part.way, b % bars, p, b, part.fill && b == part.bars - 1 });
    }

    return score;
}

void Drums::set (const DrumSong& wanted)
{
    song = wanted;

    if (repeated >= (int) song.parts.size())
        repeated = -1;

    auto next = makeScore (song);
    const juce::SpinLock::ScopedLockType scope (lock);
    nextScore.swap (next);
    scoreWaits = true;
}

void Drums::setKit (std::shared_ptr<const Kit> next)
{
    const auto itsRate = next != nullptr ? next->getSampleRate() : 0.0;
    const juce::SpinLock::ScopedLockType scope (lock);
    nextKit.swap (next);
    kitWaits = true;
    kitRate = itsRate;
}

void Drums::update()
{
    std::shared_ptr<const Score> oldScore;
    std::shared_ptr<const Kit> oldKit;
    const juce::SpinLock::ScopedLockType scope (lock);

    if (! scoreWaits)
        oldScore.swap (nextScore);
    if (! kitWaits)
        oldKit.swap (nextKit);
}

//==============================================================================
void Drums::prepare (double newSampleRate)
{
    sampleRate = newSampleRate;
    hush();
}

void Drums::hush()
{
    for (auto& voice : voices)
        voice.left = 0;

    bar = nullptr;
    isOver = false;
}

/** A new song or a new kit. */
bool Drums::take()
{
    const juce::SpinLock::ScopedTryLockType scope (lock);

    if (! scope.isLocked())
        return false;

    const auto isNew = scoreWaits.exchange (false);

    if (isNew)
        score.swap (nextScore);

    if (kitWaits)
    {
        for (auto& voice : voices)
            voice.left = 0;                     // they belong to the old one

        kit.swap (nextKit);
        kitWaits = false;
    }

    return isNew;
}

void Drums::start()
{
    place = -1;
    count = 0;
    lastFill = 1;
    isOver = wasFill = false;
    nextBar();
}

int Drums::findPart (int part) const
{
    const auto& places = score->places;
    const auto found = std::find_if (places.begin(), places.end(), [part] (const Place& p) { return p.part == part; });
    return found != places.end() ? (int) (found - places.begin()) : -1;
}

int Drums::getFirstBeats()
{
    if (scoreWaits || kitWaits)
        take();

    if (score == nullptr || score->grooves.empty())
        return beats;

    return score->places.empty() ? score->grooves.front()->beats
                                 : score->grooves[(size_t) score->places[(size_t) juce::jmax (0, findPart (wantedPart))].groove]->beats;
}

int Drums::getSamplesToBar (double beatsPerMinute) const
{
    return isOver || bar == nullptr ? 0 : juce::jmax (0, (int) std::ceil ((beats - tiny - position) * 60.0 * sampleRate / beatsPerMinute));
}

void Drums::nextBar()
{
    const auto part = place >= 0 && score != nullptr && place < (int) score->places.size() ? score->places[(size_t) place].part : -1;
    const auto barOfPart = part >= 0 ? score->places[(size_t) place].barOfPart : -1;
    const auto isNew = take();
    position = 0.0;
    nextHit = 0;
    bar = nullptr;

    if (score == nullptr || ! canPlay() || score->grooves.empty())
        return;

    const auto& places = score->places;
    crashes = std::exchange (wasFill, false);
    auto fill = -1;
    const auto asked = wantedFill.exchange (-1);
    const Groove* groove = score->grooves.front();

    if (places.empty())
    {
        wantedPart = -1;
        place = -1;
        const auto& bars = groove->ways[(size_t) score->way];
        if (bars.empty())
            return;

        bar = &bars[(size_t) count % bars.size()];
        nowPart = 0;
        nowBar = count;
        fill = asked >= 0 ? asked : score->fillEvery > 0 && (count + 1) % score->fillEvery == 0 ? 2 : -1;
    }
    else
    {
        // With another song it goes on where it was, as far as that is still there.
        if (isNew && part >= 0)
            place = findPart (part) >= 0 ? juce::jmin (findPart (part) + barOfPart, (int) places.size() - 1) : (int) places.size() - 1;

        const auto leaves = place + 1 >= (int) places.size() || (place >= 0 && places[(size_t) (place + 1)].part != places[(size_t) place].part);

        if (const auto jump = findPart (wantedPart.exchange (-1)); jump >= 0)
            place = jump;
        else if (const auto again = findPart (repeated); again >= 0 && place >= 0 && leaves && places[(size_t) place].part == repeated)
            place = again;
        else
            ++place;

        if (place >= (int) places.size())
        {
            // One last hit together, which rings out.
            isOver = true;
            const auto seed = mixed ((juce::uint32) count, 77);
            strike (Drum::kick, 1.0f, seed);
            strike (Drum::crash1, 1.0f, seed);
            strike (Drum::crash2, 0.9f, seed);
            nowFill = false;
            return;
        }

        const auto& now = places[(size_t) place];
        groove = score->grooves[(size_t) now.groove];
        bar = &groove->ways[(size_t) now.way][(size_t) now.bar];
        nowPart = now.part;
        nowBar = now.barOfPart;
        fill = asked >= 0 ? asked : now.fill ? 2 : -1;
    }

    beats = groove->beats;

    if (fill >= 0 && groove->fills.size() == 2)
    {
        lastFill = fill > 1 ? 1 - lastFill : fill;
        bar = &groove->fills[(size_t) lastFill];
        wasFill = true;
    }

    nowFill = wasFill;
    ++count;

    // After a fill, the first beat gets a crash instead of the cymbal that keeps the time.
    if (crashes)
        strike (count % 2 == 0 ? Drum::crash1 : Drum::crash2, 0.95f, mixed ((juce::uint32) count, 99));
}

void Drums::strike (Drum drum, float strength, juce::uint32 seed)
{
    if (! canPlay())
        return;

    // Closing the hi-hat ends its open sound.
    if (drum == Drum::hat || drum == Drum::open)
        for (auto& voice : voices)
            if (voice.left > 0 && voice.drum == Drum::open)
                voice.fade = (float) std::exp (-6.9 / (0.001 * hatClosesMs * sampleRate));

    // A free voice, or the one that ends first.
    auto* voice = &voices.front();
    for (auto& other : voices)
        if (other.left < voice->left)
            voice = &other;

    // Nobody hits twice in the same way: up to 6 % harder or softer, and the hands up to 3 ms late.
    const auto isFoot = drum == Drum::kick;
    const auto hit = kit->get (drum, strength * (float) (0.94 + 0.12 * fraction (seed >> 3)), seed >> 7);
    *voice = { hit.audio, hit.length, (int) ((isFoot ? 0.0005 : 0.003) * fraction (mixed (seed, 5)) * sampleRate), hit.gain, 1.0f, drum };
}

void Drums::play (float* const* data, int channels, int from, int length)
{
    for (auto& voice : voices)
    {
        if (voice.left <= 0)
            continue;

        const auto silent = juce::jmin (voice.wait, length);
        voice.wait -= silent;
        const auto sounding = juce::jmin (voice.left, length - silent);

        for (int i = 0; i < sounding; ++i)
        {
            const auto l = voice.gain * (float) *voice.audio++, r = voice.gain * (float) *voice.audio++;
            voice.gain *= voice.fade;

            if (channels > 1)
            {
                data[0][from + silent + i] += l;
                data[1][from + silent + i] += r;
            }
            else
            {
                data[0][from + silent + i] += 0.5f * (l + r);
            }
        }

        voice.left -= sounding;
        if (voice.gain < 1.0e-9f)
            voice.left = 0;
    }
}

bool Drums::process (float* const* data, int channels, int length, double beatsPerMinute)
{
    const auto perSample = beatsPerMinute / (60.0 * sampleRate);
    auto at = 0;

    while (at < length)
    {
        auto next = length - at;

        if (! isOver && bar != nullptr)
        {
            const auto samplesTo = [&] (double beat) { return (int) juce::jmin (1.0e9, std::ceil ((beat - tiny - position) / perSample)); };

            if (samplesTo (beats) <= 0)
            {
                const auto over = position - beats;
                nextBar();
                position = std::abs (over) < 2.0 * perSample ? over : 0.0;
                continue;
            }

            while (nextHit < bar->size() && samplesTo ((*bar)[nextHit].beat) <= 0)
            {
                const auto& hit = (*bar)[nextHit++];

                if (! (crashes && hit.beat < tiny && isCymbal (hit.drum)))
                    strike (hit.drum, hit.strength, mixed ((juce::uint32) count * 64u + (juce::uint32) nextHit, (juce::uint32) hit.drum));
            }

            next = juce::jmin (next, samplesTo (nextHit < bar->size() ? (*bar)[nextHit].beat : (double) beats));
        }

        play (data, channels, at, next);
        position += next * perSample;
        at += next;
    }

    nowBeat = position;
    return ! isOver || std::any_of (voices.begin(), voices.end(), [] (const Voice& v) { return v.left > 0; });
}

juce::AudioBuffer<float> Drums::render (const DrumSong& song, std::shared_ptr<const Kit> kit, double sampleRate, double beatsPerMinute, int barsOfGroove)
{
    auto parts = song;

    if (! parts.usesParts || parts.parts.empty())
    {
        parts.usesParts = true;
        parts.parts = { { {}, song.groove, song.way, barsOfGroove, false } };
    }

    Drums player;
    player.prepare (sampleRate);
    player.set (parts);
    player.setKit (std::move (kit));

    auto beatsOfSong = 0.0;
    for (const auto& part : parts.parts)
        beatsOfSong += part.bars * Groove::find (part.groove).beats;

    const auto ringing = 5.0;
    juce::AudioBuffer<float> result (2, (int) std::ceil ((beatsOfSong * 60.0 / beatsPerMinute + ringing) * sampleRate));
    result.clear();
    player.start();
    player.process (result.getArrayOfWritePointers(), 2, result.getNumSamples(), beatsPerMinute);
    return result;
}
}
