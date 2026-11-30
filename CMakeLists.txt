# Wanderer — a monophonic analog-style synthesizer (VST3 + standalone) on JUCE 8, its engine built from Vital's code.
# Build: build.cmd (Windows, Visual Studio 2026, from a mapped drive: JUCE tools dislike Cyrillic paths).
cmake_minimum_required(VERSION 3.22)

project(Wanderer VERSION 0.1.3 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set_property(GLOBAL PROPERTY USE_FOLDERS YES)

# JUCE lives once in Code\Libraries for all the plugins; build.cmd maps that folder to a drive letter and passes it here.
set(OVK_LIBRARIES "${CMAKE_SOURCE_DIR}/../../Libraries" CACHE PATH "Code\\Libraries: JUCE")
add_subdirectory(${OVK_LIBRARIES}/JUCE ${CMAKE_BINARY_DIR}/JUCE)

# The window's own fonts (fonts/, drawn by tools/FontMaker): the panel lettering and the display's dot letters
file(GLOB WANDERER_FONTS CONFIGURE_DEPENDS fonts/*.ttf)
if(WANDERER_FONTS)
    juce_add_binary_data(WandererFonts HEADER_NAME WandererFonts.h NAMESPACE wandererfonts SOURCES ${WANDERER_FONTS})
endif()

# The factory banks (data/banks/*.wandererbank), read by src/plugin/presets.cpp and written to
# Documents\Wanderer\Banks (Code\Libraries\PresetMenu)
file(GLOB WANDERER_BANKS CONFIGURE_DEPENDS data/banks/*.wandererbank)
juce_add_binary_data(WandererBanks HEADER_NAME WandererBanks.h NAMESPACE wandererbanks SOURCES ${WANDERER_BANKS})

# The libraries the synths of the line share, one copy each in Code\Libraries: the ARP tab, the presets' memory and
# the PRESETS tab, the look made of pictures
add_subdirectory(${OVK_LIBRARIES}/Arpeggiator ${CMAKE_BINARY_DIR}/Arpeggiator)
add_subdirectory(${OVK_LIBRARIES}/PresetMenu ${CMAKE_BINARY_DIR}/PresetMenu)
add_subdirectory(${OVK_LIBRARIES}/SkinLibrary ${CMAKE_BINARY_DIR}/SkinLibrary)

# Code shared by the plugin and the test program:
#   src/vital         what is taken from Vital (framework, half-band filters, parameter table)
#   src/engine        the new sound code (oscillators, mixer, the two filters, modulation busses, the voice)
#   src/plugin        the plugin: parameters, presets' form, the processor
#   src/ui            the window
file(GLOB_RECURSE WANDERER_SOURCES CONFIGURE_DEPENDS src/*.cpp)
list(REMOVE_ITEM WANDERER_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/src/plugin/plugin_entry.cpp)

set(WANDERER_DEFINES
    WANDERER_VERSION="${PROJECT_VERSION}"
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_DISPLAY_SPLASH_SCREEN=0
    JUCE_REPORT_APP_USAGE=0
    JUCE_VST3_CAN_REPLACE_VST2=0
    # No Direct2D inside the plugin (a patch in Code/Libraries/JUCE, see JUCE-patches.md there): a Direct3D device costs
    # about 50 MB for as long as the plugin's file is loaded
    OVK_NO_DIRECT2D=1)
if(MSVC)
    # MSVC doesn't announce SSE2 on x64; Vital's SIMD code looks for __SSE2__ (gcc and clang define it themselves)
    list(APPEND WANDERER_DEFINES __SSE2__=1 _ENABLE_EXTENDED_ALIGNED_STORAGE)
endif()

set(WANDERER_MODULES
    juce::juce_audio_basics juce::juce_audio_formats juce::juce_audio_processors juce::juce_audio_utils juce::juce_core
    juce::juce_data_structures juce::juce_events juce::juce_graphics juce::juce_gui_basics)

function(wanderer_common target)
    target_sources(${target} PRIVATE ${WANDERER_SOURCES})
    target_include_directories(${target} PRIVATE src)
    target_compile_definitions(${target} PRIVATE ${WANDERER_DEFINES})
    target_link_libraries(${target} PRIVATE ${WANDERER_MODULES} WandererBanks Arpeggiator PresetMenu SkinLibrary
        juce::juce_recommended_config_flags juce::juce_recommended_lto_flags)
    if(WANDERER_FONTS)
        target_link_libraries(${target} PRIVATE WandererFonts)
    endif()
    if(MSVC)
        # /fp:fast as Vital is built: its filters and fast maths are written for it
        target_compile_options(${target} PRIVATE /MP /fp:fast /bigobj /W3 /wd4100 /wd4244 /wd4267 /wd4305)
    endif()
endfunction()

# The plugin: a VST3 instrument, a standalone app and, on macOS, an Audio Unit. The side input is the mixer's EXTERNAL channel.
if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/src/plugin/plugin_processor.cpp)
    set(WANDERER_FORMATS VST3 Standalone)
    if(APPLE)
        list(APPEND WANDERER_FORMATS AU)
    endif()
    juce_add_plugin(Wanderer
        PRODUCT_NAME "Wanderer"
        COMPANY_NAME "AkaTorich"
        BUNDLE_ID "com.ovk.wanderer"
        PLUGIN_MANUFACTURER_CODE Ovkx
        PLUGIN_CODE Wndr
        FORMATS ${WANDERER_FORMATS}
        IS_SYNTH TRUE
        NEEDS_MIDI_INPUT TRUE
        NEEDS_MIDI_OUTPUT FALSE
        IS_MIDI_EFFECT FALSE
        EDITOR_WANTS_KEYBOARD_FOCUS FALSE
        VST3_CATEGORIES Instrument Synth
        AU_MAIN_TYPE kAudioUnitType_MusicDevice
        COPY_PLUGIN_AFTER_BUILD FALSE)
    target_sources(Wanderer PRIVATE src/plugin/plugin_entry.cpp)
    wanderer_common(Wanderer)
endif()

# Sound and window checks without a DAW
file(GLOB WANDERER_TESTS CONFIGURE_DEPENDS tests/*.cpp)
juce_add_console_app(WandererTest PRODUCT_NAME "WandererTest")
target_sources(WandererTest PRIVATE ${WANDERER_TESTS})
target_compile_definitions(WandererTest PRIVATE JUCE_STANDALONE_APPLICATION=1
    JUCE_MODAL_LOOPS_PERMITTED=1)   # WandererTest --window runs the message loop for a few seconds at a time
wanderer_common(WandererTest)
if(MSVC)
    # symbols for the test program: a crash in it shows its place
    target_compile_options(WandererTest PRIVATE /Zi)
    target_link_options(WandererTest PRIVATE /DEBUG)
endif()
