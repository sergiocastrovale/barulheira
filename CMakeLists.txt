cmake_minimum_required(VERSION 3.22)

set(CMAKE_OSX_DEPLOYMENT_TARGET "11.0" CACHE STRING "")
set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64" CACHE STRING "")

project(Barulheira VERSION 1.3.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
# Link the MSVC runtime statically, so users need no Visual C++ redistributable.
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

# To use a local JUCE checkout: -DFETCHCONTENT_SOURCE_DIR_JUCE=/path/to/JUCE
include(FetchContent)
FetchContent_Declare(JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG        9.0.7
    GIT_SHALLOW    ON)
FetchContent_MakeAvailable(JUCE)

# barulheira_with_sizes(<list>)
#
# Adds the pictures for each size of the window, which render/sizes.py made, behind each picture in the list.
function(barulheira_with_sizes list)
    set(all)
    foreach(file ${${list}})
        list(APPEND all "${file}")
        if(file MATCHES "^(.*)(\\.png|\\.jpg)$")
            foreach(percent 75 100 125 150)
                list(APPEND all "${CMAKE_MATCH_1}_${percent}${CMAKE_MATCH_2}")
            endforeach()
        endif()
    endforeach()
    set(${list} ${all} PARENT_SCOPE)
endfunction()

set(ui_assets
    ui/assets/knob.png
    ui/assets/knob_gold.png
    ui/assets/knob_silver.png
    ui/assets/knob_skirt.png
    ui/assets/knob_dial.png
    ui/assets/knob_pointer.png
    ui/assets/knob_chicken.png
    ui/assets/knob_cream.png
    ui/assets/knob_round.png
    ui/assets/knob_metal.png
    ui/assets/knob_midget.png
    ui/assets/knob_knurled.png
    ui/assets/knob_grip.png
    ui/assets/knob_flange.png
    ui/assets/knob_fluted.png
    ui/assets/knob_turned.png
    ui/assets/knob_selector.png
    ui/assets/knob_rimmed.png
    ui/assets/knob_magenta.png
    ui/assets/knob_teal.png
    ui/assets/knob_pearl.png
    ui/assets/knob_small_magenta.png
    ui/assets/knob_small_teal.png
    ui/assets/knob_small_pearl.png
    ui/assets/knob_saucer.png
    ui/assets/knob_stud.png
    ui/assets/knob_fin.png
    ui/assets/knob_ridge.png
    ui/assets/knob_ribbed.png
    ui/assets/knob_peg.png
    ui/assets/knob_hat.png
    ui/assets/knob_brass_flange.png
    ui/assets/knob_brass_ribbed.png
    ui/assets/knob_frost.png
    ui/assets/knob_domed.png
    ui/assets/knob_machined.png
    ui/assets/knob_gilded.png
    ui/assets/knob_lobed.png
    ui/assets/knob_oxblood.png
    ui/assets/knob_lilac.png
    ui/assets/knob_snow.png
    ui/assets/knob_smooth.png
    ui/assets/knob_drum.png
    ui/assets/knob_barrel.png
    ui/assets/knob_ruby.png
    ui/assets/knob_jet.png
    ui/assets/knob_bar.png
    ui/assets/knob_trimmer.png
    ui/assets/knob_lemon.png
    ui/assets/knob_chalk.png
    ui/assets/knob_pebble.png
    ui/assets/knob_canary.png
    ui/assets/knob_azure.png
    ui/assets/knob_scarlet.png
    ui/assets/knob_amber.png
    ui/assets/knob_pewter.png
    ui/assets/knob_lagoon.png
    ui/assets/knob_onyx.png
    ui/assets/knob_nib.png
    ui/assets/knob_notched.png
    ui/assets/knob_engraved.png
    ui/assets/knob_ember.png
    ui/assets/knob_cherry.png
    ui/assets/knob_ivory.png
    ui/assets/knob_ferrule.png
    ui/assets/knob_hoop.png
    ui/assets/knob_crown.png
    ui/assets/knob_collar.png
    ui/assets/knob_pin.png
    ui/assets/knob_wheel.png
    ui/assets/knob_beak.png
    ui/assets/knob_tyre.png
    ui/assets/switch_up.png
    ui/assets/switch_down.png
    ui/assets/toggle_up.png
    ui/assets/toggle_middle.png
    ui/assets/toggle_down.png
    ui/assets/fader.png
    ui/assets/fader_block.png
    ui/assets/fader_ivory.png
    ui/assets/led_off.png
    ui/assets/led_on.png
    ui/assets/cab_4x12.png
    ui/assets/cab_2x12.png
    ui/assets/cab_1x10.png
    ui/assets/cab_1x8.png
    ui/assets/cab_3x10.png
    ui/assets/cab_4x10.png
    ui/assets/cab_1x12.png
    ui/assets/cab_1x15.png
    ui/fonts/BarlowCondensed-SemiBold.ttf
    ui/fonts/Righteous-Regular.ttf)
barulheira_with_sizes(ui_assets)
juce_add_binary_data(UiAssets NAMESPACE UiAssets HEADER_NAME UiAssets.h SOURCES ${ui_assets})
set_target_properties(UiAssets PROPERTIES POSITION_INDEPENDENT_CODE ON)

# In the order of the list of presets.
juce_add_binary_data(PresetAssets NAMESPACE PresetAssets HEADER_NAME PresetAssets.h SOURCES
    "presets/Clean.json"
    "presets/Dirty.json"
    "presets/Rhythm.json"
    "presets/Heavy.json"
    "presets/Lead.json"
    "presets/Ambient.json"
    "presets/Weird.json"
    "presets/Classic.json"
    "presets/Bass.json"
    "presets/Pedals Only.json")
set_target_properties(PresetAssets PROPERTIES POSITION_INDEPENDENT_CODE ON)

include(studio/Libraries.cmake)

# The drummer: only in the app, so the plugin does not get bigger. See scripts/make_kit.py.
juce_add_binary_data(DrumAssets NAMESPACE DrumAssets HEADER_NAME DrumAssets.h SOURCES
    studio/grooves.txt
    studio/kit/kit.txt
    studio/kit/kick.flac
    studio/kit/snare.flac
    studio/kit/hat.flac
    studio/kit/open.flac
    studio/kit/tom1.flac
    studio/kit/tom2.flac
    studio/kit/tom3.flac
    studio/kit/tom4.flac
    studio/kit/crash1.flac
    studio/kit/crash2.flac
    studio/kit/ride.flac
    studio/kit/bell.flac
    studio/kit/china.flac)
set_target_properties(DrumAssets PROPERTIES POSITION_INDEPENDENT_CODE ON)

# All code of the plugin. INTERFACE: compiled into the plugin and into the tests, because
# JUCE modules are configured per program.
set(sources
    core/AmpRegistry.cpp
    core/AmpRig.cpp
    core/Board.cpp
    core/CabRegistry.cpp
    core/Cabinet.cpp
    core/Parameters.cpp
    core/PedalRegistry.cpp
    core/Registry.cpp
    core/Stage.cpp
    core/dsp/CabinetModel.cpp
    core/dsp/Springs.cpp
    plugin/History.cpp
    plugin/Plugin.cpp
    plugin/Presets.cpp
    plugin/Scenes.cpp
    studio/Drums.cpp
    studio/Kit.cpp
    studio/MidiControl.cpp
    studio/SoundFiles.cpp
    studio/Studio.cpp
    studio/Takes.cpp
    ui/AddPanel.cpp
    ui/Artwork.cpp
    ui/BoardView.cpp
    ui/BottomBar.cpp
    ui/ChainBar.cpp
    ui/Choice.cpp
    ui/Controls.cpp
    ui/DrumView.cpp
    ui/Editor.cpp
    ui/GearTypes.cpp
    ui/Icons.cpp
    ui/IrFolder.cpp
    ui/LiveView.cpp
    ui/Look.cpp
    ui/MidiView.cpp
    ui/NameBar.cpp
    ui/PedalView.cpp
    ui/PitchReader.cpp
    ui/PresetBrowser.cpp
    ui/RigView.cpp
    ui/Rows.cpp
    ui/SceneBar.cpp
    ui/SectionBar.cpp
    ui/SettingsView.cpp
    ui/StudioView.cpp
    ui/TempoBar.cpp
    ui/TopStrip.cpp
    ui/TunerView.cpp
    ui/WaveView.cpp)
list(TRANSFORM sources PREPEND "${CMAKE_CURRENT_SOURCE_DIR}/")
add_library(BarulheiraCode INTERFACE)
target_sources(BarulheiraCode INTERFACE ${sources})
target_include_directories(BarulheiraCode INTERFACE . core plugin ui)
target_compile_definitions(BarulheiraCode INTERFACE
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0)
target_link_libraries(BarulheiraCode INTERFACE
    BarulheiraStudio
    PresetAssets
    UiAssets
    juce::juce_audio_formats
    juce::juce_audio_processors
    juce::juce_dsp
    juce::juce_recommended_config_flags
    juce::juce_recommended_warning_flags)

# barulheira_add_fast(<files>)
#
# Compiles them a second time for newer processors. See core/Fast.h.
function(barulheira_add_fast)
    foreach(file ${ARGN})
        get_filename_component(name "${file}" NAME)
        set(wrapper "${CMAKE_BINARY_DIR}/fast/Fast${name}")
        file(CONFIGURE OUTPUT "${wrapper}" CONTENT [[
#include "core/Fast.h"

#if BARULHEIRA_FAST
 #include "@file@"
#endif

BARULHEIRA_FAST_END
]] @ONLY)
        target_sources(BarulheiraCode INTERFACE "${wrapper}")
    endforeach()
endfunction()

set(circuits core/AmpRegistry.cpp core/PedalRegistry.cpp core/dsp/Springs.cpp)
list(TRANSFORM circuits PREPEND "${CMAKE_CURRENT_SOURCE_DIR}/")
barulheira_add_fast(${circuits})

# barulheira_add_pedal(<Name> SOURCES <files> ASSETS <images>), and the same for an amp
#
# Adds its code and artwork. A pedal also needs a line in core/PedalRegistry.cpp, an amp one in core/AmpRegistry.cpp.
function(barulheira_add_pedal name)
    cmake_parse_arguments(ARG "" "" "SOURCES;ASSETS" ${ARGN})
    barulheira_with_sizes(ARG_ASSETS)

    juce_add_binary_data(${name}Assets NAMESPACE ${name}Assets HEADER_NAME ${name}Assets.h SOURCES ${ARG_ASSETS})
    set_target_properties(${name}Assets PROPERTIES POSITION_INDEPENDENT_CODE ON)

    list(TRANSFORM ARG_SOURCES PREPEND "${CMAKE_CURRENT_SOURCE_DIR}/")
    target_sources(BarulheiraCode INTERFACE ${ARG_SOURCES})
    barulheira_add_fast(${ARG_SOURCES})
    target_include_directories(BarulheiraCode INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}")
    target_link_libraries(BarulheiraCode INTERFACE ${name}Assets)
endfunction()

function(barulheira_add_amp)
    barulheira_add_pedal(${ARGV})
endfunction()

file(GLOB gear CONFIGURE_DEPENDS pedals/*/CMakeLists.txt amps/*/CMakeLists.txt)
foreach(item ${gear})
    get_filename_component(folder "${item}" DIRECTORY)
    add_subdirectory("${folder}")
endforeach()

# PLUGIN_CODE is part of the plugin's identity: changing it breaks saved DAW projects.
juce_add_plugin(Barulheira
    PRODUCT_NAME             "Barulheira"
    COMPANY_NAME             "Barulheira"
    COMPANY_WEBSITE          "https://github.com/sergiocastrovale/barulheira"
    BUNDLE_ID                "io.github.sergiocastrovale.barulheira"
    PLUGIN_MANUFACTURER_CODE Baru
    PLUGIN_CODE              Brlh
    FORMATS                  VST3 Standalone
    VST3_CATEGORIES          Fx Guitar
    ICON_BIG                 "${CMAKE_CURRENT_SOURCE_DIR}/app/icon.png"
    MICROPHONE_PERMISSION_ENABLED TRUE
    MICROPHONE_PERMISSION_TEXT "Barulheira plays the guitar or bass that comes in here."
    COPY_PLUGIN_AFTER_BUILD  FALSE)
target_link_libraries(Barulheira PRIVATE BarulheiraCode juce::juce_audio_devices juce::juce_audio_utils)

# The app. ASIO on Windows and JACK on Linux have the shortest delay.
target_sources(Barulheira_Standalone PRIVATE app/App.cpp)
target_link_libraries(Barulheira_Standalone PRIVATE DrumAssets)
target_compile_definitions(Barulheira PUBLIC
    JUCE_USE_CUSTOM_PLUGIN_STANDALONE_APP=1
    $<$<PLATFORM_ID:Windows>:JUCE_ASIO=1>
    $<$<PLATFORM_ID:Linux>:JUCE_JACK=1>)

option(BARULHEIRA_TESTS "Build the test program" ON)
if(BARULHEIRA_TESTS)
    enable_testing()
    file(MAKE_DIRECTORY "${CMAKE_BINARY_DIR}/app-test")
    add_test(NAME "App" COMMAND Barulheira_Standalone --self-test "${CMAKE_BINARY_DIR}/app-test")
    set_tests_properties("App" PROPERTIES TIMEOUT 60)
    add_subdirectory(tests)
endif()
