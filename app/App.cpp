// The standalone app: a window with the same editor as the plugin, and settings for the sound card.

#include "DrumAssets.h"
#include "Editor.h"

#include <juce_audio_plugin_client/juce_audio_plugin_client.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_audio_plugin_client/Standalone/juce_StandaloneFilterWindow.h>

namespace barulheira
{
/** Opens every MIDI device, also one that is plugged in later, and hands on what it sends. */
class MidiDevices final : private juce::MidiInputCallback
{
public:
    MidiDevices (juce::AudioDeviceManager& m, MidiControl& c) : manager (m), control (c)
    {
        manager.addMidiInputDeviceCallback ({}, this);
        connection = juce::MidiDeviceListConnection::make ([this] { update(); });
        control.onLookAgain = [this] { update(); };
        update();
    }

    ~MidiDevices() override
    {
        control.onLookAgain = nullptr;
        connection.reset();
        manager.removeMidiInputDeviceCallback ({}, this);
    }

private:
    void update()
    {
        const auto now = juce::MidiInput::getAvailableDevices();
        juce::StringArray open, busy;

        // One that comes back has to be opened again.
        for (const auto& device : known)
            if (! now.contains (device))
                manager.setMidiInputDeviceEnabled (device.identifier, false);

        for (const auto& device : now)
        {
            manager.setMidiInputDeviceEnabled (device.identifier, true);
            (manager.isMidiInputDeviceEnabled (device.identifier) ? open : busy).add (device.name);
        }

        known = now;
        control.setDevices (open, busy);
    }

    void handleIncomingMidiMessage (juce::MidiInput*, const juce::MidiMessage& message) override    { control.receive (message); }

