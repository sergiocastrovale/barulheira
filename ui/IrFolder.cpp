#include "IrFolder.h"

namespace barulheira
{
namespace
{
constexpr int titleHeight = 30;
}

IrFolder::IrFolder()
{
    list.setRowHeight (25);
    list.count = [this] { return (int) items.size(); };
    list.nameOf = [this] (int row) { return nameOf (row); };
    list.draw = [this] (juce::Graphics& g, int row, juce::Rectangle<int> area) { drawRow (g, row, area); };
    list.onClick = [this] (int row, juce::Point<int>) { click (row); };
    addAndMakeVisible (list);

    setTitle ("Folder with impulse responses");
    setWantsKeyboardFocus (true);
}

void IrFolder::setLoaded (const juce::String& path)
{
    // The path can be from another system.
    const auto file = path.isEmpty() ? juce::File() : juce::File::createFileWithoutCheckingPath (path);

    if (file == loaded)
        return;

    loaded = last = file;

    if (const auto parent = file.getParentDirectory(); file == juce::File() || ! juce::File::isAbsolutePath (path) || ! parent.isDirectory())
        open ({});
    else if (parent != folder || indexOf (file) < 0)
        open (parent);

    if (const auto row = indexOf (file); row >= 0)
        list.scrollToEnsureRowIsOnscreen (row);

    repaint();
}

void IrFolder::open (const juce::File& wanted)
{
    folder = wanted;
    update();
    list.scrollToEnsureRowIsOnscreen (juce::jmax (0, indexOf (loaded)));
}

void IrFolder::update()
{
    items.clear();

    if (! folder.isDirectory())
        folder = juce::File();

    if (isUsable())
    {
        auto found = folder.findChildFiles (juce::File::findFilesAndDirectories | juce::File::ignoreHiddenFiles, false);
        std::sort (found.begin(), found.end(), [] (const juce::File& a, const juce::File& b) { return a.getFileName().compareNatural (b.getFileName()) < 0; });

        if (const auto parent = folder.getParentDirectory(); parent != folder)
            items.push_back ({ Item::Kind::up, parent });

        for (const auto& file : found)
            if (file.isDirectory())
                items.push_back ({ Item::Kind::folder, file });

        firstSound = (int) items.size();

        for (const auto& file : found)
            if (! file.isDirectory() && file.hasFileExtension (endings))
                items.push_back ({ Item::Kind::sound, file });
    }

    list.updateContent();
    repaint();
}

int IrFolder::indexOf (const juce::File& file) const
{
    const auto found = std::find_if (items.begin(), items.end(), [&file] (const Item& item) { return item.kind == Item::Kind::sound && item.file == file; });
    return found != items.end() ? (int) std::distance (items.begin(), found) : -1;
}

void IrFolder::choose (const Item& item)
{
    last = item.file;
    list.scrollToEnsureRowIsOnscreen (indexOf (last));

    if (onChoose != nullptr)
        onChoose (juce::File (last));
}

void IrFolder::click (int row)
{
    if (! juce::isPositiveAndBelow (row, items.size()))
        return;

    if (isShowing())
        grabKeyboardFocus();

    if (const auto item = items[(size_t) row]; item.kind == Item::Kind::sound)
        choose (item);
    else
        open (item.file);
}

bool IrFolder::step (int direction)
{
    const auto count = (int) items.size() - firstSound;

    if (! isUsable() || count < 1)
        return false;

    const auto now = indexOf (last) - firstSound;
    const auto next = now < 0 ? (direction > 0 ? 0 : count - 1) : (now + direction + count) % count;
    choose (items[(size_t) (firstSound + next)]);
    return true;
}

bool IrFolder::keyPressed (const juce::KeyPress& key)
{
    if (key == juce::KeyPress::upKey || key == juce::KeyPress::downKey)
        return step (key == juce::KeyPress::upKey ? -1 : 1);

    return false;
}

//==============================================================================
juce::String IrFolder::nameOf (int row) const
{
    if (! juce::isPositiveAndBelow (row, items.size()))
        return {};

    const auto& item = items[(size_t) row];
    return item.kind == Item::Kind::up ? "Up to " + (item.file.getFileName().isNotEmpty() ? item.file.getFileName() : item.file.getFullPathName())
         : item.kind == Item::Kind::folder ? item.file.getFileName() : item.file.getFileNameWithoutExtension();
}

juce::StringArray IrFolder::getNames() const
{
    juce::StringArray names;
    for (int row = 0; row < (int) items.size(); ++row)
        names.add (nameOf (row));
    return names;
}

juce::String IrFolder::getPlace() const
{
    const auto count = (int) items.size() - firstSound, now = indexOf (loaded) - firstSound;
    return now >= 0 ? juce::String (now + 1) + " / " + juce::String (count) : count == 1 ? juce::String ("1 file") : juce::String (count) + " files";
}

void IrFolder::drawRow (juce::Graphics& g, int row, juce::Rectangle<int> area) const
{
    const auto& item = items[(size_t) row];
    const auto isSound = item.kind == Item::Kind::sound, isLoaded = isSound && item.file == loaded;

    if (isLoaded)
    {
        g.setColour (colour::raised);
        g.fillRoundedRectangle (area.toFloat().reduced (2.0f, 1.0f), 4.0f);
    }

    auto text = area.reduced (10, 0);

    if (! isSound)
    {
        const auto mark = text.removeFromLeft (16).toFloat().withSizeKeepingCentre (8.0f, 8.0f).translated (-3.0f, 0.0f);
        juce::Path arrow;
        arrow.addTriangle (mark.getTopLeft(), mark.getBottomLeft(), { mark.getRight(), mark.getCentreY() });
        if (item.kind == Item::Kind::up)
            arrow.applyTransform (juce::AffineTransform::rotation (-juce::MathConstants<float>::halfPi, mark.getCentreX(), mark.getCentreY()));
        g.setColour (colour::accent.withAlpha (0.8f));
        g.fillPath (arrow);
    }

    g.setColour (isLoaded ? colour::accent : isSound ? colour::text : colour::dim);
    g.setFont (Look::label (16.0f));
    g.drawFittedText (nameOf (row), text, juce::Justification::centredLeft, 1, 0.75f);
}

void IrFolder::paint (juce::Graphics& g)
{
    const auto box = getLocalBounds().toFloat().reduced (0.5f);
    g.setColour (colour::floor.withAlpha (0.9f));
    g.fillRoundedRectangle (box, 7.0f);
    g.setColour (colour::line);
    g.drawRoundedRectangle (box, 7.0f, 1.0f);
    g.fillRect (1, titleHeight, getWidth() - 2, 1);

    auto title = getLocalBounds().withHeight (titleHeight).reduced (12, 0);
    g.setFont (Look::label (16.0f));
    g.setColour (colour::accent);
    g.drawText (getPlace(), title.removeFromRight (90), juce::Justification::centredRight);
    g.setColour (colour::dim);
    g.drawFittedText (folder.getFileName(), title, juce::Justification::centredLeft, 1, 0.75f);
}

void IrFolder::resized()
{
    list.setBounds (getLocalBounds().withTrimmedTop (titleHeight + 1).reduced (2, 3));
}
}
