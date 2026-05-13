cmake_minimum_required(VERSION 3.15)
project(HasanToneSuite VERSION 1.0.0)

# JUCE setup
set(JUCE_ENABLE_MODULE_SOURCE_GROUPS ON)
add_subdirectory(JUCE)

# Plugin target
juce_add_plugin(HasanToneSuite
    COMPANY_NAME "Hasan Badem"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    PLUGIN_MANUFACTURER_CODE Hasn
    PLUGIN_CODE H001
    FORMATS VST3 Standalone
    PRODUCT_NAME "HasanToneSuite"
    VST3_CATEGORIES "Fx" "Distortion"
)

juce_generate_juce_header(HasanToneSuite)

# Source files
target_sources(HasanToneSuite
    PRIVATE
        source/core/PluginProcessor.cpp
        source/core/PluginProcessor.h
        source/core/PluginWrapper.cpp
        source/gui/PluginEditor.cpp
        source/gui/PluginEditor.h
        source/dsp/DspChain.h
        source/dsp/NoiseGate.h
)

# JUCE modules
target_compile_definitions(HasanToneSuite
    PUBLIC
        JUCE_DISPLAY_SPLASH_SCREEN=0
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(HasanToneSuite
    PRIVATE
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)
