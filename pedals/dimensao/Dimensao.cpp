#include "Dimensao.h"
#include "DimensaoAssets.h"
#include "DimensaoLayout.h"

namespace barulheira
{
Dimensao::Dimensao (ParameterState& state) : CircuitStage (state, "dimensao", {}), mode (raw ("mode")), stereo (raw ("stereo"))
{
}

PedalType Dimensao::type()
{
    return { "dimensao", juce::String::fromUTF8 ("Dimensão"), juce::Colour (0xffa58fd6), false,
             [] (ParameterList& p)
             {
                 p.onOff  ("on",     "On",     false);
                 p.choice ("mode",   "Mode",   { "1", "2", "3", "4" }, 0);
                 p.onOff  ("stereo", "Stereo", false);
             },
             [] (ParameterState& state) -> std::unique_ptr<Pedal> { return std::make_unique<Dimensao> (state); },
             "DIMENSION CHORUS" };
}

PedalLayout Dimensao::createLayout()
{
    using Kind = PedalLayout::Painted::Kind;
    namespace at = dimensao_layout;

    return { .enclosure = Artwork (DimensaoAssets::getNamedResource, "enclosure.png"),
             .pictures = Artwork (DimensaoAssets::getNamedResource, "switches.png"),
             .painted = { { "on", at::onArea, at::onPicture, Kind::foot },
                          { "on", at::lightArea, at::lightPicture, Kind::light },
                          { .control = "stereo", .area = at::stereoArea, .picture = at::stereoPicture, .reach = at::stereoReach },
                          { .control = "mode", .area = at::mode0Area, .picture = at::mode0Picture, .values = { { "mode", 0 } } },
                          { .control = "mode", .area = at::mode1Area, .picture = at::mode1Picture, .values = { { "mode", 1 } } },
                          { .control = "mode", .area = at::mode2Area, .picture = at::mode2Picture, .values = { { "mode", 2 } } },
                          { .control = "mode", .area = at::mode3Area, .picture = at::mode3Picture, .values = { { "mode", 3 } } } } };
}
}