    juce::AudioDeviceManager& manager;
    MidiControl& control;
    juce::Array<juce::MidiDeviceInfo> known;
    juce::MidiDeviceListConnection connection;
};

/** Whether the input is heard. It goes on by itself when somebody chooses a sound card. Before that it stays off, because the one that the
    system offers may be a microphone near speakers, which would howl. */
class InputSwitch final : public juce::ChangeBroadcaster,
                          private juce::ChangeListener
{
public:
    explicit InputSwitch (juce::StandalonePluginHolder& h) : holder (h)
    {
        holder.deviceManager.addChangeListener (this);
        update();
    }

    ~InputSwitch() override
    {
        holder.deviceManager.removeChangeListener (this);
    }

    bool isOn() const                       { return on; }

    /** For this sound card. Another one that is chosen later starts with the input on. */
    void set (bool wanted)
    {
        if (card.isNotEmpty())
            holder.settings->setValue (offForKey, wanted ? juce::String() : card);
        else
            holder.settings->setValue (withoutChoiceKey, wanted);

        update();
    }

private:
    static constexpr auto offForKey = "inputOffFor", withoutChoiceKey = "inputOnWithoutChoice";

    /** Type and name of the sound card that the user has chosen, if it is open and has an input. */
    juce::String getChosen() const
    {
        const auto chosen = holder.deviceManager.createStateXml();         // only knows what was chosen, not what was found
        auto* device = holder.deviceManager.getCurrentAudioDevice();

        if (chosen == nullptr || device == nullptr || device->getActiveInputChannels().isZero())
            return {};

        // If the chosen one is not connected, another one takes its place.
        const auto open = holder.deviceManager.getAudioDeviceSetup().inputDeviceName;
        const auto name = chosen->getStringAttribute ("audioInputDeviceName", chosen->getStringAttribute ("audioDeviceName"));
        return open.isNotEmpty() && name == open ? holder.deviceManager.getCurrentAudioDeviceType() + ": " + open : juce::String();
    }

    void changeListenerCallback (juce::ChangeBroadcaster*) override     { update(); }

    void update()
    {
        const auto now = getChosen();

        if (now != card && now.isNotEmpty() && card.isNotEmpty())
            holder.settings->setValue (offForKey, juce::String());

        card = now;
        on = card.isNotEmpty() ? holder.settings->getValue (offForKey) != card : holder.settings->getBoolValue (withoutChoiceKey, false);
        holder.getMuteInputValue().setValue (! on);
        sendChangeMessage();
    }

    juce::StandalonePluginHolder& holder;
    juce::String card;                      // the one that was chosen, or empty
    bool on = false;
};

/** The sound card of the app, and what the Studio has to know about it. */
class SoundCard final : public juce::ChangeBroadcaster,
                        private juce::ChangeListener
{
public:
    explicit SoundCard (juce::StandalonePluginHolder& h) : input (h), holder (h)
    {
        input.addChangeListener (this);         // also tells about the sound card
        refresh();
    }

    ~SoundCard() override                       { input.removeChangeListener (this); }

    /** Samples from the output back to the input, as the sound card tells. */
    static int getDelay (juce::AudioIODevice& device)
    {
        return juce::jmax (device.getCurrentBufferSizeSamples(), device.getInputLatencyInSamples() + device.getOutputLatencyInSamples());     // these include the buffer
    }

    /** Why nothing can be heard, or nothing. */
    juce::String getProblem() const
    {
        auto* device = getDevice();

        if (device == nullptr)
            return "No sound card is open.";

        return device->getActiveInputChannels().isZero() ? device->getName() + ": no input is chosen." : juce::String();
    }

    juce::String getStatus() const
    {
        if (const auto problem = getProblem(); problem.isNotEmpty())
            return problem;

        auto& device = *getDevice();
        const auto rate = device.getCurrentSampleRate();
        return device.getName() + ", " + juce::String (rate / 1000.0, 1) + " kHz, " + juce::String (device.getCurrentBufferSizeSamples())
             + " samples, about " + juce::String (juce::roundToInt (1000.0 * getDelay (device) / juce::jmax (1.0, rate))) + " ms from string to speaker";
    }

    juce::AudioDeviceManager& getManager() const    { return holder.deviceManager; }

    InputSwitch input;

private:
    juce::AudioIODevice* getDevice() const          { return holder.deviceManager.getCurrentAudioDevice(); }

    void changeListenerCallback (juce::ChangeBroadcaster*) override
    {
        refresh();
        sendChangeMessage();
    }

    void refresh()
    {
        auto& studio = dynamic_cast<Plugin&> (*holder.processor).studio;
        auto* device = getDevice();
        studio.inputIsOff = ! input.isOn() || device == nullptr || device->getActiveInputChannels().isZero();
        studio.roundTrip = device != nullptr ? getDelay (*device) : 0;
    }

    juce::StandalonePluginHolder& holder;
};

/** A small button in shades of grey. */
class GreyButton final : public juce::Button
{
public:
    GreyButton() : juce::Button (juce::String())                { setMouseCursor (juce::MouseCursor::PointingHandCursor); }

