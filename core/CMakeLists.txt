juce_add_binary_data(CoreAssets NAMESPACE CoreAssets HEADER_NAME CoreAssets.h SOURCES
    assets/knob.png
    assets/switch_up.png
    assets/switch_down.png
    assets/toggle_up.png
    assets/toggle_down.png
    assets/led_off.png
    assets/led_on.png)
set_target_properties(CoreAssets PROPERTIES POSITION_INDEPENDENT_CODE ON)

# INTERFACE: compiled into each plugin, because JUCE modules are configured per plugin.
add_library(BarulheiraCore INTERFACE)
target_sources(BarulheiraCore INTERFACE
    "${CMAKE_CURRENT_SOURCE_DIR}/BaseProcessor.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Controls.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/PedalEditor.cpp")
target_include_directories(BarulheiraCore INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}")
target_compile_definitions(BarulheiraCore INTERFACE
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0)
target_link_libraries(BarulheiraCore INTERFACE
    CoreAssets
    juce::juce_audio_processors
    juce::juce_dsp
    juce::juce_recommended_config_flags
    juce::juce_recommended_warning_flags)
