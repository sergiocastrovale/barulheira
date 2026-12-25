// The standalone app: a window with the same editor as the plugin, and a row for the sound card below it.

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

/** Opens the list of foot switches. The light tells that something arrives. */
class MidiButton final : public juce::TextButton,
                         private juce::Timer
{
public:
    explicit MidiButton (const MidiControl& c) : juce::TextButton ("MIDI"), control (c)
    {
        setTooltip ("Foot switches and expression pedals. The light blinks when one sends something");
        startTimerHz (30);
    }

    void paintButton (juce::Graphics& g, bool highlighted, bool down) override
    {
        juce::TextButton::paintButton (g, highlighted, down);
        g.setColour (lit > 0 ? colour::good : colour::line.brighter (0.2f));
        g.fillEllipse (juce::Rectangle<float> (8.0f, 8.0f).withCentre ({ 14.0f, 0.5f * (float) getHeight() }));
    }

private:
    void timerCallback() override
    {
        const auto was = lit;
        lit = std::exchange (messages, control.getMessages()) != control.getMessages() ? 4 : juce::jmax (0, lit - 1);

        if ((was > 0) != (lit > 0))
            repaint();
    }

    const MidiControl& control;
    int messages = 0, lit = 0;
};

/** Input switch, sound card and its settings, and MIDI. */
class SoundCardBar final : public juce::Component,
                           private juce::ChangeListener
{
public:
    static constexpr int height = 40;

    MidiButton midi;

    explicit SoundCardBar (juce::StandalonePluginHolder& h) : midi (dynamic_cast<Plugin&> (*h.processor).midi), holder (h)
    {
        for (auto* button : std::initializer_list<juce::Button*> { &input, &settings, &midi })
            addAndMakeVisible (button);

        input.setTooltip ("Switches the input on and off. Off at first, because a microphone near speakers would howl.");
        input.onClick = [this]
        {
            auto& muted = holder.getMuteInputValue();
            muted.setValue (! (bool) muted.getValue());
            refresh();
        };
        settings.onClick = [this] { showSettings(); };

        holder.deviceManager.addChangeListener (this);
        refresh();
    }

    ~SoundCardBar() override
    {
        holder.deviceManager.removeChangeListener (this);
    }

    /** Samples from the output back to the input, as the sound card tells. */
    static int getDelay (juce::AudioIODevice& device)
    {
        return juce::jmax (device.getCurrentBufferSizeSamples(), device.getInputLatencyInSamples() + device.getOutputLatencyInSamples());     // these include the buffer
    }

    juce::String getStatus() const
    {
        auto* device = holder.deviceManager.getCurrentAudioDevice();

        if (device == nullptr)
            return "No sound card is open. Choose one in the audio settings.";

        if (device->getActiveInputChannels().isZero())
            return device->getName() + ": no input is chosen. Choose one in the audio settings.";

        const auto rate = device->getCurrentSampleRate();
        const auto buffer = device->getCurrentBufferSizeSamples();

        return device->getName() + ", " + juce::String (rate / 1000.0, 1) + " kHz, " + juce::String (buffer)
             + " samples, about " + juce::String (juce::roundToInt (1000.0 * getDelay (*device) / juce::jmax (1.0, rate))) + " ms from string to speaker";
    }

    void paint (juce::Graphics& g) override
    {
        g.fillAll (colour::strip);
        g.setColour (colour::line);
        g.fillRect (0, 0, getWidth(), 1);

        g.setColour (colour::dim);
        g.setFont (Look::label (16.0f));
        g.drawText (getStatus(), getLocalBounds().withLeft (input.getRight() + 16).withRight (midi.getX() - 16), juce::Justification::centredLeft);
    }

    void resized() override
    {
        auto row = getLocalBounds().reduced (20, 7);
        input.setBounds (row.removeFromLeft (110));
        settings.setBounds (row.removeFromRight (120));
        row.removeFromRight (8);
        midi.setBounds (row.removeFromRight (80));
    }

private:
    void changeListenerCallback (juce::ChangeBroadcaster*) override     { refresh(); }

    void refresh()
    {
        const auto muted = (bool) holder.getMuteInputValue().getValue();
        input.setButtonText (muted ? "Input is off" : "Input is on");
        input.setToggleState (! muted, juce::dontSendNotification);
        repaint();

        auto& studio = dynamic_cast<Plugin&> (*holder.processor).studio;
        auto* device = holder.deviceManager.getCurrentAudioDevice();
        studio.inputIsOff = muted || device == nullptr || device->getActiveInputChannels().isZero();
        studio.roundTrip = device != nullptr ? getDelay (*device) : 0;
    }

    void showSettings()
    {
        // One tick per channel instead of per pair, so a guitar can be in any input. A single one goes to both sides.
        auto selector = std::make_unique<juce::AudioDeviceSelectorComponent> (holder.deviceManager, 0, 2, 1, 2, false, false, false, false);
        selector->setSize (520, 480);

        juce::DialogWindow::LaunchOptions options;
        options.content.setOwned (selector.release());
        options.dialogTitle = "Audio settings";
        options.dialogBackgroundColour = colour::floor;
        options.componentToCentreAround = getTopLevelComponent();
        options.useNativeTitleBar = true;
        options.resizable = false;
        options.launchAsync();
    }

    juce::StandalonePluginHolder& holder;
    juce::TextButton input, settings { "Audio settings" };
};

