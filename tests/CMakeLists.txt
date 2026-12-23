# One program per pedal and one run per sample rate, so they can work at the same time: ctest -j 8
function(barulheira_add_tests pedal)
    juce_add_console_app(${pedal}Tests PRODUCT_NAME ${pedal}Tests)
    target_sources(${pedal}Tests PRIVATE ${pedal}Tests.cpp)
    target_link_libraries(${pedal}Tests PRIVATE ${pedal}Code juce::juce_audio_formats)

    foreach(rate 0 ${ARGN})
        add_test(NAME ${pedal}-${rate} COMMAND ${pedal}Tests ${rate})
    endforeach()
endfunction()

barulheira_add_tests(Aperto 44100 48000 96000)
barulheira_add_tests(Hairy 44100 48000 96000 192000)
target_compile_definitions(HairyTests PRIVATE SPICE_FOLDER="${CMAKE_CURRENT_SOURCE_DIR}/spice")