    void paintButton (juce::Graphics& g, bool highlighted, bool down) override
    {
        const auto area = getLocalBounds().toFloat().reduced (0.5f);
        const auto grey = colour::dim.brighter (highlighted || down ? 0.7f : 0.35f);
        g.setColour (grey.withAlpha (0.6f));
        g.drawRoundedRectangle (area, 5.0f, 1.0f);
        g.setColour (grey);
        g.setFont (Look::label (15.0f));
        g.drawText (getButtonText(), getLocalBounds(), juce::Justification::centred, false);
    }
};

/** The first page of the settings. */
class AudioSettings final : public juce::Component,
                            private juce::ChangeListener
{
public:
    explicit AudioSettings (SoundCard& c)
        : card (c),
          // One tick per channel instead of per pair, so a guitar can be in any input. A single one goes to both sides.
          selector (card.getManager(), 0, 2, 1, 2, false, false, false, false)
    {
        setLookAndFeel (&juce::LookAndFeel::getDefaultLookAndFeel());       // it has the colours for lists, which the window lacks
        button.onClick = [this] { card.input.set (! card.input.isOn()); };
        addAndMakeVisible (button);
        addAndMakeVisible (selector);
        card.addChangeListener (this);
        refresh();
    }

    ~AudioSettings() override
    {
        card.removeChangeListener (this);
        setLookAndFeel (nullptr);
    }

    void paint (juce::Graphics& g) override
    {
        g.setColour (colour::line.brighter (0.15f));
        g.fillRect (0, getHeight() - footerHeight, getWidth(), 1);

        g.setColour (card.getProblem().isEmpty() ? colour::dim : colour::bad);
        g.setFont (Look::label (16.0f));
        g.drawFittedText (card.getStatus(), getLocalBounds().removeFromBottom (footerHeight).withTrimmedRight (buttonWidth + 12).withTrimmedTop (6), juce::Justification::centredLeft, 1);
    }

    void resized() override
    {
        auto area = getLocalBounds();
        button.setBounds (area.removeFromBottom (footerHeight).withTrimmedTop (6).removeFromRight (buttonWidth).withSizeKeepingCentre (buttonWidth, 24));

        // It gives itself the height that its rows need.
        const auto width = juce::jmin (620, area.getWidth());
        selector.setBounds ((area.getWidth() - width) / 2, 0, width, juce::jmax (1, selector.getHeight()));
    }

    void childBoundsChanged (juce::Component* child) override
    {
        const auto height = selector.getHeight() + gapAbove + footerHeight;

        if (child != &selector || height == (int) getProperties()["height"])
            return;

        getProperties().set ("height", height);
        if (auto* parent = getParentComponent())
            parent->resized();
    }

private:
    static constexpr int footerHeight = 34, gapAbove = 8, buttonWidth = 92;

    void changeListenerCallback (juce::ChangeBroadcaster*) override     { refresh(); }

    void refresh()
    {
        button.setButtonText (card.input.isOn() ? "Input is on" : "Input is off");
        repaint();
    }

    SoundCard& card;
    GreyButton button;
    juce::AudioDeviceSelectorComponent selector;
};

/** The editor, which decides about the size of the window. */
class Content final : public juce::Component,
                      private juce::ComponentListener,
                      private juce::ChangeListener
{
public:
    explicit Content (juce::StandalonePluginHolder& holder)
        : processor (*holder.processor), card (holder), editor (processor.createEditorAndMakeActive())
    {
        addAndMakeVisible (*editor);
        editor->addComponentListener (this);
        getEditor().settings.createAudioPage = [this] { return std::make_unique<AudioSettings> (card); };
        card.addChangeListener (this);
        changeListenerCallback (nullptr);
        fitToEditor();
    }

    ~Content() override
    {
        card.removeChangeListener (this);
        editor->removeComponentListener (this);
        processor.editorBeingDeleted (editor.get());
    }

    void resized() override
    {
        const juce::ScopedValueSetter<bool> scope (isPlacing, true);
        editor->setBounds (getLocalBounds());           // more than one of its sizes when the window is maximised
    }

    Editor& getEditor()                                         { return dynamic_cast<Editor&> (*editor); }
    const SoundCard& getCard() const                            { return card; }

private:
    void changeListenerCallback (juce::ChangeBroadcaster*) override     { getEditor().bottom.setProblem (card.getProblem()); }

    void componentMovedOrResized (juce::Component&, bool, bool wasResized) override
    {
        if (wasResized && ! isPlacing)
            fitToEditor();
    }

    void fitToEditor()      { setSize (editor->getWidth(), editor->getHeight()); }

    juce::AudioProcessor& processor;
    SoundCard card;                                             // the settings in the editor need it
    std::unique_ptr<juce::AudioProcessorEditor> editor;
    bool isPlacing = false;
};

class Window final : public juce::DocumentWindow
{
public:
    Window (const juce::String& name, juce::PropertySet& s, std::unique_ptr<juce::StandalonePluginHolder> h)
        : DocumentWindow (name, colour::floor, allButtons), settings (s), holder (std::move (h)), content (*holder), midi (holder->deviceManager, dynamic_cast<Plugin&> (*holder->processor).midi)
    {
        setUsingNativeTitleBar (true);
        setContentNonOwned (&content, true);
        setResizable (false, false);
        content.getEditor().onWindowSize = [this]
        {
            setFullScreen (false);
            juce::MessageManager::callAsync ([window = juce::Component::SafePointer<Window> (this)] { if (window != nullptr) window->keepOnScreen(); });
        };

        const auto& displays = juce::Desktop::getInstance().getDisplays();
        const juce::Point<int> last { settings.getIntValue ("windowX", -1), settings.getIntValue ("windowY", -1) };
        const auto* known = last.x >= 0 ? displays.getDisplayForPoint (last.toFloat()) : nullptr;
        if (const auto* display = known != nullptr ? known : displays.getPrimaryDisplay())
        {
            const auto area = display->userBounds.toNearestInt().reduced (0, 20);
            if (known != nullptr)
                setBounds (getBounds().withPosition (last).constrainedWithin (area));
            else
                centreWithSize (getWidth(), getHeight());
        }

        if (settings.getBoolValue ("windowIsMaximised"))
            setFullScreen (true);
    }

