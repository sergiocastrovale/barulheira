# Two libraries that only the Studio needs. Both are fetched, like JUCE.

if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

# LAME writes MP3 files. LGPL. It comes without a CMake file and without a download over git.
FetchContent_Declare(lame
    URL      https://downloads.sourceforge.net/project/lame/lame/3.100/lame-3.100.tar.gz
             https://deb.debian.org/debian/pool/main/l/lame/lame_3.100.orig.tar.gz
    URL_HASH SHA256=ddfe36cab873794038ae2c1210557ad34857a4b6bdc515785d1da9e175b1da1e
    SOURCE_SUBDIR no-cmake-file-here)
FetchContent_MakeAvailable(lame)

set(lame_files)
foreach(name bitstream encoder fft gain_analysis id3tag lame mpglib_interface newmdct presets psymodel quantize quantize_pvt
             reservoir set_get tables takehiro util vbrquantize VbrTag version)
    list(APPEND lame_files "${lame_SOURCE_DIR}/libmp3lame/${name}.c")
endforeach()
add_library(BarulheiraLame STATIC ${lame_files})
target_include_directories(BarulheiraLame PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/studio/lame" "${lame_SOURCE_DIR}/libmp3lame" PUBLIC "${lame_SOURCE_DIR}/include")
target_compile_definitions(BarulheiraLame PRIVATE HAVE_CONFIG_H)
target_compile_options(BarulheiraLame PRIVATE $<IF:$<C_COMPILER_ID:MSVC>,/w,-w>)     # not our code
set_target_properties(BarulheiraLame PROPERTIES POSITION_INDEPENDENT_CODE ON)

# Signalsmith Stretch plays slower without a change of pitch. MIT. Only headers, and it asks for a newer CMake than we do.
FetchContent_Declare(signalsmith_stretch
    GIT_REPOSITORY https://github.com/Signalsmith-Audio/signalsmith-stretch.git
    GIT_TAG        a670068d9aeb64913331d5cc29337b19a457a7df     # 1.4.0
    SOURCE_SUBDIR  no-cmake-file-here)
FetchContent_Declare(signalsmith_linear
    GIT_REPOSITORY https://github.com/Signalsmith-Audio/linear.git
    GIT_TAG        de55e6a50ffcf6f8f43f649692d94691c7025151     # 0.6.4
    SOURCE_SUBDIR  no-cmake-file-here)
FetchContent_MakeAvailable(signalsmith_stretch signalsmith_linear)

add_library(BarulheiraStudio INTERFACE)
target_include_directories(BarulheiraStudio SYSTEM INTERFACE "${signalsmith_stretch_SOURCE_DIR}/include" "${signalsmith_linear_SOURCE_DIR}/include")
target_link_libraries(BarulheiraStudio INTERFACE BarulheiraLame)
