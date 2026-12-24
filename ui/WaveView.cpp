#include "WaveView.h"

namespace barulheira
{
namespace
{
constexpr float inset = 6.0f;
constexpr double shortestLoop = 0.1;        // seconds

/** Quiet playing would be a thin line otherwise. */
float raised (float level)
{
    return std::copysign (std::pow (juce::jmin (1.0f, std::abs (level)), 0.6f), level);
}

void paintLane (juce::Graphics& g, juce::Rectangle<float> area)
{
    g.setColour (colour::strip);
    g.fillRoundedRectangle (area, 8.0f);
    g.setColour (colour::line);
    g.drawRoundedRectangle (area.reduced (0.5f), 8.0f, 1.0f);
}
}

//==============================================================================
LiveWave::LiveWave (Studio& s) : studio (s)
{
    setTitle ("What you play");
    setTooltip ("What you play now. Orange: the sound. Grey: the dry guitar. Red: it is being recorded");
}

void LiveWave::resized()
{
    shown.assign ((size_t) juce::jmax (0, getWidth() - 2 * (int) inset), {});
}

void LiveWave::refresh()
{
    auto any = false;

    while (const auto count = studio.pullColumns (fresh.data(), (int) fresh.size()))
    {
        const auto used = juce::jmin ((size_t) count, shown.size());
        std::rotate (shown.begin(), shown.begin() + (std::ptrdiff_t) used, shown.end());
        std::copy (fresh.begin() + (count - (std::ptrdiff_t) used), fresh.begin() + count, shown.end() - (std::ptrdiff_t) used);
        any = true;
    }

    if (any && isShowing())
        repaint();
}

void LiveWave::paint (juce::Graphics& g)
{
    const auto area = getLocalBounds().toFloat();
    const auto middle = area.getCentreY(), half = 0.5f * area.getHeight() - inset;
    paintLane (g, area);
    g.setColour (colour::line);
    g.fillRect (inset, middle - 0.5f, area.getWidth() - 2.0f * inset, 1.0f);

    juce::RectangleList<float> dry, chain, recorded;

    for (size_t i = 0; i < shown.size(); ++i)
    {
        const auto& column = shown[i];
        const auto x = inset + (float) i;

        if (const auto reach = half * raised (column.dry); reach > 0.5f)
            dry.addWithoutMerging ({ x, middle - reach, 1.0f, 2.0f * reach });

        const auto top = middle - half * raised (column.chain.getEnd()), bottom = middle - half * raised (column.chain.getStart());
        if (bottom - top > 0.5f)
            (column.recorded ? recorded : chain).addWithoutMerging ({ x, top, 1.0f, bottom - top });
    }

    g.setColour (colour::dim.withAlpha (0.45f));
    g.fillRectList (dry);
    g.setColour (colour::accent.withAlpha (0.85f));
    g.fillRectList (chain);
    g.setColour (colour::bad.withAlpha (0.9f));
    g.fillRectList (recorded);
}

//==============================================================================
TrackWave::TrackWave (Studio& s) : studio (s)
{
    setTitle ("Track");
    setTooltip ("Click to go there. Drag over a part to repeat it, click outside of it to end that");
}

float TrackWave::xOf (double seconds) const
{
    const auto* track = studio.getTrack();
    return track == nullptr || track->seconds <= 0.0 ? inset : inset + (float) (seconds / track->seconds) * ((float) getWidth() - 2.0f * inset);
}

double TrackWave::secondsAt (float x) const
{
    const auto* track = studio.getTrack();
    return track == nullptr ? 0.0 : juce::jlimit (0.0, 1.0, (double) (x - inset) / juce::jmax (1.0, getWidth() - 2.0 * inset)) * track->seconds;
}

void TrackWave::refresh()
{
    if (std::exchange (revision, studio.getRevision()) != studio.getRevision())
        repaint();

    if (const auto now = xOf (studio.getPosition()); std::abs (now - cursor) > 0.4f)
    {
        for (const auto x : { cursor, now })
            repaint (juce::Rectangle<float> (x - 3.0f, 0.0f, 6.0f, (float) getHeight()).toNearestInt());
        cursor = now;
    }
}

void TrackWave::mouseDown (const juce::MouseEvent&)
{
}

void TrackWave::mouseDrag (const juce::MouseEvent& e)
{
    if (studio.getTrack() == nullptr || ! e.mouseWasDraggedSinceMouseDown())
        return;

    const auto part = juce::Range<double>::between (secondsAt (e.mouseDownPosition.x), secondsAt (e.position.x));
    studio.setLoop (part.getLength() >= shortestLoop ? part : juce::Range<double>());
    repaint();
}

void TrackWave::mouseUp (const juce::MouseEvent& e)
{
    if (studio.getTrack() == nullptr || e.mouseWasDraggedSinceMouseDown())
        return;

    const auto to = secondsAt (e.position.x);
    if (const auto loop = studio.getLoop(); ! loop.isEmpty() && ! loop.contains (to))
        studio.setLoop ({});

    studio.seek (to);
    repaint();
}

void TrackWave::paint (juce::Graphics& g)
{
    const auto area = getLocalBounds().toFloat();
    paintLane (g, area);

    const auto* track = studio.getTrack();

    if (track == nullptr)
    {
        g.setColour (colour::dim);
        g.setFont (Look::label (19.0f));
        g.drawText (studio.isLoading() ? "Reading..." : "Drop a song here to play along with it", area, juce::Justification::centred, false);
        return;
    }

    const auto loop = studio.getLoop();
    const auto middle = area.getCentreY(), half = 0.5f * area.getHeight() - inset;

    if (! loop.isEmpty())
    {
        g.setColour (colour::accent.withAlpha (0.16f));
        g.fillRect (juce::Rectangle<float>::leftTopRightBottom (xOf (loop.getStart()), 1.0f, xOf (loop.getEnd()), area.getBottom() - 1.0f));
    }

    juce::RectangleList<float> inside, outside;
    const auto width = (int) (area.getWidth() - 2.0f * inset), parts = (int) track->overview.size();

    for (int i = 0; i < width && parts > 0; ++i)
    {
        const auto first = juce::jmin (parts - 1, i * parts / width), last = juce::jlimit (first, parts - 1, (i + 1) * parts / width - 1);
        auto range = track->overview[(size_t) first];
        for (int k = first + 1; k <= last; ++k)
            range = range.getUnionWith (track->overview[(size_t) k]);

        const auto x = inset + (float) i;
        const auto top = middle - half * raised (range.getEnd()), bottom = juce::jmax (top + 1.0f, middle - half * raised (range.getStart()));
        const auto isInside = loop.isEmpty() || loop.contains (secondsAt (x));
        (isInside ? inside : outside).addWithoutMerging ({ x, top, 1.0f, bottom - top });
    }

    g.setColour (colour::good.withAlpha (0.75f));
    g.fillRectList (inside);
    g.setColour (colour::dim.withAlpha (0.4f));
    g.fillRectList (outside);

    g.setColour (colour::text);
    g.fillRect (juce::Rectangle<float> (2.0f, area.getHeight() - 4.0f).withCentre ({ xOf (studio.getPosition()), middle }));
}
}