    ~Window() override
    {
        settings.setValue ("windowIsMaximised", isFullScreen());
        if (! isFullScreen())
        {
            settings.setValue ("windowX", getX());
            settings.setValue ("windowY", getY());
        }
        clearContentComponent();
    }

    void closeButtonPressed() override      { juce::JUCEApplication::getInstance()->systemRequestedQuit(); }

    juce::StandalonePluginHolder& getHolder()       { return *holder; }
    Content& getContent()                           { return content; }

private:
    /** A larger size may reach over the edge. */
    void keepOnScreen()
    {
        if (const auto* display = juce::Desktop::getInstance().getDisplays().getDisplayForRect (getBounds()); display != nullptr && ! isFullScreen())
        {
            auto area = display->userBounds.toNearestInt();
            if (auto* peer = getPeer())
                if (const auto frame = peer->getFrameSizeIfPresent())
                    area = frame->subtractedFrom (area);

            setBounds (getBounds().constrainedWithin (area));
        }
    }

    juce::PropertySet& settings;
    std::unique_ptr<juce::StandalonePluginHolder> holder;
    Content content;
    MidiDevices midi;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Window)
};

/** The look of the editor, with colours for what only the audio settings have. */
struct AppLook final : Look
{
    AppLook()
    {
        setColour (juce::ComboBox::backgroundColourId,      colour::raised);
        setColour (juce::ComboBox::outlineColourId,         colour::line);
        setColour (juce::ComboBox::arrowColourId,           colour::dim);
        setColour (juce::ComboBox::textColourId,            colour::text);
        setColour (juce::ListBox::backgroundColourId,       colour::strip);
        setColour (juce::ListBox::outlineColourId,          colour::line);
        setColour (juce::ListBox::textColourId,             colour::text);
        setColour (juce::ScrollBar::thumbColourId,          colour::dim);
        setColour (juce::ToggleButton::tickColourId,        colour::accent);
        setColour (juce::Label::textColourId,               colour::text);
        setColour (juce::ResizableWindow::backgroundColourId, colour::floor);
    }
};

/** With "--self-test <folder>" it starts with its own settings, records for two seconds, saves pictures of itself and the state of
    the sound card there, and quits. */
