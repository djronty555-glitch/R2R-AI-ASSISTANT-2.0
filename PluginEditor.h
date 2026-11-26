#pragma once
#include "PluginProcessor.h"

class R2RAIAssistantAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit R2RAIAssistantAudioProcessorEditor(R2RAIAssistantAudioProcessor&);
    ~R2RAIAssistantAudioProcessorEditor() override;
    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void sendPrompt();
    void setStatus(const juce::String&);

    R2RAIAssistantAudioProcessor& processor;
    juce::Label title, status;
    juce::TextEditor apiKey, model, conversation, prompt;
    juce::TextButton send{"Send"};
    juce::TextButton clear{"Clear"};
    juce::String systemPrompt =
        "You are R2R AI Assistant for DJ R2R Music. Help with DJ remix production, "
        "EDM, Circuit Remix, Psy Trance, mixing, mastering, sound design, lyrics, "
        "YouTube music metadata and workflow. Respond in the language the user uses, "
        "especially Hindi or English. Give practical, structured suggestions.";

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(R2RAIAssistantAudioProcessorEditor)
};
