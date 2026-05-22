cmake_minimum_required(VERSION 3.22)

# Read version from VERSION file (single source of truth)
file(READ "${CMAKE_CURRENT_SOURCE_DIR}/VERSION" PROJECT_VERSION_STRING)
string(STRIP "${PROJECT_VERSION_STRING}" PROJECT_VERSION_STRING)

project(oMaMo-ConvolutionTelescope VERSION ${PROJECT_VERSION_STRING})

# Find JUCE — adjust the path if JUCE is installed elsewhere
# find_package(JUCE CONFIG REQUIRED)

# Uncomment and configure once JUCE is set up:
# juce_add_plugin(ConvolutionTelescope
#     COMPANY_NAME "oMaMo"
#     PLUGIN_MANUFACTURER_CODE OmMo
#     PLUGIN_CODE CnTl
#     FORMATS VST3 AU Standalone
#     PRODUCT_NAME "Convolution Telescope FIR"
# )

# target_sources(ConvolutionTelescope PRIVATE
#     src/PluginProcessor.cpp
#     src/PluginEditor.cpp
# )

# target_include_directories(ConvolutionTelescope PRIVATE include)

message(STATUS "oMaMo-ConvolutionTelescope v${PROJECT_VERSION_STRING} configured")
