cmake_minimum_required(VERSION 3.22)
project(R2R_AI_Assistant VERSION 0.1.0)

include(FetchContent)
FetchContent_Declare(juce
  GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
  GIT_TAG 8.0.6
)
FetchContent_MakeAvailable(juce)

juce_add_plugin(R2RAIAssistant
  COMPANY_NAME "DJ R2R Music"
  PRODUCT_NAME "R2R AI Assistant"
  PLUGIN_MANUFACTURER_CODE R2RM
  PLUGIN_CODE R2AI
  FORMATS VST3 Standalone
  IS_SYNTH FALSE
  IS_MIDI_EFFECT FALSE
  NEEDS_MIDI_INPUT FALSE
  NEEDS_MIDI_OUTPUT FALSE
  EDITOR_WANTS_KEYBOARD_FOCUS TRUE
)

target_sources(R2RAIAssistant PRIVATE
  Source/PluginProcessor.cpp
  Source/PluginProcessor.h
  Source/PluginEditor.cpp
  Source/PluginEditor.h
)
target_compile_features(R2RAIAssistant PRIVATE cxx_std_17)
target_compile_definitions(R2RAIAssistant PRIVATE
  JUCE_WEB_BROWSER=0
  JUCE_USE_CURL=0
  JUCE_VST3_CAN_REPLACE_VST2=0
)
target_link_libraries(R2RAIAssistant PRIVATE
  juce::juce_audio_utils
  juce::juce_gui_extra
  juce::juce_dsp
  PUBLIC juce::juce_recommended_config_flags
  juce::juce_recommended_warning_flags
)
