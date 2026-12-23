# Circuits that several amps have in common.
target_sources(BarulheiraCode INTERFACE
    "${CMAKE_CURRENT_SOURCE_DIR}/BlackfaceCircuit.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Blackfaces.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/FenderPreamp.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/TopBoostPower.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Tremolo.cpp")
target_include_directories(BarulheiraCode INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}")
