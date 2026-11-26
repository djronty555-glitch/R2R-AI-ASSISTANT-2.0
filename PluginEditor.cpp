#include "PluginEditor.h"

R2RAIAssistantAudioProcessorEditor::R2RAIAssistantAudioProcessorEditor(R2RAIAssistantAudioProcessor& p)
    : AudioProcessorEditor(&p), processor(p)
{
    setSize(640, 520);
    title.setText("R2R AI ASSISTANT  |  DJ R2R MUSIC", juce::dontSendNotification);
    title.setFont(juce::Font(22.0f, juce::Font::bold));
    title.setColour(juce::Label::textColourId, juce::Colours::cyan);
    addAndMakeVisible(title);

    apiKey.setTextToShowWhenEmpty("OpenAI API key (starts with sk-)", juce::Colours::grey);
    apiKey.setPasswordCharacter('*');
    addAndMakeVisible(apiKey);

    model.setText("gpt-4.1-mini", juce::dontSendNotification);
    model.setTextToShowWhenEmpty("Model name", juce::Colours::grey);
    addAndMakeVisible(model);

    conversation.setMultiLine(true);
    conversation.setReadOnly(true);
    conversation.setScrollbarsShown(true);
    conversation.setText("Welcome! Ask about EDM production, Circuit Remix, mixing, mastering, FX chains, or YouTube SEO.\n\n");
    addAndMakeVisible(conversation);

    prompt.setMultiLine(false);
    prompt.setTextToShowWhenEmpty("Ask R2R AI something…", juce::Colours::grey);
    prompt.onReturnKey = [this] { sendPrompt(); };
    addAndMakeVisible(prompt);

    send.onClick = [this] { sendPrompt(); };
    addAndMakeVisible(send);
    clear.onClick = [this] { conversation.clear(); };
    addAndMakeVisible(clear);

    status.setText("Online AI • Add API key to start • API usage may incur charges", juce::dontSendNotification);
    status.setColour(juce::Label::textColourId, juce::Colours::lightgrey);
    addAndMakeVisible(status);
}

R2RAIAssistantAudioProcessorEditor::~R2RAIAssistantAudioProcessorEditor() {}

void R2RAIAssistantAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff101722));
    g.setColour(juce::Colour(0xff26384b));
    g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(8), 10.0f, 1.0f);
}

void R2RAIAssistantAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced(14);
    title.setBounds(area.removeFromTop(36));
    area.removeFromTop(6);
    auto settings = area.removeFromTop(32);
    apiKey.setBounds(settings.removeFromLeft((int)(settings.getWidth() * 0.68f)).reduced(2));
    model.setBounds(settings.reduced(2));
    area.removeFromTop(8);
    status.setBounds(area.removeFromTop(22));
    area.removeFromTop(4);
    auto bottom = area.removeFromBottom(36);
    send.setBounds(bottom.removeFromRight(76));
    bottom.removeFromRight(8);
    clear.setBounds(bottom.removeFromRight(70));
    prompt.setBounds(bottom.reduced(2));
    area.removeFromBottom(6);
    conversation.setBounds(area);
}

void R2RAIAssistantAudioProcessorEditor::setStatus(const juce::String& s)
{
    status.setText(s, juce::dontSendNotification);
}

void R2RAIAssistantAudioProcessorEditor::sendPrompt()
{
    const auto userText = prompt.getText().trim();
    const auto key = apiKey.getText().trim();
    const auto selectedModel = model.getText().trim();

    if (userText.isEmpty()) return;
    if (key.isEmpty()) { setStatus("Please enter your API key first."); return; }

    prompt.clear();
    conversation.insertTextAtCaret("YOU: " + userText + "\n\n");
    setStatus("Connecting to AI…");
    send.setEnabled(false);

    auto* editor = this;
    std::thread([editor, key, selectedModel, userText, system = systemPrompt]()
    {
        juce::String responseText;
        juce::String errorText;
        juce::DynamicObject::Ptr body = new juce::DynamicObject();
        body->setProperty("model", selectedModel.isNotEmpty() ? selectedModel : "gpt-4.1-mini");
        juce::Array<juce::var> messages;
        juce::DynamicObject::Ptr sys = new juce::DynamicObject();
        sys->setProperty("role", "system");
        sys->setProperty("content", system);
        messages.add(juce::var(sys.get()));
        juce::DynamicObject::Ptr user = new juce::DynamicObject();
        user->setProperty("role", "user");
        user->setProperty("content", userText);
        messages.add(juce::var(user.get()));
        body->setProperty("messages", messages);

        auto json = juce::JSON::toString(juce::var(body.get()));
        juce::URL url("https://api.openai.com/v1/chat/completions");
        url = url.withPOSTData(json);
        juce::URL::InputStreamOptions opts(juce::URL::ParameterHandling::inPostBody);
        opts.withConnectionTimeoutMs(30000)
            .withExtraHeaders("Authorization: Bearer " + key + "\r\nContent-Type: application/json\r\n");
        auto stream = url.createInputStream(opts);
        if (stream != nullptr)
        {
            auto raw = stream->readEntireStreamAsString();
            auto parsed = juce::JSON::parse(raw);
            if (parsed.isObject())
            {
                auto choices = parsed.getProperty("choices", juce::var()).getArray();
                if (choices != nullptr && !choices->isEmpty())
                {
                    auto message = (*choices)[0].getProperty("message", juce::var());
                    responseText = message.getProperty("content", juce::var()).toString();
                }
                if (responseText.isEmpty())
                    errorText = parsed.getProperty("error", juce::var()).getProperty("message", juce::var()).toString();
            }
            else errorText = "Could not parse API response.";
        }
        else errorText = "Connection failed. Check internet/API key and retry.";

        juce::MessageManager::callAsync([editor, responseText, errorText]()
        {
            editor->send.setEnabled(true);
            if (responseText.isNotEmpty())
            {
                editor->conversation.insertTextAtCaret("R2R AI: " + responseText + "\n\n");
                editor->setStatus("Ready");
            }
            else
            {
                editor->conversation.insertTextAtCaret("ERROR: " + (errorText.isNotEmpty() ? errorText : "No response") + "\n\n");
                editor->setStatus("Request failed");
            }
        });
    }).detach();
}
