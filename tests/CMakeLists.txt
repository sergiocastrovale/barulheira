juce_add_console_app(BarulheiraTests PRODUCT_NAME BarulheiraTests)
target_sources(BarulheiraTests PRIVATE Main.cpp ApertoTests.cpp HairyTests.cpp CircuitPedalTests.cpp TimePedalTests.cpp BoardTests.cpp StripTests.cpp EditorTests.cpp)
target_link_libraries(BarulheiraTests PRIVATE BarulheiraCode juce::juce_audio_formats)
target_compile_definitions(BarulheiraTests PRIVATE TEST_FOLDER="${CMAKE_CURRENT_SOURCE_DIR}")

# One run per group and sample rate, so they can work at the same time: ctest -j 8
function(barulheira_add_test group)
    foreach(rate ${ARGN})
        add_test(NAME "${group} ${rate}" COMMAND BarulheiraTests "${group}" ${rate})
    endforeach()
endfunction()

barulheira_add_test("Aperto" 44100 48000 96000)
barulheira_add_test("Hairy"  44100 48000 96000 192000)
barulheira_add_test("Crista" 44100 48000 96000 192000)
barulheira_add_test("Fado"   44100 48000 96000 192000)
barulheira_add_test("Bruto"  44100 48000 96000 192000)
barulheira_add_test("Turbina" 44100 48000 96000 192000)
barulheira_add_test("Saudade" 44100 48000 96000 192000)
barulheira_add_test("Neblina" 44100 48000 96000 192000)
barulheira_add_test("Feitio" 44100 48000 96000 192000)
barulheira_add_test("Board"  44100 48000 96000 192000)
barulheira_add_test("Strip"  44100 48000 96000 192000)
barulheira_add_test("Tuner"  44100 48000 96000 192000)

foreach(group "Hairy circuit" "Crista circuit" "Fado circuit" "Bruto circuit" "Turbina circuit" "Saudade circuit"
              "Plugin" "Presets" "Editor")
    add_test(NAME "${group}" COMMAND BarulheiraTests "${group}")
endforeach()

# Speed can only be measured while nothing else is running.
foreach(group "Aperto" "Hairy" "Crista" "Fado" "Bruto" "Turbina" "Saudade" "Neblina" "Feitio" "Board")
    add_test(NAME "${group} cost" COMMAND BarulheiraTests "${group} cost")
    set_tests_properties("${group} cost" PROPERTIES RUN_SERIAL ON)
endforeach()
