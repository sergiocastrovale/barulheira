cmake_minimum_required(VERSION 3.22)

set(CMAKE_OSX_DEPLOYMENT_TARGET "11.0" CACHE STRING "")
set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64" CACHE STRING "")

project(Barulheira VERSION 0.1.0 LANGUAGES C CXX)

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

add_subdirectory(core)

# barulheira_add_plugin(<Name> CODE <4 chars> CATEGORIES <VST3 categories> SOURCES <files> ASSETS <images>)
#
# Creates <Name> (the VST3 plugin) and <Name>Code (the same code, for tests).
# CODE is part of the plugin's identity: changing it breaks saved DAW projects.
function(barulheira_add_plugin name)
    cmake_parse_arguments(ARG "" "CODE" "CATEGORIES;SOURCES;ASSETS" ${ARGN})

    juce_add_binary_data(${name}Assets NAMESPACE ${name}Assets HEADER_NAME ${name}Assets.h SOURCES ${ARG_ASSETS})
    set_target_properties(${name}Assets PROPERTIES POSITION_INDEPENDENT_CODE ON)

    list(TRANSFORM ARG_SOURCES PREPEND "${CMAKE_CURRENT_SOURCE_DIR}/")
    add_library(${name}Code INTERFACE)
    target_sources(${name}Code INTERFACE ${ARG_SOURCES})
    target_include_directories(${name}Code INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}")
    target_link_libraries(${name}Code INTERFACE BarulheiraCore ${name}Assets)

    juce_add_plugin(${name}
        PRODUCT_NAME             "${name}"
        COMPANY_NAME             "Barulheira"
        COMPANY_WEBSITE          "https://github.com/sergiocastrovale/barulheira"
        BUNDLE_ID                "io.github.sergiocastrovale.barulheira.${name}"
        PLUGIN_MANUFACTURER_CODE Baru
        PLUGIN_CODE              ${ARG_CODE}
        FORMATS                  VST3
        VST3_CATEGORIES          ${ARG_CATEGORIES}
        COPY_PLUGIN_AFTER_BUILD  FALSE)
    target_link_libraries(${name} PRIVATE ${name}Code)
endfunction()

add_subdirectory(plugins/aperto)
add_subdirectory(plugins/hairy)

option(BARULHEIRA_TESTS "Build the test program" ON)
if(BARULHEIRA_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
