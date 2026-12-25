barulheira_add_pedal(Nuvens
    SOURCES Nuvens.cpp
    ASSETS  enclosure.png switches.png)
# The program of the real module, once for all processors.
target_sources(BarulheiraCode INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/NuvensModule.cpp")
target_include_directories(BarulheiraCode INTERFACE firmware)
