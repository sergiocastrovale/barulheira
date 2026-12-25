#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

namespace barulheira
{
/** Whoever shows a menu for a right-click on a control. That is the window, and only in the app. */
class ControlMenus
{
public:
    virtual ~ControlMenus() = default;

    /** False if there is none. */
    virtual bool showControlMenu (juce::Component&, const juce::String& target) = 0;
};

/** What a control stands for. See MidiControl. */
inline void setTarget (juce::Component& control, const juce::String& target)        { control.getProperties().set ("target", target); }
inline juce::String getTarget (const juce::Component& control)                      { return control.getProperties()["target"].toString(); }

/** True if this was a right-click, and there is a menu now. */
inline bool showMenuOf (juce::Component& control, const juce::MouseEvent& e)
{
    const auto target = getTarget (control);
    auto* menus = e.mods.isPopupMenu() && target.isNotEmpty() ? control.findParentComponentOfClass<ControlMenus>() : nullptr;
    return menus != nullptr && menus->showControlMenu (control, target);
}

/** A knob or button with a menu for right-clicks, if the window has one. Otherwise it is as always. */
template <typename Base>
class WithMenu : public Base
{
public:
    using Base::Base;

    void mouseDown (const juce::MouseEvent& e) override
    {
        if (! (asked = showMenuOf (*this, e)))
            Base::mouseDown (e);
    }

    void mouseDrag (const juce::MouseEvent& e) override
    {
        if (! asked)
            Base::mouseDrag (e);
    }

    void mouseUp (const juce::MouseEvent& e) override
    {
        if (! std::exchange (asked, false))
            Base::mouseUp (e);
    }

private:
    bool asked = false;
};
}