/** The editor with the row below. The editor decides about the size. */
class Content final : public juce::Component,
                      private juce::ComponentListener
{
public:
    explicit Content (juce::StandalonePluginHolder& holder)
        : processor (*holder.processor), editor (processor.createEditorAndMakeActive()), bar (holder)
    {
        addAndMakeVisible (*editor);
        addAndMakeVisible (bar);
        editor->addComponentListener (this);
        bar.midi.onClick = [this] { getEditor().setMidiOpen (! getEditor().midi.isVisible()); };
        fitToEditor();
    }

    ~Content() override
    {
        editor->removeComponentListener (this);
        processor.editorBeingDeleted (editor.get());
    }

    /** Makes it smaller if it does not fit on a small screen. */
    void shrinkTo (juce::Rectangle<int> area)
    {
        const auto scale = juce::jmin ((double) area.getWidth() / editor->getWidth(), (double) (area.getHeight() - SoundCardBar::height) / editor->getHeight());
        if (scale < 1.0)
            editor->setBoundsConstrained (editor->getBounds().withSize (juce::roundToInt (editor->getWidth() * scale), juce::roundToInt (editor->getHeight() * scale)));
    }

    void resized() override
    {
        auto area = getLocalBounds();
        bar.setBounds (area.removeFromBottom (SoundCardBar::height));

        const juce::ScopedValueSetter<bool> scope (isPlacing, true);
        editor->setBoundsConstrained (area);
    }

    juce::ComponentBoundsConstrainer* getConstrainer() const    { return editor->getConstrainer(); }
    Editor& getEditor()                                         { return dynamic_cast<Editor&> (*editor); }
    juce::String getStatus() const                              { return bar.getStatus(); }

private:
    void componentMovedOrResized (juce::Component&, bool, bool wasResized) override
    {
        if (wasResized && ! isPlacing)
            fitToEditor();
    }

    void fitToEditor()      { setSize (editor->getWidth(), editor->getHeight() + SoundCardBar::height); }

    juce::AudioProcessor& processor;
    std::unique_ptr<juce::AudioProcessorEditor> editor;
    SoundCardBar bar;
    bool isPlacing = false;
};