class App final : public juce::JUCEApplication,
                  private juce::Timer
{
public:
    const juce::String getApplicationName() override        { return JucePlugin_Name; }
    const juce::String getApplicationVersion() override     { return JucePlugin_VersionString; }

    /** Two of them would overwrite each other's settings. */
    bool moreThanOneInstanceAllowed() override              { return getTestFolder() != juce::File(); }

    void anotherInstanceStarted (const juce::String&) override
    {
        if (window != nullptr)
            window->toFront (true);
    }

    void initialise (const juce::String&) override
    {
        Kit::setFiles (DrumAssets::getNamedResource);
        const auto test = getTestFolder();

        juce::PropertiesFile::Options options;
        options.applicationName = JucePlugin_Name;
        options.filenameSuffix = ".settings";
        options.osxLibrarySubFolder = "Application Support";
       #if JUCE_LINUX || JUCE_BSD
        options.folderName = ".config/Barulheira";
       #else
        options.folderName = "Barulheira";
       #endif
        settings = std::make_unique<juce::PropertiesFile> (test != juce::File() ? test.getChildFile ("test.settings") : options.getDefaultFile(), options);

        juce::LookAndFeel::setDefaultLookAndFeel (&look);
        window = std::make_unique<Window> (getApplicationName(), *settings, std::make_unique<juce::StandalonePluginHolder> (settings.get(), false));
        window->setVisible (true);
        startTimer (20000);

        if (test != juce::File())
        {
            // As quiet as it gets: a sound card may be chosen in these settings, and somebody may wear headphones.
            dynamic_cast<Plugin&> (*window->getHolder().processor).params.getParameter ("output")->setValueNotifyingHost (0.0f);
            juce::Timer::callAfterDelay (1500, [this, test]
            {
                getStudio().getTakes().setFolder (test, false);
                dynamic_cast<Plugin&> (*window->getHolder().processor).record();
            });
            juce::Timer::callAfterDelay (3500, [this, test] { finishTest (test); });
        }
    }

    void shutdown() override
    {
        stopTimer();
        window = nullptr;
        if (settings != nullptr)
            settings->saveIfNeeded();
        juce::LookAndFeel::setDefaultLookAndFeel (nullptr);
    }

    void systemRequestedQuit() override
    {
        if (window != nullptr)
        {
            window->getHolder().savePluginState();
            getStudio().finish();
        }

        // An open dialog has to close first.
        if (juce::ModalComponentManager::getInstance()->cancelAllModalComponents())
            juce::Timer::callAfterDelay (100, [this] { systemRequestedQuit(); });
        else
            quit();
    }

private:
    /** So that a crash or a power cut costs at most the last moments of a sound. Nothing is written if nothing has changed. */
    void timerCallback() override
    {
        window->getHolder().savePluginState();
        settings->saveIfNeeded();
    }

    Studio& getStudio()     { return dynamic_cast<Plugin&> (*window->getHolder().processor).studio; }

    juce::File getTestFolder() const
    {
        const auto words = getCommandLineParameterArray();
        const auto at = words.indexOf ("--self-test");
        return at >= 0 && at + 1 < words.size() ? juce::File::getCurrentWorkingDirectory().getChildFile (words[at + 1].unquoted()) : juce::File();
    }

    void finishTest (const juce::File& folder)
    {
        auto& content = window->getContent();
        auto& editor = content.getEditor();
        const auto takePicture = [&folder] (const juce::String& name, juce::Component& part)
        {
            const auto picture = folder.getChildFile (name);
            picture.deleteFile();
            juce::FileOutputStream stream (picture);
            return stream.openedOk() && juce::PNGImageFormat().writeImageToStream (part.createComponentSnapshot (part.getLocalBounds()), stream);
        };

        auto saved = takePicture ("app.png", content);
        const auto seconds = getStudio().getRecordedSeconds();
        getStudio().stop();
        getStudio().wait();
        editor.setSection (Section::studio);
        editor.refresh();
        saved = takePicture ("studio.png", content) && saved;
        editor.setSettingsOpen (true, SettingsView::Tab::midi);
        editor.refresh();
        saved = takePicture ("midi.png", content) && saved;
        const auto midi = editor.settings.midi.getStatus();
        editor.setSettingsOpen (true);
        saved = takePicture ("audio.png", content) && saved;
        saved = folder.getChildFile ("app.txt").replaceWithText (content.getCard().getStatus() + (content.getCard().input.isOn() ? "\ninput is on" : "\ninput is off") + "\nrecorded " + juce::String (seconds, 2) + " s, " + juce::String (getStudio().getTakes().find().size())
                                                                 + " recording, " + juce::String (getStudio().roundTrip.load()) + " samples round trip: " + getStudio().getMessage().text
                                                                 + "\n" + midi + "\n") && saved;
        setApplicationReturnValue (saved ? 0 : 1);
        systemRequestedQuit();
    }

    AppLook look;
    std::unique_ptr<juce::PropertiesFile> settings;
    std::unique_ptr<Window> window;
};
}

JUCE_CREATE_APPLICATION_DEFINE (barulheira::App)
