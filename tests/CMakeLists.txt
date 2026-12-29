juce_add_console_app(BarulheiraTests PRODUCT_NAME BarulheiraTests)
target_sources(BarulheiraTests PRIVATE Main.cpp ApertoTests.cpp PeloTests.cpp CircuitPedalTests.cpp ClassicPedalTests.cpp MorePedalTests.cpp RigPedalTests.cpp TimePedalTests.cpp AmpCircuitTests.cpp AmpTests.cpp BoardTests.cpp StripTests.cpp StudioTests.cpp PracticeTests.cpp SceneTests.cpp MidiTests.cpp EditorTests.cpp PatternTests.cpp HandsTests.cpp ThreadTests.cpp)
target_link_libraries(BarulheiraTests PRIVATE BarulheiraCode DrumAssets juce::juce_audio_formats)
target_compile_definitions(BarulheiraTests PRIVATE TEST_FOLDER="${CMAKE_CURRENT_SOURCE_DIR}")

# One run per group and sample rate, so they can work at the same time: ctest -j 8
# Gear also runs with its circuits for older processors, where there are two versions (core/Fast.h).
function(barulheira_add_test group)
    foreach(rate ${ARGN})
        add_test(NAME "${group} ${rate}" COMMAND BarulheiraTests "${group}" ${rate})
    endforeach()
    if(CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64|AMD64" AND NOT group MATCHES "Cabinet|Board|Strip|Transpose|Tuner|Tempo|Studio|Practice|Drums|Echoes")
        add_test(NAME "${group} plain" COMMAND BarulheiraTests --plain "${group}" 48000)
    endif()
endfunction()

barulheira_add_test("Aperto" 44100 48000 96000)
barulheira_add_test("Pelo"  44100 48000 96000 192000)
barulheira_add_test("Abismo" 44100 48000 96000 192000)
barulheira_add_test("Crista" 44100 48000 96000 192000)
barulheira_add_test("Dezena" 44100 48000 96000 192000)
barulheira_add_test("Bisturi" 44100 48000 96000 192000)
barulheira_add_test("Quimera" 44100 48000 96000 192000)
barulheira_add_test("Fado"   44100 48000 96000 192000)
barulheira_add_test("Ferrugem" 44100 48000 96000 192000)
barulheira_add_test("Bruto"  44100 48000 96000 192000)
barulheira_add_test("Enxame" 44100 48000 96000 192000)
barulheira_add_test("Turbina" 44100 48000 96000 192000)
barulheira_add_test("Ciclone" 44100 48000 96000 192000)
barulheira_add_test("Amor" 44100 48000 96000 192000)
barulheira_add_test("Dimensao" 44100 48000 96000 192000)
barulheira_add_test("Espiral" 44100 48000 96000 192000)
barulheira_add_test("Saudade" 44100 48000 96000 192000)
barulheira_add_test("Orbita" 44100 48000 96000 192000)
barulheira_add_test("Vaivem" 44100 48000 96000 192000)
barulheira_add_test("Beira" 44100 48000 96000 192000)
barulheira_add_test("Repete" 44100 48000 96000 192000)
barulheira_add_test("Sosia" 44100 48000 96000 192000)
barulheira_add_test("Nuvens" 44100 48000 96000 192000)
barulheira_add_test("Neblina" 44100 48000 96000 192000)
barulheira_add_test("Feitio" 44100 48000 96000 192000)
# Those of ClassicPedalTests.cpp.
set(classic_pedals "Grito" "Faisca" "Brasa" "Serra" "Careta" "Torto" "Birra" "Miau" "Noventa" "Remoinho" "Coro" "Mare" "Alicerce" "Microbio" "Campainha" "Rasga")
# Those of MorePedalTests.cpp.
set(more_pedals "Impulso" "Labareda" "Catavento" "Conjunto" "Joia" "Gravidade" "Lembra" "Cola")
# Those of RigPedalTests.cpp.
set(rig_pedals "Demais" "Mofo" "Couteiro" "Empurrao" "Dado" "Quebra" "Fabrica" "Chefia" "Triturador" "Pedrinha" "Fagulha")
foreach(pedal ${classic_pedals} ${more_pedals} ${rig_pedals})
    barulheira_add_test("${pedal}" 44100 48000 96000 192000)
    add_test(NAME "${pedal} circuit" COMMAND BarulheiraTests "${pedal} circuit")
endforeach()
foreach(amp "Marechal2203" "Marechal2205" "Marechal4140" "MarechalJubileu" "MarechalJVM" "FendaDupla" "FendaVibrante" "FendaRei" "FendaPrincipe" "Voz30" "SemIgual30" "Solnado100" "Ervilha5150" "Helena5150" "GasoleoVH4" "Banco2C" "BancoIII" "BancoEstrelado" "Feiticeiro002" "FritoBE100" "CarvaoLegado" "BomSilva" "OrlandoJC120" "Fenda85" "SolBeta" "Rendeiro100" "PolitomMini" "Lesma147" "Marechal1959" "Marechal1987" "Marechal1992" "Marechal45" "Marechal100" "MarechalMajor" "LenhaSupergrupo" "MarechalTres" "FendaBaixista" "FendaGemea" "FendaTweed" "FendaCampea" "FendaLuxo" "FendaPalco" "FendaBaixista100" "Prateado1484" "Supremo6424" "Sol200S" "Galego800" "BancoDuplo" "BancoQuadruplo" "BancoV" "BancoIV" "IdaMP1" "Angulo530" "Altivo103" "Laranja120" "AmparoB15" "AmparoSVT")
    barulheira_add_test("${amp}" 44100 48000 96000 192000)
    add_test(NAME "${amp} circuit" COMMAND BarulheiraTests "${amp} circuit")
endforeach()
foreach(amp marechal_800_2203 marechal_800_2205 marechal_800_4140 marechal_jubileu marechal_jvm fenda_dupla fenda_vibrante fenda_rei fenda_principe voz_30 sem_igual_30 solnado_100 ervilha_5150 helena_5150_3 gasoleo_vh4 banco_2c banco_iii banco_estrelado feiticeiro_002 frito_be_100 carvao_legado bom_silva orlando_jc_120 fenda_85 sol_beta rendeiro_100 politom_mini lesma_147 marechal_1959 marechal_1987 marechal_1992 marechal_45 marechal_100 marechal_major lenha_supergrupo marechal_tres fenda_baixista fenda_gemea fenda_tweed fenda_campea fenda_luxo fenda_palco fenda_baixista100 prateado_1484 supremo_6424 sol_200s galego_800 banco_duplo banco_quadruplo banco_v banco_iv ida_mp1 angulo_530 altivo_103 laranja_120 amparo_b15 amparo_svt)
    add_test(NAME "${amp} at rest" COMMAND BarulheiraTests "${amp} at rest")
    add_test(NAME "${amp} silence" COMMAND BarulheiraTests "${amp} silence")
endforeach()
# Those of the last line are in MorePedalTests.cpp.
foreach(pedal abismo alicerce birra bisturi brasa bruto careta crista dezena enxame fado faisca grito quimera torto rasga
              impulso catavento joia gravidade cola demais mofo couteiro empurrao dado quebra chefia triturador fagulha)
    add_test(NAME "${pedal} at rest" COMMAND BarulheiraTests "${pedal} at rest")
endforeach()
barulheira_add_test("Cabinet" 44100 48000 96000 192000)
barulheira_add_test("Amps"   44100 48000 96000 192000)
barulheira_add_test("Board"  44100 48000 96000 192000)
barulheira_add_test("Strip"  44100 48000 96000 192000)
barulheira_add_test("Transpose" 44100 48000 96000 192000)
barulheira_add_test("Tuner"  44100 48000 96000 192000)
barulheira_add_test("Tempo"  44100 48000 96000 192000)
barulheira_add_test("Studio" 44100 48000 96000 192000)
barulheira_add_test("Practice" 44100 48000 96000 192000)
barulheira_add_test("Echoes" 44100 48000 96000 192000)
barulheira_add_test("Drums"  44100 48000 96000 192000)
barulheira_add_test("Hands on pedals" 44100 48000 96000)
barulheira_add_test("Hands on amps" 44100 48000 96000)

foreach(group "Broken effects" "Threads" "Convolver" "Patterns" "Fast circuits" "Pelo circuit" "Abismo circuit" "Crista circuit" "Dezena circuit" "Bisturi circuit" "Quimera circuit" "Fado circuit" "Ferrugem circuit" "Bruto circuit" "Enxame circuit" "Turbina circuit" "Ciclone circuit" "Amor circuit" "Dimensao circuit" "Saudade circuit" "Orbita circuit" "Vaivem circuit" "Beira circuit" "Repete circuit" "Nuvens circuit" "Espiral numbers" "Sosia numbers" "Tubes" "Springs" "Tremolos" "Two speakers" "Amp changes"
              "Plugin" "Sound files" "Takes" "Drum grooves" "Presets" "Old projects" "History" "Scenes" "MIDI" "Preset levels" "Preset levels Clean" "Preset levels Dirty" "Preset levels Rhythm" "Preset levels Heavy" "Preset levels Lead"
              "Preset levels Ambient" "Preset levels Weird" "Preset levels Classic" "Preset levels Bass" "Preset levels Pedals Only" "Editor" "Gear list")
    add_test(NAME "${group}" COMMAND BarulheiraTests "${group}")
endforeach()

# Speed can only be measured while nothing else is running.
foreach(group "Aperto" "Pelo" "Abismo" "Crista" "Dezena" "Bisturi" "Quimera" "Fado" "Ferrugem" "Bruto" "Enxame" "Turbina" "Ciclone" "Amor" "Dimensao" "Espiral" "Saudade" "Orbita" "Vaivem" "Beira" "Repete" "Sosia" "Nuvens" "Neblina" "Feitio" ${classic_pedals} ${more_pedals} ${rig_pedals} "Marechal2203" "Marechal2205" "FendaDupla" "FendaVibrante" "FendaPrincipe" "Voz30" "SemIgual30" "Solnado100" "Ervilha5150" "Helena5150" "GasoleoVH4" "Banco2C" "BancoEstrelado" "Feiticeiro002" "FritoBE100" "CarvaoLegado" "BomSilva" "OrlandoJC120" "Marechal1959" "MarechalTres" "FendaBaixista" "FendaTweed" "FendaLuxo" "BancoDuplo" "BancoQuadruplo" "IdaMP1" "Angulo530" "Altivo103" "Laranja120" "AmparoB15" "AmparoSVT" "Amps" "Board" "Transpose" "Studio" "Drums")
    add_test(NAME "${group} cost" COMMAND BarulheiraTests "${group} cost")
    set_tests_properties("${group} cost" PROPERTIES RUN_SERIAL ON)
endforeach()

find_package(Python3 COMPONENTS Interpreter)

# Every pedal and amp has its file, its place in the tables and its picture. See docs/pictures.md.
if(Python3_FOUND)
    add_test(NAME "Pictures" COMMAND "${Python3_EXECUTABLE}" "${PROJECT_SOURCE_DIR}/scripts/docs_pictures.py" --check)
    # Every picture has its copies for the sizes of the window, and they are not older than itself.
    add_test(NAME "Picture sizes" COMMAND "${Python3_EXECUTABLE}" "${PROJECT_SOURCE_DIR}/render/sizes.py" --check)
endif()

# No code outside the fast circuits may need a new processor.
find_program(OBJDUMP objdump)
if(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND CMAKE_SYSTEM_PROCESSOR STREQUAL "x86_64" AND Python3_FOUND AND OBJDUMP)
    add_test(NAME "Old processors" COMMAND "${Python3_EXECUTABLE}" "${PROJECT_SOURCE_DIR}/scripts/check_fast.py" $<TARGET_FILE:BarulheiraTests>)
endif()
