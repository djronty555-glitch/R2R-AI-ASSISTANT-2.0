#include "PluginProcessor.h"
#include "PluginEditor.h"

R2RAIAssistantAudioProcessor::R2RAIAssistantAudioProcessor()
    : AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true))
{
}

bool R2RAIAssistantAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::mono()
        || layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

void R2RAIAssistantAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    // V1 is a chat assistant, not an audio processor. Pass audio through untouched.
}

juce::AudioProcessorEditor* R2RAIAssistantAudioProcessor::createEditor()
{
    return new R2RAIAssistantAudioProcessorEditor(*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new R2RAIAssistantAudioProcessor();
}
