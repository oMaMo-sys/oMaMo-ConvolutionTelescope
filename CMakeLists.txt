cmake_minimum_required(VERSION 3.22)

# VERSION file is the single source of truth for the version
file(READ "${CMAKE_CURRENT_SOURCE_DIR}/VERSION" PROJECT_VERSION_STRING)
string(STRIP "${PROJECT_VERSION_STRING}" PROJECT_VERSION_STRING)

set(CMAKE_OSX_DEPLOYMENT_TARGET "11.0" CACHE STRING "Minimum macOS version")

project(oMaMo-ConvolutionTelescope VERSION ${PROJECT_VERSION_STRING} LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# JUCE is fetched and pinned here, so any machine (or CI runner) builds the same thing
include(FetchContent)
FetchContent_Declare(JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.4
    GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(JUCE)

set(TELESCOPE_SOURCES src/PluginProcessor.cpp)
set(TELESCOPE_DEFINES JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)

# ---- The plugin (VST3 + AU) ----
juce_add_plugin(ConvolutionTelescope
    COMPANY_NAME "oMaMo"
    BUNDLE_ID com.omamo.convolutiontelescope
    PLUGIN_MANUFACTURER_CODE OmMo
    PLUGIN_CODE CnTl
    FORMATS VST3 AU
    PRODUCT_NAME "Convolution Telescope FIR"
    VERSION ${PROJECT_VERSION_STRING}
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE)

target_sources(ConvolutionTelescope PRIVATE ${TELESCOPE_SOURCES})
target_include_directories(ConvolutionTelescope PRIVATE src)
target_compile_definitions(ConvolutionTelescope PUBLIC ${TELESCOPE_DEFINES})
target_link_libraries(ConvolutionTelescope
    PRIVATE juce::juce_audio_utils juce::juce_dsp
    PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_lto_flags juce::juce_recommended_warning_flags)

# ---- Headless render test: runs the processor without a host ----
juce_add_console_app(RenderTest PRODUCT_NAME "RenderTest")
target_sources(RenderTest PRIVATE tests/RenderTest.cpp ${TELESCOPE_SOURCES})
target_include_directories(RenderTest PRIVATE src)
target_compile_definitions(RenderTest PRIVATE ${TELESCOPE_DEFINES})
target_link_libraries(RenderTest
    PRIVATE juce::juce_audio_utils juce::juce_dsp
    PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_warning_flags)

message(STATUS "oMaMo-ConvolutionTelescope v${PROJECT_VERSION_STRING} configured")
