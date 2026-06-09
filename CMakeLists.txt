cmake_minimum_required(VERSION 3.22)
project(AmpSim VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Fast-math for all targets; exceptions must stay enabled for JUCE internals
add_compile_options(-O3 -ffast-math)

include(FetchContent)
FetchContent_Declare(JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG        8.0.7
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(AmpSim
    COMPANY_NAME              "defo-wd"
    PLUGIN_MANUFACTURER_CODE  Dfwd
    PLUGIN_CODE               Amsp
    FORMATS                   VST3 Standalone
    PRODUCT_NAME              "AmpSim"
    IS_SYNTH                  FALSE
    NEEDS_MIDI_INPUT          FALSE
    NEEDS_MIDI_OUTPUT         FALSE
    IS_MIDI_EFFECT            FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD   FALSE
)

target_sources(AmpSim PRIVATE
    cpp/plugin/PluginProcessor.cpp
    cpp/plugin/PluginEditor.cpp
)

target_include_directories(AmpSim PRIVATE
    cpp          # exposes cpp/faust/... and cpp/generated/...
)

juce_generate_juce_header(AmpSim)

target_compile_definitions(AmpSim PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
    FAUST_EXE=1
)

target_link_libraries(AmpSim
    PRIVATE
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)