class Window final : public juce::DocumentWindow
{
public:
    Window (const juce::String& name, juce::PropertySet& s, std::unique_ptr<juce::StandalonePluginHolder> h)
        : DocumentWindow (name, colour::floor, allButtons), settings (s), holder (std::move (h)), content (*holder), midi (holder->deviceManager, dynamic_cast<Plugin&> (*holder->processor).midi), limits (*this)
    {
        setUsingNativeTitleBar (true);
        setContentNonOwned (&content, true);
        setConstrainer (&limits);
        setResizable (true, false);

        const auto& displays = juce::Desktop::getInstance().getDisplays();
        const juce::Point<int> last { settings.getIntValue ("windowX", -1), settings.getIntValue ("windowY", -1) };
        const auto* known = last.x >= 0 ? displays.getDisplayForPoint (last.toFloat()) : nullptr;
        if (const auto* display = known != nullptr ? known : displays.getPrimaryDisplay())
        {
            const auto area = display->userBounds.toNearestInt().reduced (0, 20);
            content.shrinkTo (area);
            if (known != nullptr)
                setBounds (getBounds().withPosition (last).constrainedWithin (area));
            else
                centreWithSize (getWidth(), getHeight());
        }
    }

    ~Window() override
    {
        settings.setValue ("windowX", getX());
        settings.setValue ("windowY", getY());
        setConstrainer (nullptr);
        clearContentComponent();
    }

    void closeButtonPressed() override      { juce::JUCEApplication::getInstance()->systemRequestedQuit(); }

    juce::StandalonePluginHolder& getHolder()       { return *holder; }
    Content& getContent()                           { return content; }

private:
    /** The limits of the editor, plus what is around it. */
    struct Limits final : juce::BorderedComponentBoundsConstrainer
    {
        explicit Limits (Window& w) : window (w) {}

        juce::ComponentBoundsConstrainer* getWrappedConstrainer() const override    { return window.content.getConstrainer(); }

        juce::BorderSize<int> getAdditionalBorder() const override
        {
            juce::BorderSize<int> frame;
            if (auto* peer = window.getPeer())
                if (const auto size = peer->getFrameSizeIfPresent())
                    frame = *size;

            return frame.addedTo (window.getContentComponentBorder()).addedTo (juce::BorderSize<int> (0, 0, SoundCardBar::height, 0));
        }

        Window& window;
    };

    juce::PropertySet& settings;
    std::unique_ptr<juce::StandalonePluginHolder> holder;
    Content content;
    MidiDevices midi;
    Limits limits;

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
class App final : public juce::JUCEApplication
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

        if (test != juce::File())
        {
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
        const auto takePicture = [&] (const juce::String& name)
        {
            const auto picture = folder.getChildFile (name);
            picture.deleteFile();
            juce::FileOutputStream stream (picture);
            return stream.openedOk() && juce::PNGImageFormat().writeImageToStream (content.createComponentSnapshot (content.getLocalBounds()), stream);
        };

        auto saved = takePicture ("app.png");
        const auto seconds = getStudio().getRecordedSeconds();
        getStudio().stop();
        getStudio().wait();
        editor.setSection (Section::studio);
        editor.refresh();
        saved = takePicture ("studio.png") && saved;
        editor.setMidiOpen (true);
        editor.refresh();
        saved = takePicture ("midi.png") && saved;
        saved = folder.getChildFile ("app.txt").replaceWithText (content.getStatus() + "\nrecorded " + juce::String (seconds, 2) + " s, " + juce::String (getStudio().getTakes().find().size())
                                                                 + " recording, " + juce::String (getStudio().roundTrip.load()) + " samples round trip: " + getStudio().getMessage().text
                                                                 + "\n" + editor.midi.getStatus() + "\n") && saved;
        setApplicationReturnValue (saved ? 0 : 1);
        systemRequestedQuit();
    }

    AppLook look;
    std::unique_ptr<juce::PropertiesFile> settings;
    std::unique_ptr<Window> window;
};
}

JUCE_CREATE_APPLICATION_DEFINE (barulheira::App)
