# Circuits that several amps have in common.
set(sources BlackfaceCircuit.cpp Blackfaces.cpp FenderPreamp.cpp FourInputCircuit.cpp TopBoostPower.cpp Tremolo.cpp TwoNinety.cpp)
list(TRANSFORM sources PREPEND "${CMAKE_CURRENT_SOURCE_DIR}/")
target_sources(BarulheiraCode INTERFACE ${sources})
barulheira_add_fast(${sources})
target_include_directories(BarulheiraCode INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}")
